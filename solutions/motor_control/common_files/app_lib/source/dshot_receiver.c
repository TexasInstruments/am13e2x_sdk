/*
 * dshot_receiver.c — DShot Receiver Engine
 *
 * Implements the complete DShot receiver state machine for the
 * 3shunt_drv8300drge_am13e230x_lp motor control project.
 *
 * Ported from Dshot_Standalone/main.c (receiver engine only).
 * Commander code (TIMG12, DMA CH1, PA3, DShotCommander) is NOT present.
 *
 * Hardware used:
 *   TIMG4  — input capture (baud detect + edge timing) / PWM output (BiDShot reply)
 *   DMA0_CH2 — P→M for RX (32 half-period captures), M→P for TX (23 reply words)
 *   PA26   — bidirectional DShot signal pin (pull-up for BiDShot)
 *
 * State machine overview:
 *   Power-on:  ioirq = entryirq  (rising-edge period measurement)
 *   After baud detect: ioirq = dshotirq, iodma = dshotdma
 *   dshotirq: detects frame gap (LOAD overflow), reads polarity, arms DMA RX
 *   dshotdma: PATH1=TX complete→dshotreset; PATH2=BiDShot TX arm; PATH3=RX decode
 */

#include "dshot_receiver.h"
#include "motor_common.h" /* MOTOR_Vars_t, MOTOR_Handle, MOTOR_InputCtrl_t */
#include "motor_params.h" /* MOTOR_DRONE2312_RATED_SPEED_Hz, MOTOR_DRONE2312_NUM_POLE_PAIRS */

/* ── Shared state variables ──────────────────────────────────────────────── */

volatile float32_t throt    = 0;  /* decoded throttle (0–2000, negative in 3D reverse) */
volatile int       ertm     = 0;  /* electrical revolution time in µs (0 = stopped)    */
volatile int       erpm     = 0;  /* electrical RPM (informational, not used by engine) */
volatile int       temp1    = 0;  /* ESC temperature °C (written by application)        */
volatile int       temp2    = 0;  /* motor temperature °C (written by application)      */
volatile int       volt     = 0;  /* DC bus voltage raw (written by application)        */
volatile int       curr     = 0;  /* phase current raw (written by application)         */
volatile int       csum     = 0;  /* checksum (reserved)                                */
volatile int       dshotval = 0;  /* pre-encoded eRPM value for next BiDShot reply      */
volatile int       beepval  = -1; /* beacon value (reserved, not used in this port)     */

char telreq     = 0; /* telemetry request flag (set on TLM bit in frame)  */
char dshotext   = 0; /* extended telemetry enable (cmd 13/14)             */
char throt_mode = 0; /* 0=unidirectional, 1=3D bidirectional              */
char dshotinv   = 0; /* 0=normal DShot, 1=BiDShot (line idles HIGH)       */

/* ── DShot timer state ───────────────────────────────────────────────────── */

volatile uint16_t dshotarr1 = 0; /* frame-gap timeout: 1 bit period in timer counts */
volatile uint16_t dshotarr2 = 0; /* BiDShot reply bit period (2.5× DShot rate)      */

uint32_t dshotbuf1[32]; /* RX buffer: 32 half-period captures from DMA     */

/*
 * dshotbuf2[23] — BiDShot reply buffer.
 * Encoding for MSPM0 timer with ZACT_CCP_LOW | CUACT_CCP_HIGH:
 *   value = 0           → CC=0 → output HIGH immediately → NRZI "high" state
 *   value = dshotarr2+1 → CC unreachable → output stays LOW → NRZI "low" state
 * Initialized to 0 (all HIGH = idle-high for BiDShot line).
 * Dynamically encoded by dshotEncodeReply() before each TX.
 */
uint32_t dshotbuf2[23] = {-1, -1, 0, -1, 0, -1, -1, 0, -1, 0, -1, -1, 0, -1, 0, -1, 0, -1, -1, -1};

/* ── Function pointer dispatch (called from ISR handlers in isr.c) ──────── */

volatile Func ioirq = 0; /* timer ISR dispatch: entryirq → dshotirq after baud detect */
volatile Func iodma = 0; /* DMA ISR dispatch: dshotdma after baud detect              */

uint32_t dShot_intSource = 0; /* pending interrupt source read in TIMG4_0_IRQHandler */

/* ── Internal state ──────────────────────────────────────────────────────── */

/* Baud detection state (used by entryirq) */
static int n = 0; /* edge count (first capture discarded) */
static int d = 0; /* last detected speed index            */

/* Debug/diagnostic (not used in production) */
volatile int m_found       = 0; /* last detected m value from entryirq */
volatile int decoded_frame = 0; /* last decoded 16-bit frame           */

/* ── Forward declarations ────────────────────────────────────────────────── */

void        entryirq(void); /* baud detection ISR — non-static (called via ioirq ptr) */
static void dshotirq(void);
static void dshotdma(void);
static int  dshotcrc(int x, int inv);
static void dshotreset(void);
static void dshotresync(void);

/* ── initio ──────────────────────────────────────────────────────────────── */

/*
 * initio() — set ioirq to entryirq to start baud detection.
 * Called from DShot_ReceiverInit().
 * Taken verbatim from Dshot_Standalone/main.c.
 */
void initio(void)
{
    ioirq = entryirq;
}

/* ── entryirq ────────────────────────────────────────────────────────────── */

/*
 * entryirq() — auto-baud detection ISR (called via ioirq on CC0_UP_EVENT).
 *
 * Measures the period between consecutive rising edges on PA26.
 * After 4 consistent measurements at the same DShot speed, transitions to
 * dshotirq/dshotdma and configures dshotarr1/dshotarr2.
 *
 * Speed detection:
 *   m=3 → DShot1200 (bit period < CLK/800000 = 125 counts @ 100MHz)
 *   m=2 → DShot600  (bit period < CLK/400000 = 250 counts)
 *   m=1 → DShot300  (bit period < CLK/200000 = 500 counts)
 *   m=0 → DShot150  (bit period < CLK/100000 = 1000 counts)
 *
 * Adapted from Dshot_Standalone/main.c entryirq():
 *   - Removed GPIO toggle debug calls (GPIO_GRP_0 not present in motor ctrl project)
 *   - All timing and state machine logic is identical.
 */
void entryirq(void)
{
    int t = (int)DL_Timer_getCaptureCompareValue(APP_TIMER_INST, DL_TIMER_CC_0_INDEX);
    if (!n++)
    {
        return; /* first capture is always invalid — skip */
    }

    int m = 3;
    while (t >= (int)CLK_CNT(APP_DSHOT_TIMER_CLOCK, 800000U))
    {
        t >>= 1;
        --m;
    }

    m_found = m;

    if (d != m)
    { /* speed changed — restart detection */
        d = m;
        n = 1;
        return;
    }
    if (m < 0 || n < 4)
    {
        return; /* need 4 consistent samples */
    }

    /* Baud rate confirmed — switch to DShot receive mode */
    ioirq = dshotirq;
    iodma = dshotdma;

    /*
     * dshotarr1 = 1 bit period in timer counts.
     *   150000 << m gives the bit-rate frequency in Hz:
     *     m=0 → 150kHz → 6.67µs per bit (DShot150)
     *     m=1 → 300kHz → 3.33µs per bit (DShot300)
     *     m=2 → 600kHz → 1.67µs per bit (DShot600)
     *     m=3 → 1200kHz → 0.83µs per bit (DShot1200)
     *   Timer resets on every edge; if no edge arrives within 1 bit period
     *   the LOAD overflow fires → frame gap detected.
     *
     * dshotarr2 = BiDShot reply bit period.
     *   Reply is sent at 2.5× the DShot bit rate per the BiDShot spec.
     *   375000 << m = 2.5 × (150000 << m).
     */
    dshotarr1 = (uint16_t)(CLK_CNT(APP_DSHOT_TIMER_CLOCK, (uint32_t)(75000 << m)) - 1U);
    dshotarr2 = (uint16_t)(CLK_CNT(APP_DSHOT_TIMER_CLOCK, (uint32_t)(375000 << m)) - 1U);

    /*
     * Switch from CC0_UP interrupt (rising-edge period measurement) to
     * LOAD interrupt (timer overflow = frame gap detection).
     * Set ARR = dshotarr1 so overflow fires after 1 bit period of silence.
     */
    DL_TimerG_clearInterruptStatus(APP_TIMER_INST, DL_TIMERG_INTERRUPT_LOAD_EVENT | DL_TIMERG_INTERRUPT_CC0_UP_EVENT);
    DL_TimerG_enableInterrupt(APP_TIMER_INST, DL_TIMERG_INTERRUPT_LOAD_EVENT);
    DL_TimerG_disableInterrupt(APP_TIMER_INST, DL_TIMERG_INTERRUPT_CC0_UP_EVENT);

    DL_TimerG_stopCounter(APP_TIMER_INST);
    DL_TimerG_setLoadValue(APP_TIMER_INST, dshotarr1);

    /*
     * Change capture trigger to both edges (rising and falling) so DMA
     * captures both the low-time and high-time of each DShot bit.
     */
    DL_TimerG_setCaptureCompareCtl(
        APP_TIMER_INST, DL_TIMER_CC_MODE_CAPTURE,
        (DL_TIMER_CC_ZCOND_TRIG_EDGE | DL_TIMER_CC_ACOND_TIMCLK | DL_TIMER_CC_CCOND_TRIG_EDGE), DL_TIMER_CC_0_INDEX);

    DL_TimerG_startCounter(APP_TIMER_INST);

    m_found = m;
}

/* ── dshotirq ────────────────────────────────────────────────────────────── */

/*
 * dshotirq() — frame gap handler (called via ioirq on LOAD overflow).
 *
 * A LOAD overflow means no edge arrived for 1 full bit period = frame gap.
 * On each frame gap:
 *   1. Read PA26 pin level to detect DShot polarity (normal vs BiDShot)
 *   2. Disable LOAD interrupt (DMA takes over; dshotresync re-enables it)
 *   3. Arm DMA RX to capture 32 half-periods into dshotbuf1[]
 *
 * Taken verbatim from Dshot_Standalone/main.c dshotirq().
 */
static void dshotirq(void)
{
    if (dShot_intSource == DL_TIMER_IIDX_LOAD)
    {
        /*
         * Detect DShot polarity by reading PA26 during the frame gap:
         *   HIGH during silence → BiDShot (idles high, open-drain pull-up)
         *   LOW  during silence → normal DShot (idles low)
         */
        dshotinv = (DL_GPIO_readPins(APP_RECEIVER_GPIO_PORT, APP_RECEIVER_GPIO_PIN) > 0U) ? 1 : 0;

        /* Disable LOAD interrupt — DMA handles the rest of this frame */
        DL_TimerG_disableInterrupt(APP_TIMER_INST, DL_TIMERG_INTERRUPT_LOAD_EVENT);

        /* Arm DMA: capture 32 half-periods from TIMG4 CC → dshotbuf1[] */
        HAL_setDSHOTTIMERDMATriggerRX((uint32_t)&dshotbuf1[0], 32U);
    }
}

/* ── dshotreset ──────────────────────────────────────────────────────────── */

/*
 * dshotreset() — switch TIMG4 and PA26 back to input capture (RX) mode.
 *
 * Called after a BiDShot reply TX completes (PATH 1 in dshotdma).
 * Restores the timer to both-edge capture mode, switches PA26 back to input,
 * re-routes the DMA trigger to CC0_UP_EVENT, and re-arms RX DMA.
 *
 * Taken verbatim from Dshot_Standalone/main.c dshotreset().
 */
static void dshotreset(void)
{
    // Stop everything
    HAL_DisableDSHOTTIMERDMATrigger();

    DL_TimerG_clearInterruptStatus(APP_TIMER_INST, DL_TIMERG_INTERRUPT_LOAD_EVENT | DL_TIMERG_INTERRUPT_CC0_UP_EVENT);

    DL_TimerG_setCaptureCompareCtl(
        APP_TIMER_INST, DL_TIMER_CC_MODE_CAPTURE,
        (DL_TIMER_CC_ZCOND_TRIG_EDGE | DL_TIMER_CC_ACOND_TIMCLK | DL_TIMER_CC_CCOND_TRIG_EDGE), DL_TIMER_CC_0_INDEX);

    /* set pin to input */
    DL_GPIO_setInputEnableBit(APP_RECEIVER_GPIO_PINCM, DL_GPIO_INPUT_ENABLE);
    DL_TimerG_setCCPDirection(APP_TIMER_INST, DL_TIMER_CC0_INPUT);

    DL_TimerG_clearInterruptStatus(APP_TIMER_INST, DL_TIMERG_INTERRUPT_LOAD_EVENT | DL_TIMERG_INTERRUPT_CC0_UP_EVENT);
    DL_TimerG_disableEvent(APP_TIMER_INST, DL_TIMERG_GEN_EVENT1, (DL_TIMER_EVENT_LOAD_EVENT));
    DL_TimerG_enableEvent(APP_TIMER_INST, DL_TIMERG_GEN_EVENT1, (DL_TIMER_EVENT_CC0_UP_EVENT));

    DL_TimerG_setLoadValue(APP_TIMER_INST, dshotarr1);
    DL_Timer_setTimerCount(APP_TIMER_INST, 0); /* restart counter from 0 */

    // Re-arm DMA for RX (input capture)
    HAL_setDSHOTTIMERDMATriggerRX((uint32_t)&dshotbuf1[0], 32);
}

/* ── dshotresync ─────────────────────────────────────────────────────────── */

/*
 * dshotresync() — error recovery on CRC error or invalid pulse timing.
 *
 * Re-arms the LOAD interrupt so dshotirq() can detect the next frame gap.
 * For BiDShot, calls dshotreset() first to restore input capture mode.
 *
 * Taken verbatim from Dshot_Standalone/main.c dshotresync().
 */
static void dshotresync(void)
{
    /* For BiDShot: reset timer to input capture mode first */
    if (dshotinv)
    {
        dshotreset();
    }

    /* Disable DMA channel (for non-BiDShot path; already disabled in dshotreset for BiDShot) */
    HAL_DisableDSHOTTIMERDMATrigger();

    /* Re-arm the LOAD interrupt so dshotirq() can detect the next frame gap
       and re-arm DMA for the next frame */
    DL_TimerG_setLoadValue(APP_TIMER_INST, dshotarr1);
    DL_TimerG_clearInterruptStatus(APP_TIMER_INST, DL_TIMERG_INTERRUPT_LOAD_EVENT);
    DL_TimerG_enableInterrupt(APP_TIMER_INST, DL_TIMERG_INTERRUPT_LOAD_EVENT);
}

/* ── dshotcrc ────────────────────────────────────────────────────────────── */

/*
 * dshotcrc() — compute/verify 4-bit DShot CRC.
 *   x   = 16-bit frame value (CRC is in bits [3:0])
 *   inv = 1 for BiDShot (CRC nibble is bitwise-inverted in the frame)
 * Returns 0 if CRC is valid, non-zero if invalid.
 *
 * Taken verbatim from Dshot_Standalone/main.c dshotcrc().
 */
static int dshotcrc(int x, int inv)
{
    int a = x;
    for (int b = x; b >>= 4; a ^= b)
        ;
    if (inv)
    {
        a = ~a;
    }
    return a & 0xf;
}

/* ── dshotdma ────────────────────────────────────────────────────────────── */

/*
 * dshotdma() — DMA complete handler (called via iodma from DSHOT_TIMER_DMA_Handler).
 *
 * Three paths:
 *
 * PATH 1 — TX COMPLETE (DMA was M→P = BiDShot reply just sent):
 *   Switch timer back to input capture (RX) mode via dshotreset().
 *   Pre-encode the next reply while waiting for the next frame.
 *
 * PATH 2 — BIDSHOT TX ARM (RX DMA complete, dshotinv=1):
 *   Stop RX DMA, encode reply, switch PA26 to output, arm TX DMA,
 *   set 30µs output delay.
 *   Falls through to PATH 3 to decode the received frame.
 *
 * PATH 3 — RX DECODE (always runs after PATH 2 or when dshotinv=0):
 *   Decode 32 half-periods in dshotbuf1[] into a 16-bit DShot frame.
 *   Validate CRC. Extract throttle value and telemetry bit.
 *   Handle special commands (3D mode, extended telemetry, etc.).
 *
 * Adapted from Dshot_Standalone/main.c dshotdma():
 *   - Removed GPIO debug toggle (GPIO_GRP_0_DEBUG_PIN not in motor ctrl project)
 *   - All protocol logic is identical.
 */
static void dshotdma(void)
{
    static const char gcr[] = {0x19, 0x1b, 0x12, 0x13, 0x1d, 0x15, 0x16, 0x17,
                               0x1a, 0x09, 0x0a, 0x0b, 0x1e, 0x0d, 0x0e, 0x0f};
    static int        cmd, cnt, rep;

    /* if memory to peripheral ,ie in TX mode */
    if (HAL_isDSHOTTIMERDMAinTX())
    { /* prepare the dshotbuf2 frame to send for case of Bidirectional DShot*/
        /* once a TX is done we switch back the timer to capture mode */
        dshotreset();
        if (!dshotval)
        {
            int a = ertm ? __min(ertm, 65408) : 65408;
            int b = 0;
            while (a > 511)
            {
                a >>= 1, ++b;  // Convert RPM to 12 bit format, this is the normalization step
            }
            dshotval = a | (b << 9);  // dshotval = mantissa | (exponent << 9)
        }
        int val = (int)dshotval;               /* read volatile once to avoid undefined evaluation order */
        int a   = val << 4 | dshotcrc(val, 1); /* Append CRC 4 bits, note CRC is inverted */
        int b   = 0;

        /* GCR Encoding (16-bit -> 20-bit) , b is the 20-bit GCR-encoded value after this loop */
        for (int i = 0, j = 0; i < 16; i += 4, j += 5)
        {
            b |= gcr[a >> i & 0xf] << j;
        }

        /* NRZL Bit Encoding */
        for (int p = -1, i = 19; i >= 0; --i)
        {
            if (b >> i & 1)
            {
                p = ~p;
            }
            dshotbuf2[20 - i] = p;
        }
        if (!rep || !--rep)
        {
            dshotval = 0;
        }
        return;
    }

    if (dshotinv)
    {  // Bidirectional DSHOT
        /* Disable DMA channel */

        HAL_DisableDSHOTTIMERDMATrigger();

        /* Clear events and interrupt status */
        DL_TimerG_clearInterruptStatus(APP_TIMER_INST,
                                       DL_TIMERG_INTERRUPT_LOAD_EVENT | DL_TIMERG_INTERRUPT_CC0_UP_EVENT);
        DL_Timer_clearEventsStatus(APP_TIMER_INST, DL_TIMERG_GEN_EVENT1,
                                   DL_TIMER_EVENT_CC0_UP_EVENT | DL_TIMER_EVENT_LOAD_EVENT);
        DL_TimerG_disableEvent(APP_TIMER_INST, DL_TIMERG_GEN_EVENT1, (DL_TIMER_EVENT_CC0_UP_EVENT));

        /* Set to PWM output and inverted mode */
        DL_TimerG_setCaptureCompareCtl(
            APP_TIMER_INST, DL_TIMER_CC_MODE_COMPARE,
            (DL_TIMER_CC_ZCOND_NONE | DL_TIMER_CC_ACOND_TIMCLK | DL_TIMER_CC_CCOND_NOCAPTURE), DL_TIMER_CC_0_INDEX);

        /* set action to high and make zero event occur to force the output to high state*/
        DL_Timer_setCaptureCompareAction(APP_TIMER_INST, (DL_TIMER_CC_ZACT_CCP_HIGH | DL_TIMER_CC_CUACT_CCP_HIGH),
                                         DL_TIMER_CC_0_INDEX);
        DL_Timer_setTimerCount(APP_TIMER_INST, -1);

        // Force update the CC value to 0
        DL_TimerG_setCaptCompUpdateMethod(APP_TIMER_INST, DL_TIMER_CC_UPDATE_METHOD_IMMEDIATE,
                                          DL_TIMERG_CAPTURE_COMPARE_0_INDEX);
        DL_TimerG_setCaptureCompareValue(APP_TIMER_INST, 0, DL_TIMER_CC_0_INDEX);
        DL_TimerG_setCaptCompUpdateMethod(APP_TIMER_INST, DL_TIMER_CC_UPDATE_METHOD_ZERO_OR_LOAD_EVT,
                                          DL_TIMERG_CAPTURE_COMPARE_0_INDEX);

        /* Configure inverted PWM */
        DL_Timer_setCaptureCompareAction(APP_TIMER_INST, (DL_TIMER_CC_ZACT_CCP_LOW | DL_TIMER_CC_CUACT_CCP_HIGH),
                                         DL_TIMER_CC_0_INDEX);

        /* set pin to output */
        DL_GPIO_setInputEnableBit(APP_RECEIVER_GPIO_PINCM, DL_GPIO_INPUT_DISABLE);
        DL_TimerG_setCCPDirection(APP_TIMER_INST, DL_TIMER_CC0_OUTPUT);

        HAL_setDSHOTTIMERDMATriggerTX((uint32_t)&dshotbuf2[0], 23);

        __disable_irq();
        DL_TimerG_setLoadValue(APP_TIMER_INST, dshotarr2);
        DL_Timer_setTimerCount(APP_TIMER_INST, dshotarr2 - CLK_CNT(APP_DSHOT_TIMER_CLOCK, 33333));  // 30us output delay
        DL_TimerG_enableEvent(APP_TIMER_INST, DL_TIMERG_GEN_EVENT1, (DL_TIMER_EVENT_LOAD_EVENT));
        __enable_irq();
    }

    /* decode the DShot packet */
    int      x = 0;
    uint32_t y = (uint32_t)(dshotarr1 + 1U); /* Two bit time */
    uint32_t z = y >> 2U;                    /* Half-bit time */
    for (int i = 0; i < 32; i += 2)
    {
        if (i && dshotbuf1[i] >= y)
        { /* Invalid pulse timing */
            dshotresync();
            return;
        }
        x <<= 1;
        if (dshotbuf1[i + 1U] >= z)
        {
            x |= 1; /* High time > one-fourth bit time is condition to detect bit as 1 */
        }
    }
    decoded_frame = x;
    if (dshotcrc(x, dshotinv))
    {  // Invalid checksum
        dshotresync();
        return;
    }

    int tlm   = x & 0x10;  // Extract Telemetry bit
    x       >>= 5;         // 11 bit Trottle data
    if (!x || x > 47)
    {
        if (tlm)
        {
            telreq = 1;  // Telemetry request
        }
        throt = x ? throt_mode ? (x > 1047 ? x - 1047 : 47 - x) << 1 : x - 47 : 0;
        cmd   = 0;
        return;
    }
    if (!tlm || ertm)
    {
        return;  // Telemetry bit must be set, motor must be stopped
    }

    /* Clear counter if command in not consecutive */
    if (cmd != x)
    {
        cmd = x;
        cnt = 0;
    }
    /* limit counting of repeated packets to 10 */
    if (cnt < 10)
    {
        ++cnt;
    }

    /* Dispatch special commands after required repeat count */
    switch (cmd)
    {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            // DSHOT_CMD_BEACON1..5 — play beacon (audio not available in this port)
            break;
        case 7:  // DSHOT_CMD_SPIN_DIRECTION_1
            if (cnt == 6)
            { /* cfg.revdir = 0; */
            }
            break;
        case 8:  // DSHOT_CMD_SPIN_DIRECTION_2
            if (cnt == 6)
            { /* cfg.revdir = 1; */
            }
            break;
        case 9:  // DSHOT_CMD_3D_MODE_OFF
            if (cnt == 6)
            {
                throt_mode = 0;
            }
            break;
        case 10:  // DSHOT_CMD_3D_MODE_ON
            if (cnt == 6)
            {
                throt_mode = 1;
            }
            break;
        case 12:  // DSHOT_CMD_SAVE_SETTINGS
            if (cnt != 6)
            {
                break;
            }
            /* beepval = savecfg(); */
            break;
        case 13:  // DSHOT_CMD_EXTENDED_TELEMETRY_ENABLE
            if (cnt == 6)
            {
                dshotext = 1;
                dshotval = 0xe00;  // Send enable confirmation
                rep      = 10;
            }
            break;
        case 14:  // DSHOT_CMD_EXTENDED_TELEMETRY_DISABLE
            if (cnt == 6)
            {
                dshotext = 0;
                dshotval = 0xeff;  // Send disable confirmation
                rep      = 10;
            }
            break;
        case 20:  // DSHOT_CMD_SPIN_DIRECTION_NORMAL
            if (cnt == 6)
            { /* flipdir = 0; */
            }
            break;
        case 21:  // DSHOT_CMD_SPIN_DIRECTION_REVERSED
            if (cnt == 6)
            { /* flipdir = 1; */
            }
            break;
        case 47:  // Reset settings
            if (cnt != 6)
            {
                break;
            }
            /*beepval = resetcfg();*/
            break;
    }
}
/* ── autotelem ───────────────────────────────────────────────────────────── */

/*
 * autotelem() — schedule extended DShot telemetry value updates.
 *
 * Cycles through 4 telemetry types every time it is called:
 *   0: ESC temperature  (0x200 | temp1)
 *   1: Motor temperature (0x800 | temp2)
 *   2: Voltage          (0x400 | volt/4 scaled)
 *   3: Current          (0x600 | curr scaled)
 *
 * Only runs when dshotext=1 (enabled by DSHOT_CMD_EXTENDED_TELEMETRY_ENABLE).
 * Sets dshotval atomically (IRQ-disabled) so dshotEncodeReply() picks it up.
 *
 * Taken verbatim from Dshot_Standalone/main.c autotelem().
 */
static void autotelem(void)
{
    static int n_telem = 0;
    int        x       = 0;

    if (!dshotext)
    {
        return;
    }

    switch (n_telem++)
    {
        case 0:
            x = 0x200 | (temp1 & 0xff); /* ESC temp °C   */
            break;
        case 1:
            x = 0x800 | (temp2 & 0xff); /* motor temp °C */
            break;
        case 2:
            x = 0x400 | ((volt * 41 >> 10) & 0xff); /* voltage V/4   */
            break;
        case 3:
            x       = 0x600 | ((curr * 41 >> 12) & 0xff); /* current A     */
            n_telem = 0;
            break;
        default:
            n_telem = 0;
            break;
    }

    __disable_irq();
    if (!dshotval)
    {
        dshotval = x;
    }
    __enable_irq();
}

/* ── Lifecycle functions ─────────────────────────────────────────────────── */

void DShot_ReceiverInit(void)
{
    /* Initialize TIMG4 and PA26 */
    APP_TIMER_INIT();

    /* Set ioirq = entryirq to start baud detection */
    initio();

    /* Enable TIMG4 timer interrupt (NVIC) */
    NVIC_EnableIRQ(APP_TIMER_INT);

    HAL_DisableDSHOTTIMERDMATrigger();

    /* Clear and enable DMA complete interrupt (NVIC) */
    DL_DMA_clearInterruptStatus(APP_DSHOT_TIMER_DMA_DMA_INST, APP_DSHOT_TIMER_DMA_CHANNEL_INTERRUPT_MASK);
    NVIC_EnableIRQ(DSHOT_TIMER_DMA);
}

void DShot_ReceiverDeInit(void)
{
    /* Reset baud detection state */
    n = 0;

    /* Stop DMA */
    HAL_DisableDSHOTTIMERDMATrigger();

    /* Disable NVIC interrupts */
    NVIC_DisableIRQ(APP_TIMER_INT);
    DL_DMA_clearInterruptStatus(APP_DSHOT_TIMER_DMA_DMA_INST, APP_DSHOT_TIMER_DMA_CHANNEL_INTERRUPT_MASK);
    NVIC_DisableIRQ(DSHOT_TIMER_DMA);
}

/* ── Background loop tasks ───────────────────────────────────────────────── */

void DShot_Task_1ms(void)
{
    static uint32_t tickms = 0U;
    ++tickms;
    if (!(tickms & 31U))
    {
        autotelem(); /* call autotelem every 32ms */
    }
}

/* ── Motor control bridge functions ─────────────────────────────────────── */

void DShot_updateErtm(float speed_Hz, int pole_pairs)
{
    if (speed_Hz > 0.0f)
    {
        /*
         * ertm = electrical revolution time in µs.
         * speed_Hz is already in electrical Hz (from FOC observer).
         * pole_pairs is used here only if speed_Hz is mechanical Hz.
         * For the FAST/ESMO observer, outVars.speed_Hz is electrical Hz,
         * so pole_pairs should be passed as 1 in that case.
         * Adjust the call site in main.c accordingly.
         */
        ertm = (int)(1000000.0f / (speed_Hz * (float)pole_pairs));
    }
    else
    {
        ertm = 0;
    }
}

void DShot_bridgeToMotorControl(void *motorHandle)
{
    MOTOR_Vars_t *motor = (MOTOR_Vars_t *)motorHandle;

    if (throt == 0)
    {
        /* Disarm: stop motor */
        motor->inputCtrl.flagEnableRunAndIdentify = false;
    }
    else if (throt > 0)
    {
        /* Forward throttle: scale 1–2000 → 0–RATED_SPEED_Hz */
        motor->inputCtrl.speedRef_Hz              = ((float)throt / 2000.0f) * motorParams_M1->RatedSpeed_Hz;
        motor->inputCtrl.flagEnableRunAndIdentify = true;
    }
    else
    {
        /* Reverse throttle (3D mode, throt < 0): scale |throt| → speed */
        motor->inputCtrl.speedRef_Hz              = ((float)(-throt) / 2000.0f) * motorParams_M1->RatedSpeed_Hz;
        motor->inputCtrl.flagEnableRunAndIdentify = true;
    }
}
