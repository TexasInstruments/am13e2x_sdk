/*
 * dshot_receiver.h — DShot Receiver Engine Public Interface
 *
 * Provides the public API for the DShot receiver engine integrated into the
 * 3shunt_drv8300drge_am13e230x_lp motor control project.
 *
 * The receiver engine:
 *   - Auto-detects DShot150/300/600/1200 baud rate
 *   - Decodes 16-bit DShot frames (unidirectional and bidirectional)
 *   - Validates 4-bit CRC (normal and inverted for BiDShot)
 *   - Extracts throttle value (0–2000) and telemetry request bit
 *   - Sends GCR+NRZI encoded eRPM reply for BiDShot
 *   - Handles special commands (3D mode, extended telemetry, etc.)
 *
 * Bridge functions translate between DShot protocol values and the motor
 * control system variables (MOTOR_Vars_t / MOTOR_InputCtrl_t).
 *
 * ISR handlers (TIMG4_0_IRQHandler, DSHOT_TIMER_DMA_Handler) are defined
 * in isr.c and dispatch through the ioirq / iodma function pointers declared
 * in dshot_receiver.c.
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include <math_types.h>
#include "dshot_hal.h"

/* ── Shared state variables (defined in dshot_receiver.c) ───────────────── */

/*
 * throt — decoded throttle value.
 *   0        : disarm / motor stop
 *   1–2000   : throttle (maps to speedRef_Hz via DShot_bridgeToMotorControl)
 *   Negative : reverse direction in 3D mode (throt_mode = 1)
 * Written by dshotdma(); read by DShot_bridgeToMotorControl().
 */
extern volatile float throt;

/*
 * ertm — electrical revolution time in microseconds.
 *   0        : motor stopped (dshotEncodeReply encodes 65408 = "stopped")
 *   > 0      : ertm_µs = 1,000,000 / (speed_Hz × pole_pairs)
 * Written by DShot_updateErtm(); read by dshotEncodeReply().
 */
extern volatile int ertm;

/*
 * dshotval — pre-encoded eRPM value for the next BiDShot reply.
 *   0        : encode from ertm on next reply
 *   Non-zero : send this value for dshotRep frames (extended telemetry)
 * Written by autotelem() and the special command handler in dshotdma().
 */
extern volatile int dshotval;

/*
 * dshotext — extended DShot telemetry enable flag.
 *   0 : standard BiDShot eRPM reply only
 *   1 : autotelem() cycles through temp/voltage/current telemetry values
 * Written by the DSHOT_CMD_EXTENDED_TELEMETRY_ENABLE/DISABLE handler.
 */
extern char dshotext;

/*
 * telreq — telemetry request flag.
 *   Set to 1 when a DShot frame with the telemetry bit set is received.
 *   Intended for UART telemetry output (KISS/iBUS/S.Port) — not implemented
 *   in this port but preserved for future use.
 */
extern char telreq;

/*
 * throt_mode — throttle mode.
 *   0 : unidirectional (forward only, throt 0–2000)
 *   1 : 3D mode (bidirectional, throt negative = reverse)
 * Written by DSHOT_CMD_3D_MODE_OFF (cmd 9) and DSHOT_CMD_3D_MODE_ON (cmd 10).
 */
extern char throt_mode;

/*
 * dshotinv — DShot polarity flag.
 *   0 : normal DShot (line idles LOW)
 *   1 : BiDShot / inverted DShot (line idles HIGH, open-drain pull-up)
 * Detected by dshotirq() by reading PA26 during the frame gap.
 */
extern char dshotinv;

/*
 * Telemetry source variables — written by the motor control application
 * and read by autotelem() to build extended DShot telemetry replies.
 *   temp1 : ESC temperature (°C)
 *   temp2 : Motor temperature (°C)
 *   volt  : DC bus voltage (raw ADC counts, scaled in autotelem)
 *   curr  : Phase current (raw ADC counts, scaled in autotelem)
 */
extern volatile int temp1, temp2, volt, curr;

/* ── Function pointer types (used by ISR handlers in isr.c) ─────────────── */

/*
 * Func — void function pointer type.
 * ioirq and iodma are volatile Func variables defined in dshot_receiver.c.
 * The ISR handlers in isr.c call through these pointers.
 */
typedef void (*Func)(void);
extern volatile Func ioirq;
extern volatile Func iodma;

/*
 * dShot_intSource — pending interrupt source read in TIMG4_0_IRQHandler.
 * Passed to dshotirq() to distinguish LOAD (frame gap) from CC0_UP (edge).
 */
extern uint32_t dShot_intSource;

/* ── Lifecycle functions ─────────────────────────────────────────────────── */

/*
 * DShot_ReceiverInit() — initialize the DShot receiver.
 *   1. Calls APP_TIMER_INIT() to configure TIMG4 and PA26.
 *   2. Calls initio() to set ioirq = entryirq (baud detection state).
 *   3. Enables NVIC interrupts: APP_TIMER_INT (TIMG4) and DSHOT_TIMER_DMA.
 *   4. Clears and enables the DMA interrupt status.
 * Call once from main() after HAL_enableGlobalInts().
 */
void DShot_ReceiverInit(void);

/*
 * DShot_ReceiverDeInit() — stop the DShot receiver.
 *   Disables NVIC interrupts and DMA channel.
 *   Resets the baud detection counter so re-init starts fresh.
 * Call before re-initializing (e.g., protocol change test).
 */
void DShot_ReceiverDeInit(void);

/* ── Background loop tasks ───────────────────────────────────────────────── */

/*
 * DShot_Task_1ms() — 1ms background task for the DShot receiver.
 *   Increments an internal tick counter and calls autotelem() every 32ms
 *   to schedule extended DShot telemetry value updates.
 * Call from the motor control background loop at 1ms cadence.
 */
void DShot_Task_1ms(void);

/* ── Motor control bridge functions ─────────────────────────────────────── */

/*
 * DShot_updateErtm() — convert FOC speed observer output to DShot ertm.
 *   speed_Hz   : motorVars_M1.outVars.speed_Hz (electrical Hz from observer)
 *   pole_pairs : number of motor pole pairs (e.g., MOTOR_DRONE2312_NUM_POLE_PAIRS = 7)
 *
 *   ertm = 1,000,000 / (speed_Hz × pole_pairs)  [µs per electrical revolution]
 *   ertm = 0 when speed_Hz <= 0 (motor stopped; dshotEncodeReply sends 65408)
 *
 * Call from the background loop after reading motorVars_M1.outVars.speed_Hz.
 */
void DShot_updateErtm(float speed_Hz, int pole_pairs);

/*
 * DShot_bridgeToMotorControl() — map decoded DShot throttle to motor control.
 *   motorHandle : pointer to MOTOR_Vars_t (cast to void* to avoid circular
 *                 include between dshot_receiver.h and motor_common.h)
 *
 *   throt == 0  → inputCtrl.flagEnableRunAndIdentify = false  (disarm)
 *   throt > 0   → inputCtrl.speedRef_Hz =
 *                     (throt / 2000.0f) × MOTOR_DRONE2312_RATED_SPEED_Hz
 *                 inputCtrl.flagEnableRunAndIdentify = true
 *   throt < 0   → 3D mode reverse: speedRef_Hz from |throt|,
 *                 inputCtrl.direction = -1.0f
 *
 * Call from the background loop after DShot_Task_1ms().
 */
void DShot_bridgeToMotorControl(void *motorHandle);

#ifdef __cplusplus
}
#endif
