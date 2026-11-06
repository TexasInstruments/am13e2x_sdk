

/*
 * Copyright (c) 2026, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/**
 * \defgroup DL_EPWM DL EPWM API
 * \ingroup DL_AM13E232X
 *
 * @{
 */

#ifndef DL_EPWM_H
#define DL_EPWM_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stdbool.h"     /* Standard boolean type header file */
#include "stddef.h"      /* Standard definitions header file */
#include "stdint.h"      /* Standard integer types header file */
#include "soc.h"         /* SoC device header file */
#include "dl_common.h"   /* DriverLib common definitions header file */
#include "hw_epwm.h"     /* EPWM hardware header file */
#include "hw_hrpwmcal.h" /* HRPWM Calibration hardware header file */

/* ========================================================================== */
/*                 Public Definitions and Macros                              */
/* ========================================================================== */

/** \brief Sync Out Source Mask with all sources selected. */
#define DL_EPWM_SYNC_OUT_SOURCE_MASK                                                                       \
    (EPWM_EPWMSYNCOUTEN_SWEN_MASK | EPWM_EPWMSYNCOUTEN_ZEROEN_MASK | EPWM_EPWMSYNCOUTEN_CMPBEN_MASK |      \
     EPWM_EPWMSYNCOUTEN_CMPCEN_MASK | EPWM_EPWMSYNCOUTEN_CMPDEN_MASK | EPWM_EPWMSYNCOUTEN_DCAEVT1EN_MASK | \
     EPWM_EPWMSYNCOUTEN_DCBEVT1EN_MASK)

/** \brief Maximum valid value for rising edge delay count. */
#define DL_EPWM_DB_RED_COUNT_MAX (0x3FFFU)

/** \brief Maximum valid value for falling edge delay count. */
#define DL_EPWM_DB_FED_COUNT_MAX (0x3FFFU)

/** \brief Maximum valid value for chopper duty cycle count. */
#define DL_EPWM_CHOPPER_DUTY_CYCLE_COUNT_MAX (6U)

/** \brief Maximum valid value for chopper clock frequency divider. */
#define DL_EPWM_CHOPPER_FREQ_DIV_MAX (7U)

/** \brief Maximum valid value for chopper first pulse width. */
#define DL_EPWM_CHOPPER_FIRST_PULSE_WIDTH_MAX (15U)

/** \brief Mask for valid values for Tripzone signal. */
#define DL_EPWM_TZ_SIGNAL_VALID_MASK (0xFFFFU)

/** \brief Mask for valid values for Tripzone interrupts. */
#define DL_EPWM_TZ_INTERRUPT_VALID_MASK (0xFEU)

/** \brief Mask for valid values for Tripzone flags. */
#define DL_EPWM_TZ_FLAG_VALID_MASK (0xFFU)

/** \brief Mask for valid values for Tripzone cycle-by-cycle and one-shot flags. */
#define DL_EPWM_TZ_CBC_OST_FLAG_VALID_MASK (0x1FFU)

/** \brief Mask for valid values for Tripzone events that can be forced. */
#define DL_EPWM_TZ_FRC_EVT_VALID_MASK (0xFEU)

/** \brief Maximum valid value for prescale pulse count. */
#define DL_EPWM_PRESCALE_PULSE_COUNT_MAX (7U)

/** \brief Maximum valid value for interrupt event count. */
#define DL_EPWM_INT_EVT_COUNT_MAX (15U)

/** \brief Maximum valid value for ADC Prescale count. */
#define DL_EPWM_ADC_PRESCALE_COUNT_MAX (15U)

/** \brief Maximum valid value for event count written to ADC SOC init register. */
#define DL_EPWM_SOC_INIT_EVT_COUNT_MAX (15U)

/** \brief Trip combination input select for DC. */
#define DL_EPWM_DCTRIPSEL_COMBINATION_SEL (0x0000000FU)

/** \brief Mask for valid values for DC Combinational trip input. */
#define DL_EPWM_DC_CMB_TRIPIN_VALID_MASK (0x7FFFU)

/** \brief Maximum valid value for edge count given as input to DC edge filter. */
#define DL_EPWM_DC_EDGE_FILTER_COUNT_MAX (7U)

/** \brief Maximum valid value for Valley trigger count. */
#define DL_EPWM_VALLEY_TRIGGER_COUNT_MAX (15U)

/** \brief Mask for valid values for Global load register. */
#define DL_EPWM_GL_REG_VALID_MASK (0x7FFU)

/** \brief Key used by EPWM Lock register. */
#define DL_EPWM_LOCK_REG_KEY (0xA5A50000U)

/** \brief OTTOCAL counter period value (HRPRD) used during SFO calibration runs. */
#define DL_EPWM_HRPWM_SFO_CAL_PERIOD (65535U)

/** \brief Number of MEP delay steps used for the first calibration measurement point. */
#define DL_EPWM_HRPWM_SFO_MEP_STEP_A (80U)

/** \brief Number of MEP delay steps used for the second calibration measurement point. */
#define DL_EPWM_HRPWM_SFO_MEP_STEP_B (200U)

/** \brief Bit offset of the 8-bit HR data value within its 16-bit HRPWM register field. */
#define DL_EPWM_HRPWM_HR_DATA_OFS (8U)

/** \brief Number of HR bits in the HRPWM Dead Band delay register field (DBREDHR/DBFEDHR). */
#define DL_EPWM_HRPWM_DB_HR_BITS (7U)

/** \brief HRPWM SFO calibration completed successfully and HRMSTEP has been updated. */
#define DL_EPWM_HRPWMCALIBRATION_COMPLETE (0)

/** \brief HRPWM SFO calibration is still in progress. */
#define DL_EPWM_HRPWMCALIBRATION_INCOMPLETE (1)

/** \brief HRPWM SFO calibration failed: computed MEP scale factor exceeds the maximum of 255. */
#define DL_EPWM_HRPWMCALIBRATION_ERROR (2)

/** \brief Maximum valid 24-bit consolidated count (phase shift, time base period, counter compare). */
#define DL_EPWM_HRPWM_PHASE_COUNT_MAX (0xFFFFFFU)

/** \brief Maximum valid 8-bit high resolution count (hrPhaseCount, hrPeriodCount, hrCompCount, mepCount). */
#define DL_EPWM_HRPWM_HR_COUNT_MAX (0xFFU)

/** \brief Maximum valid 11-bit translator remainder value. */
#define DL_EPWM_HRPWM_TRREM_MAX (EPWM_TRREM_TRREM_MASK)

/** \brief Maximum valid 21-bit consolidated Rising Edge Delay count. */
#define DL_EPWM_HRPWM_RED_COUNT_MAX (0x1FFFFFU)

/** \brief Maximum valid 7-bit high resolution Rising/Falling Edge Delay count. */
#define DL_EPWM_HRPWM_HR_RED_FED_COUNT_MAX (0x7FU)

/** \brief Mask for the 8-bit HR data portion of a consolidated HRPWM count value. */
#define DL_EPWM_HRPWM_HR_DATA_MASK (0xFFU)

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */

/**
 * \brief Time Base Clock Divider Values.
 */
typedef enum
{
    /** \brief Divide clock by 1 */
    DL_EPWM_CLOCK_DIVIDER_1   = 0U,
    /** \brief Divide clock by 2 */
    DL_EPWM_CLOCK_DIVIDER_2   = 1U,
    /** \brief Divide clock by 4 */
    DL_EPWM_CLOCK_DIVIDER_4   = 2U,
    /** \brief Divide clock by 8 */
    DL_EPWM_CLOCK_DIVIDER_8   = 3U,
    /** \brief Divide clock by 16 */
    DL_EPWM_CLOCK_DIVIDER_16  = 4U,
    /** \brief Divide clock by 32 */
    DL_EPWM_CLOCK_DIVIDER_32  = 5U,
    /** \brief Divide clock by 64 */
    DL_EPWM_CLOCK_DIVIDER_64  = 6U,
    /** \brief Divide clock by 128 */
    DL_EPWM_CLOCK_DIVIDER_128 = 7U,
} DL_EPWM_CLOCK_DIVIDER;

/**
 * \brief High Speed Time Base Clock Divider Values.
 */
typedef enum
{
    /** \brief Divide clock by 1 */
    DL_EPWM_HS_CLOCK_DIVIDER_1  = 0U,
    /** \brief Divide clock by 2 */
    DL_EPWM_HS_CLOCK_DIVIDER_2  = 1U,
    /** \brief Divide clock by 4 */
    DL_EPWM_HS_CLOCK_DIVIDER_4  = 2U,
    /** \brief Divide clock by 6 */
    DL_EPWM_HS_CLOCK_DIVIDER_6  = 3U,
    /** \brief Divide clock by 8 */
    DL_EPWM_HS_CLOCK_DIVIDER_8  = 4U,
    /** \brief Divide clock by 10 */
    DL_EPWM_HS_CLOCK_DIVIDER_10 = 5U,
    /** \brief Divide clock by 12 */
    DL_EPWM_HS_CLOCK_DIVIDER_12 = 6U,
    /** \brief Divide clock by 14 */
    DL_EPWM_HS_CLOCK_DIVIDER_14 = 7U,
} DL_EPWM_HS_CLOCK_DIVIDER;

/**
 * \brief Period Register Load Mode.
 */
typedef enum
{
    /** \brief PWM Period register access is through shadow register */
    DL_EPWM_PERIOD_LOAD_MODE_SHADOW_LOAD = 0U,
    /** \brief PWM Period register access is direct */
    DL_EPWM_PERIOD_LOAD_MODE_DIRECT_LOAD = 1U,
} DL_EPWM_PERIOD_LOAD_MODE;

/**
 * \brief Time Base Counter Modes.
 */
typedef enum
{
    /** \brief Up - count mode */
    DL_EPWM_TIME_BASE_COUNT_MODE_UP          = 0U,
    /** \brief Down - count mode */
    DL_EPWM_TIME_BASE_COUNT_MODE_DOWN        = 1U,
    /** \brief Up - down - count mode */
    DL_EPWM_TIME_BASE_COUNT_MODE_UP_DOWN     = 2U,
    /** \brief Stop - Freeze counter */
    DL_EPWM_TIME_BASE_COUNT_MODE_STOP_FREEZE = 3U,
} DL_EPWM_TIME_BASE_COUNT_MODE;

/**
 * \brief Period Shadow Register Load Mode.
 */
typedef enum
{
    /** \brief Shadow to active load occurs when time base counter reaches 0 */
    DL_EPWM_PERIOD_SHADOW_LOAD_MODE_COUNTER_ZERO = 0U,
    /** \brief Shadow to active load occurs when time base counter reaches 0 and a SYNC occurs */
    DL_EPWM_PERIOD_SHADOW_LOAD_MODE_COUNTER_SYNC = 1U,
    /** \brief Shadow to active load occurs only when a SYNC occurs */
    DL_EPWM_PERIOD_SHADOW_LOAD_MODE_SYNC         = 2U,
} DL_EPWM_PERIOD_SHADOW_LOAD_MODE;

/**
 * \brief Dead Band Counter Clock Mode.
 */
typedef enum
{
    /** \brief Dead band counter runs at TBCLK rate */
    DL_EPWM_DEAD_BAND_CLOCK_MODE_FULL_CYCLE = 0U,
    /** \brief Dead band counter runs at 2*TBCLK rate */
    DL_EPWM_DEAD_BAND_CLOCK_MODE_HALF_CYCLE = 1U,
} DL_EPWM_DEAD_BAND_CLOCK_MODE;

/**
 * \brief Synchronization Count Mode.
 */
typedef enum
{
    /** \brief Count down after sync event */
    DL_EPWM_SYNC_COUNT_MODE_DOWN_AFTER_SYNC = 0U,
    /** \brief Count up after sync event */
    DL_EPWM_SYNC_COUNT_MODE_UP_AFTER_SYNC   = 1U,
} DL_EPWM_SYNC_COUNT_MODE;

/**
 * \brief Synchronization Input Pulse Source.
 */
typedef enum
{
    /** \brief Disable Sync-in */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_DISABLE        = 0U,
    /** \brief Sync-in source is ECAP0 sync-out signal */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP0  = 3U,
    /** \brief Sync-in source is ECAP1 sync-out signal */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP1  = 4U,
    /** \brief Sync-in source is MCPWM0 sync-out signal */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_MCPWM0 = 5U,
    /** \brief Sync-in source is MCPWM1 sync-out signal */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_MCPWM1 = 6U,
    /** \brief Sync-in source is MCPWM2 sync-out signal */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_MCPWM2 = 7U,
    /** \brief Sync-in source is ECAP2 sync-out signal */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP2  = 10U,
    /** \brief Sync-in source is EPWM0 sync-out signal */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM0  = 11U,
    /** \brief Sync-in source is EPWM1 sync-out signal */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM1  = 12U,
    /** \brief Sync-in source is EPWM2 sync-out signal */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM2  = 13U,
    /** \brief Sync-in source is EPWM3 sync-out signal */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM3  = 14U,
    /** \brief Sync-in source is EPWM4 sync-out signal */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM4  = 15U,
    /** \brief Sync-in source is EPWM5 sync-out signal */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM5  = 16U,
    /** \brief Sync-in source is ECAT_SYNC0 */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_ECAT_SYNC0     = 17U,
    /** \brief Sync-in source is ECAT_SYNC1 */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_ECAT_SYNC1     = 18U,
    /** \brief Sync-in source is FSIRXA_TRIG1 */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_FSIRXA_TRIG1   = 19U,
    /** \brief Sync-in source is INPUTXBAR5 */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_INPUTXBAR5     = 20U,
    /** \brief Sync-in source is INPUTXBAR6 */
    DL_EPWM_SYNC_IN_PULSE_SOURCE_INPUTXBAR6     = 21U,
} DL_EPWM_SYNC_IN_PULSE_SOURCE;

/**
 * \brief One-Shot Synchronization Output Trigger.
 */
typedef enum
{
    /** \brief Trigger is OSHT sync */
    DL_EPWM_ONE_SHOT_SYNC_OUT_TRIGGER_SYNC   = 0x0U,
    /** \brief Trigger is OSHT reload */
    DL_EPWM_ONE_SHOT_SYNC_OUT_TRIGGER_RELOAD = 0x1U,
} DL_EPWM_ONE_SHOT_SYNC_OUT_TRIGGER;

/**
 * \brief Synchronization Output Source.
 */
typedef enum
{
    /** \brief Counter equals Period */
    DL_EPWM_SYNC_PULSE_SOURCE_PERIOD     = 0U,
    /** \brief Counter equals zero */
    DL_EPWM_SYNC_PULSE_SOURCE_ZERO       = 1U,
    /** \brief Counter equals COMPC when counting up */
    DL_EPWM_SYNC_PULSE_SOURCE_COMPC_UP   = 4U,
    /** \brief Counter equals COMPC when counting down */
    DL_EPWM_SYNC_PULSE_SOURCE_COMPC_DOWN = 5U,
    /** \brief Counter equals COMPD when counting up */
    DL_EPWM_SYNC_PULSE_SOURCE_COMPD_UP   = 6U,
    /** \brief Counter equals COMPD when counting down */
    DL_EPWM_SYNC_PULSE_SOURCE_COMPD_DOWN = 7U,
} DL_EPWM_SYNC_PULSE_SOURCE;

/**
 * \brief Sync-out pulse source selection values.
 *
 * These values can be OR'd together to enable or disable multiple sync-out sources simultaneously.
 */
typedef enum
{
    /** \brief Sync out pulse on software force */
    DL_EPWM_SYNC_OUT_PULSE_ON_SOFTWARE       = EPWM_EPWMSYNCOUTEN_SWEN_MASK,
    /** \brief Sync out pulse on counter equals zero */
    DL_EPWM_SYNC_OUT_PULSE_ON_CNTR_ZERO      = EPWM_EPWMSYNCOUTEN_ZEROEN_MASK,
    /** \brief Sync out pulse on counter equals compare B */
    DL_EPWM_SYNC_OUT_PULSE_ON_CNTR_COMPARE_B = EPWM_EPWMSYNCOUTEN_CMPBEN_MASK,
    /** \brief Sync out pulse on counter equals compare C */
    DL_EPWM_SYNC_OUT_PULSE_ON_CNTR_COMPARE_C = EPWM_EPWMSYNCOUTEN_CMPCEN_MASK,
    /** \brief Sync out pulse on counter equals compare D */
    DL_EPWM_SYNC_OUT_PULSE_ON_CNTR_COMPARE_D = EPWM_EPWMSYNCOUTEN_CMPDEN_MASK,
    /** \brief Sync out pulse on digital compare A event 1 sync */
    DL_EPWM_SYNC_OUT_PULSE_ON_DCA_EVT1_SYNC  = EPWM_EPWMSYNCOUTEN_DCAEVT1EN_MASK,
    /** \brief Sync out pulse on digital compare B event 1 sync */
    DL_EPWM_SYNC_OUT_PULSE_ON_DCB_EVT1_SYNC  = EPWM_EPWMSYNCOUTEN_DCBEVT1EN_MASK,
    /** \brief Sync Out Pulse On All */
    DL_EPWM_SYNC_OUT_PULSE_ON_ALL            = DL_EPWM_SYNC_OUT_SOURCE_MASK,
} DL_EPWM_SYNC_OUT_PULSE_SOURCE;

/**
 * \brief Counter Compare Module.
 */
typedef enum
{
    /** \brief Counter compare A */
    DL_EPWM_COUNTER_COMPARE_MODULE_A = 0U,
    /** \brief Counter compare B */
    DL_EPWM_COUNTER_COMPARE_MODULE_B = 2U,
    /** \brief Counter compare C */
    DL_EPWM_COUNTER_COMPARE_MODULE_C = 5U,
    /** \brief Counter compare D */
    DL_EPWM_COUNTER_COMPARE_MODULE_D = 7U,
} DL_EPWM_COUNTER_COMPARE_MODULE;

/**
 * \brief Counter Compare Shadow Load Mode.
 */
typedef enum
{
    /** \brief Load when counter equals zero */
    DL_EPWM_COUNTER_COMPARE_LOAD_MODE_ON_CNTR_ZERO             = 0U,
    /** \brief Load when counter equals period */
    DL_EPWM_COUNTER_COMPARE_LOAD_MODE_ON_CNTR_PERIOD           = 1U,
    /** \brief Load when counter equals zero or period */
    DL_EPWM_COUNTER_COMPARE_LOAD_MODE_ON_CNTR_ZERO_PERIOD      = 2U,
    /** \brief Freeze shadow to active load */
    DL_EPWM_COUNTER_COMPARE_LOAD_MODE_FREEZE                   = 3U,
    /** \brief Load on sync or when counter equals zero */
    DL_EPWM_COUNTER_COMPARE_LOAD_MODE_ON_SYNC_CNTR_ZERO        = 4U,
    /** \brief Load on sync or when counter equals period */
    DL_EPWM_COUNTER_COMPARE_LOAD_MODE_ON_SYNC_CNTR_PERIOD      = 5U,
    /** \brief Load on sync or when counter equals zero or period */
    DL_EPWM_COUNTER_COMPARE_LOAD_MODE_ON_SYNC_CNTR_ZERO_PERIOD = 6U,
    /** \brief Load on sync only */
    DL_EPWM_COUNTER_COMPARE_LOAD_MODE_ON_SYNC_ONLY             = 8U,
} DL_EPWM_COUNTER_COMPARE_LOAD_MODE;

/**
 * \brief Action Qualifier Module.
 */
typedef enum
{
    /** \brief Action Qualifier A */
    DL_EPWM_ACTION_QUALIFIER_MODULE_A = 0U,
    /** \brief Action Qualifier B */
    DL_EPWM_ACTION_QUALIFIER_MODULE_B = 2U,
} DL_EPWM_ACTION_QUALIFIER_MODULE;

/**
 * \brief Action Qualifier Shadow Load Mode.
 */
typedef enum
{
    /** \brief Load when counter equals zero */
    DL_EPWM_ACTION_QUALIFIER_LOAD_MODE_ON_CNTR_ZERO             = 0U,
    /** \brief Load when counter equals period */
    DL_EPWM_ACTION_QUALIFIER_LOAD_MODE_ON_CNTR_PERIOD           = 1U,
    /** \brief Load when counter equals zero or period */
    DL_EPWM_ACTION_QUALIFIER_LOAD_MODE_ON_CNTR_ZERO_PERIOD      = 2U,
    /** \brief Freeze shadow to active load */
    DL_EPWM_ACTION_QUALIFIER_LOAD_MODE_FREEZE                   = 3U,
    /** \brief Load on sync or when counter equals zero */
    DL_EPWM_ACTION_QUALIFIER_LOAD_MODE_ON_SYNC_CNTR_ZERO        = 4U,
    /** \brief Load on sync or when counter equals period */
    DL_EPWM_ACTION_QUALIFIER_LOAD_MODE_ON_SYNC_CNTR_PERIOD      = 5U,
    /** \brief Load on sync or when counter equals zero or period */
    DL_EPWM_ACTION_QUALIFIER_LOAD_MODE_ON_SYNC_CNTR_ZERO_PERIOD = 6U,
    /** \brief Load on sync only */
    DL_EPWM_ACTION_QUALIFIER_LOAD_MODE_ON_SYNC_ONLY             = 8U,
} DL_EPWM_ACTION_QUALIFIER_LOAD_MODE;

/**
 * \brief Action Qualifier Trigger Source.
 */
typedef enum
{
    /** \brief Digital compare event A 1 */
    DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_DCA_1      = 0U,
    /** \brief Digital compare event A 2 */
    DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_DCA_2      = 1U,
    /** \brief Digital compare event B 1 */
    DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_DCB_1      = 2U,
    /** \brief Digital compare event B 2 */
    DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_DCB_2      = 3U,
    /** \brief Trip zone 1 */
    DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_TZ_1       = 4U,
    /** \brief Trip zone 2 */
    DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_TZ_2       = 5U,
    /** \brief Trip zone 3 */
    DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_TZ_3       = 6U,
    /** \brief ePWM sync */
    DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_SYNCIN     = 7U,
    /** \brief Digital compare filter event */
    DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_DC_EVTFILT = 8U,
} DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE;

/**
 * \brief Action Qualifier Output Events.
 */
typedef enum
{
    /** \brief Time base counter equals zero */
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_ZERO      = 0U,
    /** \brief Time base counter equals period */
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_PERIOD    = 2U,
    /** \brief Time base counter up equals COMPA */
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_UP_CMPA   = 4U,
    /** \brief Time base counter down equals COMPA */
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_DOWN_CMPA = 6U,
    /** \brief Time base counter up equals COMPB */
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_UP_CMPB   = 8U,
    /** \brief Time base counter down equals COMPB */
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_DOWN_CMPB = 10U,
    /** \brief T1 event on count up */
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_T1_COUNT_UP        = 1U,
    /** \brief T1 event on count down */
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_T1_COUNT_DOWN      = 3U,
    /** \brief T2 event on count up */
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_T2_COUNT_UP        = 5U,
    /** \brief T2 event on count down */
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_T2_COUNT_DOWN      = 7U,
} DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT;

/**
 * \brief Action Qualifier Output Actions.
 */
typedef enum
{
    /** \brief No change in the output pins */
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_NO_CHANGE = 0U,
    /** \brief Set output pins to low */
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_LOW       = 1U,
    /** \brief Set output pins to High */
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_HIGH      = 2U,
    /** \brief Toggle the output pins */
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_TOGGLE    = 3U,
} DL_EPWM_ACTION_QUALIFIER_OUTPUT;

/**
 * \brief Action Qualifier Output Module Selection.
 *
 * In DL_EPWM_setXCMPActionQualifierAction, member values (A=0, B=1) are used directly as 16-bit halfword offsets within
 * the XAQCTLA/B register pair: A=0 addresses XAQCTLA, B=1 addresses XAQCTLB.
 */
typedef enum
{
    /** \brief ePWMxA output */
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_A = 0U,
    /** \brief ePWMxB output */
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_B = 1U,
} DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE;

/**
 * \brief Action Qualifier Event Actions.
 */
typedef enum
{
    /** \brief Time base counter equals zero and no change in the output pins */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_ZERO      = 0x0U,
    /** \brief Time base counter equals zero and set output pins to low */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_LOW_ZERO            = 0x1U,
    /** \brief Time base counter equals zero and set output pins to high */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_HIGH_ZERO           = 0x2U,
    /** \brief Time base counter equals zero and toggle the output pins */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_ZERO         = 0x3U,
    /** \brief Time base counter equals period and no change in the output pins */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_PERIOD    = 0x0U,
    /** \brief Time base counter equals period and set output pins to low */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_LOW_PERIOD          = 0x4U,
    /** \brief Time base counter equals period and set output pins to high */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_HIGH_PERIOD         = 0x8U,
    /** \brief Time base counter equals period and toggle the output pins */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_PERIOD       = 0xCU,
    /** \brief Time base counter up equals COMPA and no change in the output pins */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_UP_CMPA   = 0x00U,
    /** \brief Time base counter up equals COMPA and set output pins to low */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_LOW_UP_CMPA         = 0x10U,
    /** \brief Time base counter up equals COMPA and set output pins to high */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_HIGH_UP_CMPA        = 0x20U,
    /** \brief Time base counter up equals COMPA and toggle the output pins */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_UP_CMPA      = 0x30U,
    /** \brief Time base counter down equals COMPA and no change in the output pins */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_DOWN_CMPA = 0x00U,
    /** \brief Time base counter down equals COMPA and set output pins to low */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_LOW_DOWN_CMPA       = 0x40U,
    /** \brief Time base counter down equals COMPA and set output pins to high */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_HIGH_DOWN_CMPA      = 0x80U,
    /** \brief Time base counter down equals COMPA and toggle the output pins */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_DOWN_CMPA    = 0xC0U,
    /** \brief Time base counter up equals COMPB and no change in the output pins */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_UP_CMPB   = 0x000U,
    /** \brief Time base counter up equals COMPB and set output pins to low */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_LOW_UP_CMPB         = 0x100U,
    /** \brief Time base counter up equals COMPB and set output pins to high */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_HIGH_UP_CMPB        = 0x200U,
    /** \brief Time base counter up equals COMPB and toggle the output pins */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_UP_CMPB      = 0x300U,
    /** \brief Time base counter down equals COMPB and no change in the output pins */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_DOWN_CMPB = 0x000U,
    /** \brief Time base counter down equals COMPB and set output pins to low */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_LOW_DOWN_CMPB       = 0x400U,
    /** \brief Time base counter down equals COMPB and set output pins to high */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_HIGH_DOWN_CMPB      = 0x800U,
    /** \brief Time base counter down equals COMPB and toggle the output pins */
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_DOWN_CMPB    = 0xC00U,
} DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION;

/**
 * \brief Additional Action Qualifier Event Actions.
 */
typedef enum
{
    /** \brief T1 event on count up and no change in the output pins */
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_UP_T1   = 0x0U,
    /** \brief T1 event on count up and set output pins to low */
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_LOW_UP_T1         = 0x1U,
    /** \brief T1 event on count up and set output pins to high */
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_HIGH_UP_T1        = 0x2U,
    /** \brief T1 event on count up and toggle the output pins */
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_UP_T1      = 0x3U,
    /** \brief T1 event on count down and no change in the output pins */
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_DOWN_T1 = 0x0U,
    /** \brief T1 event on count down and set output pins to low */
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_LOW_DOWN_T1       = 0x4U,
    /** \brief T1 event on count down and set output pins to high */
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_HIGH_DOWN_T1      = 0x8U,
    /** \brief T1 event on count down and toggle the output pins */
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_DOWN_T1    = 0xCU,
    /** \brief T2 event on count up and no change in the output pins */
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_UP_T2   = 0x00U,
    /** \brief T2 event on count up and set output pins to low */
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_LOW_UP_T2         = 0x10U,
    /** \brief T2 event on count up and set output pins to high */
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_HIGH_UP_T2        = 0x20U,
    /** \brief T2 event on count up and toggle the output pins */
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_UP_T2      = 0x30U,
    /** \brief T2 event on count down and no change in the output pins */
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_DOWN_T2 = 0x00U,
    /** \brief T2 event on count down and set output pins to low */
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_LOW_DOWN_T2       = 0x40U,
    /** \brief T2 event on count down and set output pins to high */
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_HIGH_DOWN_T2      = 0x80U,
    /** \brief T2 event on count down and toggle the output pins */
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_DOWN_T2    = 0xC0U,
} DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION;

/**
 * \brief Action Qualifier Continuous Software Force Shadow Mode.
 */
typedef enum
{
    /** \brief Shadow mode load when counter equals zero */
    DL_EPWM_ACTION_QUALIFIER_CONT_FORCE_SH_LOAD_ON_CNTR_ZERO        = 0U,
    /** \brief Shadow mode load when counter equals period */
    DL_EPWM_ACTION_QUALIFIER_CONT_FORCE_SH_LOAD_ON_CNTR_PERIOD      = 1U,
    /** \brief Shadow mode load when counter equals zero or period */
    DL_EPWM_ACTION_QUALIFIER_CONT_FORCE_SH_LOAD_ON_CNTR_ZERO_PERIOD = 2U,
    /** \brief No shadow load mode. Immediate mode only */
    DL_EPWM_ACTION_QUALIFIER_CONT_FORCE_IMMEDIATE_LOAD              = 3U,
} DL_EPWM_ACTION_QUALIFIER_CONT_FORCE;

/**
 * \brief Action Qualifier Software Output Actions.
 */
typedef enum
{
    /** \brief Software forcing disabled */
    DL_EPWM_ACTION_QUALIFIER_SW_OUTPUT_DISABLED    = 0U,
    /** \brief Set output pins to low */
    DL_EPWM_ACTION_QUALIFIER_SW_OUTPUT_OUTPUT_LOW  = 1U,
    /** \brief Set output pins to High */
    DL_EPWM_ACTION_QUALIFIER_SW_OUTPUT_OUTPUT_HIGH = 2U,
} DL_EPWM_ACTION_QUALIFIER_SW_OUTPUT;

/**
 * \brief Dead Band Output Selection.
 */
typedef enum
{
    /** \brief DB output is ePWMA */
    DL_EPWM_DEAD_BAND_OUTPUT_A = 1U,
    /** \brief DB output is ePWMB */
    DL_EPWM_DEAD_BAND_OUTPUT_B = 0U,
} DL_EPWM_DEAD_BAND_OUTPUT;

/**
 * \brief Dead Band Delay Mode.
 */
typedef enum
{
    /** \brief DB RED (Rising Edge Delay) mode */
    DL_EPWM_DEAD_BAND_DELAY_MODE_RED = 1U,
    /** \brief DB FED (Falling Edge Delay) mode */
    DL_EPWM_DEAD_BAND_DELAY_MODE_FED = 0U,
} DL_EPWM_DEAD_BAND_DELAY_MODE;

/**
 * \brief Dead Band Delay Polarity.
 */
typedef enum
{
    /** \brief DB polarity is not inverted */
    DL_EPWM_DEAD_BAND_POLARITY_HIGH = 0U,
    /** \brief DB polarity is inverted */
    DL_EPWM_DEAD_BAND_POLARITY_LOW  = 1U,
} DL_EPWM_DEAD_BAND_POLARITY;

/**
 * \brief Dead band inputs.
 */
typedef enum
{
    /** \brief Dead Band Input source is EPWMA */
    DL_EPWM_DB_INPUT_EPWMA  = 0U,
    /** \brief Dead Band Input source is EPWMB */
    DL_EPWM_DB_INPUT_EPWMB  = 1U,
    /** \brief Dead Band Input source is the output of Rising Edge delay */
    DL_EPWM_DB_INPUT_DB_RED = 2U,
} DL_EPWM_DB_INPUT;

/**
 * \brief Dead Band Control Shadow Load Mode.
 */
typedef enum
{
    /** \brief Load when counter equals zero */
    DL_EPWM_DEAD_BAND_CONTROL_LOAD_MODE_ON_CNTR_ZERO        = 0U,
    /** \brief Load when counter equals period */
    DL_EPWM_DEAD_BAND_CONTROL_LOAD_MODE_ON_CNTR_PERIOD      = 1U,
    /** \brief Load when counter equals zero or period */
    DL_EPWM_DEAD_BAND_CONTROL_LOAD_MODE_ON_CNTR_ZERO_PERIOD = 2U,
    /** \brief Freeze shadow to active load */
    DL_EPWM_DEAD_BAND_CONTROL_LOAD_MODE_FREEZE              = 3U,
} DL_EPWM_DEAD_BAND_CONTROL_LOAD_MODE;

/**
 * \brief Rising Edge Delay Count Shadow Load Mode.
 */
typedef enum
{
    /** \brief Load when counter equals zero */
    DL_EPWM_RISING_EDGE_DELAY_LOAD_MODE_ON_CNTR_ZERO        = 0U,
    /** \brief Load when counter equals period */
    DL_EPWM_RISING_EDGE_DELAY_LOAD_MODE_ON_CNTR_PERIOD      = 1U,
    /** \brief Load when counter equals zero or period */
    DL_EPWM_RISING_EDGE_DELAY_LOAD_MODE_ON_CNTR_ZERO_PERIOD = 2U,
    /** \brief Freeze shadow to active load */
    DL_EPWM_RISING_EDGE_DELAY_LOAD_MODE_FREEZE              = 3U,
} DL_EPWM_RISING_EDGE_DELAY_LOAD_MODE;

/**
 * \brief Falling Edge Delay Count Shadow Load Mode.
 */
typedef enum
{
    /** \brief Load when counter equals zero */
    DL_EPWM_FALLING_EDGE_DELAY_LOAD_MODE_ON_CNTR_ZERO        = 0U,
    /** \brief Load when counter equals period */
    DL_EPWM_FALLING_EDGE_DELAY_LOAD_MODE_ON_CNTR_PERIOD      = 1U,
    /** \brief Load when counter equals zero or period */
    DL_EPWM_FALLING_EDGE_DELAY_LOAD_MODE_ON_CNTR_ZERO_PERIOD = 2U,
    /** \brief Freeze shadow to active load */
    DL_EPWM_FALLING_EDGE_DELAY_LOAD_MODE_FREEZE              = 3U,
} DL_EPWM_FALLING_EDGE_DELAY_LOAD_MODE;

/**
 * \brief Trip Zone signal selection values.
 *
 * These values can be OR'd together to enable or disable multiple Trip Zone signals simultaneously. Used with the TZSEL
 * register.
 */
typedef enum
{
    /** \brief TZ1 signal (INPUTXBAR0) as CBC trip source */
    DL_EPWM_TZ_SIGNAL_CBC1    = 0x0001U,
    /** \brief TZ2 signal (INPUTXBAR1) as CBC trip source */
    DL_EPWM_TZ_SIGNAL_CBC2    = 0x0002U,
    /** \brief TZ3 signal (INPUTXBAR2) as CBC trip source */
    DL_EPWM_TZ_SIGNAL_CBC3    = 0x0004U,
    /** \brief TZ4 signal (INPUTXBAR49) as CBC trip source */
    DL_EPWM_TZ_SIGNAL_CBC4    = 0x0008U,
    /** \brief TZ5 signal (INPUTXBAR50) as CBC trip source */
    DL_EPWM_TZ_SIGNAL_CBC5    = 0x0010U,
    /** \brief TZ6 signal (DEBUG_HALT) as CBC trip source */
    DL_EPWM_TZ_SIGNAL_CBC6    = 0x0020U,
    /** \brief Digital compare A event 2 signal as CBC trip source */
    DL_EPWM_TZ_SIGNAL_DCAEVT2 = 0x0040U,
    /** \brief Digital compare B event 2 signal as CBC trip source */
    DL_EPWM_TZ_SIGNAL_DCBEVT2 = 0x0080U,
    /** \brief TZ1 signal (INPUTXBAR0) as one-shot trip source */
    DL_EPWM_TZ_SIGNAL_OSHT1   = 0x0100U,
    /** \brief TZ2 signal (INPUTXBAR1) as one-shot trip source */
    DL_EPWM_TZ_SIGNAL_OSHT2   = 0x0200U,
    /** \brief TZ3 signal (INPUTXBAR2) as one-shot trip source */
    DL_EPWM_TZ_SIGNAL_OSHT3   = 0x0400U,
    /** \brief TZ4 signal (INPUTXBAR49) as one-shot trip source */
    DL_EPWM_TZ_SIGNAL_OSHT4   = 0x0800U,
    /** \brief TZ5 signal (INPUTXBAR50) as one-shot trip source */
    DL_EPWM_TZ_SIGNAL_OSHT5   = 0x1000U,
    /** \brief TZ6 signal (DEBUG_HALT) as one-shot trip source */
    DL_EPWM_TZ_SIGNAL_OSHT6   = 0x2000U,
    /** \brief Digital compare A event 1 signal as one-shot trip source */
    DL_EPWM_TZ_SIGNAL_DCAEVT1 = 0x4000U,
    /** \brief Digital compare B event 1 signal as one-shot trip source */
    DL_EPWM_TZ_SIGNAL_DCBEVT1 = 0x8000U,
} DL_EPWM_TZ_SIGNAL;

/**
 * \brief Trip Zone Digital Compare Type.
 */
typedef enum
{
    /** \brief Digital Compare output 1 A */
    DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_A1 = 0U,
    /** \brief Digital Compare output 2 A */
    DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_A2 = 3U,
    /** \brief Digital Compare output 1 B */
    DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_B1 = 6U,
    /** \brief Digital Compare output 2 B */
    DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_B2 = 9U,
} DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT;

/**
 * \brief Trip Zone Digital Compare Output Event.
 */
typedef enum
{
    /** \brief Event is disabled */
    DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_EVENT_DC_DISABLED        = 0U,
    /** \brief Event when DCxH low */
    DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_EVENT_DCXH_LOW           = 1U,
    /** \brief Event when DCxH high */
    DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_EVENT_DCXH_HIGH          = 2U,
    /** \brief Event when DCxL low */
    DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_EVENT_DCXL_LOW           = 3U,
    /** \brief Event when DCxL high */
    DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_EVENT_DCXL_HIGH          = 4U,
    /** \brief Event when DCxL high and DCxH low */
    DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_EVENT_DCXL_HIGH_DCXH_LOW = 5U,
} DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_EVENT;

/**
 * \brief Trip Zone Event.
 */
typedef enum
{
    /** \brief TZ1 - TZ6, DCAEVT2, DCAEVT1 */
    DL_EPWM_TRIP_ZONE_EVENT_TZA     = 0U,
    /** \brief TZ1 - TZ6, DCBEVT2, DCBEVT1 */
    DL_EPWM_TRIP_ZONE_EVENT_TZB     = 1U,
    /** \brief DCAEVT1 (Digital Compare A event 1) */
    DL_EPWM_TRIP_ZONE_EVENT_DCAEVT1 = 2U,
    /** \brief DCAEVT2 (Digital Compare A event 2) */
    DL_EPWM_TRIP_ZONE_EVENT_DCAEVT2 = 3U,
    /** \brief DCBEVT1 (Digital Compare B event 1) */
    DL_EPWM_TRIP_ZONE_EVENT_DCBEVT1 = 4U,
    /** \brief DCBEVT2 (Digital Compare B event 2) */
    DL_EPWM_TRIP_ZONE_EVENT_DCBEVT2 = 5U,
} DL_EPWM_TRIP_ZONE_EVENT;

/**
 * \brief Trip Zone Action.
 */
typedef enum
{
    /** \brief High impedance output */
    DL_EPWM_TRIP_ZONE_ACTION_HIGH_Z  = 0U,
    /** \brief High voltage state */
    DL_EPWM_TRIP_ZONE_ACTION_HIGH    = 1U,
    /** \brief Low voltage state */
    DL_EPWM_TRIP_ZONE_ACTION_LOW     = 2U,
    /** \brief Disable action */
    DL_EPWM_TRIP_ZONE_ACTION_DISABLE = 3U,
} DL_EPWM_TRIP_ZONE_ACTION;

/**
 * \brief Trip Zone Advanced Event.
 */
typedef enum
{
    /** \brief TZ1 - TZ6, DCBEVT2, DCBEVT1 while counting down */
    DL_EPWM_TRIP_ZONE_ADVANCED_EVENT_TZB_D = 9U,
    /** \brief TZ1 - TZ6, DCBEVT2, DCBEVT1 while counting up */
    DL_EPWM_TRIP_ZONE_ADVANCED_EVENT_TZB_U = 6U,
    /** \brief TZ1 - TZ6, DCAEVT2, DCAEVT1 while counting down */
    DL_EPWM_TRIP_ZONE_ADVANCED_EVENT_TZA_D = 3U,
    /** \brief TZ1 - TZ6, DCAEVT2, DCAEVT1 while counting up */
    DL_EPWM_TRIP_ZONE_ADVANCED_EVENT_TZA_U = 0U,
} DL_EPWM_TRIP_ZONE_ADVANCED_EVENT;

/**
 * \brief Trip Zone Advanced Action.
 */
typedef enum
{
    /** \brief High impedance output */
    DL_EPWM_TRIP_ZONE_ADVANCED_ACTION_HIGH_Z  = 0U,
    /** \brief High voltage state */
    DL_EPWM_TRIP_ZONE_ADVANCED_ACTION_HIGH    = 1U,
    /** \brief Low voltage state */
    DL_EPWM_TRIP_ZONE_ADVANCED_ACTION_LOW     = 2U,
    /** \brief Toggle the output */
    DL_EPWM_TRIP_ZONE_ADVANCED_ACTION_TOGGLE  = 3U,
    /** \brief Disable action */
    DL_EPWM_TRIP_ZONE_ADVANCED_ACTION_DISABLE = 7U,
} DL_EPWM_TRIP_ZONE_ADVANCED_ACTION;

/**
 * \brief Trip Zone Advanced Digital Compare Event.
 */
typedef enum
{
    /** \brief Digital Compare event A/B 1 while counting up */
    DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT_DCxEVT1_U = 0U,
    /** \brief Digital Compare event A/B 1 while counting down */
    DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT_DCxEVT1_D = 3U,
    /** \brief Digital Compare event A/B 2 while counting up */
    DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT_DCxEVT2_U = 6U,
    /** \brief Digital Compare event A/B 2 while counting down */
    DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT_DCxEVT2_D = 9U,
} DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT;

/**
 * \brief Trip Zone Interrupts.
 */
typedef enum
{
    /** \brief Trip Zones Cycle By Cycle interrupt */
    DL_EPWM_TZ_INTERRUPT_CBC     = 0x2U,
    /** \brief Trip Zones One Shot interrupt */
    DL_EPWM_TZ_INTERRUPT_OST     = 0x4U,
    /** \brief Digital Compare A Event 1 interrupt */
    DL_EPWM_TZ_INTERRUPT_DCAEVT1 = 0x8U,
    /** \brief Digital Compare A Event 2 interrupt */
    DL_EPWM_TZ_INTERRUPT_DCAEVT2 = 0x10U,
    /** \brief Digital Compare B Event 1 interrupt */
    DL_EPWM_TZ_INTERRUPT_DCBEVT1 = 0x20U,
    /** \brief Digital Compare B Event 2 interrupt */
    DL_EPWM_TZ_INTERRUPT_DCBEVT2 = 0x40U,
    /** \brief Trip Zones Capture Event interrupt */
    DL_EPWM_TZ_INTERRUPT_CAPEVT  = 0x80U,
} DL_EPWM_TZ_INTERRUPT;

/**
 * \brief Cycle-by-Cycle Trip Zone Clear Event.
 */
typedef enum
{
    /** \brief Clear CBC pulse when counter equals zero */
    DL_EPWM_CYCLE_BY_CYCLE_TRIP_ZONE_CLEAR_MODE_ZERO        = 0U,
    /** \brief Clear CBC pulse when counter equals period */
    DL_EPWM_CYCLE_BY_CYCLE_TRIP_ZONE_CLEAR_MODE_PERIOD      = 1U,
    /** \brief Clear CBC pulse when counter equals zero or period */
    DL_EPWM_CYCLE_BY_CYCLE_TRIP_ZONE_CLEAR_MODE_ZERO_PERIOD = 2U,
} DL_EPWM_CYCLE_BY_CYCLE_TRIP_ZONE_CLEAR_MODE;

/**
 * \brief Trip Zone Flags.
 */
typedef enum
{
    /** \brief Global Trip Zone interrupt flag */
    DL_EPWM_TZ_FLAG_INTERRUPT = 0x1U,
    /** \brief Trip Zones Cycle By Cycle flag */
    DL_EPWM_TZ_FLAG_CBC       = 0x2U,
    /** \brief Trip Zones One Shot flag */
    DL_EPWM_TZ_FLAG_OST       = 0x4U,
    /** \brief Digital Compare A Event 1 flag */
    DL_EPWM_TZ_FLAG_DCAEVT1   = 0x8U,
    /** \brief Digital Compare A Event 2 flag */
    DL_EPWM_TZ_FLAG_DCAEVT2   = 0x10U,
    /** \brief Digital Compare B Event 1 flag */
    DL_EPWM_TZ_FLAG_DCBEVT1   = 0x20U,
    /** \brief Digital Compare B Event 2 flag */
    DL_EPWM_TZ_FLAG_DCBEVT2   = 0x40U,
    /** \brief Trip Zones Capture Event flag */
    DL_EPWM_TZ_FLAG_CAPEVT    = 0x80U,
} DL_EPWM_TZ_FLAG;

/**
 * \brief Cycle by Cycle Trip Zone flag.
 */
typedef enum
{
    /** \brief Cycle by cycle flag 1 */
    DL_EPWM_TZ_CBC_FLAG_1       = 0x1U,
    /** \brief Cycle by cycle flag 2 */
    DL_EPWM_TZ_CBC_FLAG_2       = 0x2U,
    /** \brief Cycle by cycle flag 3 */
    DL_EPWM_TZ_CBC_FLAG_3       = 0x4U,
    /** \brief Cycle by cycle flag 4 */
    DL_EPWM_TZ_CBC_FLAG_4       = 0x8U,
    /** \brief Cycle by cycle flag 5 */
    DL_EPWM_TZ_CBC_FLAG_5       = 0x10U,
    /** \brief Cycle by cycle flag 6 */
    DL_EPWM_TZ_CBC_FLAG_6       = 0x20U,
    /** \brief Cycle by cycle flag for Digital compare event A2 */
    DL_EPWM_TZ_CBC_FLAG_DCAEVT2 = 0x40U,
    /** \brief Cycle by cycle flag for Digital compare event B2 */
    DL_EPWM_TZ_CBC_FLAG_DCBEVT2 = 0x80U,
    /** \brief Cycle by cycle flag for capture event */
    DL_EPWM_TZ_CBC_FLAG_CAPEVT  = 0x100U,
} DL_EPWM_TZCBC_FLAG;

/**
 * \brief One shot Trip Zone flag.
 */
typedef enum
{
    /** \brief One shot flag for OST1 */
    DL_EPWM_TZ_OST_FLAG_OST1    = 0x1U,
    /** \brief One shot flag for OST2 */
    DL_EPWM_TZ_OST_FLAG_OST2    = 0x2U,
    /** \brief One shot flag for OST3 */
    DL_EPWM_TZ_OST_FLAG_OST3    = 0x4U,
    /** \brief One shot flag for OST4 */
    DL_EPWM_TZ_OST_FLAG_OST4    = 0x8U,
    /** \brief One shot flag for OST5 */
    DL_EPWM_TZ_OST_FLAG_OST5    = 0x10U,
    /** \brief One shot flag for OST6 */
    DL_EPWM_TZ_OST_FLAG_OST6    = 0x20U,
    /** \brief One shot flag for Digital compare event A1 */
    DL_EPWM_TZ_OST_FLAG_DCAEVT1 = 0x40U,
    /** \brief One shot flag for Digital compare event B1 */
    DL_EPWM_TZ_OST_FLAG_DCBEVT1 = 0x80U,
    /** \brief One shot flag for capture event */
    DL_EPWM_TZ_OST_FLAG_CAPEVT  = 0x100U,
} DL_EPWM_TZOST_FLAG;

/**
 * \brief Trip zone Events that can be forced.
 */
typedef enum
{
    /** \brief Force Cycle By Cycle trip event */
    DL_EPWM_TZ_FORCE_EVENT_CBC     = 0x2U,
    /** \brief Force a One-Shot Trip Event */
    DL_EPWM_TZ_FORCE_EVENT_OST     = 0x4U,
    /** \brief Force Digital Compare Output A Event 1 */
    DL_EPWM_TZ_FORCE_EVENT_DCAEVT1 = 0x8U,
    /** \brief Force Digital Compare Output A Event 2 */
    DL_EPWM_TZ_FORCE_EVENT_DCAEVT2 = 0x10U,
    /** \brief Force Digital Compare Output B Event 1 */
    DL_EPWM_TZ_FORCE_EVENT_DCBEVT1 = 0x20U,
    /** \brief Force Digital Compare Output B Event 2 */
    DL_EPWM_TZ_FORCE_EVENT_DCBEVT2 = 0x40U,
    /** \brief Force a Capture Event */
    DL_EPWM_TZ_FORCE_EVENT_CAPEVT  = 0x80U,
} DL_EPWM_TZ_FORCE_EVENTS;

/**
 * \brief EPWM Time base Counter Interrupts.
 */
typedef enum
{
    /** \brief Time-base counter is disabled */
    DL_EPWM_INT_TBCTR_DISABLED       = 0U,
    /** \brief Time-base counter equal to zero */
    DL_EPWM_INT_TBCTR_ZERO           = 1U,
    /** \brief Time-base counter equal to period */
    DL_EPWM_INT_TBCTR_PERIOD         = 2U,
    /** \brief Time-base counter equal to zero or period */
    DL_EPWM_INT_TBCTR_ZERO_OR_PERIOD = 3U,
    /** \brief Time-base counter equal to CMPA when the timer is incrementing */
    DL_EPWM_INT_TBCTR_U_CMPA         = 4U,
    /** \brief Time-base counter equal to CMPC when the timer is incrementing */
    DL_EPWM_INT_TBCTR_U_CMPC         = 8U,
    /** \brief Time-base counter equal to CMPA when the timer is decrementing */
    DL_EPWM_INT_TBCTR_D_CMPA         = 5U,
    /** \brief Time-base counter equal to CMPC when the timer is decrementing */
    DL_EPWM_INT_TBCTR_D_CMPC         = 10U,
    /** \brief Time-base counter equal to CMPB when the timer is incrementing */
    DL_EPWM_INT_TBCTR_U_CMPB         = 6U,
    /** \brief Time-base counter equal to CMPD when the timer is incrementing */
    DL_EPWM_INT_TBCTR_U_CMPD         = 12U,
    /** \brief Time-base counter equal to CMPB when the timer is decrementing */
    DL_EPWM_INT_TBCTR_D_CMPB         = 7U,
    /** \brief Time-base counter equal to CMPD when the timer is decrementing */
    DL_EPWM_INT_TBCTR_D_CMPD         = 14U,
} DL_EPWM_TBC_INTERRUPTS;

/**
 * \brief ADC Start of Conversion Type.
 */
typedef enum
{
    /** \brief SOC A */
    DL_EPWM_ADC_START_OF_CONVERSION_TYPE_A = 0U,
    /** \brief SOC B */
    DL_EPWM_ADC_START_OF_CONVERSION_TYPE_B = 1U,
} DL_EPWM_ADC_START_OF_CONVERSION;

/**
 * \brief ADC Trigger Event Source.
 */
typedef enum
{
    /** \brief Event is based on DCxEVT1 */
    DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_DCxEVT1              = 0U,
    /** \brief Time-base counter equal to zero */
    DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_ZERO           = 1U,
    /** \brief Time-base counter equal to period */
    DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_PERIOD         = 2U,
    /** \brief Time-base counter equal to zero or period */
    DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_ZERO_OR_PERIOD = 3U,
    /** \brief Time-base counter equal to CMPA when the timer is incrementing */
    DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPA         = 4U,
    /** \brief Time-base counter equal to CMPC when the timer is incrementing */
    DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPC         = 8U,
    /** \brief Time-base counter equal to CMPA when the timer is decrementing */
    DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPA         = 5U,
    /** \brief Time-base counter equal to CMPC when the timer is decrementing */
    DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPC         = 10U,
    /** \brief Time-base counter equal to CMPB when the timer is incrementing */
    DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPB         = 6U,
    /** \brief Time-base counter equal to CMPD when the timer is incrementing */
    DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPD         = 12U,
    /** \brief Time-base counter equal to CMPB when the timer is decrementing */
    DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPB         = 7U,
    /** \brief Time-base counter equal to CMPD when the timer is decrementing */
    DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPD         = 14U,
} DL_EPWM_ADC_START_OF_CONVERSION_SOURCE;

/**
 * \brief Digital Compare Type.
 */
typedef enum
{
    /** \brief Digital Compare A High */
    DL_EPWM_DIGITAL_COMPARE_TYPE_DCAH = 0U,
    /** \brief Digital Compare A Low */
    DL_EPWM_DIGITAL_COMPARE_TYPE_DCAL = 1U,
    /** \brief Digital Compare B High */
    DL_EPWM_DIGITAL_COMPARE_TYPE_DCBH = 2U,
    /** \brief Digital Compare B Low */
    DL_EPWM_DIGITAL_COMPARE_TYPE_DCBL = 3U,
} DL_EPWM_DIGITAL_COMPARE;

/**
 * \brief Digital Compare Trip Input Selection.
 */
typedef enum
{
    /** \brief Trip 1 - EPWMXBAR0 */
    DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN1     = 0U,
    /** \brief Trip 2 - EPWMXBAR1 */
    DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN2     = 1U,
    /** \brief Trip 3 - EPWMXBAR2 */
    DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN3     = 2U,
    /** \brief Trip 4 - EPWMXBAR3 */
    DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN4     = 3U,
    /** \brief Trip 5 - EPWMXBAR4 */
    DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN5     = 4U,
    /** \brief Trip 6 - EPWMXBAR5 */
    DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN6     = 5U,
    /** \brief Trip 7 - EPWMXBAR6 */
    DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN7     = 6U,
    /** \brief Trip 8 - EPWMXBAR7 */
    DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN8     = 7U,
    /** \brief Trip 9 - EPWMXBAR8 */
    DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN9     = 8U,
    /** \brief Trip 10 - EPWMXBAR9 */
    DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN10    = 9U,
    /** \brief Trip 11 - EPWMXBAR10 */
    DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN11    = 10U,
    /** \brief Trip 12 - EPWMXBAR11 */
    DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN12    = 11U,
    /** \brief Trip 13 - EPWMXBAR12 */
    DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN13    = 12U,
    /** \brief Trip 14 - EPWMXBAR13 */
    DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN14    = 13U,
    /** \brief Trip 15 - EPWMXBAR14 */
    DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN15    = 14U,
    /** \brief All Trips (Trip 1 to Trip 15) are selected */
    DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_COMBINATION = 15U,
} DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT;

/**
 * \brief Digital Compare Blanking Pulse.
 */
typedef enum
{
    /** \brief Time base counter equals period */
    DL_EPWM_DIGITAL_COMPARE_BLANKING_PULSE_TBCTR_PERIOD      = 0U,
    /** \brief Time base counter equals zero */
    DL_EPWM_DIGITAL_COMPARE_BLANKING_PULSE_TBCTR_ZERO        = 1U,
    /** \brief Time base counter equals zero or period */
    DL_EPWM_DIGITAL_COMPARE_BLANKING_PULSE_TBCTR_ZERO_PERIOD = 2U,
    /** \brief Blank pulse mix */
    DL_EPWM_DIGITAL_COMPARE_BLANKING_PULSE_BLANK_PULSE_MIX   = 3U,
} DL_EPWM_DIGITAL_COMPARE_BLANKING_PULSE;

/**
 * \brief Digital Compare Filter Input.
 */
typedef enum
{
    /** \brief DC filter signal source is DCAEVT1 */
    DL_EPWM_DIGITAL_COMPARE_FILTER_INPUT_DCAEVT1 = 0U,
    /** \brief DC filter signal source is DCAEVT2 */
    DL_EPWM_DIGITAL_COMPARE_FILTER_INPUT_DCAEVT2 = 1U,
    /** \brief DC filter signal source is DCBEVT1 */
    DL_EPWM_DIGITAL_COMPARE_FILTER_INPUT_DCBEVT1 = 2U,
    /** \brief DC filter signal source is DCBEVT2 */
    DL_EPWM_DIGITAL_COMPARE_FILTER_INPUT_DCBEVT2 = 3U,
} DL_EPWM_DIGITAL_COMPARE_FILTER_INPUT;

/**
 * \brief Digital Compare Edge Filter Mode.
 */
typedef enum
{
    /** \brief Digital Compare Edge filter rising (low to high) edge mode */
    DL_EPWM_DIGITAL_COMPARE_EDGE_FILTER_MODE_RISING  = 0U,
    /** \brief Digital Compare Edge filter falling (high to low) edge mode */
    DL_EPWM_DIGITAL_COMPARE_EDGE_FILTER_MODE_FALLING = 1U,
    /** \brief Digital Compare Edge filter both edges mode */
    DL_EPWM_DIGITAL_COMPARE_EDGE_FILTER_MODE_BOTH    = 2U,
} DL_EPWM_DIGITAL_COMPARE_EDGE_FILTER_MODE;

/**
 * \brief Digital Compare Module.
 */
typedef enum
{
    /** \brief Digital Compare Module A */
    DL_EPWM_DIGITAL_COMPARE_MODULE_A = 0U,
    /** \brief Digital Compare Module B */
    DL_EPWM_DIGITAL_COMPARE_MODULE_B = 1U,
} DL_EPWM_DIGITAL_COMPARE_MODULE;

/**
 * \brief Digital Compare Event.
 */
typedef enum
{
    /** \brief Digital Compare Event number 1 */
    DL_EPWM_DIGITAL_COMPARE_EVENT_1 = 0U,
    /** \brief Digital Compare Event number 2 */
    DL_EPWM_DIGITAL_COMPARE_EVENT_2 = 1U,
} DL_EPWM_DIGITAL_COMPARE_EVENT;

/**
 * \brief Digital Compare Event Source.
 */
typedef enum
{
    /** \brief Signal source is unfiltered (DCAEVT1/2) */
    DL_EPWM_DIGITAL_COMPARE_EVENT_SOURCE_ORIG_SIGNAL = 0U,
    /** \brief Signal source is filtered (DCEVTFILT) */
    DL_EPWM_DIGITAL_COMPARE_EVENT_SOURCE_FILT_SIGNAL = 1U,
} DL_EPWM_DIGITAL_COMPARE_EVENT_SOURCE;

/**
 * \brief Digital Compare Synchronization Mode.
 */
typedef enum
{
    /** \brief DC input signal is synced with TBCLK */
    DL_EPWM_DIGITAL_COMPARE_SYNC_MODE_SYNCED     = 0U,
    /** \brief DC input signal is not synced with TBCLK */
    DL_EPWM_DIGITAL_COMPARE_SYNC_MODE_NOT_SYNCED = 1U,
} DL_EPWM_DIGITAL_COMPARE_SYNC_MODE;

/**
 * \brief Digital Compare CBC Latch Mode.
 */
typedef enum
{
    /** \brief DC cycle-by-cycle(CBC) latch is disabled */
    DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_MODE_DISABLED = 0x0U,
    /** \brief DC cycle-by-cycle(CBC) latch is enabled */
    DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_MODE_ENABLED  = 0x1U,
} DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_MODE;

/**
 * \brief Digital Compare CBC Latch Clear Event.
 */
typedef enum
{
    /** \brief Clear CBC latch when counter equals zero */
    DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_CLEAR_EVENT_CNTR_ZERO           = 0x0U,
    /** \brief Clear CBC latch when counter equals period */
    DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_CLEAR_EVENT_ON_CNTR_PERIOD      = 0x1U,
    /** \brief Clear CBC latch when counter equals zero or period */
    DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_CLEAR_EVENT_ON_CNTR_ZERO_PERIOD = 0x2U,
} DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_CLEAR_EVENT;

/**
 * \brief DC combinational trip input bitmask.
 */
typedef enum
{
    /** \brief Trip 1 input - EPWMXBAR0 */
    DL_EPWM_DC_COMBINATIONAL_TRIPIN1  = 0x1U,
    /** \brief Trip 2 input - EPWMXBAR1 */
    DL_EPWM_DC_COMBINATIONAL_TRIPIN2  = 0x2U,
    /** \brief Trip 3 input - EPWMXBAR2 */
    DL_EPWM_DC_COMBINATIONAL_TRIPIN3  = 0x4U,
    /** \brief Trip 4 input - EPWMXBAR3 */
    DL_EPWM_DC_COMBINATIONAL_TRIPIN4  = 0x8U,
    /** \brief Trip 5 input - EPWMXBAR4 */
    DL_EPWM_DC_COMBINATIONAL_TRIPIN5  = 0x10U,
    /** \brief Trip 6 input - EPWMXBAR5 */
    DL_EPWM_DC_COMBINATIONAL_TRIPIN6  = 0x20U,
    /** \brief Trip 7 input - EPWMXBAR6 */
    DL_EPWM_DC_COMBINATIONAL_TRIPIN7  = 0x40U,
    /** \brief Trip 8 input - EPWMXBAR7 */
    DL_EPWM_DC_COMBINATIONAL_TRIPIN8  = 0x80U,
    /** \brief Trip 9 input - EPWMXBAR8 */
    DL_EPWM_DC_COMBINATIONAL_TRIPIN9  = 0x100U,
    /** \brief Trip 10 input - EPWMXBAR9 */
    DL_EPWM_DC_COMBINATIONAL_TRIPIN10 = 0x200U,
    /** \brief Trip 11 input - EPWMXBAR10 */
    DL_EPWM_DC_COMBINATIONAL_TRIPIN11 = 0x400U,
    /** \brief Trip 12 input - EPWMXBAR11 */
    DL_EPWM_DC_COMBINATIONAL_TRIPIN12 = 0x800U,
    /** \brief Trip 13 input - EPWMXBAR12 */
    DL_EPWM_DC_COMBINATIONAL_TRIPIN13 = 0x1000U,
    /** \brief Trip 14 input - EPWMXBAR13 */
    DL_EPWM_DC_COMBINATIONAL_TRIPIN14 = 0x2000U,
    /** \brief Trip 15 input - EPWMXBAR14 */
    DL_EPWM_DC_COMBINATIONAL_TRIPIN15 = 0x4000U,
} DL_EPWM_DC_COMBINATIONAL_TRIP_IN;

/**
 * \brief Valley Trigger Source.
 */
typedef enum
{
    /** \brief Valley capture triggered by software */
    DL_EPWM_VALLEY_TRIGGER_SOURCE_SOFTWARE         = 0U,
    /** \brief Valley capture triggered when counter is equal to zero */
    DL_EPWM_VALLEY_TRIGGER_SOURCE_CNTR_ZERO        = 1U,
    /** \brief Valley capture triggered when counter is equal to period */
    DL_EPWM_VALLEY_TRIGGER_SOURCE_CNTR_PERIOD      = 2U,
    /** \brief Valley capture triggered when counter is equal to zero or period */
    DL_EPWM_VALLEY_TRIGGER_SOURCE_CNTR_ZERO_PERIOD = 3U,
    /** \brief Valley capture triggered by DCAEVT1 (Digital Compare A event 1) */
    DL_EPWM_VALLEY_TRIGGER_SOURCE_DCAEVT1          = 4U,
    /** \brief Valley capture triggered by DCAEVT2 (Digital Compare A event 2) */
    DL_EPWM_VALLEY_TRIGGER_SOURCE_DCAEVT2          = 5U,
    /** \brief Valley capture triggered by DCBEVT1 (Digital Compare B event 1) */
    DL_EPWM_VALLEY_TRIGGER_SOURCE_DCBEVT1          = 6U,
    /** \brief Valley capture triggered by DCBEVT2 (Digital Compare B event 2) */
    DL_EPWM_VALLEY_TRIGGER_SOURCE_DCBEVT2          = 7U,
} DL_EPWM_VALLEY_TRIGGER_SOURCE;

/**
 * \brief Valley Delay Mode.
 */
typedef enum
{
    /** \brief Delay value equals the offset value defined by software */
    DL_EPWM_VALLEY_DELAY_MODE_SW_DELAY                    = 0U,
    /** \brief Delay value equals the sum of the Hardware counter value and the offset value defined by software */
    DL_EPWM_VALLEY_DELAY_MODE_VCNT_DELAY_SW_DELAY         = 1U,
    /** \brief Delay value equals the Hardware counter shifted by (1 + the offset value defined by software) */
    DL_EPWM_VALLEY_DELAY_MODE_VCNT_DELAY_SHIFT_1_SW_DELAY = 2U,
    /** \brief Delay value equals the Hardware counter shifted by (2 + the offset value defined by software) */
    DL_EPWM_VALLEY_DELAY_MODE_VCNT_DELAY_SHIFT_2_SW_DELAY = 3U,
    /** \brief Delay value equals the Hardware counter shifted by (4 + the offset value defined by software) */
    DL_EPWM_VALLEY_DELAY_MODE_VCNT_DELAY_SHIFT_4_SW_DELAY = 4U,
} DL_EPWM_VALLEY_DELAY_MODE;

/**
 * \brief Valley Count Event.
 */
typedef enum
{
    /** \brief Valley count start edge */
    DL_EPWM_VALLEY_COUNTER_EDGE_START_EDGE = 0U,
    /** \brief Valley count stop edge */
    DL_EPWM_VALLEY_COUNTER_EDGE_STOP_EDGE  = 1U,
} DL_EPWM_VALLEY_COUNTER_EDGE;

/**
 * \brief Global Load Trigger Source.
 */
typedef enum
{
    /** \brief Load when counter is equal to zero */
    DL_EPWM_GLOBAL_LOAD_TRIGGER_CNTR_ZERO             = 0x0U,
    /** \brief Load when counter is equal to period */
    DL_EPWM_GLOBAL_LOAD_TRIGGER_CNTR_PERIOD           = 0x1U,
    /** \brief Load when counter is equal to zero or period */
    DL_EPWM_GLOBAL_LOAD_TRIGGER_CNTR_ZERO_PERIOD      = 0x2U,
    /** \brief Load on sync event */
    DL_EPWM_GLOBAL_LOAD_TRIGGER_SYNC                  = 0x3U,
    /** \brief Load on sync event or when counter is equal to zero */
    DL_EPWM_GLOBAL_LOAD_TRIGGER_SYNC_OR_CNTR_ZERO     = 0x4U,
    /** \brief Load on sync event or when counter is equal to period */
    DL_EPWM_GLOBAL_LOAD_TRIGGER_SYNC_OR_CNTR_PERIOD   = 0x5U,
    /** \brief Load on sync event or when counter is equal to period or zero */
    DL_EPWM_GLOBAL_LOAD_TRIGGER_SYNC_CNTR_ZERO_PERIOD = 0x6U,
    /** \brief Load when counter is equal to CMPC while incrementing */
    DL_EPWM_GLOBAL_LOAD_TRIGGER_CNTR_U_CMPC           = 0x8U,
    /** \brief Load when counter is equal to CMPC while decrementing */
    DL_EPWM_GLOBAL_LOAD_TRIGGER_CNTR_D_CMPC           = 0x9U,
    /** \brief Load when counter is equal to CMPD while incrementing */
    DL_EPWM_GLOBAL_LOAD_TRIGGER_CNTR_U_CMPD           = 0xAU,
    /** \brief Load when counter is equal to CMPD while decrementing */
    DL_EPWM_GLOBAL_LOAD_TRIGGER_CNTR_D_CMPD           = 0xBU,
    /** \brief Load on global force */
    DL_EPWM_GLOBAL_LOAD_TRIGGER_GLOBAL_FORCE          = 0xFU,
} DL_EPWM_GLOBAL_LOAD_TRIGGER;

/**
 * \brief Register to be globally loaded.
 */
typedef enum
{
    /** \brief Global load TBPRD:TBPRDHR */
    DL_EPWM_GL_REGISTER_TBPRD_TBPRDHR  = 0x1U,
    /** \brief Global load CMPA:CMPAHR */
    DL_EPWM_GL_REGISTER_CMPA_CMPAHR    = 0x2U,
    /** \brief Global load CMPB:CMPBHR */
    DL_EPWM_GL_REGISTER_CMPB_CMPBHR    = 0x4U,
    /** \brief Global load CMPC */
    DL_EPWM_GL_REGISTER_CMPC           = 0x8U,
    /** \brief Global load CMPD */
    DL_EPWM_GL_REGISTER_CMPD           = 0x10U,
    /** \brief Global load DBRED:DBREDHR */
    DL_EPWM_GL_REGISTER_DBRED_DBREDHR  = 0x20U,
    /** \brief Global load DBFED:DBFEDHR */
    DL_EPWM_GL_REGISTER_DBFED_DBFEDHR  = 0x40U,
    /** \brief Global load DBCTL */
    DL_EPWM_GL_REGISTER_DBCTL          = 0x80U,
    /** \brief Global load AQCTLA/A2 */
    DL_EPWM_GL_REGISTER_AQCTLA_AQCTLA2 = 0x100U,
    /** \brief Global load AQCTLB/B2 */
    DL_EPWM_GL_REGISTER_AQCTLB_AQCTLB2 = 0x200U,
    /** \brief Global load AQCSFRC */
    DL_EPWM_GL_REGISTER_AQCSFRC        = 0x400U,
} DL_EPWM_GLOBAL_LOAD_REGISTER;

/**
 * \brief Register Lock Groups.
 */
typedef enum
{
    /** \brief HRPWM register group */
    DL_EPWM_LOCK_REGISTER_GROUP_HRPWM           = 0x1U,
    /** \brief Global load register group */
    DL_EPWM_LOCK_REGISTER_GROUP_GLOBAL_LOAD     = 0x2U,
    /** \brief Trip zone register group */
    DL_EPWM_LOCK_REGISTER_GROUP_TRIP_ZONE       = 0x4U,
    /** \brief Trip zone clear group */
    DL_EPWM_LOCK_REGISTER_GROUP_TRIP_ZONE_CLEAR = 0x8U,
    /** \brief Digital compare group */
    DL_EPWM_LOCK_REGISTER_GROUP_DIGITAL_COMPARE = 0x10U,
} DL_EPWM_LOCK_REGISTER_GROUP;

/**
 * \brief Emulation Mode.
 */
typedef enum
{
    /** \brief Stop after next Time Base counter increment or decrement */
    DL_EPWM_EMULATION_MODE_STOP_AFTER_NEXT_TB    = 0U,
    /** \brief Stop when counter completes whole cycle */
    DL_EPWM_EMULATION_MODE_STOP_AFTER_FULL_CYCLE = 1U,
    /** \brief Free run */
    DL_EPWM_EMULATION_MODE_FREE_RUN              = 2U,
} DL_EPWM_EMULATION_MODE;

/**
 * \brief HRPWM channel selection (A or B).
 */
typedef enum
{
    /** \brief HRPWM Channel A */
    DL_EPWM_HRPWM_CHANNEL_A = 0U,
    /** \brief HRPWM Channel B */
    DL_EPWM_HRPWM_CHANNEL_B = 8U,
} DL_EPWM_HRPWM_CHANNEL;

/**
 * \brief MEP (Micro Edge Positioner) edge control mode.
 */
typedef enum
{
    /** \brief HRPWM MEP disabled */
    DL_EPWM_HRPWM_MEP_CTRL_DISABLE                 = 0U,
    /** \brief MEP controls rising edge */
    DL_EPWM_HRPWM_MEP_CTRL_RISING_EDGE             = 1U,
    /** \brief MEP controls falling edge */
    DL_EPWM_HRPWM_MEP_CTRL_FALLING_EDGE            = 2U,
    /** \brief MEP controls both rising and falling edge */
    DL_EPWM_HRPWM_MEP_CTRL_RISING_AND_FALLING_EDGE = 3U,
} DL_EPWM_HRPWM_MEP_EDGE_MODE;

/**
 * \brief MEP (Micro Edge Positioner) control source mode.
 */
typedef enum
{
    /** \brief CMPAHR/CMPBHR or TBPRDHR controls MEP edge */
    DL_EPWM_HRPWM_MEP_DUTY_PERIOD_CTRL = 0U,
    /** \brief TBPHSHR controls MEP edge */
    DL_EPWM_HRPWM_MEP_PHASE_CTRL       = 1U,
} DL_EPWM_HRPWM_MEP_CTRL_MODE;

/**
 * \brief HRPWM shadow-to-active load event.
 *
 * Used for counter compare shadow load event and dead-band RED/FED load modes.
 */
typedef enum
{
    /** \brief Load when counter equals zero */
    DL_EPWM_HRPWM_LOAD_ON_CNTR_ZERO        = 0U,
    /** \brief Load when counter equals period */
    DL_EPWM_HRPWM_LOAD_ON_CNTR_PERIOD      = 1U,
    /** \brief Load when counter equals zero or period */
    DL_EPWM_HRPWM_LOAD_ON_CNTR_ZERO_PERIOD = 2U,
    /** \brief Load on translator event CMPA/B-3 */
    DL_EPWM_HRPWM_LOAD_ON_CMPX_EQ          = 3U,
} DL_EPWM_HRPWM_LOAD_MODE;

/**
 * \brief HRPWM ePWMxB output signal selection.
 */
typedef enum
{
    /** \brief ePWMxB output is the normal ePWMxB signal */
    DL_EPWM_HRPWM_OUTPUT_ON_B_NORMAL = 0U,
    /** \brief ePWMxB output is an inverted version of ePWMxA */
    DL_EPWM_HRPWM_OUTPUT_ON_B_INV_A  = 1U,
} DL_EPWM_HRPWM_CHANNEL_B_OUTPUT;

/**
 * \brief HRPWM counter compare module selection (A or B).
 */
typedef enum
{
    /** \brief Counter compare A (CMPA:CMPAHR registers) */
    DL_EPWM_HRPWM_COUNTER_COMPARE_A = 0U,
    /** \brief Counter compare B (CMPB:CMPBHR registers) */
    DL_EPWM_HRPWM_COUNTER_COMPARE_B = 4U,
} DL_EPWM_HRPWM_COUNTER_COMPARE_MODULE;

/**
 * \brief HRPWM Dead Band MEP (Micro Edge Positioner) edge control.
 */
typedef enum
{
    /** \brief HRPWM Dead Band MEP disabled */
    DL_EPWM_HRPWM_DB_MEP_CTRL_DISABLE = 0U,
    /** \brief MEP controls Rising Edge Delay */
    DL_EPWM_HRPWM_DB_MEP_CTRL_RED     = 1U,
    /** \brief MEP controls Falling Edge Delay */
    DL_EPWM_HRPWM_DB_MEP_CTRL_FED     = 2U,
    /** \brief MEP controls both Rising and Falling Edge Delay */
    DL_EPWM_HRPWM_DB_MEP_CTRL_RED_FED = 3U,
} DL_EPWM_HRPWM_MEP_DEAD_BAND_EDGE_MODE;

/**
 * \brief HRPWM calibration context structure.
 *
 * Holds per-instance calibration state for the MEP Scale Factor Optimizer (SFO). Allocate one HRCalContext per HRPWM
 * instance and initialise it with DL_EPWM_setHRCalContextDefaultValues before the first call to
 * DL_EPWM_calibrateHRPWMScaleFactor.
 */
typedef struct
{
    uint16_t Hrc1;           /**< Counter value captured during the first calibration run. */
    uint16_t Hrc2;           /**< Counter value captured during the second calibration run. */
    uint16_t TaskPtr;        /**< A pointer to the next task to execute. */
    uint16_t MEPScaleFactor; /**< Computed MEP scale factor for this HRPWM instance. */
} DL_EPWM_HRCalContext;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/**
 * \brief Sets the time base count.
 *
 * This function sets the 16 bit counter value of the time base counter.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] count time base count value.
 */
__STATIC_INLINE void DL_EPWM_setTimeBaseCounter(EPWM_Regs *epwmHwRegsPtr, uint16_t count)
{
    /* Write to TBCTR register. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TBCTR), count, EPWM_TBCTR_TBCTR_OFS, EPWM_TBCTR_TBCTR_MASK);
    __DSB();
}

/**
 * \brief Sets the time base clock and the high speed time base clock count pre-scaler.
 *
 * This function sets the pre-scaler (divider) value for the time base clock counter and the high speed time base clock
 * counter. The equation for the output clock is: TBCLK = EPWMCLK/(highSpeedPrescaler * prescaler). Note: EPWMCLK is a
 * scaled version of SYSCLK. At reset EPWMCLK is half SYSCLK. Valid values for prescaler: @ref DL_EPWM_CLOCK_DIVIDER.
 * Valid values for highSpeedPrescaler: @ref DL_EPWM_HS_CLOCK_DIVIDER.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] prescaler time base count prescale value.
 * \param[in] highSpeedPrescaler high speed time base count prescale value.
 */
__STATIC_INLINE void DL_EPWM_setClockPrescaler(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_CLOCK_DIVIDER prescaler,
                                               DL_EPWM_HS_CLOCK_DIVIDER highSpeedPrescaler)
{
    /* Write to CLKDIV and HSPCLKDIV bit. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TBCTL), prescaler, EPWM_TBCTL_CLKDIV_OFS, EPWM_TBCTL_CLKDIV_MASK);
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TBCTL), highSpeedPrescaler, EPWM_TBCTL_HSPCLKDIV_OFS,
                             EPWM_TBCTL_HSPCLKDIV_MASK);

    __DSB();
}

/**
 * \brief Sets PWM period load mode.
 *
 * This function sets the load mode for the PWM period. If loadMode is set to @ref DL_EPWM_PERIOD_LOAD_MODE_SHADOW_LOAD,
 * a write or read to the TBPRD (PWM Period count register) accesses the shadow register. If loadMode is set to @ref
 * DL_EPWM_PERIOD_LOAD_MODE_DIRECT_LOAD, a write or read to the TBPRD register accesses the register directly.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] loadMode PWM period load mode.
 */
__STATIC_INLINE void DL_EPWM_setPeriodLoadMode(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_PERIOD_LOAD_MODE loadMode)
{
    if (loadMode == DL_EPWM_PERIOD_LOAD_MODE_SHADOW_LOAD)
    {
        /* Clear PRDLD. */
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->TBCTL), EPWM_TBCTL_PRDLD_MASK);
        __DSB();
    }
    else
    {
        /* Set  PRDLD. */
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->TBCTL), EPWM_TBCTL_PRDLD_MASK);
        __DSB();
    }
}

/**
 * \brief Sets time base counter mode.
 *
 * This function sets up the time base counter mode. Valid values for counterMode: @ref DL_EPWM_TIME_BASE_COUNT_MODE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] counterMode time base counter mode.
 */
__STATIC_INLINE void DL_EPWM_setTimeBaseCounterMode(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_TIME_BASE_COUNT_MODE counterMode)
{
    /* Write to CTRMODE bit. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TBCTL), counterMode, EPWM_TBCTL_CTRMODE_OFS, EPWM_TBCTL_CTRMODE_MASK);
    __DSB();
}

/**
 * \brief Sets shadow to active period load on sync mode.
 *
 * This function sets up the shadow to active Period register load mode with respect to a sync event. Valid values for
 * shadowLoadMode: @ref DL_EPWM_PERIOD_SHADOW_LOAD_MODE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] shadowLoadMode shadow to active load mode.
 */
__STATIC_INLINE void DL_EPWM_selectPeriodLoadEvent(EPWM_Regs                      *epwmHwRegsPtr,
                                                   DL_EPWM_PERIOD_SHADOW_LOAD_MODE shadowLoadMode)
{
    /* Write to PRDLDSYNC bit. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TBCTL2), shadowLoadMode, EPWM_TBCTL2_PRDLDSYNC_OFS,
                             EPWM_TBCTL2_PRDLDSYNC_MASK);
    __DSB();
}

/**
 * \brief Returns time base counter value.
 *
 * This function returns the current value of the time base counter.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return The current time base counter value.
 */
__STATIC_INLINE uint16_t DL_EPWM_getTimeBaseCounterValue(const EPWM_Regs *epwmHwRegsPtr)
{
    /* Returns TBCTR value. */
    __DSB();
    return (DL_Common_regRd16(&(epwmHwRegsPtr->TBCTR)));
}

/**
 * \brief Returns time base counter maximum status.
 *
 * This function returns the status of the time base max counter.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return Returns true if the time base counter has reached its maximum value, false otherwise.
 */
__STATIC_INLINE bool DL_EPWM_getTimeBaseCounterOverflowStatus(const EPWM_Regs *epwmHwRegsPtr)
{
    __DSB();
    return DL_Common_reg16CheckBit(&(epwmHwRegsPtr->TBSTS), EPWM_TBSTS_CTRMAX_OFS);
}

/**
 * \brief Clears max time base counter event.
 *
 * This function clears the max time base counter latch event. The latch event occurs when the time base counter reaches
 * its maximum value of 0xFFFF.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_clearTimeBaseCounterOverflowEvent(EPWM_Regs *epwmHwRegsPtr)
{
    /* Set CTRMAX bit. */
    __DSB();
    DL_Common_regWr16(&(epwmHwRegsPtr->TBSTS), EPWM_TBSTS_CTRMAX_MASK);
    __DSB();
}

/**
 * \brief Returns time base counter direction.
 *
 * This function returns the direction of the time base counter.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return Returns the time base counter direction value (counting up or counting down).
 */
__STATIC_INLINE uint16_t DL_EPWM_getTimeBaseCounterDirection(const EPWM_Regs *epwmHwRegsPtr)
{
    /* Return CTRDIR bit. */
    __DSB();
    return (DL_Common_reg16FldExtract(&(epwmHwRegsPtr->TBSTS), EPWM_TBSTS_CTRDIR_OFS, EPWM_TBSTS_CTRDIR_MASK));
}

/**
 * \brief Sets the PWM period count.
 *
 * This function sets the period of the PWM count. The value of periodCount is the value written to the register. User
 * should map the desired period or frequency of the waveform into the correct periodCount. Invoke the function @ref
 * DL_EPWM_selectPeriodLoadEvent with the appropriate parameter to set the load mode of the Period count. periodCount
 * has a maximum valid value of 0xFFFF
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] periodCount period count value.
 */
__STATIC_INLINE void DL_EPWM_setTimeBasePeriod(EPWM_Regs *epwmHwRegsPtr, uint16_t periodCount)
{
    __DSB();
    DL_Common_regWr16(&(epwmHwRegsPtr->TBPRD), periodCount);
    __DSB();
}

/**
 * \brief Gets the PWM period count.
 *
 * This function gets the period of the PWM count.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return The period count value.
 */
__STATIC_INLINE uint16_t DL_EPWM_getTimeBasePeriod(const EPWM_Regs *epwmHwRegsPtr)
{
    /* Read from TBPRD register. */
    __DSB();
    return (DL_Common_regRd16(&(epwmHwRegsPtr->TBPRD)));
}

/**
 * \brief Sets Dead Band Counter clock rate.
 *
 * This function sets up the Dead Band counter clock rate with respect to TBCLK (ePWM time base counter). Valid values
 * for clockMode: @ref DL_EPWM_DEAD_BAND_CLOCK_MODE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] clockMode Dead Band counter clock mode.
 */
__STATIC_INLINE void DL_EPWM_setDeadBandCounterClock(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_DEAD_BAND_CLOCK_MODE clockMode)
{
    /* Set the DB clock mode. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DBCTL), clockMode, EPWM_DBCTL_HALFCYCLE_OFS, EPWM_DBCTL_HALFCYCLE_MASK);
    __DSB();
}

/**
 * \brief Sets count mode after phase shift sync.
 *
 * This function sets the time base count to count up or down after a new phase value set by the @ref
 * DL_EPWM_setPhaseShift. The count direction is determined by the variable mode. Valid values for mode: @ref
 * DL_EPWM_SYNC_COUNT_MODE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] mode Count mode after sync.
 */
__STATIC_INLINE void DL_EPWM_setCountModeAfterSync(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_SYNC_COUNT_MODE mode)
{
    if (mode == DL_EPWM_SYNC_COUNT_MODE_UP_AFTER_SYNC)
    {
        /* Set PHSDIR bit. */
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->TBCTL), EPWM_TBCTL_PHSDIR_MASK);
        __DSB();
    }
    else
    {
        /* Clear PHSDIR bit. */
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->TBCTL), EPWM_TBCTL_PHSDIR_MASK);
        __DSB();
    }
}

/**
 * \brief Forces a software sync pulse.
 *
 * This function causes a single software initiated sync pulse.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_forceSyncPulse(EPWM_Regs *epwmHwRegsPtr)
{
    /* Set SWFSYNC bit. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->TBCTL), EPWM_TBCTL_SWFSYNC_MASK);
    __DSB();
}

/**
 * \brief Sets up the source for sync-in pulse.
 *
 * This function sets the sync-in pulse source. Valid values for source: @ref DL_EPWM_SYNC_IN_PULSE_SOURCE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] source Sync-in pulse source.
 */
__STATIC_INLINE void DL_EPWM_setSyncInPulseSource(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_SYNC_IN_PULSE_SOURCE source)
{
    /* Set EPWM Sync-In Source Mode. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->EPWMSYNCINSEL), source, EPWM_EPWMSYNCINSEL_SEL_OFS,
                             EPWM_EPWMSYNCINSEL_SEL_MASK);
    __DSB();
}

/**
 * \brief Enables sync-out pulse source.
 *
 * This function enables the sync-out pulse source. Below valid values for param source can be OR'd together to enable
 * multiple sync-out sources: @ref DL_EPWM_SYNC_OUT_PULSE_SOURCE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] source sync-out pulse source.
 */
__STATIC_INLINE void DL_EPWM_enableSyncOutPulseSource(EPWM_Regs *epwmHwRegsPtr, uint16_t source)
{
    ASSERT(((source & ~DL_EPWM_SYNC_OUT_SOURCE_MASK) == 0U) && (source != 0U));

    /* Enable selected EPWM Sync-Out Sources. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->EPWMSYNCOUTEN), source);
    __DSB();
}

/**
 * \brief Disables sync-out pulse source.
 *
 * This function disables the sync-out pulse source. Below valid values for param source can be OR'd together to disable
 * multiple sync-out sources: @ref DL_EPWM_SYNC_OUT_PULSE_SOURCE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] source sync-out pulse source.
 */
__STATIC_INLINE void DL_EPWM_disableSyncOutPulseSource(EPWM_Regs *epwmHwRegsPtr, uint16_t source)
{
    ASSERT(source <= DL_EPWM_SYNC_OUT_SOURCE_MASK);

    /* Disable EPWM Sync-Out Sources. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->EPWMSYNCOUTEN), source);
    __DSB();
}

/**
 * \brief Sets up the one-shot sync-out trigger source.
 *
 * This function sets the one-shot sync-out trigger source. Valid values for trigger: @ref
 * DL_EPWM_ONE_SHOT_SYNC_OUT_TRIGGER.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] trigger one-shot sync-out signal trigger source.
 */
__STATIC_INLINE void DL_EPWM_setOneShotSyncOutTrigger(EPWM_Regs                        *epwmHwRegsPtr,
                                                      DL_EPWM_ONE_SHOT_SYNC_OUT_TRIGGER trigger)
{
    /* Set source for One-Shot Sync-Out Pulse. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TBCTL3), trigger, EPWM_TBCTL3_OSSFRCEN_OFS, EPWM_TBCTL3_OSSFRCEN_MASK);
    __DSB();
}

/**
 * \brief Enables phase shift load.
 *
 * This function enables loading of phase shift when the appropriate sync event occurs.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_enablePhaseShiftLoad(EPWM_Regs *epwmHwRegsPtr)
{
    /* Set PHSEN bit. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->TBCTL), EPWM_TBCTL_PHSEN_MASK);
    __DSB();
}

/**
 * \brief Disables phase shift load.
 *
 * This function disables loading of phase shift.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disablePhaseShiftLoad(EPWM_Regs *epwmHwRegsPtr)
{
    /* Clear PHSEN bit. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->TBCTL), EPWM_TBCTL_PHSEN_MASK);
    __DSB();
}

/**
 * \brief Enables one shot sync mode.
 *
 * This function enables one shot sync mode.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_enableOneShotSync(EPWM_Regs *epwmHwRegsPtr)
{
    /* Set OSHTSYNCMODE bit. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->TBCTL2), EPWM_TBCTL2_OSHTSYNCMODE_MASK);
    __DSB();
}

/**
 * \brief Disables one shot sync mode.
 *
 * This function disables one shot sync mode.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableOneShotSync(EPWM_Regs *epwmHwRegsPtr)
{
    /* Clear OSHTSYNCMODE bit. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->TBCTL2), EPWM_TBCTL2_OSHTSYNCMODE_MASK);
    __DSB();
}

/**
 * \brief Starts one shot sync mode.
 *
 * This function propagates a one shot sync pulse.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_startOneShotSync(EPWM_Regs *epwmHwRegsPtr)
{
    /* Set OSHTSYNC bit. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->TBCTL2), EPWM_TBCTL2_OSHTSYNC_MASK);
    __DSB();
}

/**
 * \brief Returns external sync signal status.
 *
 * This function returns the external sync signal status.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return Returns true if an external sync signal event has occurred, false otherwise.
 */
__STATIC_INLINE bool DL_EPWM_getSyncStatus(const EPWM_Regs *epwmHwRegsPtr)
{
    __DSB();
    return DL_Common_reg16CheckBit(&(epwmHwRegsPtr->TBSTS), EPWM_TBSTS_SYNCI_OFS);
}

/**
 * \brief Clears external sync signal event.
 *
 * This function clears the external sync signal latch event.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_clearSyncEvent(EPWM_Regs *epwmHwRegsPtr)
{
    /* Set SYNCI bit. */
    __DSB();
    DL_Common_regWr16(&(epwmHwRegsPtr->TBSTS), EPWM_TBSTS_SYNCI_MASK);
    __DSB();
}

/**
 * \brief Sets the phase shift offset counter value.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] phaseCount Phase shift count value.
 */
__STATIC_INLINE void DL_EPWM_setPhaseShift(EPWM_Regs *epwmHwRegsPtr, uint16_t phaseCount)
{
    /* Write to TBPHS bit. */
    __DSB();
    DL_Common_reg32FldInsert(&(epwmHwRegsPtr->TBPHS), phaseCount, EPWM_TBPHS_TBPHS_OFS, EPWM_TBPHS_TBPHS_MASK);
    __DSB();
}

/**
 * \brief Sets the PWM sync output pulse source.
 *
 * This function sets the PWM sync output pulse source. Valid values for syncPulseSource: @ref
 * DL_EPWM_SYNC_PULSE_SOURCE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] syncPulseSource PWM sync output pulse source.
 */
__STATIC_INLINE void DL_EPWM_setSyncPulseSource(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_SYNC_PULSE_SOURCE syncPulseSource)
{
    /* Set the PWMSYNC source. */
    if (syncPulseSource < DL_EPWM_SYNC_PULSE_SOURCE_COMPC_UP)
    {
        /* Configuration for PERIOD or ZERO. */
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->HRPCTL), syncPulseSource, EPWM_HRPCTL_PWMSYNCSEL_OFS,
                                 (EPWM_HRPCTL_PWMSYNCSELX_MASK | EPWM_HRPCTL_PWMSYNCSEL_MASK));
        __DSB();
    }
    else
    {
        /* Configuration for COMPC or COMPD. */
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->HRPCTL), syncPulseSource, EPWM_HRPCTL_PWMSYNCSELX_OFS,
                                 EPWM_HRPCTL_PWMSYNCSELX_MASK);
        __DSB();
    }
}

/**
 * \brief Sets up the Counter Compare shadow load mode.
 *
 * This function enables and sets up the counter compare shadow load mode. Valid values for compModule: @ref
 * DL_EPWM_COUNTER_COMPARE_MODULE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] compModule Counter compare module.
 * \param[in] loadMode Shadow to active load mode.
 */
__STATIC_INLINE void DL_EPWM_setCounterCompareShadowLoadMode(EPWM_Regs                        *epwmHwRegsPtr,
                                                             DL_EPWM_COUNTER_COMPARE_MODULE    compModule,
                                                             DL_EPWM_COUNTER_COMPARE_LOAD_MODE loadMode)
{
    uint16_t syncModeOffset;
    uint16_t loadModeOffset;
    uint16_t shadowModeOffset;
    if ((compModule == DL_EPWM_COUNTER_COMPARE_MODULE_A) || (compModule == DL_EPWM_COUNTER_COMPARE_MODULE_C))
    {
        syncModeOffset   = EPWM_CMPCTL_LOADASYNC_OFS; /* Same for LOADCSYNC */
        loadModeOffset   = EPWM_CMPCTL_LOADAMODE_OFS; /* Same for LOADCMODE */
        shadowModeOffset = EPWM_CMPCTL_SHDWAMODE_OFS; /* Same for SHDWCMODE */
    }
    else
    {
        syncModeOffset   = EPWM_CMPCTL_LOADBSYNC_OFS; /* Same for LOADDSYNC */
        loadModeOffset   = EPWM_CMPCTL_LOADBMODE_OFS; /* Same for LOADDMODE */
        shadowModeOffset = EPWM_CMPCTL_SHDWBMODE_OFS; /* Same for SHDWDMODE */
    }

    /* Set the appropriate sync and load mode bits and enable shadow load mode. */
    if ((compModule == DL_EPWM_COUNTER_COMPARE_MODULE_A) || (compModule == DL_EPWM_COUNTER_COMPARE_MODULE_B))
    {
        /* CMPCTL register for A&B. */
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->CMPCTL), (loadMode >> 2U), syncModeOffset,
                                 ((uint16_t)0x3U << syncModeOffset));
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->CMPCTL), (loadMode & EPWM_CMPCTL_LOADAMODE_MASK), loadModeOffset,
                                 (EPWM_CMPCTL_LOADAMODE_MASK << loadModeOffset));
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->CMPCTL), ((uint16_t)0x1U << shadowModeOffset));
    }
    else
    {
        /* CMPCTL2 register for C&D. */
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->CMPCTL2), (loadMode >> 2U), syncModeOffset,
                                 ((uint16_t)0x3U << syncModeOffset));
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->CMPCTL2), (loadMode & EPWM_CMPCTL2_LOADCMODE_MASK), loadModeOffset,
                                 (EPWM_CMPCTL2_LOADCMODE_MASK << loadModeOffset));
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->CMPCTL2), ((uint16_t)0x1U << shadowModeOffset));
    }

    __DSB();
}

/**
 * \brief Disables Counter Compare shadow load mode.
 *
 * This function disables counter compare shadow load mode. Valid values for compModule: @ref
 * DL_EPWM_COUNTER_COMPARE_MODULE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] compModule Counter compare module.
 */
__STATIC_INLINE void DL_EPWM_disableCounterCompareShadowLoadMode(EPWM_Regs                     *epwmHwRegsPtr,
                                                                 DL_EPWM_COUNTER_COMPARE_MODULE compModule)
{
    uint16_t shadowModeOffset;
    if ((compModule == DL_EPWM_COUNTER_COMPARE_MODULE_A) || (compModule == DL_EPWM_COUNTER_COMPARE_MODULE_C))
    {
        shadowModeOffset = EPWM_CMPCTL_SHDWAMODE_OFS; /* Same for SHDWCMODE */
    }
    else
    {
        shadowModeOffset = EPWM_CMPCTL_SHDWBMODE_OFS; /* Same for SHDWDMODE */
    }

    /* Disable shadow load mode. */
    if (((uint32_t)compModule & 0x1U) == 0U)
    {
        /* CMPCTL register for A&B. */
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->CMPCTL), 0x1U, shadowModeOffset,
                                 ((uint16_t)0x1U << shadowModeOffset));
        __DSB();
    }
    else
    {
        /* CMPCTL2 register for C&D. */
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->CMPCTL2), 0x1U, shadowModeOffset,
                                 ((uint16_t)0x1U << shadowModeOffset));
        __DSB();
    }
}

/**
 * \brief Sets counter compare values.
 *
 * This function sets the counter compare value for counter compare registers. The maximum value for compCount is
 * 0xFFFF. Valid values for compModule: @ref DL_EPWM_COUNTER_COMPARE_MODULE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] compModule Counter compare module.
 * \param[in] compCount Counter compare count value.
 */
__STATIC_INLINE void DL_EPWM_setCounterCompareValue(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_COUNTER_COMPARE_MODULE compModule,
                                                    uint16_t compCount)
{
    /* Write to the counter compare registers. */
    if (compModule == DL_EPWM_COUNTER_COMPARE_MODULE_A)
    {
        /* Write to COMPA bits (high word of 32-bit register). */
        __DSB();
        DL_Common_reg32FldInsert(&(epwmHwRegsPtr->CMPA), compCount, EPWM_CMPA_CMPA_OFS, EPWM_CMPA_CMPA_MASK);
        __DSB();
    }
    else if (compModule == DL_EPWM_COUNTER_COMPARE_MODULE_B)
    {
        /* Write to COMPB bits (high word of 32-bit register). */
        __DSB();
        DL_Common_reg32FldInsert(&(epwmHwRegsPtr->CMPB), compCount, EPWM_CMPB_CMPB_OFS, EPWM_CMPB_CMPB_MASK);
        __DSB();
    }
    else if (compModule == DL_EPWM_COUNTER_COMPARE_MODULE_C)
    {
        /* Write to COMPC bits. */
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->CMPC), compCount, EPWM_CMPC_CMPC_OFS, EPWM_CMPC_CMPC_MASK);
        __DSB();
    }
    else
    {
        /* Write to COMPD bits. */
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->CMPD), compCount, EPWM_CMPD_CMPD_OFS, EPWM_CMPD_CMPD_MASK);
        __DSB();
    }
}

/**
 * \brief Gets counter compare values.
 *
 * This function gets the counter compare value for counter compare registers. Valid values for compModule: @ref
 * DL_EPWM_COUNTER_COMPARE_MODULE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] compModule Counter compare module.
 * \param[out] *ctrCmpPtr Pointer to the returned counter compare value.
 */
__STATIC_INLINE void DL_EPWM_getCounterCompareValue(const EPWM_Regs               *epwmHwRegsPtr,
                                                    DL_EPWM_COUNTER_COMPARE_MODULE compModule, uint16_t *ctrCmpPtr)
{
    ASSERT(ctrCmpPtr != NULL);

    if (ctrCmpPtr != NULL)
    {
        /* Read from the counter compare registers. */
        if (compModule == DL_EPWM_COUNTER_COMPARE_MODULE_A)
        {
            /* Read COMPA bits (high word of 32-bit register). */
            __DSB();
            *ctrCmpPtr =
                (uint16_t)DL_Common_reg32FldExtract(&(epwmHwRegsPtr->CMPA), EPWM_CMPA_CMPA_OFS, EPWM_CMPA_CMPA_MASK);
            __DSB();
        }
        else if (compModule == DL_EPWM_COUNTER_COMPARE_MODULE_B)
        {
            /* Read COMPB bits (high word of 32-bit register). */
            __DSB();
            *ctrCmpPtr =
                (uint16_t)DL_Common_reg32FldExtract(&(epwmHwRegsPtr->CMPB), EPWM_CMPB_CMPB_OFS, EPWM_CMPB_CMPB_MASK);
            __DSB();
        }
        else if (compModule == DL_EPWM_COUNTER_COMPARE_MODULE_C)
        {
            /* Read COMPC bits. */
            __DSB();
            *ctrCmpPtr = DL_Common_regRd16(&(epwmHwRegsPtr->CMPC));
            __DSB();
        }
        else
        {
            /* Read COMPD bits. */
            __DSB();
            *ctrCmpPtr = DL_Common_regRd16(&(epwmHwRegsPtr->CMPD));
            __DSB();
        }
    }
}

/**
 * \brief Returns the counter compare shadow register full status.
 *
 * This function returns the counter Compare shadow register full status flag. Valid values for compModule: @ref
 * DL_EPWM_COUNTER_COMPARE_MODULE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] compModule Counter compare module.
 * \param[out] *ctrCmpShdwStatusPtr Pointer to the output counter compare shadow status.
 */
__STATIC_INLINE void DL_EPWM_getCounterCompareShadowStatus(const EPWM_Regs               *epwmHwRegsPtr,
                                                           DL_EPWM_COUNTER_COMPARE_MODULE compModule,
                                                           bool                          *ctrCmpShdwStatusPtr)
{
    ASSERT(ctrCmpShdwStatusPtr != NULL);

    if (ctrCmpShdwStatusPtr != NULL)
    {
        /* Read the value of SHDWAFULL or SHDWBFULL bit. */
        if (compModule == DL_EPWM_COUNTER_COMPARE_MODULE_A)
        {
            __DSB();
            *ctrCmpShdwStatusPtr = DL_Common_reg16CheckBit(&(epwmHwRegsPtr->CMPCTL), EPWM_CMPCTL_SHDWAFULL_OFS);
            __DSB();
        }
        else
        {
            __DSB();
            *ctrCmpShdwStatusPtr = DL_Common_reg16CheckBit(&(epwmHwRegsPtr->CMPCTL), EPWM_CMPCTL_SHDWBFULL_OFS);
            __DSB();
        }
    }
}

/**
 * \brief Enables and sets the Action Qualifier shadow load mode.
 *
 * This function enables and sets the Action Qualifier shadow load mode. Valid values for aqModule: @ref
 * DL_EPWM_ACTION_QUALIFIER_MODULE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] aqModule Action Qualifier module.
 * \param[in] loadMode Shadow to active load mode.
 */
__STATIC_INLINE void DL_EPWM_setActionQualifierShadowLoadMode(EPWM_Regs                         *epwmHwRegsPtr,
                                                              DL_EPWM_ACTION_QUALIFIER_MODULE    aqModule,
                                                              DL_EPWM_ACTION_QUALIFIER_LOAD_MODE loadMode)
{
    /* Set the appropriate sync and load mode bits and also enable shadow load mode. Shadow to active load can also be
     * frozen. */
    if (aqModule == DL_EPWM_ACTION_QUALIFIER_MODULE_A)
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->AQCTL), EPWM_AQCTL_SHDWAQAMODE_MASK);
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->AQCTL), (loadMode >> 2U), EPWM_AQCTL_LDAQASYNC_OFS,
                                 EPWM_AQCTL_LDAQASYNC_MASK);
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->AQCTL), (loadMode & 0x3U), EPWM_AQCTL_LDAQAMODE_OFS,
                                 EPWM_AQCTL_LDAQAMODE_MASK);
    }
    else
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->AQCTL), EPWM_AQCTL_SHDWAQBMODE_MASK);
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->AQCTL), (loadMode >> 2U), EPWM_AQCTL_LDAQBSYNC_OFS,
                                 EPWM_AQCTL_LDAQBSYNC_MASK);
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->AQCTL), (loadMode & 0x3U), EPWM_AQCTL_LDAQBMODE_OFS,
                                 EPWM_AQCTL_LDAQBMODE_MASK);
    }

    __DSB();
}

/**
 * \brief Disables Action Qualifier shadow load mode.
 *
 * This function disables the Action Qualifier shadow load mode. Valid values for aqModule: @ref
 * DL_EPWM_ACTION_QUALIFIER_MODULE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] aqModule Action Qualifier module.
 */
__STATIC_INLINE void DL_EPWM_disableActionQualifierShadowLoadMode(EPWM_Regs                      *epwmHwRegsPtr,
                                                                  DL_EPWM_ACTION_QUALIFIER_MODULE aqModule)
{
    /* Disable shadow load mode. Action qualifier is loaded on immediate mode only. */
    if (aqModule == DL_EPWM_ACTION_QUALIFIER_MODULE_A)
    {
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->AQCTL), EPWM_AQCTL_SHDWAQAMODE_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->AQCTL), EPWM_AQCTL_SHDWAQBMODE_MASK);
        __DSB();
    }
}

/**
 * \brief Sets up Action qualifier trigger source for event T1.
 *
 * This function sets up the sources for Action Qualifier event T1. Valid values for trigger: @ref
 * DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] trigger Action Qualifier T1 trigger source.
 */
__STATIC_INLINE void DL_EPWM_setActionQualifierT1TriggerSource(EPWM_Regs                              *epwmHwRegsPtr,
                                                               DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE trigger)
{
    /* Set T1 trigger source. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->AQTSRCSEL), trigger, EPWM_AQTSRCSEL_T1SEL_OFS, EPWM_AQTSRCSEL_T1SEL_MASK);
    __DSB();
}

/**
 * \brief Sets up Action qualifier trigger source for event T2.
 *
 * This function sets up the sources for Action Qualifier event T2. Valid values for trigger: @ref
 * DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE. Valid values for event: @ref DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] trigger Action Qualifier T2 trigger source.
 */
__STATIC_INLINE void DL_EPWM_setActionQualifierT2TriggerSource(EPWM_Regs                              *epwmHwRegsPtr,
                                                               DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE trigger)
{
    /* Set T2 trigger source. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->AQTSRCSEL), trigger, EPWM_AQTSRCSEL_T2SEL_OFS, EPWM_AQTSRCSEL_T2SEL_MASK);
    __DSB();
}

/**
 * \brief Sets up Action qualifier outputs.
 *
 * This function sets up the Action Qualifier output on ePWM A or ePWMB, depending on the value of epwmOutput, to a
 * value specified by outPut based on the input events - specified by event. Valid values for epwmOutput: @ref
 * DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE. Valid values for output: @ref DL_EPWM_ACTION_QUALIFIER_OUTPUT. Valid values
 * for event: @ref DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] epwmOutput ePWM output pin type.
 * \param[in] output Action Qualifier output value.
 * \param[in] event Event that causes the output change.
 */
__STATIC_INLINE void DL_EPWM_setActionQualifierAction(EPWM_Regs                             *epwmHwRegsPtr,
                                                      DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE epwmOutput,
                                                      DL_EPWM_ACTION_QUALIFIER_OUTPUT        output,
                                                      DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT  event)
{
    /* If the event occurs on T1 or T2 events. */
    if ((event & 0x1U) == 1U)
    {
        /* Write to T1U,T1D,T2U or T2D of AQCTLA2 register. */
        if (epwmOutput == DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_A)
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->AQCTLA2), output, ((uint32_t)event - 1U),
                                     ((uint16_t)3U << (event - 1U)));
            __DSB();
        }
        else
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->AQCTLB2), output, ((uint32_t)event - 1U),
                                     ((uint16_t)3U << (event - 1U)));
            __DSB();
        }
    }
    else
    {
        /* Write to ZRO,PRD,CAU,CAD,CBU or CBD bits of AQCTLA register. */
        if (epwmOutput == DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_A)
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->AQCTLA), output, event, ((uint16_t)3U << event));
            __DSB();
        }
        else
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->AQCTLB), output, event, ((uint16_t)3U << event));
            __DSB();
        }
    }
}

/**
 * \brief Sets up Action qualifier event outputs.
 *
 * This function sets up the Action Qualifier output on ePWMA or ePWMB, depending on the value of epwmOutput, to a value
 * specified by action. Valid action param values from different time base counter scenarios should be OR'd together to
 * configure complete action for a pwm output. Valid values for epwmOutput: @ref DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] epwmOutput ePWM output pin type.
 * \param[in] action Desired action when the specified event occurs.
 */
__STATIC_INLINE void DL_EPWM_setActionQualifierActionComplete(EPWM_Regs                             *epwmHwRegsPtr,
                                                              DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE epwmOutput,
                                                              DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION  action)
{
    /* Write to ZRO, PRD, CAU, CAD, CBU or CBD bits of AQCTLA register. */
    if (epwmOutput == DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_A)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->AQCTLA), action, EPWM_AQCTLA_ZRO_OFS,
                                 (EPWM_AQCTLA_ZRO_MASK | EPWM_AQCTLA_PRD_MASK | EPWM_AQCTLA_CAU_MASK |
                                  EPWM_AQCTLA_CAD_MASK | EPWM_AQCTLA_CBU_MASK | EPWM_AQCTLA_CBD_MASK));
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->AQCTLB), action, EPWM_AQCTLB_ZRO_OFS,
                                 (EPWM_AQCTLB_ZRO_MASK | EPWM_AQCTLB_PRD_MASK | EPWM_AQCTLB_CAU_MASK |
                                  EPWM_AQCTLB_CAD_MASK | EPWM_AQCTLB_CBU_MASK | EPWM_AQCTLB_CBD_MASK));
        __DSB();
    }
}

/**
 * \brief Sets up Additional action qualifier event outputs.
 *
 * This function sets up the Additional Action Qualifier output on ePWMA or ePWMB depending on the value of epwmOutput,
 * to a value specified by action. Valid action param values from different event scenarios should be OR'd together to
 * configure complete action for a pwm output. Valid values for epwmOutput: @ref DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] epwmOutput ePWM output pin type.
 * \param[in] action Desired action when the specified event occurs.
 */
__STATIC_INLINE void DL_EPWM_setAdditionalActionQualifierActionComplete(
    EPWM_Regs *epwmHwRegsPtr, DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE epwmOutput,
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION action)
{
    /* Write to T1U, T1D, T2U or T2D of AQCTLA2 register. */
    if (epwmOutput == DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_A)
    {
        __DSB();
        DL_Common_reg16FldInsert(
            &(epwmHwRegsPtr->AQCTLA2), action, EPWM_AQCTLA2_T1U_OFS,
            (EPWM_AQCTLA2_T1U_MASK | EPWM_AQCTLA2_T1D_MASK | EPWM_AQCTLA2_T2U_MASK | EPWM_AQCTLA2_T2D_MASK));
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16FldInsert(
            &(epwmHwRegsPtr->AQCTLB2), action, EPWM_AQCTLB2_T1U_OFS,
            (EPWM_AQCTLB2_T1U_MASK | EPWM_AQCTLB2_T1D_MASK | EPWM_AQCTLB2_T2U_MASK | EPWM_AQCTLB2_T2D_MASK));
        __DSB();
    }
}

/**
 * \brief Sets up Action qualifier continuous software load mode.
 *
 * This function sets up the AQCFRSC register load mode for continuous software force reload mode. The software force
 * actions are determined by the @ref DL_EPWM_setActionQualifierContSWForceAction function. Valid values for mode: @ref
 * DL_EPWM_ACTION_QUALIFIER_CONT_FORCE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] mode Mode for shadow to active load mode.
 */
__STATIC_INLINE void DL_EPWM_setActionQualifierContSWForceShadowMode(EPWM_Regs                          *epwmHwRegsPtr,
                                                                     DL_EPWM_ACTION_QUALIFIER_CONT_FORCE mode)
{
    /* Set the Action qualifier software action reload mode. */
    /* Write to RLDCSF bit. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->AQSFRC), mode, EPWM_AQSFRC_RLDCSF_OFS, EPWM_AQSFRC_RLDCSF_MASK);
    __DSB();
}

/**
 * \brief Triggers a continuous software forced event.
 *
 * This function triggers a continuous software forced Action Qualifier output on ePWM A or B based on the value of
 * epwmOutput. Valid values for epwmOutput: @ref DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE. Valid values for output: @ref
 * DL_EPWM_ACTION_QUALIFIER_OUTPUT.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] epwmOutput ePWM output pin type.
 * \param[in] output Action Qualifier output value.
 */
__STATIC_INLINE void DL_EPWM_setActionQualifierContSWForceAction(EPWM_Regs                             *epwmHwRegsPtr,
                                                                 DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE epwmOutput,
                                                                 DL_EPWM_ACTION_QUALIFIER_SW_OUTPUT     output)
{
    /* Initiate a continuous software forced output. */
    if (epwmOutput == DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_A)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->AQCSFRC), output, EPWM_AQCSFRC_CSFA_OFS, EPWM_AQCSFRC_CSFA_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->AQCSFRC), output, EPWM_AQCSFRC_CSFB_OFS, EPWM_AQCSFRC_CSFB_MASK);
        __DSB();
    }
}

/**
 * \brief Sets up one time software forced Action qualifier outputs.
 *
 * This function sets up the one time software forced Action Qualifier output on ePWM A or ePWMB, depending on the value
 * of epwmOutput to a value specified by outPut. Valid values for epwmOutput: @ref
 * DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE. Valid values for output: @ref DL_EPWM_ACTION_QUALIFIER_OUTPUT.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] epwmOutput ePWM output pin type.
 * \param[in] output Action Qualifier output value.
 */
__STATIC_INLINE void DL_EPWM_setActionQualifierSWAction(EPWM_Regs                             *epwmHwRegsPtr,
                                                        DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE epwmOutput,
                                                        DL_EPWM_ACTION_QUALIFIER_OUTPUT        output)
{
    /* Set the one time software forced action. */
    if (epwmOutput == DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_A)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->AQSFRC), output, EPWM_AQSFRC_ACTSFA_OFS, EPWM_AQSFRC_ACTSFA_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->AQSFRC), output, EPWM_AQSFRC_ACTSFB_OFS, EPWM_AQSFRC_ACTSFB_MASK);
        __DSB();
    }
}

/**
 * \brief Triggers a one time software forced event on Action qualifier.
 *
 * This function triggers a one time software forced Action Qualifier event on ePWM A or B based on the value of
 * epwmOutput. Valid values for epwmOutput: @ref DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] epwmOutput ePWM output pin type.
 */
__STATIC_INLINE void DL_EPWM_forceActionQualifierSWAction(EPWM_Regs                             *epwmHwRegsPtr,
                                                          DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE epwmOutput)
{
    /* Initiate a software forced event. */
    if (epwmOutput == DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_A)
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->AQSFRC), EPWM_AQSFRC_OTSFA_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->AQSFRC), EPWM_AQSFRC_OTSFB_MASK);
        __DSB();
    }
}

/**
 * \brief Sets Dead Band output swap mode.
 *
 * This function sets up the output swap mode for the Dead Band module. The output swap allows swapping of PWM outputs A
 * and B. Valid values for output: @ref DL_EPWM_DEAD_BAND_OUTPUT.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] output Dead Band output channel.
 * \param[in] enableSwapMode Enable or disable output swap mode.
 */
__STATIC_INLINE void DL_EPWM_setDeadBandOutputSwapMode(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_DEAD_BAND_OUTPUT output,
                                                       bool enableSwapMode)
{
    uint16_t mask;

    mask = (uint16_t)1U << (output + EPWM_DBCTL_OUTSWAP_OFS);

    if (enableSwapMode == true)
    {
        /* Set the appropriate outswap bit to swap output. */
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->DBCTL), mask);
        __DSB();
    }
    else
    {
        /* Clear the appropriate outswap bit to disable output swap. */
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DBCTL), mask);
        __DSB();
    }
}

/**
 * \brief Sets Dead Band signal output mode.
 *
 * This function sets up the dead band delay mode. The delayMode variable determines if the applied delay is Rising Edge
 * or Falling Edge. The enableDelayMode determines if a dead band delay should be applied. Valid values for delayMode:
 * @ref DL_EPWM_DEAD_BAND_DELAY_MODE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] delayMode Dead Band delay type.
 * \param[in] enableDelayMode Dead band delay mode enable/disable.
 */
__STATIC_INLINE void DL_EPWM_setDeadBandDelayMode(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_DEAD_BAND_DELAY_MODE delayMode,
                                                  bool enableDelayMode)
{
    uint16_t mask;

    mask = (uint16_t)1U << (delayMode + EPWM_DBCTL_OUT_MODE_OFS);

    if (enableDelayMode == true)
    {
        /* Set the appropriate outmode bit to enable Dead Band delay. */
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->DBCTL), mask);
        __DSB();
    }
    else
    {
        /* Clear the appropriate outmode bit to disable Dead Band delay. */
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DBCTL), mask);
        __DSB();
    }
}

/**
 * \brief Sets Dead Band delay polarity.
 *
 * This function sets up the polarity as determined by the variable polarity of the Falling Edge or Rising Edge delay
 * depending on the value of delayMode. Valid values for delayMode: @ref DL_EPWM_DEAD_BAND_DELAY_MODE. Valid values for
 * polarity: @ref DL_EPWM_DEAD_BAND_POLARITY.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] delayMode Dead Band delay type.
 * \param[in] polarity Polarity of the delayed signal.
 */
__STATIC_INLINE void DL_EPWM_setDeadBandDelayPolarity(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_DEAD_BAND_DELAY_MODE delayMode,
                                                      DL_EPWM_DEAD_BAND_POLARITY polarity)
{
    uint16_t shift;

    shift = (uint16_t)((delayMode ^ 0x1U) + EPWM_DBCTL_POLSEL_OFS);

    /* Set the appropriate polsel bits for dead band polarity. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DBCTL), polarity, shift, ((uint16_t)1U << shift));
    __DSB();
}

/**
 * \brief Sets Rising Edge Dead Band delay input.
 *
 * This function sets up the rising Edge delay input signal. Valid values for input: @ref DL_EPWM_DB_INPUT_EPWMA and
 * @ref DL_EPWM_DB_INPUT_EPWMB.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] input Input signal to the dead band.
 */
__STATIC_INLINE void DL_EPWM_setRisingEdgeDeadBandDelayInput(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_DB_INPUT input)
{
    /* Set the Rising Edge Delay input. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DBCTL), input, EPWM_DBCTL_IN_MODE_OFS,
                             ((uint16_t)1U << EPWM_DBCTL_IN_MODE_OFS));
    __DSB();
}

/**
 * \brief Sets Falling Edge Dead Band delay input.
 *
 * This function sets up the falling Edge delay input signal. Valid values for input: @ref DL_EPWM_DB_INPUT.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] input Input signal to the dead band.
 */
__STATIC_INLINE void DL_EPWM_setFallingEdgeDeadBandDelayInput(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_DB_INPUT input)
{
    if (input == DL_EPWM_DB_INPUT_DB_RED)
    {
        /* Set the Falling Edge Delay input. */
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->DBCTL), EPWM_DBCTL_DEDB_MODE_MASK);
        __DSB();
    }
    else
    {
        /* Set the Falling Edge Delay input. */
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DBCTL), EPWM_DBCTL_DEDB_MODE_MASK);
        __DSB();

        /* Set the Rising Edge Delay input. */
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DBCTL), input, (EPWM_DBCTL_IN_MODE_OFS + 1U),
                                 ((uint16_t)1U << (EPWM_DBCTL_IN_MODE_OFS + 1U)));
        __DSB();
    }
}

/**
 * \brief Sets the Dead Band control shadow load mode.
 *
 * This function enables and sets the Dead Band control register shadow load mode. Valid values for loadMode: @ref
 * DL_EPWM_DEAD_BAND_CONTROL_LOAD_MODE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] loadMode Shadow to active load mode.
 */
__STATIC_INLINE void DL_EPWM_setDeadBandControlShadowLoadMode(EPWM_Regs                          *epwmHwRegsPtr,
                                                              DL_EPWM_DEAD_BAND_CONTROL_LOAD_MODE loadMode)
{
    /* Enable the shadow mode and setup the load event. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->DBCTL2), EPWM_DBCTL2_SHDWDBCTLMODE_MASK);
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DBCTL2), loadMode, EPWM_DBCTL2_LOADDBCTLMODE_OFS,
                             EPWM_DBCTL2_LOADDBCTLMODE_MASK);
    __DSB();
}

/**
 * \brief Disables Dead Band control shadow load mode.
 *
 * This function disables the Dead Band control register shadow load mode.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableDeadBandControlShadowLoadMode(EPWM_Regs *epwmHwRegsPtr)
{
    /* Disable the shadow load mode. Only immediate load mode only. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DBCTL2), EPWM_DBCTL2_SHDWDBCTLMODE_MASK);
    __DSB();
}

/**
 * \brief Sets the RED (Rising Edge Delay) shadow load mode.
 *
 * This function sets the Rising Edge Delay register shadow load mode. Valid values for loadMode: @ref
 * DL_EPWM_RISING_EDGE_DELAY_LOAD_MODE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] loadMode Shadow to active load event.
 */
__STATIC_INLINE void DL_EPWM_setRisingEdgeDelayCountShadowLoadMode(EPWM_Regs                          *epwmHwRegsPtr,
                                                                   DL_EPWM_RISING_EDGE_DELAY_LOAD_MODE loadMode)
{
    /* Enable the shadow mode. Set-up the load mode. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->DBCTL), EPWM_DBCTL_SHDWDBREDMODE_MASK);
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DBCTL), loadMode, EPWM_DBCTL_LOADREDMODE_OFS,
                             EPWM_DBCTL_LOADREDMODE_MASK);
    __DSB();
}

/**
 * \brief Disables the RED (Rising Edge Delay) shadow load mode.
 *
 * This function disables the Rising Edge Delay register shadow load mode.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableRisingEdgeDelayCountShadowLoadMode(EPWM_Regs *epwmHwRegsPtr)
{
    /* Disable the shadow mode. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DBCTL), EPWM_DBCTL_SHDWDBREDMODE_MASK);
    __DSB();
}

/**
 * \brief Sets the FED (Falling Edge Delay) shadow load mode.
 *
 * This function enables and sets the Falling Edge Delay register shadow load mode. Valid values for loadMode: @ref
 * DL_EPWM_FALLING_EDGE_DELAY_LOAD_MODE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] loadMode Shadow to active load event.
 */
__STATIC_INLINE void DL_EPWM_setFallingEdgeDelayCountShadowLoadMode(EPWM_Regs                           *epwmHwRegsPtr,
                                                                    DL_EPWM_FALLING_EDGE_DELAY_LOAD_MODE loadMode)
{
    /* Enable the shadow mode. Setup the load mode. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->DBCTL), EPWM_DBCTL_SHDWDBFEDMODE_MASK);
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DBCTL), loadMode, EPWM_DBCTL_LOADFEDMODE_OFS,
                             EPWM_DBCTL_LOADFEDMODE_MASK);
    __DSB();
}

/**
 * \brief Disables the FED (Falling Edge Delay) shadow load mode.
 *
 * This function disables the Falling Edge Delay register shadow load mode.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableFallingEdgeDelayCountShadowLoadMode(EPWM_Regs *epwmHwRegsPtr)
{
    /* Disable the shadow mode. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DBCTL), EPWM_DBCTL_SHDWDBFEDMODE_MASK);
    __DSB();
}

/**
 * \brief Sets ePWM RED count.
 *
 * This function sets the RED (Rising Edge Delay) count value. The value of redCount should be less than 0x4000U.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] redCount RED (Rising Edge Delay) count.
 */
__STATIC_INLINE void DL_EPWM_setRisingEdgeDelayCount(EPWM_Regs *epwmHwRegsPtr, uint16_t redCount)
{
    ASSERT(redCount <= DL_EPWM_DB_RED_COUNT_MAX);

    /* Set the RED (Rising Edge Delay) count. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DBRED), redCount, EPWM_DBRED_DBRED_OFS, EPWM_DBRED_DBRED_MASK);
    __DSB();
}

/**
 * \brief Sets ePWM FED count.
 *
 * This function sets the FED (Falling Edge Delay) count value. The value of fedCount should be less than 0x4000U.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] fedCount FED (Falling Edge Delay) count.
 */
__STATIC_INLINE void DL_EPWM_setFallingEdgeDelayCount(EPWM_Regs *epwmHwRegsPtr, uint16_t fedCount)
{
    ASSERT(fedCount <= DL_EPWM_DB_FED_COUNT_MAX);

    /* Set the FED (Falling Edge Delay) count. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DBFED), fedCount, EPWM_DBFED_DBFED_OFS, EPWM_DBFED_DBFED_MASK);
    __DSB();
}

/**
 * \brief Enables chopper mode.
 *
 * This function enables ePWM chopper module.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_enableChopper(EPWM_Regs *epwmHwRegsPtr)
{
    /* Set CHPEN bit. Enable Chopper. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->PCCTL), EPWM_PCCTL_CHPEN_MASK);
    __DSB();
}

/**
 * \brief Disables chopper mode.
 *
 * This function disables ePWM chopper module.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableChopper(EPWM_Regs *epwmHwRegsPtr)
{
    /* Clear CHPEN bit. Disable Chopper. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->PCCTL), EPWM_PCCTL_CHPEN_MASK);
    __DSB();
}

/**
 * \brief Sets chopper duty cycle.
 *
 * This function sets the chopping clock duty cycle. The value of dutyCycleCount should be less than 7. The
 * dutyCycleCount value is converted to the actual chopper duty cycle value based on the following equation: chopper
 * duty cycle = (dutyCycleCount + 1) / 8
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] dutyCycleCount The chopping clock duty cycle count (must be less than 7)
 */
__STATIC_INLINE void DL_EPWM_setChopperDutyCycle(EPWM_Regs *epwmHwRegsPtr, uint16_t dutyCycleCount)
{
    ASSERT(dutyCycleCount <= DL_EPWM_CHOPPER_DUTY_CYCLE_COUNT_MAX);

    /* Set the chopper duty cycle. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->PCCTL), dutyCycleCount, EPWM_PCCTL_CHPDUTY_OFS, EPWM_PCCTL_CHPDUTY_MASK);
    __DSB();
}

/**
 * \brief Sets chopper clock frequency scaler.
 *
 * This function sets the scaler for the chopping clock frequency. The value of freqDiv should be less than 8. The
 * chopping clock frequency is altered based on the following equation: chopper clock frequency = SYSCLKOUT / (1 +
 * freqDiv)
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] freqDiv The chopping clock frequency divider (must be less than 8)
 */
__STATIC_INLINE void DL_EPWM_setChopperFreq(EPWM_Regs *epwmHwRegsPtr, uint16_t freqDiv)
{
    ASSERT(freqDiv <= DL_EPWM_CHOPPER_FREQ_DIV_MAX);

    /* Set the chopper clock. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->PCCTL), freqDiv, EPWM_PCCTL_CHPFREQ_OFS, EPWM_PCCTL_CHPFREQ_MASK);
    __DSB();
}

/**
 * \brief Sets chopper first pulse width.
 *
 * This function sets the first pulse width of chopper output waveform. The value of firstPulseWidth should be less than
 * 0x10. The value of the first pulse width in seconds is given using the following equation: first pulse width = 1 /
 * (((firstPulseWidth + 1) * SYSCLKOUT)/8)
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] firstPulseWidth The width of the first pulse (must be less than 0x10)
 */
__STATIC_INLINE void DL_EPWM_setChopperFirstPulseWidth(EPWM_Regs *epwmHwRegsPtr, uint16_t firstPulseWidth)
{
    ASSERT(firstPulseWidth <= DL_EPWM_CHOPPER_FIRST_PULSE_WIDTH_MAX);

    /* Set the chopper clock. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->PCCTL), firstPulseWidth, EPWM_PCCTL_OSHTWTH_OFS, EPWM_PCCTL_OSHTWTH_MASK);
    __DSB();
}

/**
 * \brief Enables Trip Zone signal.
 *
 * This function enables the Trip Zone signals specified by tzSignal as a source for the Trip Zone module. A logical OR
 * of the valid values can be passed as the tzSignal parameter. Valid trip zone signals: @ref DL_EPWM_TZ_SIGNAL.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] tzSignal The Trip Zone signal.
 */
__STATIC_INLINE void DL_EPWM_enableTripZoneSignals(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_TZ_SIGNAL tzSignal)
{
    /* Set the trip zone bits. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->TZSEL), tzSignal);
    __DSB();
}

/**
 * \brief Disables Trip Zone signal.
 *
 * This function disables the Trip Zone signal specified by tzSignal as a source for the Trip Zone module. A logical OR
 * of the valid values can be passed as the tzSignal parameter. Valid trip zone signals: @ref DL_EPWM_TZ_SIGNAL.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] tzSignal The Trip Zone signal.
 */
__STATIC_INLINE void DL_EPWM_disableTripZoneSignals(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_TZ_SIGNAL tzSignal)
{
    /* Clear the trip zone bits. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->TZSEL), tzSignal);
    __DSB();
}

/**
 * \brief Sets Digital compare conditions that cause Trip Zone event.
 *
 * This function sets up the Digital Compare output Trip Zone event sources. The dcType variable specifies the event
 * source to be whether Digital Compare output A or Digital Compare output B. The dcEvent parameter specifies the event
 * that causes Trip Zone. Valid values for dcType: @ref DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT. Valid values for
 * dcEvent: @ref DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_EVENT.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] dcType The Digital Compare output type.
 * \param[in] dcEvent The Digital Compare output event.
 */
__STATIC_INLINE void DL_EPWM_setTripZoneDigitalCompareEventCondition(
    EPWM_Regs *epwmHwRegsPtr, DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT dcType,
    DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_EVENT dcEvent)
{
    /* Set Digital Compare Events conditions that cause a Digital Compare trip. */
    if (dcType == DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_A1)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZDCSEL), dcEvent, EPWM_TZDCSEL_DCAEVT1_OFS,
                                 EPWM_TZDCSEL_DCAEVT1_MASK);
        __DSB();
    }
    else if (dcType == DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_A2)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZDCSEL), dcEvent, EPWM_TZDCSEL_DCAEVT2_OFS,
                                 EPWM_TZDCSEL_DCAEVT2_MASK);
        __DSB();
    }
    else if (dcType == DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_B1)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZDCSEL), dcEvent, EPWM_TZDCSEL_DCBEVT1_OFS,
                                 EPWM_TZDCSEL_DCBEVT1_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZDCSEL), dcEvent, EPWM_TZDCSEL_DCBEVT2_OFS,
                                 EPWM_TZDCSEL_DCBEVT2_MASK);
        __DSB();
    }
}

/**
 * \brief Enables advanced Trip Zone event Action.
 *
 * This function enables the advanced actions of the Trip Zone events. The advanced features combine the trip zone
 * events with the direction of the counter.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_enableTripZoneAdvAction(EPWM_Regs *epwmHwRegsPtr)
{
    /* Enable Advanced feature. Set ETZE bit. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->TZCTL2), EPWM_TZCTL2_ETZE_MASK);
    __DSB();
}

/**
 * \brief Disables advanced Trip Zone event Action.
 *
 * This function disables the advanced actions of the Trip Zone events.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableTripZoneAdvAction(EPWM_Regs *epwmHwRegsPtr)
{
    /* Disable Advanced feature. clear ETZE bit. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->TZCTL2), EPWM_TZCTL2_ETZE_MASK);
    __DSB();
}

/**
 * \brief Sets Trip Zone Action.
 *
 * This function sets the Trip Zone Action to be taken when a Trip Zone event occurs. Disable the advanced Trip Zone
 * event using @ref DL_EPWM_disableTripZoneAdvAction before calling this function. This function operates on both ePWMA
 * and ePWMB depending on the tzEvent parameter. Valid values for tzEvent: @ref DL_EPWM_TRIP_ZONE_EVENT. Valid values
 * for tzAction: @ref DL_EPWM_TRIP_ZONE_ACTION.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] tzEvent The Trip Zone event type.
 * \param[in] tzAction The Trip Zone Action.
 */
__STATIC_INLINE void DL_EPWM_setTripZoneAction(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_TRIP_ZONE_EVENT tzEvent,
                                               DL_EPWM_TRIP_ZONE_ACTION tzAction)
{
    /* Set the Action for Trip Zone events. */
    switch (tzEvent)
    {
        case DL_EPWM_TRIP_ZONE_EVENT_TZA:
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTL), tzAction, EPWM_TZCTL_TZA_OFS, EPWM_TZCTL_TZA_MASK);
            __DSB();
            break;
        case DL_EPWM_TRIP_ZONE_EVENT_TZB:
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTL), tzAction, EPWM_TZCTL_TZB_OFS, EPWM_TZCTL_TZB_MASK);
            __DSB();
            break;
        case DL_EPWM_TRIP_ZONE_EVENT_DCAEVT1:
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTL), tzAction, EPWM_TZCTL_DCAEVT1_OFS,
                                     EPWM_TZCTL_DCAEVT1_MASK);
            __DSB();
            break;
        case DL_EPWM_TRIP_ZONE_EVENT_DCAEVT2:
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTL), tzAction, EPWM_TZCTL_DCAEVT2_OFS,
                                     EPWM_TZCTL_DCAEVT2_MASK);
            __DSB();
            break;
        case DL_EPWM_TRIP_ZONE_EVENT_DCBEVT1:
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTL), tzAction, EPWM_TZCTL_DCBEVT1_OFS,
                                     EPWM_TZCTL_DCBEVT1_MASK);
            __DSB();
            break;
        default:
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTL), tzAction, EPWM_TZCTL_DCBEVT2_OFS,
                                     EPWM_TZCTL_DCBEVT2_MASK);
            __DSB();
            break;
    }
}

/**
 * \brief Sets Advanced Trip Zone Action.
 *
 * This function sets the Advanced Trip Zone Action to be taken when an advanced Trip Zone event occurs. This function
 * enables the advanced Trip Zone event. This function operates on both ePWMA and ePWMB depending on the tzAdvEvent
 * parameter. Advanced Trip Zone events take into consideration the direction of the counter in addition to Trip Zone
 * events. Valid values for tzAdvEvent: @ref DL_EPWM_TRIP_ZONE_ADVANCED_EVENT. Valid values for tzAdvAction: @ref
 * DL_EPWM_TRIP_ZONE_ADVANCED_ACTION.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] tzAdvEvent The Trip Zone event type.
 * \param[in] tzAdvAction The Trip Zone Action.
 */
__STATIC_INLINE void DL_EPWM_setTripZoneAdvAction(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_TRIP_ZONE_ADVANCED_EVENT tzAdvEvent,
                                                  DL_EPWM_TRIP_ZONE_ADVANCED_ACTION tzAdvAction)
{
    /* Set the Advanced Action for Trip Zone events. */
    if (tzAdvEvent == DL_EPWM_TRIP_ZONE_ADVANCED_EVENT_TZA_U)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTL2), tzAdvAction, EPWM_TZCTL2_TZAU_OFS, EPWM_TZCTL2_TZAU_MASK);
        __DSB();
    }
    else if (tzAdvEvent == DL_EPWM_TRIP_ZONE_ADVANCED_EVENT_TZA_D)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTL2), tzAdvAction, EPWM_TZCTL2_TZAD_OFS, EPWM_TZCTL2_TZAD_MASK);
        __DSB();
    }
    else if (tzAdvEvent == DL_EPWM_TRIP_ZONE_ADVANCED_EVENT_TZB_U)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTL2), tzAdvAction, EPWM_TZCTL2_TZBU_OFS, EPWM_TZCTL2_TZBU_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTL2), tzAdvAction, EPWM_TZCTL2_TZBD_OFS, EPWM_TZCTL2_TZBD_MASK);
        __DSB();
    }

    DL_Common_reg16SetBits(&(epwmHwRegsPtr->TZCTL2), EPWM_TZCTL2_ETZE_MASK);
    __DSB();
}

/**
 * \brief Sets Advanced Digital Compare Trip Zone Action on ePWMA.
 *
 * This function sets the Digital Compare (DC) Advanced Trip Zone Action to be taken on ePWMA when an advanced Digital
 * Compare Trip Zone A event occurs. This function enables the advanced Trip Zone event. Advanced Trip Zone events take
 * into consideration the direction of the counter in addition to Digital Compare Trip Zone events. Valid values for
 * tzAdvDCEvent: @ref DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT. Valid values for tzAdvDCAction: @ref
 * DL_EPWM_TRIP_ZONE_ADVANCED_ACTION.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] tzAdvDCEvent The Digital Compare Trip Zone event type.
 * \param[in] tzAdvDCAction The Digital Compare Trip Zone Action.
 */
__STATIC_INLINE void DL_EPWM_setTripZoneAdvDigitalCompareActionA(
    EPWM_Regs *epwmHwRegsPtr, DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT tzAdvDCEvent,
    DL_EPWM_TRIP_ZONE_ADVANCED_ACTION tzAdvDCAction)
{
    /* Set the Advanced Action for Trip Zone events. */
    if (tzAdvDCEvent == DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT_DCxEVT1_U)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTLDCA), tzAdvDCAction, EPWM_TZCTLDCA_DCAEVT1U_OFS,
                                 EPWM_TZCTLDCA_DCAEVT1U_MASK);
        __DSB();
    }
    else if (tzAdvDCEvent == DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT_DCxEVT1_D)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTLDCA), tzAdvDCAction, EPWM_TZCTLDCA_DCAEVT1D_OFS,
                                 EPWM_TZCTLDCA_DCAEVT1D_MASK);
        __DSB();
    }
    else if (tzAdvDCEvent == DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT_DCxEVT2_U)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTLDCA), tzAdvDCAction, EPWM_TZCTLDCA_DCAEVT2U_OFS,
                                 EPWM_TZCTLDCA_DCAEVT2U_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTLDCA), tzAdvDCAction, EPWM_TZCTLDCA_DCAEVT2D_OFS,
                                 EPWM_TZCTLDCA_DCAEVT2D_MASK);
        __DSB();
    }

    DL_Common_reg16SetBits(&(epwmHwRegsPtr->TZCTL2), EPWM_TZCTL2_ETZE_MASK);
    __DSB();
}

/**
 * \brief Sets Advanced Digital Compare Trip Zone Action on ePWMB.
 *
 * This function sets the Digital Compare (DC) Advanced Trip Zone Action to be taken on ePWMB when an advanced Digital
 * Compare Trip Zone B event occurs. This function enables the advanced Trip Zone event. Advanced Trip Zone events take
 * into consideration the direction of the counter in addition to Digital Compare Trip Zone events. Valid values for
 * tzAdvDCEvent: @ref DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT. Valid values for tzAdvDCAction: @ref
 * DL_EPWM_TRIP_ZONE_ADVANCED_ACTION.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] tzAdvDCEvent The Digital Compare Trip Zone event type.
 * \param[in] tzAdvDCAction The Digital Compare Trip Zone Action.
 */
__STATIC_INLINE void DL_EPWM_setTripZoneAdvDigitalCompareActionB(
    EPWM_Regs *epwmHwRegsPtr, DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT tzAdvDCEvent,
    DL_EPWM_TRIP_ZONE_ADVANCED_ACTION tzAdvDCAction)
{
    /* Set the Advanced Action for Trip Zone events. */
    if (tzAdvDCEvent == DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT_DCxEVT1_U)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTLDCB), tzAdvDCAction, EPWM_TZCTLDCB_DCBEVT1U_OFS,
                                 EPWM_TZCTLDCB_DCBEVT1U_MASK);
        __DSB();
    }
    else if (tzAdvDCEvent == DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT_DCxEVT1_D)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTLDCB), tzAdvDCAction, EPWM_TZCTLDCB_DCBEVT1D_OFS,
                                 EPWM_TZCTLDCB_DCBEVT1D_MASK);
        __DSB();
    }
    else if (tzAdvDCEvent == DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT_DCxEVT2_U)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTLDCB), tzAdvDCAction, EPWM_TZCTLDCB_DCBEVT2U_OFS,
                                 EPWM_TZCTLDCB_DCBEVT2U_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCTLDCB), tzAdvDCAction, EPWM_TZCTLDCB_DCBEVT2D_OFS,
                                 EPWM_TZCTLDCB_DCBEVT2D_MASK);
        __DSB();
    }

    DL_Common_reg16SetBits(&(epwmHwRegsPtr->TZCTL2), EPWM_TZCTL2_ETZE_MASK);
    __DSB();
}

/**
 * \brief Enables Trip Zone interrupts.
 *
 * This function enables the Trip Zone interrupts. A logical OR of the valid values can be passed as the tzInterrupt
 * parameter. Valid trip zone interrupts: @ref DL_EPWM_TZ_INTERRUPT.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] tzInterrupt The Trip Zone interrupt.
 */
__STATIC_INLINE void DL_EPWM_enableTripZoneInterrupt(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_TZ_INTERRUPT tzInterrupt)
{
    /* Enable Trip zone interrupts. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->TZEINT), tzInterrupt);
    __DSB();
}

/**
 * \brief Disables Trip Zone interrupts.
 *
 * This function disables the Trip Zone interrupts. A logical OR of the valid values can be passed as the tzInterrupt
 * parameter. Valid trip zone interrupts: @ref DL_EPWM_TZ_INTERRUPT.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] tzInterrupt The Trip Zone interrupt.
 */
__STATIC_INLINE void DL_EPWM_disableTripZoneInterrupt(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_TZ_INTERRUPT tzInterrupt)
{
    /* Disable Trip zone interrupts. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->TZEINT), tzInterrupt);
    __DSB();
}

/**
 * \brief Gets the Trip Zone status flag.
 *
 * This function returns the Trip Zone status flag. The function returns the following or the bitwise OR value of the
 * following values: @ref DL_EPWM_TZ_FLAG.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return The Trip Zone status flags
 */
__STATIC_INLINE uint16_t DL_EPWM_getTripZoneFlagStatus(const EPWM_Regs *epwmHwRegsPtr)
{
    /* Return the Trip zone flag status. */
    __DSB();
    return (DL_Common_reg16FldExtract(
        &(epwmHwRegsPtr->TZFLG), 0,
        (EPWM_TZFLG_INT_MASK | EPWM_TZFLG_CBC_MASK | EPWM_TZFLG_OST_MASK | EPWM_TZFLG_DCAEVT1_MASK |
         EPWM_TZFLG_DCAEVT2_MASK | EPWM_TZFLG_DCBEVT1_MASK | EPWM_TZFLG_DCBEVT2_MASK)));
}

/**
 * \brief Gets the Trip Zone Cycle by Cycle flag status.
 *
 * This function returns the specific Cycle by Cycle Trip Zone flag status. The function returns the following values:
 * @ref DL_EPWM_TZCBC_FLAG.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return The Cycle by Cycle Trip Zone status flags
 */
__STATIC_INLINE uint16_t DL_EPWM_getCycleByCycleTripZoneFlagStatus(const EPWM_Regs *epwmHwRegsPtr)
{
    /* Return the Cycle By Cycle Trip zone flag status. */
    __DSB();
    return (DL_Common_reg16FldExtract(
        &(epwmHwRegsPtr->TZCBCFLG), 0,
        (EPWM_TZCBCFLG_CBC1_MASK | EPWM_TZCBCFLG_CBC2_MASK | EPWM_TZCBCFLG_CBC3_MASK | EPWM_TZCBCFLG_CBC4_MASK |
         EPWM_TZCBCFLG_CBC5_MASK | EPWM_TZCBCFLG_CBC6_MASK | EPWM_TZCBCFLG_DCAEVT2_MASK | EPWM_TZCBCFLG_DCBEVT2_MASK)));
}

/**
 * \brief Gets the Trip Zone One Shot flag status.
 *
 * This function returns the specific One Shot Trip Zone flag status. The function returns the bitwise OR of the
 * following flags: @ref DL_EPWM_TZOST_FLAG.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return The One Shot Trip Zone status flags
 */
__STATIC_INLINE uint16_t DL_EPWM_getOneShotTripZoneFlagStatus(const EPWM_Regs *epwmHwRegsPtr)
{
    /* Return the One Shot Trip zone flag status. */
    __DSB();
    return (DL_Common_reg16FldExtract(
        &(epwmHwRegsPtr->TZOSTFLG), 0,
        (EPWM_TZOSTFLG_OST1_MASK | EPWM_TZOSTFLG_OST2_MASK | EPWM_TZOSTFLG_OST3_MASK | EPWM_TZOSTFLG_OST4_MASK |
         EPWM_TZOSTFLG_OST5_MASK | EPWM_TZOSTFLG_OST6_MASK | EPWM_TZOSTFLG_DCAEVT1_MASK | EPWM_TZOSTFLG_DCBEVT1_MASK)));
}

/**
 * \brief Sets the Trip Zone CBC pulse clear event.
 *
 * This function sets the event which automatically clears the CBC (Cycle by Cycle) latch. Valid values for clearEvent:
 * @ref DL_EPWM_CYCLE_BY_CYCLE_TRIP_ZONE_CLEAR_MODE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] clearEvent The CBC trip zone clear event.
 */
__STATIC_INLINE void DL_EPWM_selectCycleByCycleTripZoneClearEvent(
    EPWM_Regs *epwmHwRegsPtr, DL_EPWM_CYCLE_BY_CYCLE_TRIP_ZONE_CLEAR_MODE clearEvent)
{
    /* Set the Cycle by Cycle Trip Latch mode. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TZCLR), clearEvent, EPWM_TZCLR_CBCPULSE_OFS, EPWM_TZCLR_CBCPULSE_MASK);
    __DSB();
}

/**
 * \brief Clears Trip Zone flag.
 *
 * This function clears the Trip Zone flags. A bitwise OR of the valid values can be passed as the tzFlags parameter.
 * Valid trip zone flags: @ref DL_EPWM_TZ_FLAG.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] tzFlags The Trip Zone flags.
 */
__STATIC_INLINE void DL_EPWM_clearTripZoneFlag(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_TZ_FLAG tzFlags)
{
    /* Clear Trip zone event flag. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->TZCLR), tzFlags);
    __DSB();
}

/**
 * \brief Clears the Trip Zone Cycle by Cycle flag.
 *
 * This function clears the specific Cycle by Cycle Trip Zone flag. The following are valid values for tzCBCFlags: @ref
 * DL_EPWM_TZCBC_FLAG.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] tzCBCFlags The CBC flag to be cleared.
 */
__STATIC_INLINE void DL_EPWM_clearCycleByCycleTripZoneFlag(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_TZCBC_FLAG tzCBCFlags)
{
    /* Clear the Cycle By Cycle Trip zone flag. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->TZCBCCLR), tzCBCFlags);
    __DSB();
}

/**
 * \brief Clears the Trip Zone One Shot flag.
 *
 * This function clears the specific One Shot (OST) Trip Zone flag. The following are valid values for tzOSTFlags: @ref
 * DL_EPWM_TZOST_FLAG.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] tzOSTFlags The OST flags to be cleared.
 */
__STATIC_INLINE void DL_EPWM_clearOneShotTripZoneFlag(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_TZOST_FLAG tzOSTFlags)
{
    /* Clear the One Shot Trip zone flag. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->TZOSTCLR), tzOSTFlags);
    __DSB();
}

/**
 * \brief Forces Trip Zone events.
 *
 * This function forces a Trip Zone event. Valid values for tzForceEvent: @ref DL_EPWM_TZ_FORCE_EVENTS.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] tzForceEvent The forced Trip Zone event.
 */
__STATIC_INLINE void DL_EPWM_forceTripZoneEvent(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_TZ_FORCE_EVENTS tzForceEvent)
{
    /* Force a Trip Zone event. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->TZFRC), tzForceEvent);
    __DSB();
}

/**
 * \brief Enables ePWM interrupt.
 *
 * This function enables the ePWM interrupt.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_enableInterrupt(EPWM_Regs *epwmHwRegsPtr)
{
    /* Enable ePWM interrupt. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETSEL), EPWM_ETSEL_INTEN_MASK);
    __DSB();
}

/**
 * \brief Disables ePWM interrupt.
 *
 * This function disables the ePWM interrupt.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableInterrupt(EPWM_Regs *epwmHwRegsPtr)
{
    /* Disable ePWM interrupt. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->ETSEL), EPWM_ETSEL_INTEN_MASK);
    __DSB();
}

/**
 * \brief Sets the ePWM interrupt source.
 *
 * This function sets the ePWM interrupt source. Valid interrupt sources: @ref DL_EPWM_TBC_INTERRUPTS.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] interruptSource The ePWM interrupt source.
 */
__STATIC_INLINE void DL_EPWM_setInterruptSource(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_TBC_INTERRUPTS interruptSource)
{
    uint16_t intSource;
    if ((interruptSource == DL_EPWM_INT_TBCTR_U_CMPC) || (interruptSource == DL_EPWM_INT_TBCTR_U_CMPD) ||
        (interruptSource == DL_EPWM_INT_TBCTR_D_CMPC) || (interruptSource == DL_EPWM_INT_TBCTR_D_CMPD))
    {
        /* Shift the interrupt source by 1. */
        intSource = interruptSource >> 1U;

        /* Enable events based on comp C or comp D. */
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETSEL), EPWM_ETSEL_INTSELCMP_MASK);
        __DSB();
    }
    else if ((interruptSource == DL_EPWM_INT_TBCTR_U_CMPA) || (interruptSource == DL_EPWM_INT_TBCTR_U_CMPB) ||
             (interruptSource == DL_EPWM_INT_TBCTR_D_CMPA) || (interruptSource == DL_EPWM_INT_TBCTR_D_CMPB))
    {
        intSource = interruptSource;

        /* Enable events based on comp A or comp B. */
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->ETSEL), EPWM_ETSEL_INTSELCMP_MASK);
        __DSB();
    }
    else
    {
        intSource = interruptSource;
    }

    /* Set the interrupt source. */
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->ETSEL), intSource, EPWM_ETSEL_INTSEL_OFS, EPWM_ETSEL_INTSEL_MASK);
    __DSB();
}

/**
 * \brief Sets the ePWM interrupt event counts.
 *
 * This function sets the interrupt event count that determines the number of events that have to occur before an
 * interrupt is issued. Maximum value for eventCount is 15.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] eventCount The event count for interrupt scale.
 */
__STATIC_INLINE void DL_EPWM_setInterruptEventCount(EPWM_Regs *epwmHwRegsPtr, uint16_t eventCount)
{
    ASSERT(eventCount <= DL_EPWM_INT_EVT_COUNT_MAX);

    /* Enable advanced feature of interrupt every up to 15 events. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETPS), EPWM_ETPS_INTPSSEL_MASK);
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->ETINTPS), eventCount, EPWM_ETINTPS_INTPRD2_OFS,
                             EPWM_ETINTPS_INTPRD2_MASK);
    __DSB();
}

/**
 * \brief Returns the interrupt status.
 *
 * This function returns the ePWM interrupt status. Note: This function does not return the Trip Zone status.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return Returns true if an ePWM interrupt was generated, false otherwise.
 */
__STATIC_INLINE bool DL_EPWM_getEventTriggerInterruptStatus(const EPWM_Regs *epwmHwRegsPtr)
{
    __DSB();
    return DL_Common_reg16CheckBit(&(epwmHwRegsPtr->ETFLG), EPWM_ETFLG_INT_OFS);
}

/**
 * \brief Clears interrupt flag.
 *
 * This function clears the ePWM interrupt flag.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_clearEventTriggerInterruptFlag(EPWM_Regs *epwmHwRegsPtr)
{
    /* Clear INT bit of ETCLR register. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETCLR), EPWM_ETCLR_INT_MASK);
    __DSB();
}

/**
 * \brief Enables Pre-interrupt count load.
 *
 * This function enables the ePWM interrupt counter to be pre-interrupt loaded with a count value. Note: This is valid
 * only for advanced/expanded interrupt mode
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_enableInterruptEventCountInit(EPWM_Regs *epwmHwRegsPtr)
{
    /* Enable interrupt event count initializing/loading. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETCNTINITCTL), EPWM_ETCNTINITCTL_INTINITEN_MASK);
    __DSB();
}

/**
 * \brief Disables interrupt count load.
 *
 * This function disables the ePWM interrupt counter from being loaded with pre-interrupt count value.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableInterruptEventCountInit(EPWM_Regs *epwmHwRegsPtr)
{
    /* Disable interrupt event count initializing/loading. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->ETCNTINITCTL), EPWM_ETCNTINITCTL_INTINITEN_MASK);
    __DSB();
}

/**
 * \brief Forces a software pre interrupt event counter load.
 *
 * This function forces the ePWM interrupt counter to be loaded with the pre-configured count value. Note: make sure
 * interrupt event count initialization is enabled before invoking this function.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_forceInterruptEventCountInit(EPWM_Regs *epwmHwRegsPtr)
{
    /* Load the Interrupt Event counter value. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETCNTINITCTL), EPWM_ETCNTINITCTL_INTINITFRC_MASK);
    __DSB();
}

/**
 * \brief Sets interrupt count.
 *
 * This function sets the ePWM interrupt count. eventCount is the value of the pre-interrupt value that is to be loaded.
 * The maximum value of eventCount is 15.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] eventCount The ePWM interrupt count value.
 */
__STATIC_INLINE void DL_EPWM_setInterruptEventCountInitValue(EPWM_Regs *epwmHwRegsPtr, uint16_t eventCount)
{
    ASSERT(eventCount <= DL_EPWM_INT_EVT_COUNT_MAX);

    /* Set the Pre-interrupt event count. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->ETCNTINIT), (uint16_t)(eventCount & EPWM_ETCNTINIT_INTINIT_MASK),
                             EPWM_ETCNTINIT_INTINIT_OFS, EPWM_ETCNTINIT_INTINIT_MASK);
    __DSB();
}

/**
 * \brief Gets the interrupt count.
 *
 * This function returns the ePWM interrupt event count.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return The interrupt event count
 */
__STATIC_INLINE uint16_t DL_EPWM_getInterruptEventCount(const EPWM_Regs *epwmHwRegsPtr)
{
    /* Return the interrupt event count. */
    __DSB();
    return (DL_Common_reg16FldExtract(&(epwmHwRegsPtr->ETINTPS), EPWM_ETINTPS_INTCNT2_OFS, EPWM_ETINTPS_INTCNT2_MASK));
}

/**
 * \brief Forces ePWM interrupt.
 *
 * This function forces an ePWM interrupt.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_forceEventTriggerInterrupt(EPWM_Regs *epwmHwRegsPtr)
{
    /* Set INT bit of ETFRC register. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETFRC), EPWM_ETFRC_INT_MASK);
    __DSB();
}

/**
 * \brief Enables ADC SOC event.
 *
 * This function enables the ePWM module to trigger an ADC SOC event. Valid values for adcSOCType: @ref
 * DL_EPWM_ADC_START_OF_CONVERSION.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] adcSOCType The ADC SOC type.
 */
__STATIC_INLINE void DL_EPWM_enableADCTrigger(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_ADC_START_OF_CONVERSION adcSOCType)
{
    /* Enable an SOC. */
    if (adcSOCType == DL_EPWM_ADC_START_OF_CONVERSION_TYPE_A)
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETSEL), EPWM_ETSEL_SOCAEN_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETSEL), EPWM_ETSEL_SOCBEN_MASK);
        __DSB();
    }
}

/**
 * \brief Disables ADC SOC event.
 *
 * This function disables the ePWM module from triggering an ADC SOC event. Valid values for adcSOCType: @ref
 * DL_EPWM_ADC_START_OF_CONVERSION.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] adcSOCType The ADC SOC type.
 */
__STATIC_INLINE void DL_EPWM_disableADCTrigger(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_ADC_START_OF_CONVERSION adcSOCType)
{
    /* Disable an SOC. */
    if (adcSOCType == DL_EPWM_ADC_START_OF_CONVERSION_TYPE_A)
    {
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->ETSEL), EPWM_ETSEL_SOCAEN_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->ETSEL), EPWM_ETSEL_SOCBEN_MASK);
        __DSB();
    }
}

/**
 * \brief Sets the ePWM SOC source.
 *
 * This function sets the ePWM ADC SOC source. Valid values for adcSOCType: @ref DL_EPWM_ADC_START_OF_CONVERSION. Valid
 * values for socSource: @ref DL_EPWM_ADC_START_OF_CONVERSION_SOURCE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] adcSOCType The ADC SOC type.
 * \param[in] socSource The SOC source.
 */
__STATIC_INLINE void DL_EPWM_setADCTriggerSource(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_ADC_START_OF_CONVERSION adcSOCType,
                                                 DL_EPWM_ADC_START_OF_CONVERSION_SOURCE socSource)
{
    uint16_t source;
    if ((socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPC) ||
        (socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPD) ||
        (socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPC) ||
        (socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPD))
    {
        source = socSource >> 1U;
    }
    else
    {
        source = socSource;
    }

    if (adcSOCType == DL_EPWM_ADC_START_OF_CONVERSION_TYPE_A)
    {
        /* Set the SOC source. */
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->ETSEL), source, EPWM_ETSEL_SOCASEL_OFS, EPWM_ETSEL_SOCASEL_MASK);
        __DSB();

        /* Enable the comparator selection. */
        if ((socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPA) ||
            (socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPB) ||
            (socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPA) ||
            (socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPB))
        {
            /* Enable events based on comp A or comp B. */
            __DSB();
            DL_Common_reg16ClearBits(&(epwmHwRegsPtr->ETSEL), EPWM_ETSEL_SOCASELCMP_MASK);
            __DSB();
        }
        else if ((socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPC) ||
                 (socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPD) ||
                 (socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPC) ||
                 (socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPD))
        {
            /* Enable events based on comp C or comp D. */
            __DSB();
            DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETSEL), EPWM_ETSEL_SOCASELCMP_MASK);
            __DSB();
        }
        else
        {
            /* No action required for the other socSource options. */
        }
    }
    else
    {
        /* Enable the comparator selection. */
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->ETSEL), source, EPWM_ETSEL_SOCBSEL_OFS, EPWM_ETSEL_SOCBSEL_MASK);
        __DSB();

        /* Enable the comparator selection. */
        if ((socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPA) ||
            (socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPB) ||
            (socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPA) ||
            (socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPB))
        {
            /* Enable events based on comp A or comp B. */
            __DSB();
            DL_Common_reg16ClearBits(&(epwmHwRegsPtr->ETSEL), EPWM_ETSEL_SOCBSELCMP_MASK);
            __DSB();
        }
        else if ((socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPC) ||
                 (socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPD) ||
                 (socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPC) ||
                 (socSource == DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPD))
        {
            /* Enable events based on comp C or comp D. */
            __DSB();
            DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETSEL), EPWM_ETSEL_SOCBSELCMP_MASK);
            __DSB();
        }
        else
        {
            /* No action required for the other socSource options. */
        }
    }
}

/**
 * \brief Sets the ePWM SOC event counts.
 *
 * This function sets the SOC event count that determines the number of events that have to occur before an SOC is
 * issued. Valid values for adcSOCType: @ref DL_EPWM_ADC_START_OF_CONVERSION. preScaleCount value range: 1 to 15.
 * Generate SOC pulse every preScaleCount up to 15 events. Note: A preScaleCount value of 0 disables the prescale.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] adcSOCType The ADC SOC type.
 * \param[in] preScaleCount The event count number.
 */
__STATIC_INLINE void DL_EPWM_setADCTriggerEventPrescale(EPWM_Regs                      *epwmHwRegsPtr,
                                                        DL_EPWM_ADC_START_OF_CONVERSION adcSOCType,
                                                        uint16_t                        preScaleCount)
{
    ASSERT(preScaleCount <= DL_EPWM_ADC_PRESCALE_COUNT_MAX);

    /* Enable advanced feature of SOC every up to 15 events. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETPS), EPWM_ETPS_SOCPSSEL_MASK);
    if (adcSOCType == DL_EPWM_ADC_START_OF_CONVERSION_TYPE_A)
    {
        /* Set the count for SOC A. */
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->ETSOCPS), preScaleCount, EPWM_ETSOCPS_SOCAPRD2_OFS,
                                 EPWM_ETSOCPS_SOCAPRD2_MASK);
        __DSB();
    }
    else
    {
        /* Set the count for SOC B. */
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->ETSOCPS), preScaleCount, EPWM_ETSOCPS_SOCBPRD2_OFS,
                                 EPWM_ETSOCPS_SOCBPRD2_MASK);
        __DSB();
    }
}

/**
 * \brief Returns the SOC event status.
 *
 * This function returns the ePWM SOC status. Valid values for adcSOCType: @ref DL_EPWM_ADC_START_OF_CONVERSION. Returns
 * true if the selected adcSOCType SOC was generated. Returns false if the selected adcSOCType SOC was not generated.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] adcSOCType The ADC SOC type.
 * \param[out] *adcTrgFlgStatusPtr Pointer to the output ADC Trigger flag status.
 */
__STATIC_INLINE void DL_EPWM_getADCTriggerFlagStatus(const EPWM_Regs                *epwmHwRegsPtr,
                                                     DL_EPWM_ADC_START_OF_CONVERSION adcSOCType,
                                                     bool                           *adcTrgFlgStatusPtr)
{
    ASSERT(adcTrgFlgStatusPtr != NULL);

    if (adcTrgFlgStatusPtr != NULL)
    {
        if (adcSOCType == DL_EPWM_ADC_START_OF_CONVERSION_TYPE_A)
        {
            __DSB();
            *adcTrgFlgStatusPtr = DL_Common_reg16CheckBit(&(epwmHwRegsPtr->ETFLG), EPWM_ETFLG_SOCA_OFS);
            __DSB();
        }
        else
        {
            __DSB();
            *adcTrgFlgStatusPtr = DL_Common_reg16CheckBit(&(epwmHwRegsPtr->ETFLG), EPWM_ETFLG_SOCB_OFS);
            __DSB();
        }
    }
}

/**
 * \brief Clears SOC flag.
 *
 * This function clears the ePWM SOC flag. Valid values for adcSOCType: @ref DL_EPWM_ADC_START_OF_CONVERSION.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] adcSOCType The ADC SOC type.
 */
__STATIC_INLINE void DL_EPWM_clearADCTriggerFlag(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_ADC_START_OF_CONVERSION adcSOCType)
{
    /* Clear SOC A/B bit of ETCLR register. */
    if (adcSOCType == DL_EPWM_ADC_START_OF_CONVERSION_TYPE_A)
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETCLR), EPWM_ETCLR_SOCA_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETCLR), EPWM_ETCLR_SOCB_MASK);
        __DSB();
    }
}

/**
 * \brief Enables Pre-SOC event count load.
 *
 * This function enables the ePWM SOC event counter which is set by the @ref DL_EPWM_setADCTriggerEventCountInitValue
 * function to be loaded before an SOC event. Valid values for adcSOCType: @ref DL_EPWM_ADC_START_OF_CONVERSION. Note:
 * This is valid only for advanced/expanded SOC mode.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] adcSOCType The ADC SOC type.
 */
__STATIC_INLINE void DL_EPWM_enableADCTriggerEventCountInit(EPWM_Regs                      *epwmHwRegsPtr,
                                                            DL_EPWM_ADC_START_OF_CONVERSION adcSOCType)
{
    /* Enable SOC event count initializing/loading. */
    if (adcSOCType == DL_EPWM_ADC_START_OF_CONVERSION_TYPE_A)
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETCNTINITCTL), EPWM_ETCNTINITCTL_SOCAINITEN_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETCNTINITCTL), EPWM_ETCNTINITCTL_SOCBINITEN_MASK);
        __DSB();
    }
}

/**
 * \brief Disables Pre-SOC event count load.
 *
 * This function disables the ePWM SOC event counter from being loaded before an SOC event (only an SOC event causes an
 * increment of the counter value). Valid values for adcSOCType: @ref DL_EPWM_ADC_START_OF_CONVERSION. Note: This is
 * valid only for advanced/expanded SOC mode.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] adcSOCType The ADC SOC type.
 */
__STATIC_INLINE void DL_EPWM_disableADCTriggerEventCountInit(EPWM_Regs                      *epwmHwRegsPtr,
                                                             DL_EPWM_ADC_START_OF_CONVERSION adcSOCType)
{
    /* Disable SOC event count initializing/loading. */
    if (adcSOCType == DL_EPWM_ADC_START_OF_CONVERSION_TYPE_A)
    {
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->ETCNTINITCTL), EPWM_ETCNTINITCTL_SOCAINITEN_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->ETCNTINITCTL), EPWM_ETCNTINITCTL_SOCBINITEN_MASK);
        __DSB();
    }
}

/**
 * \brief Forces a software pre SOC event counter load.
 *
 * This function forces the ePWM SOC counter to be loaded with the pre-configured count value. Note: make sure the @ref
 * DL_EPWM_enableADCTriggerEventCountInit function is called before invoking this function.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] adcSOCType The ADC SOC type.
 */
__STATIC_INLINE void DL_EPWM_forceADCTriggerEventCountInit(EPWM_Regs                      *epwmHwRegsPtr,
                                                           DL_EPWM_ADC_START_OF_CONVERSION adcSOCType)
{
    /* Load the Interrupt Event counter value. */
    if (adcSOCType == DL_EPWM_ADC_START_OF_CONVERSION_TYPE_A)
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETCNTINITCTL), EPWM_ETCNTINITCTL_SOCAINITFRC_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETCNTINITCTL), EPWM_ETCNTINITCTL_SOCBINITFRC_MASK);
        __DSB();
    }
}

/**
 * \brief Sets ADC Trigger count values.
 *
 * This function sets the ePWM ADC Trigger count values. Valid values for adcSOCType: @ref
 * DL_EPWM_ADC_START_OF_CONVERSION. The eventCount has a maximum value of 15.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] adcSOCType The ADC SOC type.
 * \param[in] eventCount The ePWM SOC event count value.
 */
__STATIC_INLINE void DL_EPWM_setADCTriggerEventCountInitValue(EPWM_Regs                      *epwmHwRegsPtr,
                                                              DL_EPWM_ADC_START_OF_CONVERSION adcSOCType,
                                                              uint16_t                        eventCount)
{
    ASSERT(eventCount <= DL_EPWM_SOC_INIT_EVT_COUNT_MAX);

    /* Set the ADC Trigger event count. */
    if (adcSOCType == DL_EPWM_ADC_START_OF_CONVERSION_TYPE_A)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->ETCNTINIT), eventCount, EPWM_ETCNTINIT_SOCAINIT_OFS,
                                 EPWM_ETCNTINIT_SOCAINIT_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->ETCNTINIT), eventCount, EPWM_ETCNTINIT_SOCBINIT_OFS,
                                 EPWM_ETCNTINIT_SOCBINIT_MASK);
        __DSB();
    }
}

/**
 * \brief Gets the SOC event count.
 *
 * This function returns the ePWM SOC event count. Valid values for adcSOCType: @ref DL_EPWM_ADC_START_OF_CONVERSION.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] adcSOCType The ADC SOC type.
 * \param[out] *adcTrgEvtCntPtr Pointer to the output ADC Trigger event count.
 */
__STATIC_INLINE void DL_EPWM_getADCTriggerEventCount(const EPWM_Regs                *epwmHwRegsPtr,
                                                     DL_EPWM_ADC_START_OF_CONVERSION adcSOCType,
                                                     uint16_t                       *adcTrgEvtCntPtr)
{
    ASSERT(adcTrgEvtCntPtr != NULL);

    if (adcTrgEvtCntPtr != NULL)
    {
        /* Return the SOC event count. */
        if (adcSOCType == DL_EPWM_ADC_START_OF_CONVERSION_TYPE_A)
        {
            __DSB();
            *adcTrgEvtCntPtr = DL_Common_reg16FldExtract(&(epwmHwRegsPtr->ETSOCPS), EPWM_ETSOCPS_SOCACNT2_OFS,
                                                         EPWM_ETSOCPS_SOCACNT2_MASK);
            __DSB();
        }
        else
        {
            __DSB();
            *adcTrgEvtCntPtr = DL_Common_reg16FldExtract(&(epwmHwRegsPtr->ETSOCPS), EPWM_ETSOCPS_SOCBCNT2_OFS,
                                                         EPWM_ETSOCPS_SOCBCNT2_MASK);
            __DSB();
        }
    }
}

/**
 * \brief Forces SOC event.
 *
 * This function forces an ePWM SOC event. Valid values for adcSOCType: @ref DL_EPWM_ADC_START_OF_CONVERSION.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] adcSOCType The ADC SOC type.
 */
__STATIC_INLINE void DL_EPWM_forceADCTrigger(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_ADC_START_OF_CONVERSION adcSOCType)
{
    /* Set SOC A/B bit of ETFRC register. */
    if (adcSOCType == DL_EPWM_ADC_START_OF_CONVERSION_TYPE_A)
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETFRC), EPWM_ETFRC_SOCA_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->ETFRC), EPWM_ETFRC_SOCB_MASK);
        __DSB();
    }
}

/**
 * \brief Sets the DC trip input.
 *
 * This function sets the trip input to the Digital Compare (DC). For a given dcType the function sets the tripSource to
 * be the input to the DC. Valid values for tripSource: @ref DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT. Valid values for
 * dcType: @ref DL_EPWM_DIGITAL_COMPARE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] tripSource The tripSource.
 * \param[in] dcType The Digital Compare type.
 */
__STATIC_INLINE void DL_EPWM_selectDigitalCompareTripInput(EPWM_Regs                         *epwmHwRegsPtr,
                                                           DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT tripSource,
                                                           DL_EPWM_DIGITAL_COMPARE            dcType)
{
    /* Set the DC trip input. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCTRIPSEL), tripSource, ((uint32_t)dcType << 2U),
                             ((uint16_t)DL_EPWM_DCTRIPSEL_COMBINATION_SEL << (dcType << 2U)));
    __DSB();
}

/**
 * \brief Enables DC filter blanking window.
 *
 * This function enables the DC filter blanking window.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_enableDigitalCompareBlankingWindow(EPWM_Regs *epwmHwRegsPtr)
{
    /* Enable DC filter blanking window. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->DCFCTL), EPWM_DCFCTL_BLANKE_MASK);
    __DSB();
}

/**
 * \brief Disables DC filter blanking window.
 *
 * This function disables the DC filter blanking window.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableDigitalCompareBlankingWindow(EPWM_Regs *epwmHwRegsPtr)
{
    /* Disable DC filter blanking window. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DCFCTL), EPWM_DCFCTL_BLANKE_MASK);
    __DSB();
}

/**
 * \brief Enables Digital Compare Window inverse mode.
 *
 * This function enables the Digital Compare Window inverse mode. This feature allows the user to select the windowing
 * function between DCAH/L and DCBH/L signals.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_enableDigitalCompareWindowInverseMode(EPWM_Regs *epwmHwRegsPtr)
{
    /* Enable DC window inverse mode. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->DCFCTL), EPWM_DCFCTL_BLANKINV_MASK);
    __DSB();
}

/**
 * \brief Disables Digital Compare Window inverse mode.
 *
 * This function disables the Digital Compare window inverse mode.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableDigitalCompareWindowInverseMode(EPWM_Regs *epwmHwRegsPtr)
{
    /* Disable DC window inverse mode. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DCFCTL), EPWM_DCFCTL_BLANKINV_MASK);
    __DSB();
}

/**
 * \brief Sets the Digital Compare filter blanking pulse.
 *
 * This function sets the input pulse that starts the Digital Compare blanking window. Valid values for blankingPulse:
 * @ref DL_EPWM_DIGITAL_COMPARE_BLANKING_PULSE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] blankingPulse Pulse that starts blanking window.
 */
__STATIC_INLINE void DL_EPWM_setDigitalCompareBlankingEvent(EPWM_Regs                             *epwmHwRegsPtr,
                                                            DL_EPWM_DIGITAL_COMPARE_BLANKING_PULSE blankingPulse)
{
    /* Set DC blanking event. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCFCTL), blankingPulse, EPWM_DCFCTL_PULSESEL_OFS,
                             EPWM_DCFCTL_PULSESEL_MASK);
    __DSB();
}

/**
 * \brief Sets up the Digital Compare filter input.
 *
 * This function sets the signal input source that will be filtered by the Digital Compare module. Valid values for
 * filterInput: @ref DL_EPWM_DIGITAL_COMPARE_FILTER_INPUT.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] filterInput Digital Compare signal source.
 */
__STATIC_INLINE void DL_EPWM_setDigitalCompareFilterInput(EPWM_Regs                           *epwmHwRegsPtr,
                                                          DL_EPWM_DIGITAL_COMPARE_FILTER_INPUT filterInput)
{
    /* Set the signal source that will be filtered. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCFCTL), filterInput, EPWM_DCFCTL_SRCSEL_OFS, EPWM_DCFCTL_SRCSEL_MASK);
    __DSB();
}

/**
 * \brief Enables Digital Compare Edge Filter.
 *
 * This function enables the Digital Compare edge filter to generate event after configured number of edges.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_enableDigitalCompareEdgeFilter(EPWM_Regs *epwmHwRegsPtr)
{
    /* Enable DC Edge Filter. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->DCFCTL), EPWM_DCFCTL_EDGEFILTSEL_MASK);
    __DSB();
}

/**
 * \brief Disables Digital Compare Edge Filter.
 *
 * This function disables the Digital Compare edge filter.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableDigitalCompareEdgeFilter(EPWM_Regs *epwmHwRegsPtr)
{
    /* Disable DC Edge Filter. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DCFCTL), EPWM_DCFCTL_EDGEFILTSEL_MASK);
    __DSB();
}

/**
 * \brief Sets the Digital Compare Edge Filter Mode.
 *
 * This function sets the Digital Compare event filter mode. Valid values for edgeMode: @ref
 * DL_EPWM_DIGITAL_COMPARE_EDGE_FILTER_MODE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] edgeMode Digital Compare event filter mode.
 */
__STATIC_INLINE void DL_EPWM_setDigitalCompareEdgeFilterMode(EPWM_Regs                               *epwmHwRegsPtr,
                                                             DL_EPWM_DIGITAL_COMPARE_EDGE_FILTER_MODE edgeMode)
{
    /* Set DC Edge filter mode. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCFCTL), edgeMode, EPWM_DCFCTL_EDGEMODE_OFS, EPWM_DCFCTL_EDGEMODE_MASK);
    __DSB();
}

/**
 * \brief Sets the Digital Compare Edge Filter Edge Count.
 *
 * This function sets the configured edge count that the Digital Compare edge filter requires to generate events. The
 * valid range for edgeCount parameter is from 0 to 7.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] edgeCount Number of edges required to generate events (0-7).
 */
__STATIC_INLINE void DL_EPWM_setDigitalCompareEdgeFilterEdgeCount(EPWM_Regs *epwmHwRegsPtr, uint16_t edgeCount)
{
    ASSERT(edgeCount <= DL_EPWM_DC_EDGE_FILTER_COUNT_MAX);

    /* Set DC Edge filter edge count. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCFCTL), edgeCount, EPWM_DCFCTL_EDGECOUNT_OFS,
                             EPWM_DCFCTL_EDGECOUNT_MASK);
    __DSB();
}

/**
 * \brief Returns the Digital Compare Edge Filter Edge Count.
 *
 * This function returns the configured edge count that the Digital Compare edge filter requires to generate events.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return Configured edge count (0-7).
 */
__STATIC_INLINE uint16_t DL_EPWM_getDigitalCompareEdgeFilterEdgeCount(const EPWM_Regs *epwmHwRegsPtr)
{
    /* Return configured DC edge filter edge count. */
    __DSB();
    return (DL_Common_reg16FldExtract(&(epwmHwRegsPtr->DCFCTL), EPWM_DCFCTL_EDGECOUNT_OFS, EPWM_DCFCTL_EDGECOUNT_MASK));
}

/**
 * \brief Returns the Digital Compare Edge filter captured edge count status.
 *
 * This function returns the count of edges captured by the Digital Compare edge filter.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return Captured edge count (0-7).
 */
__STATIC_INLINE uint16_t DL_EPWM_getDigitalCompareEdgeFilterEdgeStatus(const EPWM_Regs *epwmHwRegsPtr)
{
    /* Return captured edge count by DC Edge filter. */
    __DSB();
    return (
        DL_Common_reg16FldExtract(&(epwmHwRegsPtr->DCFCTL), EPWM_DCFCTL_EDGESTATUS_OFS, EPWM_DCFCTL_EDGESTATUS_MASK));
}

/**
 * \brief Sets up the Digital Compare filter window offset.
 *
 * This function sets the offset between window start pulse and blanking window in TBCLK count. The function takes a
 * 16-bit count value for the offset value.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] windowOffsetCount Blanking window offset count in TBCLK cycles.
 */
__STATIC_INLINE void DL_EPWM_setDigitalCompareWindowOffset(EPWM_Regs *epwmHwRegsPtr, uint16_t windowOffsetCount)
{
    /* Set the blanking window offset in TBCLK counts. */
    __DSB();
    DL_Common_regWr16(&(epwmHwRegsPtr->DCFOFFSET), windowOffsetCount);
    __DSB();
}

/**
 * \brief Sets up the Digital Compare filter window length.
 *
 * This function sets up the Digital Compare filter blanking window length in TBCLK count. The function takes a 16-bit
 * count value for the window length.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] windowLengthCount Blanking window length count in TBCLK cycles.
 */
__STATIC_INLINE void DL_EPWM_setDigitalCompareWindowLength(EPWM_Regs *epwmHwRegsPtr, uint16_t windowLengthCount)
{
    /* Set the blanking window length in TBCLK counts. */
    __DSB();
    DL_Common_regWr16(&(epwmHwRegsPtr->DCFWINDOW), windowLengthCount);
    __DSB();
}

/**
 * \brief Returns DC filter blanking window offset count.
 *
 * This function returns DC filter blanking window offset count.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return The DC filter blanking window offset count.
 */
__STATIC_INLINE uint16_t DL_EPWM_getDigitalCompareBlankingWindowOffsetCount(const EPWM_Regs *epwmHwRegsPtr)
{
    /* Return the Blanking Window Offset count. */
    __DSB();
    return (DL_Common_regRd16(&(epwmHwRegsPtr->DCFOFFSETCNT)));
}

/**
 * \brief Returns DC filter blanking window length count.
 *
 * This function returns DC filter blanking window length count.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return The DC filter blanking window length count.
 */
__STATIC_INLINE uint16_t DL_EPWM_getDigitalCompareBlankingWindowLengthCount(const EPWM_Regs *epwmHwRegsPtr)
{
    /* Return the Blanking Window Length count. */
    __DSB();
    return (DL_Common_regRd16(&(epwmHwRegsPtr->DCFWINDOWCNT)));
}

/**
 * \brief Sets up the Digital Compare Event source.
 *
 * This function sets up the Digital Compare module event sources. Valid values for dcModule: @ref
 * DL_EPWM_DIGITAL_COMPARE_MODULE. Valid values for dcEvent: @ref DL_EPWM_DIGITAL_COMPARE_EVENT. Valid values for
 * dcEventSource: @ref DL_EPWM_DIGITAL_COMPARE_EVENT_SOURCE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] dcModule Digital Compare Module (A or B).
 * \param[in] dcEvent Digital Compare Event number (1 or 2).
 * \param[in] dcEventSource Digital Compare Event source.
 */
__STATIC_INLINE void DL_EPWM_setDigitalCompareEventSource(EPWM_Regs                           *epwmHwRegsPtr,
                                                          DL_EPWM_DIGITAL_COMPARE_MODULE       dcModule,
                                                          DL_EPWM_DIGITAL_COMPARE_EVENT        dcEvent,
                                                          DL_EPWM_DIGITAL_COMPARE_EVENT_SOURCE dcEventSource)
{
    /* Set the DC event source. */
    if (dcModule == DL_EPWM_DIGITAL_COMPARE_MODULE_A)
    {
        if (dcEvent == DL_EPWM_DIGITAL_COMPARE_EVENT_1)
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCACTL), dcEventSource, EPWM_DCACTL_EVT1SRCSEL_OFS,
                                     EPWM_DCACTL_EVT1SRCSEL_MASK);
            __DSB();
        }
        else
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCACTL), dcEventSource, EPWM_DCACTL_EVT2SRCSEL_OFS,
                                     EPWM_DCACTL_EVT2SRCSEL_MASK);
            __DSB();
        }
    }
    else
    {
        if (dcEvent == DL_EPWM_DIGITAL_COMPARE_EVENT_1)
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCBCTL), dcEventSource, EPWM_DCBCTL_EVT1SRCSEL_OFS,
                                     EPWM_DCBCTL_EVT1SRCSEL_MASK);
            __DSB();
        }
        else
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCBCTL), dcEventSource, EPWM_DCBCTL_EVT2SRCSEL_OFS,
                                     EPWM_DCBCTL_EVT2SRCSEL_MASK);
            __DSB();
        }
    }
}

/**
 * \brief Sets up the Digital Compare input sync mode.
 *
 * This function sets up the Digital Compare event sources. Valid values for dcModule: @ref
 * DL_EPWM_DIGITAL_COMPARE_MODULE. Valid values for dcEvent: @ref DL_EPWM_DIGITAL_COMPARE_EVENT. Valid values for
 * syncMode: @ref DL_EPWM_DIGITAL_COMPARE_SYNC_MODE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] dcModule Digital Compare Module (A or B).
 * \param[in] dcEvent Digital Compare Event number (1 or 2).
 * \param[in] syncMode Digital Compare Event sync mode.
 */
__STATIC_INLINE void DL_EPWM_setDigitalCompareEventSyncMode(EPWM_Regs                        *epwmHwRegsPtr,
                                                            DL_EPWM_DIGITAL_COMPARE_MODULE    dcModule,
                                                            DL_EPWM_DIGITAL_COMPARE_EVENT     dcEvent,
                                                            DL_EPWM_DIGITAL_COMPARE_SYNC_MODE syncMode)
{
    /* Set the DC event sync mode. */
    if (dcModule == DL_EPWM_DIGITAL_COMPARE_MODULE_A)
    {
        if (dcEvent == DL_EPWM_DIGITAL_COMPARE_EVENT_1)
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCACTL), syncMode, EPWM_DCACTL_EVT1FRCSYNCSEL_OFS,
                                     EPWM_DCACTL_EVT1FRCSYNCSEL_MASK);
            __DSB();
        }
        else
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCACTL), syncMode, EPWM_DCACTL_EVT2FRCSYNCSEL_OFS,
                                     EPWM_DCACTL_EVT2FRCSYNCSEL_MASK);
            __DSB();
        }
    }
    else
    {
        if (dcEvent == DL_EPWM_DIGITAL_COMPARE_EVENT_1)
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCBCTL), syncMode, EPWM_DCBCTL_EVT1FRCSYNCSEL_OFS,
                                     EPWM_DCBCTL_EVT1FRCSYNCSEL_MASK);
            __DSB();
        }
        else
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCBCTL), syncMode, EPWM_DCBCTL_EVT2FRCSYNCSEL_OFS,
                                     EPWM_DCBCTL_EVT2FRCSYNCSEL_MASK);
            __DSB();
        }
    }
}

/**
 * \brief Enables Digital Compare to generate Start of Conversion.
 *
 * This function enables the Digital Compare Event 1 to generate Start of Conversion. Valid values for dcModule: @ref
 * DL_EPWM_DIGITAL_COMPARE_MODULE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] dcModule Digital Compare Module (A or B).
 */
__STATIC_INLINE void DL_EPWM_enableDigitalCompareADCTrigger(EPWM_Regs                     *epwmHwRegsPtr,
                                                            DL_EPWM_DIGITAL_COMPARE_MODULE dcModule)
{
    /* Enable Digital Compare start of conversion generation. */
    if (dcModule == DL_EPWM_DIGITAL_COMPARE_MODULE_A)
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->DCACTL), EPWM_DCACTL_EVT1SOCE_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->DCBCTL), EPWM_DCBCTL_EVT1SOCE_MASK);
        __DSB();
    }
}

/**
 * \brief Disables Digital Compare from generating Start of Conversion.
 *
 * This function disables the Digital Compare Event 1 from generating Start of Conversion. Valid values for dcModule:
 * @ref DL_EPWM_DIGITAL_COMPARE_MODULE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] dcModule Digital Compare Module (A or B).
 */
__STATIC_INLINE void DL_EPWM_disableDigitalCompareADCTrigger(EPWM_Regs                     *epwmHwRegsPtr,
                                                             DL_EPWM_DIGITAL_COMPARE_MODULE dcModule)
{
    /* Disable Digital Compare start of conversion generation. */
    if (dcModule == DL_EPWM_DIGITAL_COMPARE_MODULE_A)
    {
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DCACTL), EPWM_DCACTL_EVT1SOCE_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DCBCTL), EPWM_DCBCTL_EVT1SOCE_MASK);
        __DSB();
    }
}

/**
 * \brief Enables Digital Compare to generate sync out pulse.
 *
 * This function enables the Digital Compare Event 1 to generate sync out pulse. Valid values for dcModule: @ref
 * DL_EPWM_DIGITAL_COMPARE_MODULE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] dcModule Digital Compare Module (A or B).
 */
__STATIC_INLINE void DL_EPWM_enableDigitalCompareSyncEvent(EPWM_Regs                     *epwmHwRegsPtr,
                                                           DL_EPWM_DIGITAL_COMPARE_MODULE dcModule)
{
    /* Enable Digital Compare sync out pulse generation. */
    if (dcModule == DL_EPWM_DIGITAL_COMPARE_MODULE_A)
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->DCACTL), EPWM_DCACTL_EVT1SYNCE_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->DCBCTL), EPWM_DCBCTL_EVT1SYNCE_MASK);
        __DSB();
    }
}

/**
 * \brief Disables Digital Compare from generating sync out pulse.
 *
 * This function disables the Digital Compare Event 1 from generating sync out pulse. Valid values for dcModule: @ref
 * DL_EPWM_DIGITAL_COMPARE_MODULE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] dcModule Digital Compare Module (A or B).
 */
__STATIC_INLINE void DL_EPWM_disableDigitalCompareSyncEvent(EPWM_Regs                     *epwmHwRegsPtr,
                                                            DL_EPWM_DIGITAL_COMPARE_MODULE dcModule)
{
    /* Disable Digital Compare sync out pulse generation. */
    if (dcModule == DL_EPWM_DIGITAL_COMPARE_MODULE_A)
    {
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DCACTL), EPWM_DCACTL_EVT1SYNCE_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DCBCTL), EPWM_DCBCTL_EVT1SYNCE_MASK);
        __DSB();
    }
}

/**
 * \brief Sets up the Digital Compare CBC latch mode.
 *
 * This function sets up the Digital Compare cycle-by-cycle latch mode. Valid values for dcModule: @ref
 * DL_EPWM_DIGITAL_COMPARE_MODULE. Valid values for dcEvent: @ref DL_EPWM_DIGITAL_COMPARE_EVENT. Valid values for
 * latchMode: @ref DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_MODE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] dcModule Digital Compare Module (A or B).
 * \param[in] dcEvent Digital Compare Event number (1 or 2).
 * \param[in] latchMode Digital Compare CBC latch mode.
 */
__STATIC_INLINE void DL_EPWM_setDigitalCompareCBCLatchMode(EPWM_Regs                             *epwmHwRegsPtr,
                                                           DL_EPWM_DIGITAL_COMPARE_MODULE         dcModule,
                                                           DL_EPWM_DIGITAL_COMPARE_EVENT          dcEvent,
                                                           DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_MODE latchMode)
{
    /* Set the DC CBC Latch Mode. */
    if (dcModule == DL_EPWM_DIGITAL_COMPARE_MODULE_A)
    {
        if (dcEvent == DL_EPWM_DIGITAL_COMPARE_EVENT_1)
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCACTL), latchMode, EPWM_DCACTL_EVT1LATSEL_OFS,
                                     EPWM_DCACTL_EVT1LATSEL_MASK);
            __DSB();
        }
        else
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCACTL), latchMode, EPWM_DCACTL_EVT2LATSEL_OFS,
                                     EPWM_DCACTL_EVT2LATSEL_MASK);
            __DSB();
        }
    }
    else
    {
        if (dcEvent == DL_EPWM_DIGITAL_COMPARE_EVENT_1)
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCBCTL), latchMode, EPWM_DCBCTL_EVT1LATSEL_OFS,
                                     EPWM_DCBCTL_EVT1LATSEL_MASK);
            __DSB();
        }
        else
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCBCTL), latchMode, EPWM_DCBCTL_EVT2LATSEL_OFS,
                                     EPWM_DCBCTL_EVT2LATSEL_MASK);
            __DSB();
        }
    }
}

/**
 * \brief Sets the Digital Compare CBC latch clear event.
 *
 * This function sets the Digital Compare cycle-by-cycle latch clear event. Valid values for dcModule: @ref
 * DL_EPWM_DIGITAL_COMPARE_MODULE. Valid values for dcEvent: @ref DL_EPWM_DIGITAL_COMPARE_EVENT. Valid values for
 * clearEvent: @ref DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_CLEAR_EVENT.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] dcModule Digital Compare Module (A or B).
 * \param[in] dcEvent Digital Compare Event number (1 or 2).
 * \param[in] clearEvent Digital Compare CBC latch clear event.
 */
__STATIC_INLINE void DL_EPWM_selectDigitalCompareCBCLatchClearEvent(
    EPWM_Regs *epwmHwRegsPtr, DL_EPWM_DIGITAL_COMPARE_MODULE dcModule, DL_EPWM_DIGITAL_COMPARE_EVENT dcEvent,
    DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_CLEAR_EVENT clearEvent)
{
    /* Set the DC CBC Latch Clear Event. */
    if (dcModule == DL_EPWM_DIGITAL_COMPARE_MODULE_A)
    {
        if (dcEvent == DL_EPWM_DIGITAL_COMPARE_EVENT_1)
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCACTL), clearEvent, EPWM_DCACTL_EVT1LATCLRSEL_OFS,
                                     EPWM_DCACTL_EVT1LATCLRSEL_MASK);
            __DSB();
        }
        else
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCACTL), clearEvent, EPWM_DCACTL_EVT2LATCLRSEL_OFS,
                                     EPWM_DCACTL_EVT2LATCLRSEL_MASK);
            __DSB();
        }
    }
    else
    {
        if (dcEvent == DL_EPWM_DIGITAL_COMPARE_EVENT_1)
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCBCTL), clearEvent, EPWM_DCBCTL_EVT1LATCLRSEL_OFS,
                                     EPWM_DCBCTL_EVT1LATCLRSEL_MASK);
            __DSB();
        }
        else
        {
            __DSB();
            DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCBCTL), clearEvent, EPWM_DCBCTL_EVT2LATCLRSEL_OFS,
                                     EPWM_DCBCTL_EVT2LATCLRSEL_MASK);
            __DSB();
        }
    }
}

/**
 * \brief Gets the Digital Compare CBC latch status.
 *
 * This function returns the Digital Compare module cycle-by-cycle latch status. Valid values for dcModule: @ref
 * DL_EPWM_DIGITAL_COMPARE_MODULE. Valid values for dcEvent: @ref DL_EPWM_DIGITAL_COMPARE_EVENT.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] dcModule Digital Compare Module (A or B).
 * \param[in] dcEvent Digital Compare Event number (1 or 2).
 * \param[out] *cbcLatchStatusPtr Pointer to the output CBC latch status.
 */
__STATIC_INLINE void DL_EPWM_getDigitalCompareCBCLatchStatus(const EPWM_Regs               *epwmHwRegsPtr,
                                                             DL_EPWM_DIGITAL_COMPARE_MODULE dcModule,
                                                             DL_EPWM_DIGITAL_COMPARE_EVENT  dcEvent,
                                                             bool                          *cbcLatchStatusPtr)
{
    ASSERT(cbcLatchStatusPtr != NULL);

    if (cbcLatchStatusPtr != NULL)
    {
        /* Get DC CBC Latch status. */
        if (dcModule == DL_EPWM_DIGITAL_COMPARE_MODULE_A)
        {
            if (dcEvent == DL_EPWM_DIGITAL_COMPARE_EVENT_1)
            {
                __DSB();
                *cbcLatchStatusPtr = DL_Common_reg16CheckBit(&(epwmHwRegsPtr->DCACTL), EPWM_DCACTL_EVT1LAT_OFS);
                __DSB();
            }
            else
            {
                __DSB();
                *cbcLatchStatusPtr = DL_Common_reg16CheckBit(&(epwmHwRegsPtr->DCACTL), EPWM_DCACTL_EVT2LAT_OFS);
                __DSB();
            }
        }
        else
        {
            if (dcEvent == DL_EPWM_DIGITAL_COMPARE_EVENT_1)
            {
                __DSB();
                *cbcLatchStatusPtr = DL_Common_reg16CheckBit(&(epwmHwRegsPtr->DCBCTL), EPWM_DCBCTL_EVT1LAT_OFS);
                __DSB();
            }
            else
            {
                __DSB();
                *cbcLatchStatusPtr = DL_Common_reg16CheckBit(&(epwmHwRegsPtr->DCBCTL), EPWM_DCBCTL_EVT2LAT_OFS);
                __DSB();
            }
        }
    }
}

/**
 * \brief Enables the Time Base Counter Capture controller.
 *
 * This function enables the Time Base Counter Capture.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_enableDigitalCompareCounterCapture(EPWM_Regs *epwmHwRegsPtr)
{
    /* Enable Time base counter capture. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->DCCAPCTL), EPWM_DCCAPCTL_CAPE_MASK);
    __DSB();
}

/**
 * \brief Disables the Time Base Counter Capture controller.
 *
 * This function disables the Digital Compare Time Base Counter Capture.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableDigitalCompareCounterCapture(EPWM_Regs *epwmHwRegsPtr)
{
    /* Disable Time base counter capture. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DCCAPCTL), EPWM_DCCAPCTL_CAPE_MASK);
    __DSB();
}

/**
 * \brief Sets the Time Base Counter Capture mode.
 *
 * This function sets up the shadow mode for the Time Base Counter Capture. If enabled, the DC Capture counter will be
 * loaded from its shadow on a CTR = PRD or CTR = 0 event.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] enableShadowMode Enable shadow mode (true) or immediate load mode (false).
 */
__STATIC_INLINE void DL_EPWM_setDigitalCompareCounterShadowMode(EPWM_Regs *epwmHwRegsPtr, bool enableShadowMode)
{
    if (enableShadowMode == true)
    {
        /* Enable DC counter shadow mode. */
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DCCAPCTL), EPWM_DCCAPCTL_SHDWMODE_MASK);
        __DSB();
    }
    else
    {
        /* Disable DC counter shadow mode (immediate load mode). */
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->DCCAPCTL), EPWM_DCCAPCTL_SHDWMODE_MASK);
        __DSB();
    }
}

/**
 * \brief Returns the DC Capture event status.
 *
 * This function returns the status of the Digital Compare Capture event.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return Returns true if a capture event has occurred, false otherwise.
 */
__STATIC_INLINE bool DL_EPWM_getDigitalCompareCaptureStatus(const EPWM_Regs *epwmHwRegsPtr)
{
    /* Read DC capture status from DCCAPCTL register. */
    __DSB();
    return DL_Common_reg16CheckBit(&(epwmHwRegsPtr->DCCAPCTL), EPWM_DCCAPCTL_CAPSTS_OFS);
}

/**
 * \brief Configures DC capture operating mode.
 *
 * This function configures the Digital Compare Capture operating mode. When disableClearMode is true, the DC Capture
 * counter will not be cleared on a blanking window start event. When false, the counter will be cleared.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] disableClearMode Disable counter clear on PULSESEL event (true) or enable clear (false).
 */
__STATIC_INLINE void DL_EPWM_configureDigitalCompareCounterCaptureMode(EPWM_Regs *epwmHwRegsPtr, bool disableClearMode)
{
    if (disableClearMode == true)
    {
        /* Disable DC counter auto-clear on PULSESEL event. */
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->DCCAPCTL), EPWM_DCCAPCTL_CAPMODE_MASK);
        __DSB();
    }
    else
    {
        /* Enable DC counter auto-clear on PULSESEL event. */
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DCCAPCTL), EPWM_DCCAPCTL_CAPMODE_MASK);
        __DSB();
    }
}

/**
 * \brief Clears DC capture latched status flag.
 *
 * This function clears the Digital Compare Capture latched status flag.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_clearDigitalCompareCaptureStatusFlag(EPWM_Regs *epwmHwRegsPtr)
{
    /* Clear digital compare capture status flag. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->DCCAPCTL), EPWM_DCCAPCTL_CAPCLR_MASK);
    __DSB();
}

/**
 * \brief Returns the DC Time Base Counter capture value.
 *
 * This function returns the DC Time Base Counter capture value.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return The DC Time Base Counter Capture count value.
 */
__STATIC_INLINE uint16_t DL_EPWM_getDigitalCompareCaptureCount(const EPWM_Regs *epwmHwRegsPtr)
{
    /* Return the DC Time Base Counter Capture count value. */
    __DSB();
    return (DL_Common_regRd16(&(epwmHwRegsPtr->DCCAP)));
}

/**
 * \brief Enables DC TRIP combinational input.
 *
 * This function enables the specified DC trip input. Valid values for tripInput: @ref DL_EPWM_DC_COMBINATIONAL_TRIP_IN.
 * Valid values for dcType: @ref DL_EPWM_DIGITAL_COMPARE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] tripInput Trip input bitmask.
 * \param[in] dcType Digital Compare Type.
 */
__STATIC_INLINE void DL_EPWM_enableDigitalCompareTripCombinationInput(EPWM_Regs                       *epwmHwRegsPtr,
                                                                      DL_EPWM_DC_COMBINATIONAL_TRIP_IN tripInput,
                                                                      DL_EPWM_DIGITAL_COMPARE          dcType)
{
    /* Set the DC trip input. */
    if (dcType == DL_EPWM_DIGITAL_COMPARE_TYPE_DCAH)
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->DCAHTRIPSEL), tripInput);
    }
    else if (dcType == DL_EPWM_DIGITAL_COMPARE_TYPE_DCAL)
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->DCALTRIPSEL), tripInput);
    }
    else if (dcType == DL_EPWM_DIGITAL_COMPARE_TYPE_DCBH)
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->DCBHTRIPSEL), tripInput);
    }
    else
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->DCBLTRIPSEL), tripInput);
    }

    /* Enable the combination input. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->DCTRIPSEL), DL_EPWM_DCTRIPSEL_COMBINATION_SEL, ((uint32_t)dcType << 2U),
                             ((uint16_t)DL_EPWM_DCTRIPSEL_COMBINATION_SEL << (dcType << 2U)));
    __DSB();
}

/**
 * \brief Disables DC TRIP combinational input.
 *
 * This function disables the specified DC trip input. Valid values for tripInput: @ref
 * DL_EPWM_DC_COMBINATIONAL_TRIP_IN. Valid values for dcType: @ref DL_EPWM_DIGITAL_COMPARE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] tripInput Trip input bitmask.
 * \param[in] dcType Digital Compare Type.
 */
__STATIC_INLINE void DL_EPWM_disableDigitalCompareTripCombinationInput(EPWM_Regs                       *epwmHwRegsPtr,
                                                                       DL_EPWM_DC_COMBINATIONAL_TRIP_IN tripInput,
                                                                       DL_EPWM_DIGITAL_COMPARE          dcType)
{
    /* Clear the DC trip input. */
    if (dcType == DL_EPWM_DIGITAL_COMPARE_TYPE_DCAH)
    {
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DCAHTRIPSEL), tripInput);
        __DSB();
    }
    else if (dcType == DL_EPWM_DIGITAL_COMPARE_TYPE_DCAL)
    {
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DCALTRIPSEL), tripInput);
        __DSB();
    }
    else if (dcType == DL_EPWM_DIGITAL_COMPARE_TYPE_DCBH)
    {
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DCBHTRIPSEL), tripInput);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->DCBLTRIPSEL), tripInput);
        __DSB();
    }
}

/**
 * \brief Enables Valley Capture mode.
 *
 * This function enables Valley Capture mode.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_enableValleyCapture(EPWM_Regs *epwmHwRegsPtr)
{
    /* Set VCAPE bit. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->VCAPCTL), EPWM_VCAPCTL_VCAPE_MASK);
    __DSB();
}

/**
 * \brief Disables valley capture mode.
 *
 * This function disables Valley Capture mode.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableValleyCapture(EPWM_Regs *epwmHwRegsPtr)
{
    /* Clear VCAPE bit. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->VCAPCTL), EPWM_VCAPCTL_VCAPE_MASK);
    __DSB();
}

/**
 * \brief Starts valley capture mode.
 *
 * This function starts Valley Capture sequence. Make sure you invoke @ref DL_EPWM_setValleyTriggerSource with the
 * trigger variable set to @ref DL_EPWM_VALLEY_TRIGGER_SOURCE_SOFTWARE before calling this function.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_startValleyCapture(EPWM_Regs *epwmHwRegsPtr)
{
    /* Set VCAPSTART bit. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->VCAPCTL), EPWM_VCAPCTL_VCAPSTART_MASK);
    __DSB();
}

/**
 * \brief Sets valley capture trigger.
 *
 * This function sets the trigger value that initiates Valley Capture sequence Set the number of Trigger source events
 * for starting and stopping the valley capture using @ref DL_EPWM_setValleyTriggerEdgeCounts.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] trigger Valley counter trigger source.
 */
__STATIC_INLINE void DL_EPWM_setValleyTriggerSource(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_VALLEY_TRIGGER_SOURCE trigger)
{
    /* Write to TRIGSEL bits. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->VCAPCTL), trigger, EPWM_VCAPCTL_TRIGSEL_OFS, EPWM_VCAPCTL_TRIGSEL_MASK);
    __DSB();
}

/**
 * \brief Sets valley capture trigger source count.
 *
 * This function sets the number of trigger events required to start and stop the valley capture count. Maximum values
 * for both startCount and stopCount is 15 corresponding to the 15th edge of the trigger event. Note: A startCount value
 * of 0 prevents starting the valley counter. A stopCount value of 0 prevents the valley counter from stopping.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] startCount Start edge count.
 * \param[in] stopCount Stop edge count.
 */
__STATIC_INLINE void DL_EPWM_setValleyTriggerEdgeCounts(EPWM_Regs *epwmHwRegsPtr, uint16_t startCount,
                                                        uint16_t stopCount)
{
    ASSERT(startCount <= DL_EPWM_VALLEY_TRIGGER_COUNT_MAX);
    ASSERT(stopCount <= DL_EPWM_VALLEY_TRIGGER_COUNT_MAX);

    /* Write to STARTEDGE and STOPEDGE bits. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->VCNTCFG), startCount, EPWM_VCNTCFG_STARTEDGE_OFS,
                             EPWM_VCNTCFG_STARTEDGE_MASK);
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->VCNTCFG), stopCount, EPWM_VCNTCFG_STOPEDGE_OFS,
                             EPWM_VCNTCFG_STOPEDGE_MASK);

    __DSB();
}

/**
 * \brief Enables valley switching delay.
 *
 * This function enables Valley switching delay.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_enableValleyHWDelay(EPWM_Regs *epwmHwRegsPtr)
{
    /* Set EDGEFILTDLYSEL bit. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->VCAPCTL), EPWM_VCAPCTL_EDGEFILTDLYSEL_MASK);
    __DSB();
}

/**
 * \brief Disables valley switching delay.
 *
 * This function disables Valley switching delay.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableValleyHWDelay(EPWM_Regs *epwmHwRegsPtr)
{
    /* Clear EDGEFILTDLYSEL bit. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->VCAPCTL), EPWM_VCAPCTL_EDGEFILTDLYSEL_MASK);
    __DSB();
}

/**
 * \brief Sets Valley delay values.
 *
 * This function sets the Valley delay value.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] delayOffsetValue Software-defined delay offset value.
 */
__STATIC_INLINE void DL_EPWM_setValleySWDelayValue(EPWM_Regs *epwmHwRegsPtr, uint16_t delayOffsetValue)
{
    /* Write to SWVDELVAL bits. */
    __DSB();
    DL_Common_regWr16(&(epwmHwRegsPtr->SWVDELVAL), delayOffsetValue);
    __DSB();
}

/**
 * \brief Sets Valley delay mode.
 *
 * This function sets the Valley delay mode values.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] delayMode Valley delay mode.
 */
__STATIC_INLINE void DL_EPWM_setValleyDelayDivider(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_VALLEY_DELAY_MODE delayMode)
{
    /* Write to VDELAYDIV bits. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->VCAPCTL), delayMode, EPWM_VCAPCTL_VDELAYDIV_OFS,
                             EPWM_VCAPCTL_VDELAYDIV_MASK);
    __DSB();
}

/**
 * \brief Gets the valley edge status bit.
 *
 * This function returns the status of the start or stop valley status depending on the value of edge. If a start or
 * stop edge has occurred, the function returns true, if not it returns false.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] edge Start or stop valley edge.
 * \param[out] *valleyEdgeStatusPtr Pointer to the output Valley edge status.
 */
__STATIC_INLINE void DL_EPWM_getValleyEdgeStatus(const EPWM_Regs *epwmHwRegsPtr, DL_EPWM_VALLEY_COUNTER_EDGE edge,
                                                 bool *valleyEdgeStatusPtr)
{
    ASSERT(valleyEdgeStatusPtr != NULL);

    if (valleyEdgeStatusPtr != NULL)
    {
        if (edge == DL_EPWM_VALLEY_COUNTER_EDGE_START_EDGE)
        {
            /* Return STARTEDGESTS status. */
            __DSB();
            *valleyEdgeStatusPtr = DL_Common_reg16CheckBit(&(epwmHwRegsPtr->VCNTCFG), EPWM_VCNTCFG_STARTEDGESTS_OFS);
        }
        else
        {
            /* Return STOPEDGESTS status. */
            __DSB();
            *valleyEdgeStatusPtr = DL_Common_reg16CheckBit(&(epwmHwRegsPtr->VCNTCFG), EPWM_VCNTCFG_STOPEDGESTS_OFS);
        }
    }
}

/**
 * \brief Gets the Valley Counter value.
 *
 * This function returns the valley time base count value which is captured upon occurrence of the stop edge condition
 * selected by @ref DL_EPWM_setValleyTriggerSource and by the stopCount variable of the @ref
 * DL_EPWM_setValleyTriggerEdgeCounts function.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return The valley base time count.
 */
__STATIC_INLINE uint16_t DL_EPWM_getValleyCount(const EPWM_Regs *epwmHwRegsPtr)
{
    /* Read VCNTVAL register. */
    __DSB();
    return (DL_Common_regRd16(&(epwmHwRegsPtr->VCNTVAL)));
}

/**
 * \brief Gets the Valley delay value.
 *
 * This function returns the hardware valley delay count.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return The valley delay count.
 */
__STATIC_INLINE uint16_t DL_EPWM_getValleyHWDelay(const EPWM_Regs *epwmHwRegsPtr)
{
    /* Read HWVDELVAL  register. */
    __DSB();
    return (DL_Common_regRd16(&(epwmHwRegsPtr->HWVDELVAL)));
}

/**
 * \brief Enables Global shadow load mode.
 *
 * This function enables Global shadow to active load mode of registers. The trigger source for loading shadow to active
 * is determined by @ref DL_EPWM_setGlobalLoadTrigger function.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_enableGlobalLoad(EPWM_Regs *epwmHwRegsPtr)
{
    /* Shadow to active load is controlled globally. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->GLDCTL), EPWM_GLDCTL_GLD_MASK);
    __DSB();
}

/**
 * \brief Disables Global shadow load mode.
 *
 * This function disables Global shadow to active load mode of registers. Loading shadow to active is determined
 * individually.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableGlobalLoad(EPWM_Regs *epwmHwRegsPtr)
{
    /* Shadow to active load is controlled individually. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->GLDCTL), EPWM_GLDCTL_GLD_MASK);
    __DSB();
}

/**
 * \brief Sets the Global shadow load pulse.
 *
 * This function sets the pulse that causes Global shadow to active load. Valid values for loadTrigger: @ref
 * DL_EPWM_GLOBAL_LOAD_TRIGGER.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] loadTrigger Pulse that triggers global shadow load.
 */
__STATIC_INLINE void DL_EPWM_setGlobalLoadTrigger(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_GLOBAL_LOAD_TRIGGER loadTrigger)
{
    /* Set the Global shadow to active load pulse. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->GLDCTL), loadTrigger, EPWM_GLDCTL_GLDMODE_OFS, EPWM_GLDCTL_GLDMODE_MASK);
    __DSB();
}

/**
 * \brief Sets the number of Global load pulse event counts.
 *
 * This function sets the number of Global Load pulse events that have to occur before a global load pulse is issued.
 * Valid values for prescaleCount range from 0 to 7. 0 being no event (disables counter), and 7 representing 7 events.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] prescalePulseCount Number of trigger pulse events per load.
 */
__STATIC_INLINE void DL_EPWM_setGlobalLoadEventPrescale(EPWM_Regs *epwmHwRegsPtr, uint16_t prescalePulseCount)
{
    ASSERT(prescalePulseCount <= DL_EPWM_PRESCALE_PULSE_COUNT_MAX);

    /* Set the number of counts that have to occur before a load strobe is issued. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->GLDCTL), prescalePulseCount, EPWM_GLDCTL_GLDPRD_OFS,
                             EPWM_GLDCTL_GLDPRD_MASK);
    __DSB();
}

/**
 * \brief Returns the number of Global load pulse event counts.
 *
 * This function returns the number of Global Load pulse events that have occurred. These pulse events are set by the
 * @ref DL_EPWM_setGlobalLoadTrigger function.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return The Global load event count.
 */
__STATIC_INLINE uint16_t DL_EPWM_getGlobalLoadEventCount(const EPWM_Regs *epwmHwRegsPtr)
{
    /* Return the number of events that have occurred. */
    __DSB();
    return (DL_Common_reg16FldExtract(&(epwmHwRegsPtr->GLDCTL), EPWM_GLDCTL_GLDCNT_OFS, EPWM_GLDCTL_GLDCNT_MASK));
}

/**
 * \brief Disables one-shot global shadow to active load.
 *
 * This function enables global continuous shadow to active load. Register load happens every time the event set by the
 * @ref DL_EPWM_setGlobalLoadTrigger occurs.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableGlobalLoadOneShotMode(EPWM_Regs *epwmHwRegsPtr)
{
    /* Enable global continuous shadow to active load. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->GLDCTL), EPWM_GLDCTL_OSHTMODE_MASK);
    __DSB();
}

/**
 * \brief Enables One shot global shadow to active load.
 *
 * This function enables a one-time global shadow to active load. Register load happens once when the event set by the
 * @ref DL_EPWM_setGlobalLoadTrigger occurs.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_enableGlobalLoadOneShotMode(EPWM_Regs *epwmHwRegsPtr)
{
    /* Enable global one-shot shadow to active load. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->GLDCTL), EPWM_GLDCTL_OSHTMODE_MASK);
    __DSB();
}

/**
 * \brief Sets One shot global shadow to active load pulse.
 *
 * This function sets a one time global shadow to active load pulse. The pulse propagates to generate a load signal if
 * any of the events set by @ref DL_EPWM_setGlobalLoadTrigger occur.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_setGlobalLoadOneShotLatch(EPWM_Regs *epwmHwRegsPtr)
{
    /* Set a one shot Global shadow load pulse. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->GLDCTL2), EPWM_GLDCTL2_OSHTLD_MASK);
    __DSB();
}

/**
 * \brief Forces a software One shot global shadow to active load pulse.
 *
 * This function forces a software a one time global shadow to active load pulse.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_forceGlobalLoadOneShotEvent(EPWM_Regs *epwmHwRegsPtr)
{
    /* Force a Software Global shadow load pulse. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->GLDCTL2), EPWM_GLDCTL2_GFRCLD_MASK);
    __DSB();
}

/**
 * \brief Enables a register to be loaded globally.
 *
 * This function enables the register specified by loadRegister to be globally loaded.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] loadRegister Register for global shadow load.
 */
__STATIC_INLINE void DL_EPWM_enableGlobalLoadRegisters(EPWM_Regs                   *epwmHwRegsPtr,
                                                       DL_EPWM_GLOBAL_LOAD_REGISTER loadRegister)
{
    /* The register specified by loadRegister is loaded globally. */
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->GLDCFG), loadRegister);
    __DSB();
}

/**
 * \brief Disables a register to be loaded globally.
 *
 * This function disables the register specified by loadRegister from being loaded globally. The shadow to active load
 * happens as specified by the register control.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] loadRegister Register for global shadow load.
 */
__STATIC_INLINE void DL_EPWM_disableGlobalLoadRegisters(EPWM_Regs                   *epwmHwRegsPtr,
                                                        DL_EPWM_GLOBAL_LOAD_REGISTER loadRegister)
{
    /* The register specified by loadRegister is loaded by individual register configuration setting. */
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->GLDCFG), loadRegister);
    __DSB();
}

/**
 * \brief Locks a group of ePWM registers.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] registerGroup Group of registers to lock.
 */
__STATIC_INLINE void DL_EPWM_lockRegisters(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_LOCK_REGISTER_GROUP registerGroup)
{
    /* Write the Key to EPWMLOCK register. */
    __DSB();
    DL_Common_regWr32(&(epwmHwRegsPtr->EPWMLOCK), (DL_EPWM_LOCK_REG_KEY | ((uint32_t)registerGroup)));
    __DSB();
}

/**
 * \brief Sets the emulation mode of the time base counter.
 *
 * This function sets the emulation behaviours of the time base counter. Valid values for emulationMode: @ref
 * DL_EPWM_EMULATION_MODE.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] emulationMode Emulation mode for the time base counter.
 */
__STATIC_INLINE void DL_EPWM_setEmulationMode(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_EMULATION_MODE emulationMode)
{
    /* Write to FREE_SOFT bits. */
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TBCTL), emulationMode, EPWM_TBCTL_FREE_SOFT_OFS,
                             EPWM_TBCTL_FREE_SOFT_MASK);
    __DSB();
}

/**
 * \brief Sets the consolidated phase shift value in high resolution mode.
 *
 * Sets both TBPHS and TBPHSHR values together. phaseCount is a 24-bit value where bits [23:8] map to TBPHS and bits
 * [7:0] map to TBPHSHR. Call enablePhaseShiftLoad and enableHRPhaseShiftLoad to enable loading of the phase shift value
 * in high resolution mode. Example: for TBPHS = 0x3C and TBPHSHR = 0x2, phaseCount = 0x3C02.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] phaseCount Consolidated phase shift count value (24-bit).
 *              Bits [23:8] map to TBPHS, Bits [7:0] map to TBPHSHR.
 */
__STATIC_INLINE void DL_EPWM_setHRPhaseShift(EPWM_Regs *epwmHwRegsPtr, uint32_t phaseCount)
{
    ASSERT(phaseCount <= DL_EPWM_HRPWM_PHASE_COUNT_MAX);

    __DSB();
    DL_Common_regWr32(&(epwmHwRegsPtr->TBPHS), (uint32_t)phaseCount << DL_EPWM_HRPWM_HR_DATA_OFS);
    __DSB();
}

/**
 * \brief Sets only the high resolution phase shift value.
 *
 * Sets only the high resolution phase shift register TBPHSHR. hrPhaseCount is an 8-bit value. Call
 * enableHRPhaseShiftLoad to enable loading of the hrPhaseCount value.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] hrPhaseCount High resolution phase shift count value (8-bit). Must be less than 256.
 */
__STATIC_INLINE void DL_EPWM_setHiResPhaseShiftOnly(EPWM_Regs *epwmHwRegsPtr, uint16_t hrPhaseCount)
{
    ASSERT(hrPhaseCount <= DL_EPWM_HRPWM_HR_COUNT_MAX);

    __DSB();
    DL_Common_reg32FldInsert(&(epwmHwRegsPtr->TBPHS), (uint32_t)hrPhaseCount << DL_EPWM_HRPWM_HR_DATA_OFS,
                             EPWM_TBPHS_TBPHSHR_OFS, EPWM_TBPHS_TBPHSHR_MASK);
    __DSB();
}

/**
 * \brief Sets the consolidated time base period in high resolution mode.
 *
 * Sets both TBPRD and TBPRDHR values together. periodCount is a 24-bit value where bits [23:8] map to TBPRD and bits
 * [7:0] map to TBPRDHR. Map the desired period or frequency of the waveform into the correct periodCount. Example: for
 * TBPRD = 0x3C and TBPRDHR = 0xA, periodCount = 0x3C0A.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] periodCount Consolidated period count value (24-bit).
 *              Bits [23:8] map to TBPRD, Bits [7:0] map to TBPRDHR.
 */
__STATIC_INLINE void DL_EPWM_setHRTimeBasePeriod(EPWM_Regs *epwmHwRegsPtr, uint32_t periodCount)
{
    ASSERT(periodCount <= DL_EPWM_HRPWM_PHASE_COUNT_MAX);

    __DSB();
    DL_Common_regWr16(&(epwmHwRegsPtr->TBPRDHR),
                      (uint16_t)((periodCount & DL_EPWM_HRPWM_HR_DATA_MASK) << DL_EPWM_HRPWM_HR_DATA_OFS));
    __DSB();
    DL_Common_regWr16(&(epwmHwRegsPtr->TBPRD), (uint16_t)(periodCount >> DL_EPWM_HRPWM_HR_DATA_OFS));

    __DSB();
}

/**
 * \brief Sets only the high resolution time base period.
 *
 * Sets only the high resolution time base counter register TBPRDHR. hrPeriodCount is an 8-bit value. Map the desired
 * period or frequency of the waveform into the correct hrPeriodCount.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] hrPeriodCount High resolution period count value (8-bit). Must be less than 256.
 */
__STATIC_INLINE void DL_EPWM_setHiResTimeBasePeriodOnly(EPWM_Regs *epwmHwRegsPtr, uint16_t hrPeriodCount)
{
    ASSERT(hrPeriodCount <= DL_EPWM_HRPWM_HR_COUNT_MAX);

    __DSB();
    DL_Common_regWr16(&(epwmHwRegsPtr->TBPRDHR), (uint16_t)(hrPeriodCount << DL_EPWM_HRPWM_HR_DATA_OFS));
    __DSB();
}

/**
 * \brief Gets the consolidated time base period used in high resolution mode.
 *
 * Returns combined TBPRD and TBPRDHR value. Result bits [23:8] = TBPRD, bits [7:0] = hrPeriodCount.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return Consolidated period count with TBPRD in bits [23:8] and TBPRDHR in bits [7:0].
 */
__STATIC_INLINE uint32_t DL_EPWM_getHRTimeBasePeriod(const EPWM_Regs *epwmHwRegsPtr)
{
    __DSB();

    uint32_t tbprd_val = (uint32_t)DL_Common_regRd16(&(epwmHwRegsPtr->TBPRD));
    __DSB();
    uint16_t tbprdhr_val = DL_Common_regRd16(&(epwmHwRegsPtr->TBPRDHR));
    __DSB();
    return ((tbprd_val << DL_EPWM_HRPWM_HR_DATA_OFS) | ((uint32_t)tbprdhr_val >> DL_EPWM_HRPWM_HR_DATA_OFS));
}

/**
 * \brief Gets only the high resolution time base period.
 *
 * Returns the TBPRDHR value (8-bit hrPeriodCount stored in bits [15:8] of the register).
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 *
 * \return High resolution period count value.
 */
__STATIC_INLINE uint16_t DL_EPWM_getHiResTimeBasePeriodOnly(const EPWM_Regs *epwmHwRegsPtr)
{
    __DSB();
    return (DL_Common_reg16FldExtract(&(epwmHwRegsPtr->TBPRDHR), EPWM_TBPRDHR_TBPRDHR_OFS, EPWM_TBPRDHR_TBPRDHR_MASK));
}

/**
 * \brief Sets the high resolution edge controlled by the MEP (Micro Edge Positioner).
 *
 * Sets the edge of the PWM output that is controlled by MEP. Writes EDGMODE for channel A or EDGMODEB for channel B in
 * the HRCNFG register. Disable MEP control, control only the rising edge, only the falling edge, or both edges.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] channel HRPWM channel (A or B).
 * \param[in] mepEdgeMode MEP edge control mode.
 */
__STATIC_INLINE void DL_EPWM_setMEPEdgeMode(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_HRPWM_CHANNEL channel,
                                            DL_EPWM_HRPWM_MEP_EDGE_MODE mepEdgeMode)
{
    if (channel == DL_EPWM_HRPWM_CHANNEL_A)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->HRCNFG), (uint16_t)mepEdgeMode, EPWM_HRCNFG_EDGMODE_OFS,
                                 EPWM_HRCNFG_EDGMODE_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->HRCNFG), (uint16_t)mepEdgeMode, EPWM_HRCNFG_EDGMODEB_OFS,
                                 EPWM_HRCNFG_EDGMODEB_MASK);
        __DSB();
    }
}

/**
 * \brief Sets the MEP (Micro Edge Positioner) control mode.
 *
 * Sets the mode (register type) the MEP controls. DL_EPWM_HRPWM_MEP_DUTY_PERIOD_CTRL: MEP is controlled by
 * CMPAHR/CMPBHR (depending on channel) or TBPRDHR. DL_EPWM_HRPWM_MEP_PHASE_CTRL: MEP is controlled by TBPHSHR. Writes
 * CTLMODE for channel A or CTLMODEB for channel B.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] channel HRPWM channel (A or B).
 * \param[in] mepCtrlMode MEP control mode (duty/period or phase).
 */
__STATIC_INLINE void DL_EPWM_setMEPControlMode(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_HRPWM_CHANNEL channel,
                                               DL_EPWM_HRPWM_MEP_CTRL_MODE mepCtrlMode)
{
    if (channel == DL_EPWM_HRPWM_CHANNEL_A)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->HRCNFG), (uint16_t)mepCtrlMode, EPWM_HRCNFG_CTLMODE_OFS,
                                 EPWM_HRCNFG_CTLMODE_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->HRCNFG), (uint16_t)mepCtrlMode, EPWM_HRCNFG_CTLMODEB_OFS,
                                 EPWM_HRCNFG_CTLMODEB_MASK);
        __DSB();
    }
}

/**
 * \brief Sets the high resolution comparator shadow load mode.
 *
 * Sets the shadow-to-active load mode of the high resolution counter compare register. Writes HRLOAD for channel A or
 * HRLOADB for channel B in HRCNFG. Load events: counter equals zero, counter equals period, counter equals zero or
 * period, or translator event CMPA/B-3.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] channel HRPWM channel (A or B).
 * \param[in] loadEvent Shadow to active load event.
 */
__STATIC_INLINE void DL_EPWM_setHRCounterCompareShadowLoadEvent(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_HRPWM_CHANNEL channel,
                                                                DL_EPWM_HRPWM_LOAD_MODE loadEvent)
{
    if (channel == DL_EPWM_HRPWM_CHANNEL_A)
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->HRCNFG), (uint16_t)loadEvent, EPWM_HRCNFG_HRLOAD_OFS,
                                 EPWM_HRCNFG_HRLOAD_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16FldInsert(&(epwmHwRegsPtr->HRCNFG), (uint16_t)loadEvent, EPWM_HRCNFG_HRLOADB_OFS,
                                 EPWM_HRCNFG_HRLOADB_MASK);
        __DSB();
    }
}

/**
 * \brief Sets the HRPWM output swap mode.
 *
 * If enableOutputSwap is true, ePWMxA signal appears on ePWMxB output and ePWMxB signal appears on ePWMxA output. If
 * enableOutputSwap is false, ePWMxA and ePWMxB outputs are unchanged.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] enableOutputSwap true to swap ePWMxA and ePWMxB outputs, false to leave unchanged.
 */
__STATIC_INLINE void DL_EPWM_setOutputSwapMode(EPWM_Regs *epwmHwRegsPtr, bool enableOutputSwap)
{
    if (enableOutputSwap == true)
    {
        __DSB();
        DL_Common_reg16SetBits(&(epwmHwRegsPtr->HRCNFG), EPWM_HRCNFG_SWAPAB_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg16ClearBits(&(epwmHwRegsPtr->HRCNFG), EPWM_HRCNFG_SWAPAB_MASK);
        __DSB();
    }
}

/**
 * \brief Sets the HRPWM output signal on ePWMxB.
 *
 * Configures the SELOUTB field in HRCNFG. If outputOnB is DL_EPWM_HRPWM_OUTPUT_ON_B_INV_A, ePWMxB output is an inverted
 * version of ePWMxA. If outputOnB is DL_EPWM_HRPWM_OUTPUT_ON_B_NORMAL, ePWMxB carries the normal ePWMxB signal.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] outputOnB Output signal selection for ePWMxB.
 */
__STATIC_INLINE void DL_EPWM_setChannelBOutputPath(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_HRPWM_CHANNEL_B_OUTPUT outputOnB)
{
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->HRCNFG), (uint16_t)outputOnB, EPWM_HRCNFG_SELOUTB_OFS,
                             EPWM_HRCNFG_SELOUTB_MASK);
    __DSB();
}

/**
 * \brief Enables MEP automatic scale mode.
 *
 * Enables the MEP (Micro Edge Positioner) to automatically scale the HRMSTEP register. The calibration function
 * DL_EPWM_calibrateHRPWMScaleFactor calculates the required MEP steps per coarse step and writes the value to HRMSTEP.
 * The MEP calibration module uses HRMSTEP to determine the number of MEP steps representing the fractional duty cycle.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_enableAutoConversion(EPWM_Regs *epwmHwRegsPtr)
{
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->HRCNFG), EPWM_HRCNFG_AUTOCONV_MASK);
    __DSB();
}

/**
 * \brief Disables MEP automatic scale mode.
 *
 * Disables the MEP (Micro Edge Positioner) from automatically scaling the HRMSTEP register.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableAutoConversion(EPWM_Regs *epwmHwRegsPtr)
{
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->HRCNFG), EPWM_HRCNFG_AUTOCONV_MASK);
    __DSB();
}

/**
 * \brief Enables the high resolution period feature.
 *
 * Sets the HRPE bit in HRPCTL. When enabled, the effective time base period is determined by both TBPRD (coarse) and
 * TBPRDHR (high resolution) as set by setHRTimeBasePeriod.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_enablePeriodControl(EPWM_Regs *epwmHwRegsPtr)
{
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->HRPCTL), EPWM_HRPCTL_HRPE_MASK);
    __DSB();
}

/**
 * \brief Disables the high resolution period feature.
 *
 * Clears the HRPE bit in HRPCTL. When disabled, only the TBPRD register determines the time base period; TBPRDHR is not
 * used.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disablePeriodControl(EPWM_Regs *epwmHwRegsPtr)
{
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->HRPCTL), EPWM_HRPCTL_HRPE_MASK);
    __DSB();
}

/**
 * \brief Enables loading of the high resolution phase shift value.
 *
 * Enables loading of the high resolution phase shift value set by setHRPhaseShift. Sets the TBPHSHRLOADE bit in HRPCTL.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_enableHRPhaseShiftLoad(EPWM_Regs *epwmHwRegsPtr)
{
    __DSB();
    DL_Common_reg16SetBits(&(epwmHwRegsPtr->HRPCTL), EPWM_HRPCTL_TBPHSHRLOADE_MASK);
    __DSB();
}

/**
 * \brief Disables loading of the high resolution phase shift value.
 *
 * Disables loading of the high resolution phase shift value set by setHRPhaseShift. Clears the TBPHSHRLOADE bit in
 * HRPCTL.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 */
__STATIC_INLINE void DL_EPWM_disableHRPhaseShiftLoad(EPWM_Regs *epwmHwRegsPtr)
{
    __DSB();
    DL_Common_reg16ClearBits(&(epwmHwRegsPtr->HRPCTL), EPWM_HRPCTL_TBPHSHRLOADE_MASK);
    __DSB();
}

/**
 * \brief Sets the Translator Remainder value.
 *
 * Sets the TRREM field in the TRREM register. trremVal must be less than 2048.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] trremVal Translator remainder value (11-bit).
 *              Must be less than 2048.
 */
__STATIC_INLINE void DL_EPWM_setTranslatorRemainder(EPWM_Regs *epwmHwRegsPtr, uint16_t trremVal)
{
    ASSERT(trremVal <= DL_EPWM_HRPWM_TRREM_MAX);

    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->TRREM), trremVal, EPWM_TRREM_TRREM_OFS, EPWM_TRREM_TRREM_MASK);
    __DSB();
}

/**
 * \brief Sets the consolidated counter compare value in high resolution mode.
 *
 * Sets both CMPx and CMPxHR together. compCount bits [23:8] = CMPx, bits [7:0] = CMPxHR. For example, with CMPA = 0xB4
 * and CMPAHR = 0x64, use compCount = 0xB464.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] compModule Counter compare module (A or B).
 * \param[in] compCount Consolidated counter compare count value (24-bit).
 *              Bits [23:8] map to CMPx, Bits [7:0] map to CMPxHR.
 */
__STATIC_INLINE void DL_EPWM_setHRCounterCompareValue(EPWM_Regs                           *epwmHwRegsPtr,
                                                      DL_EPWM_HRPWM_COUNTER_COMPARE_MODULE compModule,
                                                      uint32_t                             compCount)
{
    ASSERT(compCount <= DL_EPWM_HRPWM_PHASE_COUNT_MAX);

    if (compModule == DL_EPWM_HRPWM_COUNTER_COMPARE_A)
    {
        __DSB();
        DL_Common_regWr32(&(epwmHwRegsPtr->CMPA), (uint32_t)(compCount) << DL_EPWM_HRPWM_HR_DATA_OFS);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_regWr32(&(epwmHwRegsPtr->CMPB), (uint32_t)(compCount) << DL_EPWM_HRPWM_HR_DATA_OFS);
        __DSB();
    }
}

/**
 * \brief Sets only the high resolution counter compare value.
 *
 * Sets only the CMPxHR field (lower 16 bits of CMPA or CMPB register). hrCompCount is an 8-bit value.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] compModule Counter compare module (A or B).
 * \param[in] hrCompCount High resolution counter compare count value (8-bit). Must be less than 256.
 */
__STATIC_INLINE void DL_EPWM_setHiResCounterCompareValueOnly(EPWM_Regs                           *epwmHwRegsPtr,
                                                             DL_EPWM_HRPWM_COUNTER_COMPARE_MODULE compModule,
                                                             uint16_t                             hrCompCount)
{
    ASSERT(hrCompCount <= DL_EPWM_HRPWM_HR_COUNT_MAX);

    if (compModule == DL_EPWM_HRPWM_COUNTER_COMPARE_A)
    {
        __DSB();
        DL_Common_reg32FldInsert(&(epwmHwRegsPtr->CMPA), (uint32_t)(hrCompCount) << DL_EPWM_HRPWM_HR_DATA_OFS,
                                 EPWM_CMPA_CMPAHR_OFS, EPWM_CMPA_CMPAHR_MASK);
        __DSB();
    }
    else
    {
        __DSB();
        DL_Common_reg32FldInsert(&(epwmHwRegsPtr->CMPB), (uint32_t)(hrCompCount) << DL_EPWM_HRPWM_HR_DATA_OFS,
                                 EPWM_CMPB_CMPBHR_OFS, EPWM_CMPB_CMPBHR_MASK);
        __DSB();
    }
}

/**
 * \brief Gets the consolidated counter compare value in high resolution mode.
 *
 * Writes combined CMPx and CMPxHR value to compCountPtr. Result bits [23:8] = CMPx, bits [7:0] = hrCompCount.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] compModule Counter compare module (A or B).
 * \param[out] *compCountPtr Output: consolidated compare count with CMPx in bits [23:8] and CMPxHR in bits [7:0].
 */
__STATIC_INLINE void DL_EPWM_getHRCounterCompareValue(const EPWM_Regs                     *epwmHwRegsPtr,
                                                      DL_EPWM_HRPWM_COUNTER_COMPARE_MODULE compModule,
                                                      uint32_t                            *compCountPtr)
{
    ASSERT(compCountPtr != NULL);

    if (compCountPtr != NULL)
    {
        if (compModule == DL_EPWM_HRPWM_COUNTER_COMPARE_A)
        {
            __DSB();
            *compCountPtr = DL_Common_regRd32(&(epwmHwRegsPtr->CMPA)) >> DL_EPWM_HRPWM_HR_DATA_OFS;
            __DSB();
        }
        else
        {
            __DSB();
            *compCountPtr = DL_Common_regRd32(&(epwmHwRegsPtr->CMPB)) >> DL_EPWM_HRPWM_HR_DATA_OFS;
            __DSB();
        }
    }
}

/**
 * \brief Gets only the high resolution counter compare value.
 *
 * Writes the CMPxHR value (8-bit hrCompCount stored in bits [15:8] of CMPAHR or CMPBHR) to hrCompCountPtr.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] compModule Counter compare module (A or B).
 * \param[out] *hrCompCountPtr Output: high resolution counter compare count value (8-bit).
 */
__STATIC_INLINE void DL_EPWM_getHiResCounterCompareValueOnly(const EPWM_Regs                     *epwmHwRegsPtr,
                                                             DL_EPWM_HRPWM_COUNTER_COMPARE_MODULE compModule,
                                                             uint16_t                            *hrCompCountPtr)
{
    ASSERT(hrCompCountPtr != NULL);

    if (hrCompCountPtr != NULL)
    {
        if (compModule == DL_EPWM_HRPWM_COUNTER_COMPARE_A)
        {
            __DSB();
            *hrCompCountPtr = (uint16_t)(DL_Common_reg32FldExtract(&(epwmHwRegsPtr->CMPA), EPWM_CMPA_CMPAHR_OFS,
                                                                   EPWM_CMPA_CMPAHR_MASK) >>
                                         DL_EPWM_HRPWM_HR_DATA_OFS);
            __DSB();
        }
        else
        {
            __DSB();
            *hrCompCountPtr = (uint16_t)(DL_Common_reg32FldExtract(&(epwmHwRegsPtr->CMPB), EPWM_CMPB_CMPBHR_OFS,
                                                                   EPWM_CMPB_CMPBHR_MASK) >>
                                         DL_EPWM_HRPWM_HR_DATA_OFS);
            __DSB();
        }
    }
}

/**
 * \brief Sets the consolidated Rising Edge Delay count in high resolution mode.
 *
 * Sets both DBRED and DBREDHR together. redCount bits [20:7] = DBRED, bits [6:0] = DBREDHR. For example, with DBRED =
 * 0x4 and DBREDHR = 0x1, use redCount = ((0x4 << 7) | 0x1) = 0x201.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] redCount Consolidated rising edge delay count (21-bit).
 *              bits [20:7] map to DBRED, bits [6:0] map to DBREDHR.
 */
__STATIC_INLINE void DL_EPWM_setHRRisingEdgeDelay(EPWM_Regs *epwmHwRegsPtr, uint32_t redCount)
{
    ASSERT(redCount <= DL_EPWM_HRPWM_RED_COUNT_MAX);

    __DSB();
    DL_Common_regWr16(&(epwmHwRegsPtr->DBREDHR),
                      (uint16_t)((redCount & DL_EPWM_HRPWM_HR_RED_FED_COUNT_MAX) << EPWM_DBREDHR_DBREDHR_OFS));
    __DSB();
    DL_Common_regWr16(&(epwmHwRegsPtr->DBRED),
                      (uint16_t)((redCount >> DL_EPWM_HRPWM_DB_HR_BITS) & EPWM_DBRED_DBRED_MASK));

    __DSB();
}

/**
 * \brief Sets only the high resolution Rising Edge Delay count.
 *
 * Sets only DBREDHR. hrRedCount is a 7-bit value placed in bits [15:9] of DBREDHR.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] hrRedCount High resolution rising edge delay count (7-bit).
 *              Must be less than 128.
 */
__STATIC_INLINE void DL_EPWM_setHiResRisingEdgeDelayOnly(EPWM_Regs *epwmHwRegsPtr, uint16_t hrRedCount)
{
    ASSERT(hrRedCount <= DL_EPWM_HRPWM_HR_RED_FED_COUNT_MAX);

    __DSB();
    DL_Common_regWr16(&(epwmHwRegsPtr->DBREDHR), (uint16_t)(hrRedCount << EPWM_DBREDHR_DBREDHR_OFS));
    __DSB();
}

/**
 * \brief Sets the consolidated Falling Edge Delay count in high resolution mode.
 *
 * Sets both DBFED and DBFEDHR together. fedCount bits [20:7] = DBFED, bits [6:0] = DBFEDHR. For example, with DBFED =
 * 0x4 and DBFEDHR = 0x1, use fedCount = ((0x4 << 7) | 0x1) = 0x201.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] fedCount Consolidated falling edge delay count (21-bit).
 *              bits [20:7] map to DBFED, bits [6:0] map to DBFEDHR.
 */
__STATIC_INLINE void DL_EPWM_setHRFallingEdgeDelay(EPWM_Regs *epwmHwRegsPtr, uint32_t fedCount)
{
    ASSERT(fedCount <= DL_EPWM_HRPWM_RED_COUNT_MAX);

    __DSB();
    DL_Common_regWr16(&(epwmHwRegsPtr->DBFEDHR),
                      (uint16_t)((fedCount & DL_EPWM_HRPWM_HR_RED_FED_COUNT_MAX) << EPWM_DBFEDHR_DBFEDHR_OFS));
    __DSB();
    DL_Common_regWr16(&(epwmHwRegsPtr->DBFED),
                      (uint16_t)((fedCount >> DL_EPWM_HRPWM_DB_HR_BITS) & EPWM_DBFED_DBFED_MASK));

    __DSB();
}

/**
 * \brief Sets only the high resolution Falling Edge Delay count.
 *
 * Sets only DBFEDHR. hrFedCount is a 7-bit value placed in bits [15:9] of DBFEDHR.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] hrFedCount High resolution falling edge delay count (7-bit).
 *              Must be less than 128.
 */
__STATIC_INLINE void DL_EPWM_setHiResFallingEdgeDelayOnly(EPWM_Regs *epwmHwRegsPtr, uint16_t hrFedCount)
{
    ASSERT(hrFedCount <= DL_EPWM_HRPWM_HR_RED_FED_COUNT_MAX);

    __DSB();
    DL_Common_regWr16(&(epwmHwRegsPtr->DBFEDHR), (uint16_t)(hrFedCount << EPWM_DBFEDHR_DBFEDHR_OFS));
    __DSB();
}

/**
 * \brief Sets the high resolution MEP (Micro Edge Positioner) step count.
 *
 * Sets the HRMSTEP field in the HRPWMCAL module. mepCount is an 8-bit value.
 *
 * \param[in] *hrpwmcalHwRegsPtr is the pointer to the base address of the HRPWM Calibration module.
 * \param[in] mepCount MEP step count value (8-bit). Must be less than 256.
 */
__STATIC_INLINE void DL_EPWM_setMEPStep(HRPWMCAL_Regs *hrpwmcalHwRegsPtr, uint16_t mepCount)
{
    ASSERT(mepCount <= DL_EPWM_HRPWM_HR_COUNT_MAX);

    __DSB();
    DL_Common_reg16FldInsert(&(hrpwmcalHwRegsPtr->HRMSTEP), mepCount, HRPWMCAL_HRMSTEP_HRMSTEP_OFS,
                             HRPWMCAL_HRMSTEP_HRMSTEP_MASK);
    __DSB();
}

/**
 * \brief Sets the high resolution Dead Band edge controlled by MEP.
 *
 * Sets EDGMODEDB field in HRCNFG2. Use DL_EPWM_HRPWM_DB_MEP_CTRL_DISABLE to disable MEP control,
 * DL_EPWM_HRPWM_DB_MEP_CTRL_RED for MEP to control Rising Edge Delay, DL_EPWM_HRPWM_DB_MEP_CTRL_FED for Falling Edge
 * Delay, or DL_EPWM_HRPWM_DB_MEP_CTRL_RED_FED for both.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] mepDBEdge MEP dead band edge control mode.
 */
__STATIC_INLINE void DL_EPWM_setDeadbandMEPEdgeSelect(EPWM_Regs                            *epwmHwRegsPtr,
                                                      DL_EPWM_HRPWM_MEP_DEAD_BAND_EDGE_MODE mepDBEdge)
{
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->HRCNFG2), (uint16_t)mepDBEdge, EPWM_HRCNFG2_EDGMODEDB_OFS,
                             EPWM_HRCNFG2_EDGMODEDB_MASK);
    __DSB();
}

/**
 * \brief Sets the high resolution Dead Band Rising Edge Delay load mode.
 *
 * Sets CTLMODEDBRED field in HRCNFG2. Valid load events are DL_EPWM_HRPWM_LOAD_ON_CNTR_ZERO,
 * DL_EPWM_HRPWM_LOAD_ON_CNTR_PERIOD, and DL_EPWM_HRPWM_LOAD_ON_CNTR_ZERO_PERIOD. DL_EPWM_HRPWM_LOAD_ON_CMPX_EQ is not
 * valid for Dead Band RED.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] loadEvent Shadow to active load event for RED.
 */
__STATIC_INLINE void DL_EPWM_setHRRisingEdgeDelayLoadMode(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_HRPWM_LOAD_MODE loadEvent)
{
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->HRCNFG2), (uint16_t)loadEvent, EPWM_HRCNFG2_CTLMODEDBRED_OFS,
                             EPWM_HRCNFG2_CTLMODEDBRED_MASK);
    __DSB();
}

/**
 * \brief Sets the high resolution Dead Band Falling Edge Delay load mode.
 *
 * Sets CTLMODEDBFED field in HRCNFG2. Valid load events are DL_EPWM_HRPWM_LOAD_ON_CNTR_ZERO,
 * DL_EPWM_HRPWM_LOAD_ON_CNTR_PERIOD, and DL_EPWM_HRPWM_LOAD_ON_CNTR_ZERO_PERIOD. DL_EPWM_HRPWM_LOAD_ON_CMPX_EQ is not
 * valid for Dead Band FED.
 *
 * \param[in] *epwmHwRegsPtr is the pointer to the base address of the EPWM module.
 * \param[in] loadEvent Shadow to active load event for FED.
 */
__STATIC_INLINE void DL_EPWM_setHRFallingEdgeDelayLoadMode(EPWM_Regs *epwmHwRegsPtr, DL_EPWM_HRPWM_LOAD_MODE loadEvent)
{
    __DSB();
    DL_Common_reg16FldInsert(&(epwmHwRegsPtr->HRCNFG2), (uint16_t)loadEvent, EPWM_HRCNFG2_CTLMODEDBFED_OFS,
                             EPWM_HRCNFG2_CTLMODEDBFED_MASK);
    __DSB();
}

/**
 * \brief Initializes an HRCalContext structure to its default (zero) values.
 *
 * Zeroes all fields including Hrc1, Hrc2, TaskPtr, and MEPScaleFactor. Must be called once per instance before passing
 * the context to DL_EPWM_calibrateHRPWMScaleFactor for the first time.
 *
 * \param[out] *hrCalContextPtr Pointer to the HRCalContext structure to initialize.
 */
__STATIC_INLINE void DL_EPWM_setHRCalContextDefaultValues(DL_EPWM_HRCalContext *hrCalContextPtr)
{
    ASSERT(hrCalContextPtr != NULL);

    if (hrCalContextPtr != NULL)
    {
        hrCalContextPtr->Hrc1           = 0U;
        hrCalContextPtr->Hrc2           = 0U;
        hrCalContextPtr->TaskPtr        = 0U;
        hrCalContextPtr->MEPScaleFactor = 0U;
    }
}

/**
 * \brief Run one step of the Scale Factor Optimizer (SFO) MEP calibration state machine.
 *
 * Executes one step of a 6-state MEP calibration sequence using the HRPWMCAL module. Call repeatedly (e.g., in a
 * background loop) until DL_EPWM_HRPWMCALIBRATION_COMPLETE or DL_EPWM_HRPWMCALIBRATION_ERROR is returned. Calibration
 * state, including the computed MEPScaleFactor, is stored in hrCalContextPtr; allocate one HRCalContext per HRPWM
 * instance. Initialise hrCalContextPtr with DL_EPWM_setHRCalContextDefaultValues before the first call.
 *
 * \param[in] *hrpwmcalHwRegsPtr is the pointer to the base address of the HRPWM Calibration module.
 * \param[in, out] *hrCalContextPtr Pointer to the caller-managed HRCalContext holding calibration state across calls.
 * \param[out] *calibrationStatusPtr Pointer to the returned HRPWM calibration status.
 *              DL_EPWM_HRPWMCALIBRATION_INCOMPLETE while calibration is in progress, DL_EPWM_HRPWMCALIBRATION_COMPLETE
 * on success, DL_EPWM_HRPWMCALIBRATION_ERROR if the computed MEP scale factor is invalid.
 */
void DL_EPWM_calibrateHRPWMScaleFactor(HRPWMCAL_Regs *hrpwmcalHwRegsPtr, DL_EPWM_HRCalContext *hrCalContextPtr,
                                       int32_t *calibrationStatusPtr);

#ifdef __cplusplus
}
#endif

#endif /* DL_EPWM_H */

/** @} */
