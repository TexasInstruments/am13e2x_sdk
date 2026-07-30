/*
 *  Copyright (C) 2026 Texas Instruments Incorporated
 *
 *  Redistribution and use in source and binary forms, with or without
 *  modification, are permitted provided that the following conditions
 *  are met:
 *
 *    Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 *    Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the
 *    distribution.
 *
 *    Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 *  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 *  "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 *  LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 *  A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 *  OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 *  SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 *  LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 *  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 *  THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 *  (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 *  OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 * ACI Signal-Chain Benchmark for AM13E230X
 * =========================================
 * Hardware signal chain exercised each control cycle:
 *
 *   MCPWM counter = 0  ->  SOCA event
 *                     ->  ADC0 SOC0 (phase A)  \
 *                     ->  ADC1 SOC0 (phase B)   }  hardware trigger
 *   ADC0 INT1 fires   ->  APP_ADC0_INT1_INT_Handler
 *                       - Step 0:  ADC read   (Ia, Ib)
 *                       - Step 1:  Clarke     (Ialpha, Ibeta)
 *                       - Step 2:  Park       (Id, Iq)
 *                       - Step 3:  3x PID     (speed, Iq, Id)
 *                       - Step 4:  Inverse Park (Valpha, Vbeta)
 *                       - Step 5:  ACI motor model (ialfa, ibeta)
 *                       - Step 6:  Flux Estimator (theta_r, psi_dr, psi_qr)
 *                       - Step 7:  Speed Estimator (wr_hat)
 *                       - Step 8:  SVGEN       (Ta, Tb, Tc)
 *                       - Step 9:  PWM write   (MCPWM compare registers)
 *                       - Step 10: IClarke loopback -> next Ia, Ib
 *
 * Profiling is controlled by two macros in aci_main.h:
 *   ACI_PROFILE_MODULES    – time each step; print per-module averages
 *   ACI_PROFILE_FULL_CHAIN – include MCPWM→ADC→ISR-entry latency in total
 *
 * After DLOG_NUMBER_SAMPLES control cycles:
 *   - MCPWM is stopped
 *   - Cycle averages are computed (window: ACI_AVG_START..+ACI_AVG_COUNT-1)
 *   - Results are printed via LOG()
 *   - Pass/fail check: average of last 100 speed samples vs ACI_SPEED_REF_PU
 */

#include <stdint.h>
#include <stdbool.h>
#include <inttypes.h>
#include <math.h>

/* SDK headers */
#include "device.h"
#include "arch_counter.h"
#include "log.h"

/* Syscfg-generated peripheral configuration */
#include "ti_sdk_dl_config.h"

/* ACI algorithm headers */
#include "aci_main.h"

/* ========================================================================== */
/*  Motor model & controller instances                                        */
/* ========================================================================== */

ACI_Const   aci1Const = ACI_CONST_DEFAULTS;
ACIFE_Const fe1Const  = ACIFE_CONST_DEFAULTS;
ACISE_Const se1Const  = ACISE_CONST_DEFAULTS;

ACI   aci1 = ACI_DEFAULTS;
ACIFE fe1  = ACIFE_DEFAULTS;
ACISE se1  = ACISE_DEFAULTS;

PARK  park1  = PARK_DEFAULTS;
IPARK ipark1 = IPARK_DEFAULTS;

PIDREG3 pid1Id  = PIDREG3_DEFAULTS;
PIDREG3 pid1Iq  = PIDREG3_DEFAULTS;
PIDREG3 pid1Spd = PIDREG3_DEFAULTS;

CLARKE  clarke1  = CLARKE_DEFAULTS;
ICLARKE iclarke1 = ICLARKE_DEFAULTS;

SVGEN svgen1 = SVGEN_DEFAULTS;

/* ========================================================================== */
/*  Reference set-points                                                      */
/* ========================================================================== */

_iq idRef    = _IQ(0.4F); /* Id reference (pu)    */
_iq speedRef = _IQ(0.5F); /* Speed reference (pu) */

/* ========================================================================== */
/*  Software-loopback current state
 *  These globals are updated each ISR via IClarke and feed the next iteration.
 *  They start at zero (no current flowing at t=0).
 * ========================================================================== */

_iq Ia = 2700; /* zero current in ADC domain: ADJUST_Ia_OUTPUT(0) */
_iq Ib = 1500; /* zero current in ADC domain: ADJUST_Ib_OUTPUT(0) */

/* ========================================================================== */
/*  Data-log buffers (written each ISR, read in main for pass/fail)          */
/* ========================================================================== */

_iq DLogCh1[DLOG_NUMBER_SAMPLES]; /* aci1.ialfa  (alpha-axis current, pu) */
_iq DLogCh2[DLOG_NUMBER_SAMPLES]; /* se1.wr_hat_se (estimated speed, pu)  */

/* ========================================================================== */
/*  Pass / fail result                                                        */
/* ========================================================================== */

volatile int16_t pass           = 0;
volatile int16_t fail           = 0;
_iq              speedEndOfTest = _IQ(0.0F);

/* ========================================================================== */
/*  Benchmark iteration counter                                               */
/* ========================================================================== */

volatile int32_t ctrlLoopCount = 0;

/* ========================================================================== */
/*  Arch_Counter_Read32 call overhead
 *
 *  Measured once in main() by two back-to-back Read32 calls.  Each
 *  CalcDiff32(start, end) pair inflates the result by one call's worth of
 *  overhead (the cost of the 'end' Read32), so CyclesBuf_ISR must subtract
 *  2 × counter_read_overhead to obtain the true signal-chain cycle count.
 * ========================================================================== */

static uint32_t counter_read_overhead = 0U;

/* ========================================================================== */
/*  Cycle-count buffers
 *
 *  CyclesBuf_ISR  – total ISR work per iteration (always present)
 *  CyclesBuf_Chain – full signal chain per iteration (ACI_PROFILE_FULL_CHAIN)
 *  CyclesBuf_*    – per-step buffers           (ACI_PROFILE_MODULES)
 *
 *  avg_* variables – averages over the steady-state window; visible in the
 *                    debugger after aci_avg_count_cal() completes.
 * ========================================================================== */

static uint32_t   CyclesBuf_ISR[DLOG_NUMBER_SAMPLES];
volatile uint32_t avg_CyclesISR = 0U;

#ifdef ACI_PROFILE_FULL_CHAIN
static uint32_t   CyclesBuf_Chain[DLOG_NUMBER_SAMPLES];
volatile uint32_t avg_CyclesChain = 0U;
#endif

#ifdef ACI_PROFILE_MODULES
static uint32_t CyclesBuf_ADC[DLOG_NUMBER_SAMPLES];
static uint32_t CyclesBuf_Clarke[DLOG_NUMBER_SAMPLES];
static uint32_t CyclesBuf_Park[DLOG_NUMBER_SAMPLES];
static uint32_t CyclesBuf_PID3[DLOG_NUMBER_SAMPLES];
static uint32_t CyclesBuf_IPark[DLOG_NUMBER_SAMPLES];
static uint32_t CyclesBuf_ACI[DLOG_NUMBER_SAMPLES];
static uint32_t CyclesBuf_FluxEst[DLOG_NUMBER_SAMPLES];
static uint32_t CyclesBuf_SpdEst[DLOG_NUMBER_SAMPLES];
static uint32_t CyclesBuf_SVGEN[DLOG_NUMBER_SAMPLES];
static uint32_t CyclesBuf_PWM[DLOG_NUMBER_SAMPLES];
static uint32_t CyclesBuf_IClarke[DLOG_NUMBER_SAMPLES];

volatile uint32_t avg_Cycles_ADC     = 0U;
volatile uint32_t avg_Cycles_Clarke  = 0U;
volatile uint32_t avg_Cycles_Park    = 0U;
volatile uint32_t avg_Cycles_PID3    = 0U;
volatile uint32_t avg_Cycles_IPark   = 0U;
volatile uint32_t avg_Cycles_ACI     = 0U;
volatile uint32_t avg_Cycles_FluxEst = 0U;
volatile uint32_t avg_Cycles_SpdEst  = 0U;
volatile uint32_t avg_Cycles_SVGEN   = 0U;
volatile uint32_t avg_Cycles_PWM     = 0U;
volatile uint32_t avg_Cycles_IClarke = 0U;
#endif

/* ========================================================================== */
/*  Forward declarations                                                      */
/* ========================================================================== */

static void aci_avg_count_cal(void);

/* ========================================================================== */
/*  main()                                                                    */
/* ========================================================================== */

int main(void)
{
    /* SDK device and clock initialisation */
    Device_Init();
    SYSCFG_DL_init();

    /* Measure Arch_Counter_Read32() call overhead: two back-to-back reads.
     * The diff is the number of cycles consumed by one Read32() call, which
     * must be subtracted from any per-step timing measurement that uses it. */
    uint32_t _t0          = Arch_Counter_Read32();
    uint32_t _t1          = Arch_Counter_Read32();
    counter_read_overhead = Arch_Counter_CalcDiff32(_t0, _t1);

    /* ---------------------------------------------------------------------- */
    /* Initialise ACI motor model constants                                   */
    /* ---------------------------------------------------------------------- */
    ACI_Const_calc(&aci1Const);

    aci1.K1          = _IQ(aci1Const.K1);
    aci1.K2          = _IQ(aci1Const.K2);
    aci1.K3          = _IQ(aci1Const.K3);
    aci1.K4          = _IQ(aci1Const.K4);
    aci1.K5          = _IQ(aci1Const.K5);
    aci1.K6          = _IQ(aci1Const.K6);
    aci1.K7          = _IQ(aci1Const.K7);
    aci1.K8          = _IQ(aci1Const.K8);
    aci1.K9          = _IQ(aci1Const.K9);
    aci1.K10         = _IQ(aci1Const.K10);
    aci1.base_rpm    = 120 * BASE_FREQ / P_VALUE;
    aci1.load_torque = _IQ(TL_VALUE / BASE_TORQUE);

    /* ---------------------------------------------------------------------- */
    /* Initialise Flux Estimator constants                                    */
    /* ---------------------------------------------------------------------- */
    ACIFE_Const_calc(&fe1Const);

    fe1.K1_fe = _IQ(fe1Const.K1);
    fe1.K2_fe = _IQ(fe1Const.K2);
    fe1.K3_fe = _IQ(fe1Const.K3);
    fe1.K4_fe = _IQ(fe1Const.K4);
    fe1.K5_fe = _IQ(fe1Const.K5);
    fe1.K6_fe = _IQ(fe1Const.K6);
    fe1.K7_fe = _IQ(fe1Const.K7);
    fe1.K8_fe = _IQ(fe1Const.K8);
    fe1.Kp_fe = _IQ(0.055F);
    fe1.Ki_fe = _IQ(0.002F);

    /* ---------------------------------------------------------------------- */
    /* Initialise Speed Estimator constants                                   */
    /* ---------------------------------------------------------------------- */
    ACISE_Const_calc(&se1Const);

    se1.K1_se       = _IQ(se1Const.K1);
    se1.K2_se       = _IQ(se1Const.K2);
    se1.K3_se       = _IQ(se1Const.K3);
    se1.K4_se       = _IQ(se1Const.K4);
    se1.base_rpm_se = 120 * BASE_FREQ / P_VALUE;

    /* ---------------------------------------------------------------------- */
    /* PID gains                                                              */
    /* ---------------------------------------------------------------------- */
    pid1Id.Kp_reg3     = _IQ(0.0541F);
    pid1Id.Ki_reg3     = _IQ(0.5F);
    pid1Id.Kd_reg3     = _IQ(0.2F);
    pid1Id.Kc_reg3     = _IQ(0.1F);
    pid1Id.pid_out_max = _IQ(0.71F);
    pid1Id.pid_out_min = _IQ(-0.71F);

    pid1Iq.Kp_reg3     = _IQ(0.0541F);
    pid1Iq.Ki_reg3     = _IQ(0.5F);
    pid1Iq.Kd_reg3     = _IQ(0.2F);
    pid1Iq.Kc_reg3     = _IQ(0.1F);
    pid1Iq.pid_out_max = _IQ(0.71F);
    pid1Iq.pid_out_min = _IQ(-0.71F);

    pid1Spd.Kp_reg3     = _IQ(7.2F);
    pid1Spd.Ki_reg3     = _IQ(0.05F);
    pid1Spd.Kd_reg3     = _IQ(0.2F);
    pid1Spd.Kc_reg3     = _IQ(0.9F);
    pid1Spd.pid_out_max = _IQ(1.0F);
    pid1Spd.pid_out_min = _IQ(-1.0F);

    /* ---------------------------------------------------------------------- */
    /* Power up ADC converters                                                */
    /* ---------------------------------------------------------------------- */
    DL_ADC_powerUp(APP_ADC0_INST);
    DL_ADC_powerUp(APP_ADC1_INST);
    DEVICE_DELAY_US(5000); /* Allow internal reference to settle */

    /* ---------------------------------------------------------------------- */
    /* Start MCPWM – begins generating SOCA/SOCB triggers to the ADCs        */
    /* ---------------------------------------------------------------------- */
    DL_MCPWM_enableTBCLK();

    /* ---------------------------------------------------------------------- */
    /* Wait for DLOG_NUMBER_SAMPLES control cycles to complete                */
    /* ---------------------------------------------------------------------- */
    while (ctrlLoopCount < DLOG_NUMBER_SAMPLES)
    {
        /* deliberate idle – all work is done in APP_ADC0_INT1_INT_Handler */
    }

    /* ---------------------------------------------------------------------- */
    /* Stop MCPWM                                                             */
    /* ---------------------------------------------------------------------- */
    DL_MCPWM_setTimeBaseCounterMode(APP_MCPWM_INST, DL_MCPWM_COUNTER_MODE_STOP_FREEZE);

    /* ---------------------------------------------------------------------- */
    /* Compute cycle-count averages over the steady-state window              */
    /* ---------------------------------------------------------------------- */
    aci_avg_count_cal();

    /* ---------------------------------------------------------------------- */
    /* Print profiling results                                                */
    /* ---------------------------------------------------------------------- */
#ifdef ACI_PROFILE_MODULES
    LOG("\r\nACI Benchmark - per-module averages"
        " (samples %u..%u, 200 MHz clock):\r\n",
        (unsigned)ACI_AVG_START, (unsigned)(ACI_AVG_START + ACI_AVG_COUNT - 1U));
    LOG("  Step  0  ADC read          : %" PRIu32 " cycles\r\n", avg_Cycles_ADC);
    LOG("  Step  1  Clarke            : %" PRIu32 " cycles\r\n", avg_Cycles_Clarke);
    LOG("  Step  2  Park              : %" PRIu32 " cycles\r\n", avg_Cycles_Park);
    LOG("  Step  3  3x PID            : %" PRIu32 " cycles\r\n", avg_Cycles_PID3);
    LOG("  Step  4  Inverse Park      : %" PRIu32 " cycles\r\n", avg_Cycles_IPark);
    LOG("  [Step  5  ACI model (sim)] : %" PRIu32 " cycles\r\n", avg_Cycles_ACI);
    LOG("  Step  6  Flux estimator    : %" PRIu32 " cycles\r\n", avg_Cycles_FluxEst);
    LOG("  Step  7  Speed estimator   : %" PRIu32 " cycles\r\n", avg_Cycles_SpdEst);
    LOG("  Step  8  SVGEN             : %" PRIu32 " cycles\r\n", avg_Cycles_SVGEN);
    LOG("  Step  9  PWM write         : %" PRIu32 " cycles\r\n", avg_Cycles_PWM);
    LOG("  [Step 10  IClarke (sim)]   : %" PRIu32 " cycles\r\n", avg_Cycles_IClarke);
    LOG("  ---------------------------------------------------\r\n");
    LOG("  Total real ISR (FOC only)  : %" PRIu32 " cycles\r\n", avg_CyclesISR);
#ifdef ACI_PROFILE_FULL_CHAIN
    LOG("  Full signal chain          : %" PRIu32 " cycles\r\n", avg_CyclesChain);
#endif
#else /* total only */
    LOG("\r\nACI Benchmark - total cycle count"
        " (250 MHz clock):\r\n",
        (unsigned)ACI_AVG_START, (unsigned)(ACI_AVG_START + ACI_AVG_COUNT - 1U));
    LOG("  ISR  : %" PRIu32 " cycles\r\n", avg_CyclesISR);
#ifdef ACI_PROFILE_FULL_CHAIN
    LOG("  Full signal chain          : %" PRIu32 " cycles\r\n", avg_CyclesChain);
#endif
#endif

    /* ---------------------------------------------------------------------- */
    /* Pass / fail check
     *   Average the last 100 speed samples.
     *   Pass if within ACI_TOLERANCE of ACI_SPEED_REF_PU.
     * ---------------------------------------------------------------------- */
    speedEndOfTest = _IQ(0.0F);
    for (int32_t i = 0; i < 100; i++)
    {
        speedEndOfTest += DLogCh2[DLOG_NUMBER_SAMPLES - 1 - i];
    }
    speedEndOfTest = speedEndOfTest / 100;

    LOG("\r\nMotor speed at end of test (expected %.1f pu): %f\r\n", (double)ACI_SPEED_REF_PU, (double)speedEndOfTest);

    /* Read volatile counters into locals before passing to LOG to avoid
     * undefined behaviour from unsequenced volatile reads (IAR Pa082). */
    if (fabsf(speedEndOfTest - ACI_SPEED_REF_PU) < ACI_TOLERANCE)
    {
        pass++;
        int16_t p = pass;
        int16_t f = fail;
        LOG("ACI benchmark PASS (pass=%d, fail=%d)\r\n", (int)p, (int)f);
    }
    else
    {
        fail++;
        int16_t p = pass;
        int16_t f = fail;
        LOG("ACI benchmark FAIL (pass=%d, fail=%d)\r\n", (int)p, (int)f);
    }

    /* Spin here with results visible in debugger */
    while (1)
    {
        /* deliberate idle */
    }
}

/* ========================================================================== */
/*  aci_avg_count_cal – compute cycle-count averages over the steady-state   */
/*                      window [ACI_AVG_START .. ACI_AVG_START+ACI_AVG_COUNT) */
/* ========================================================================== */

static void aci_avg_count_cal(void)
{
    uint64_t sumISR = 0U;

#ifdef ACI_PROFILE_FULL_CHAIN
    uint64_t sumChain = 0U;
#endif

#ifdef ACI_PROFILE_MODULES
    uint64_t sumADC = 0U, sumClarke = 0U, sumPark = 0U;
    uint64_t sumPID3 = 0U, sumIPark = 0U, sumACI = 0U;
    uint64_t sumFlux = 0U, sumSpd = 0U, sumSVGEN = 0U;
    uint64_t sumPWM = 0U, sumIClarke = 0U;
#endif

    for (uint32_t k = ACI_AVG_START; k < ACI_AVG_START + ACI_AVG_COUNT; k++)
    {
        sumISR += CyclesBuf_ISR[k];

#ifdef ACI_PROFILE_FULL_CHAIN
        sumChain += CyclesBuf_Chain[k];
#endif

#ifdef ACI_PROFILE_MODULES
        sumADC     += CyclesBuf_ADC[k];
        sumClarke  += CyclesBuf_Clarke[k];
        sumPark    += CyclesBuf_Park[k];
        sumPID3    += CyclesBuf_PID3[k];
        sumIPark   += CyclesBuf_IPark[k];
        sumACI     += CyclesBuf_ACI[k];
        sumFlux    += CyclesBuf_FluxEst[k];
        sumSpd     += CyclesBuf_SpdEst[k];
        sumSVGEN   += CyclesBuf_SVGEN[k];
        sumPWM     += CyclesBuf_PWM[k];
        sumIClarke += CyclesBuf_IClarke[k];
#endif
    }

    avg_CyclesISR = (uint32_t)(sumISR / ACI_AVG_COUNT);

#ifdef ACI_PROFILE_FULL_CHAIN
    avg_CyclesChain = (uint32_t)(sumChain / ACI_AVG_COUNT);
#endif

#ifdef ACI_PROFILE_MODULES
    avg_Cycles_ADC     = (uint32_t)(sumADC / ACI_AVG_COUNT);
    avg_Cycles_Clarke  = (uint32_t)(sumClarke / ACI_AVG_COUNT);
    avg_Cycles_Park    = (uint32_t)(sumPark / ACI_AVG_COUNT);
    avg_Cycles_PID3    = (uint32_t)(sumPID3 / ACI_AVG_COUNT);
    avg_Cycles_IPark   = (uint32_t)(sumIPark / ACI_AVG_COUNT);
    avg_Cycles_ACI     = (uint32_t)(sumACI / ACI_AVG_COUNT);
    avg_Cycles_FluxEst = (uint32_t)(sumFlux / ACI_AVG_COUNT);
    avg_Cycles_SpdEst  = (uint32_t)(sumSpd / ACI_AVG_COUNT);
    avg_Cycles_SVGEN   = (uint32_t)(sumSVGEN / ACI_AVG_COUNT);
    avg_Cycles_PWM     = (uint32_t)(sumPWM / ACI_AVG_COUNT);
    avg_Cycles_IClarke = (uint32_t)(sumIClarke / ACI_AVG_COUNT);
#endif
}

/* ========================================================================== */
/*  ADC interrupt handler – full FOC control chain
 *
 *  Placed in RAM_C (C-BUS code RAM, 0x00C18000) via .TI.ramfunc.
 *  The default linker script copies .TI.ramfunc from FLASH to RAM_C at
 *  startup via the BINIT table, giving single-cycle instruction fetch with
 *  no flash wait states.
 *
 *  All algorithm calc functions (Clarke, Park, IPark, 3xPID, ACI, ACIFE,
 *  ACISE, SVGEN, IClarke) are static inline in their headers and are
 *  therefore inlined here, placing all FOC computation in RAM_C automatically.
 *  DL_ driverlib functions are likewise static inline.
 *  Arch_Counter_CalcDiff32 is static inline; Arch_Counter_Read32 is a
 *  one-instruction function that the LTO pass (-flto) inlines at link time.
 * ========================================================================== */

__attribute__((section(".TI.ramfunc"))) void APP_ADC0_INT1_INT_Handler(void)
{
    /* ---------------------------------------------------------------------- */
    /* Full-chain preamble measurement
     *   MCPWM base clock = 200 MHz (MCLK); clockDivider=2 → TBCLK_eff = 100 MHz.
     *   TBCTR counts elapsed 100 MHz ticks since SOCA (TBCTR=0).
     *   Multiply by 2 to convert to 200 MHz CPU cycles.
     * ---------------------------------------------------------------------- */
#ifdef ACI_PROFILE_FULL_CHAIN
    uint32_t mcpwm_count_entry = (uint32_t)DL_MCPWM_getTimeBaseCounterValue(APP_MCPWM_INST);
#endif

    DL_ADC_clearInterruptStatus(APP_ADC0_INST, DL_ADC_INT_NUMBER1);

    /* Ignore triggers after the benchmark run has finished */
    if (ctrlLoopCount >= DLOG_NUMBER_SAMPLES)
    {
        return;
    }

    /* ---------------------------------------------------------------------- */
    /* ISR work starts here                                                   */
    /* ---------------------------------------------------------------------- */

    /* Cache volatile ctrlLoopCount once to avoid repeated memory re-reads    */
    int32_t idx = ctrlLoopCount;

    uint32_t tIsrEntry = Arch_Counter_Read32();

#ifdef ACI_PROFILE_MODULES
    uint32_t tStart; /* step start timestamp, chained across steps */
    uint32_t tEnd;   /* step end timestamp, reused as next step's start */
#endif

    /* ------------------------------------------------------------------ */
    /* Step 0: ADC read
     *   Dummy reads consume the ADC conversion and include register-read
     *   latency in the cycle count, matching the CCS reference structure.
     *   ADJUST_Ia/Ib_INPUT then converts the ADJUST_OUTPUT-scaled loopback
     *   value back to per-unit range before Clarke uses it.               */
    /* ------------------------------------------------------------------ */
#ifdef ACI_PROFILE_MODULES
    tStart = Arch_Counter_Read32();
#endif

    (void)DL_ADC_readResult(APP_ADC0_RESULT_INST, DL_ADC_SOC_NUMBER0);
    (void)DL_ADC_readResult(APP_ADC1_RESULT_INST, DL_ADC_SOC_NUMBER0);

    Ia = ADJUST_Ia_INPUT(Ia);
    Ib = ADJUST_Ib_INPUT(Ib);

#ifdef ACI_PROFILE_MODULES
    tEnd               = Arch_Counter_Read32();
    CyclesBuf_ADC[idx] = Arch_Counter_CalcDiff32(tStart, tEnd) - counter_read_overhead;
    tStart             = tEnd;
#endif

    /* ------------------------------------------------------------------ */
    /* Step 1: Clarke transform  (3-phase -> alpha-beta)                  */
    /* ------------------------------------------------------------------ */

    clarke1.As = Ia;
    clarke1.Bs = Ib;
    Clarke_calc(&clarke1);

    _iq ialpha = clarke1.Alpha;
    _iq ibeta  = clarke1.Beta;

#ifdef ACI_PROFILE_MODULES
    tEnd                  = Arch_Counter_Read32();
    CyclesBuf_Clarke[idx] = Arch_Counter_CalcDiff32(tStart, tEnd) - counter_read_overhead;
    tStart                = tEnd;
#endif

    /* ------------------------------------------------------------------ */
    /* Step 2: Park transform  (alpha-beta -> d-q)
     *   sin/cos of fe1.theta_r_fe computed once here and shared with
     *   IPark (step 4) and ACIFE (step 6) — same angle, same iteration. */
    /* ------------------------------------------------------------------ */

    /* Compute sin/cos once; saves 4 redundant TMU CDE calls across steps 2/4/6 */
    float sin_theta = sinf(fe1.theta_r_fe * TWO_PI);
    float cos_theta = cosf(fe1.theta_r_fe * TWO_PI);

    park1.ds  = ialpha;
    park1.qs  = ibeta;
    park1.ang = fe1.theta_r_fe;
    PARK_calc_sc(&park1, sin_theta, cos_theta);

#ifdef ACI_PROFILE_MODULES
    tEnd                = Arch_Counter_Read32();
    CyclesBuf_Park[idx] = Arch_Counter_CalcDiff32(tStart, tEnd) - counter_read_overhead;
    tStart              = tEnd;
#endif

    /* ------------------------------------------------------------------ */
    /* Step 3: Three PID controllers (speed, Iq, Id)                      */
    /* ------------------------------------------------------------------ */

    pid1Spd.pid_ref_reg3 = speedRef;
    pid1Spd.pid_fdb_reg3 = se1.wr_hat_se;
    PIDREG3_calc(&pid1Spd);

    pid1Iq.pid_ref_reg3 = pid1Spd.pid_out_reg3;
    pid1Iq.pid_fdb_reg3 = park1.qe;
    PIDREG3_calc(&pid1Iq);

    pid1Id.pid_ref_reg3 = idRef;
    pid1Id.pid_fdb_reg3 = park1.de;
    PIDREG3_calc(&pid1Id);

#ifdef ACI_PROFILE_MODULES
    tEnd                = Arch_Counter_Read32();
    CyclesBuf_PID3[idx] = Arch_Counter_CalcDiff32(tStart, tEnd) - counter_read_overhead;
    tStart              = tEnd;
#endif

    /* ------------------------------------------------------------------ */
    /* Step 4: Inverse Park  (d-q -> alpha-beta, shared sin/cos)          */
    /* ------------------------------------------------------------------ */

    ipark1.de  = pid1Id.pid_out_reg3;
    ipark1.qe  = pid1Iq.pid_out_reg3;
    ipark1.ang = fe1.theta_r_fe;
    IPARK_calc_sc(&ipark1, sin_theta, cos_theta);

#ifdef ACI_PROFILE_MODULES
    tEnd                 = Arch_Counter_Read32();
    CyclesBuf_IPark[idx] = Arch_Counter_CalcDiff32(tStart, tEnd) - counter_read_overhead;
    /* tEnd is also tW1End — reused below */
#endif

    /* Real ISR timing window 1 ends here (real FOC steps 0-4 complete)
     * Under ACI_PROFILE_MODULES, tEnd already holds this timestamp.      */
#ifdef ACI_PROFILE_MODULES
    uint32_t tW1End = tEnd;
#else
    uint32_t tW1End = Arch_Counter_Read32();
#endif

    /* ------------------------------------------------------------------ */
    /* Step 5: ACI motor model  [software simulation -- excluded from ISR
     *   timing; not present in a real hardware FOC implementation]
     *   Inputs:  stator voltages (alpha-beta) from IPark
     *   Outputs: aci1.ialfa, aci1.ibeta (simulated phase currents)       */
    /* ------------------------------------------------------------------ */
#ifdef ACI_PROFILE_MODULES
    tStart = Arch_Counter_Read32();
#endif

    aci1.ualfa = ipark1.ds;
    aci1.ubeta = ipark1.qs;
    ACI_calc(&aci1);

#ifdef ACI_PROFILE_MODULES
    tEnd               = Arch_Counter_Read32();
    CyclesBuf_ACI[idx] = Arch_Counter_CalcDiff32(tStart, tEnd) - counter_read_overhead;
    /* tEnd is also tW2Start — reused below */
#endif

    /* Real ISR timing window 2 starts here (real FOC steps 6-9)
     * Under ACI_PROFILE_MODULES, tEnd already holds this timestamp.      */
#ifdef ACI_PROFILE_MODULES
    uint32_t tW2Start = tEnd;
#else
    uint32_t tW2Start = Arch_Counter_Read32();
#endif

    /* ------------------------------------------------------------------ */
    /* Step 6: Flux Estimator  (shared sin/cos + CDE atan2)
     *   Uses aci1.ialfa/ibeta from the motor model above                 */
    /* ------------------------------------------------------------------ */
#ifdef ACI_PROFILE_MODULES
    tStart = Arch_Counter_Read32();
#endif

    fe1.u_ds_fe = ipark1.ds;
    fe1.u_qs_fe = ipark1.qs;
    fe1.i_ds_fe = aci1.ialfa;
    fe1.i_qs_fe = aci1.ibeta;
    ACIFE_calc_sc(&fe1, sin_theta, cos_theta);

#ifdef ACI_PROFILE_MODULES
    tEnd                   = Arch_Counter_Read32();
    CyclesBuf_FluxEst[idx] = Arch_Counter_CalcDiff32(tStart, tEnd) - counter_read_overhead;
    tStart                 = tEnd;
#endif

    /* ------------------------------------------------------------------ */
    /* Step 7: Speed Estimator                                            */
    /* ------------------------------------------------------------------ */

    se1.i_ds_se    = ipark1.ds;
    se1.i_qs_se    = ipark1.qs;
    se1.psi_dr_se  = fe1.psi_dr_fe;
    se1.psi_qr_se  = fe1.psi_qr_fe;
    se1.theta_r_se = fe1.theta_r_fe;
    ACISE_calc(&se1);

#ifdef ACI_PROFILE_MODULES
    tEnd                  = Arch_Counter_Read32();
    CyclesBuf_SpdEst[idx] = Arch_Counter_CalcDiff32(tStart, tEnd) - counter_read_overhead;
    tStart                = tEnd;
#endif

    /* ------------------------------------------------------------------ */
    /* Step 8: Space Vector Generation                                    */
    /* ------------------------------------------------------------------ */

    svgen1.Ualpha = ipark1.ds;
    svgen1.Ubeta  = ipark1.qs;
    SVGEN_calc(&svgen1);

#ifdef ACI_PROFILE_MODULES
    tEnd                 = Arch_Counter_Read32();
    CyclesBuf_SVGEN[idx] = Arch_Counter_CalcDiff32(tStart, tEnd) - counter_read_overhead;
    tStart               = tEnd;
#endif

    /* ------------------------------------------------------------------ */
    /* Step 9: Write PWM compare registers  (3-phase duty cycles)         */
    /* ------------------------------------------------------------------ */

    uint32_t Ua = (uint32_t)(_IQmpy((_iq)ACI_PWM_HALF_MAX, svgen1.Ta) + (_iq)ACI_PWM_HALF_MAX);
    uint32_t Ub = (uint32_t)(_IQmpy((_iq)ACI_PWM_HALF_MAX, svgen1.Tb) + (_iq)ACI_PWM_HALF_MAX);
    uint32_t Uc = (uint32_t)(_IQmpy((_iq)ACI_PWM_HALF_MAX, svgen1.Tc) + (_iq)ACI_PWM_HALF_MAX);

    DL_MCPWM_setCounterCompareActiveValue(APP_MCPWM_INST, DL_MCPWM_COUNTER_COMPARE_1A, (uint16_t)Ua);
    DL_MCPWM_setCounterCompareActiveValue(APP_MCPWM_INST, DL_MCPWM_COUNTER_COMPARE_2A, (uint16_t)Ub);
    DL_MCPWM_setCounterCompareActiveValue(APP_MCPWM_INST, DL_MCPWM_COUNTER_COMPARE_3A, (uint16_t)Uc);

#ifdef ACI_PROFILE_MODULES
    tEnd               = Arch_Counter_Read32();
    CyclesBuf_PWM[idx] = Arch_Counter_CalcDiff32(tStart, tEnd) - counter_read_overhead;
    /* tEnd is also tW2End — reused below */
#endif

    /* Real ISR timing window 2 ends here (real FOC steps 6-9 complete)
     * Under ACI_PROFILE_MODULES, tEnd already holds this timestamp.      */
#ifdef ACI_PROFILE_MODULES
    uint32_t tW2End = tEnd;
#else
    uint32_t tW2End = Arch_Counter_Read32();
#endif

    /* ------------------------------------------------------------------ */
    /* Step 10: IClarke loopback  [software simulation -- excluded from
     *   ISR timing; replaced by physical DAC->ADC path in real hardware] */
    /* ------------------------------------------------------------------ */
#ifdef ACI_PROFILE_MODULES
    tStart = Arch_Counter_Read32();
#endif

    iclarke1.Alpha = aci1.ialfa;
    iclarke1.Beta  = aci1.ibeta;
    IClarke_calc(&iclarke1);

    Ia = ADJUST_Ia_OUTPUT(iclarke1.As);
    Ib = ADJUST_Ib_OUTPUT(iclarke1.Bs);

#ifdef ACI_PROFILE_MODULES
    CyclesBuf_IClarke[idx] = Arch_Counter_CalcDiff32(tStart, Arch_Counter_Read32()) - counter_read_overhead;
#endif

    /* ------------------------------------------------------------------
     * Real ISR total: window 1 (steps 0-4) + window 2 (steps 6-9).
     * ACI motor model (step 5) and IClarke loopback (step 10) are
     * software-simulation components absent in real hardware; excluded.
     * ------------------------------------------------------------------ */
    CyclesBuf_ISR[idx] = Arch_Counter_CalcDiff32(tIsrEntry, tW1End) + Arch_Counter_CalcDiff32(tW2Start, tW2End) -
                         2U * counter_read_overhead;

#ifdef ACI_PROFILE_FULL_CHAIN
    /* Full chain = MCPWM-event -> ADC-sample -> ISR-entry (TBCLK_eff=100 MHz,
     *   ×2 converts to 200 MHz CPU cycles) + ISR work computed above        */
    CyclesBuf_Chain[idx] = (mcpwm_count_entry * 2U) + CyclesBuf_ISR[idx];
#endif
    /* ------------------------------------------------------------------
     * Data log (outside timing region)
     * ------------------------------------------------------------------ */
    DLogCh1[idx] = aci1.ialfa;
    DLogCh2[idx] = se1.wr_hat_se;

    ctrlLoopCount++;
}
