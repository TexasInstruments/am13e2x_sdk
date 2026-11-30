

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
 * \defgroup DL_SDFM DL SDFM API
 * \ingroup DL_AM13E232X
 *
 * @{
 */

#ifndef DL_SDFM_H
#define DL_SDFM_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stdbool.h"   /* Standard boolean type header file */
#include "stddef.h"    /* Standard definitions header file */
#include "stdint.h"    /* Standard integer types header file */
#include "soc.h"       /* SoC device header file */
#include "dl_common.h" /* DriverLib common definitions header file */
#include "hw_sdfm.h"   /* SDFM hardware header file */

/* ========================================================================== */
/*                 Public Definitions and Macros                              */
/* ========================================================================== */

/** \brief Define for Clock synchronizer Configuration. */
#define DL_SDFM_CLOCK_SYNCHRONIZER (SDFM_SDCTLPARM1_SDCLKSYNC_MASK)

/** \brief Define for Data Synchronizer Configuration. */
#define DL_SDFM_DATA_SYNCHRONIZER (SDFM_SDCTLPARM1_SDDATASYNC_MASK)

/** \brief Define to mask out the bits in the SDCOMPHFILCTL register that aren't associated with comparator event filter
 * configurations. */
#define DL_SDFM_COMPEVT_FILTER_CONFIG_M (SDFM_SDCOMP1EVT1FLTCTL_SAMPWIN_MASK | SDFM_SDCOMP1EVT1FLTCTL_THRESH_MASK)

/** \brief Define to mask out the bits in the SDCOMPLOCK register that aren't associated with lock configuration. */
#define DL_SDFM_COMPEVT_FILTER_LOCK_M (SDFM_SDCOMP1LOCK_SDCOMP1CTL_MASK | SDFM_SDCOMP1LOCK_COMP_MASK)

/** \brief Interrupt is generated if Modulator fails. */
#define DL_SDFM_MODULATOR_FAILURE_INTERRUPT (0x200U)

/** \brief Interrupt on Comparator low-level threshold. */
#define DL_SDFM_LOW_LEVEL_THRESHOLD_INTERRUPT (0x40U)

/** \brief Interrupt on Comparator high-level threshold. */
#define DL_SDFM_HIGH_LEVEL_THRESHOLD_INTERRUPT (0x20U)

/** \brief Interrupt on Acknowledge flag. */
#define DL_SDFM_DATA_FILTER_ACKNOWLEDGE_INTERRUPT (0x1U)

/** \brief Interrupt on FIFO level. */
#define DL_SDFM_FIFO_INTERRUPT (0x1000U)

/** \brief Interrupt on FIFO overflow. */
#define DL_SDFM_FIFO_OVERFLOW_INTERRUPT (0x8000U)

/** \brief Main interrupt flag. */
#define DL_SDFM_MAIN_INTERRUPT_FLAG (0x80000000U)

/** \brief Filter 1 high-level threshold flag. */
#define DL_SDFM_FILTER_1_HIGH_THRESHOLD_FLAG (0x1U)

/** \brief Filter 1 low -level threshold flag. */
#define DL_SDFM_FILTER_1_LOW_THRESHOLD_FLAG (0x2U)

/** \brief Filter 2 high-level threshold flag. */
#define DL_SDFM_FILTER_2_HIGH_THRESHOLD_FLAG (0x4U)

/** \brief Filter 2 low -level threshold flag. */
#define DL_SDFM_FILTER_2_LOW_THRESHOLD_FLAG (0x8U)

/** \brief Filter 3 high-level threshold flag. */
#define DL_SDFM_FILTER_3_HIGH_THRESHOLD_FLAG (0x10U)

/** \brief Filter 3 low -level threshold flag. */
#define DL_SDFM_FILTER_3_LOW_THRESHOLD_FLAG (0x20U)

/** \brief Filter 4 high-level threshold flag. */
#define DL_SDFM_FILTER_4_HIGH_THRESHOLD_FLAG (0x40U)

/** \brief Filter 4 low -level threshold flag. */
#define DL_SDFM_FILTER_4_LOW_THRESHOLD_FLAG (0x80U)

/** \brief Filter 1 modulator failed flag. */
#define DL_SDFM_FILTER_1_MOD_FAILED_FLAG (0x100U)

/** \brief Filter 2 modulator failed flag. */
#define DL_SDFM_FILTER_2_MOD_FAILED_FLAG (0x200U)

/** \brief Filter 3 modulator failed flag. */
#define DL_SDFM_FILTER_3_MOD_FAILED_FLAG (0x400U)

/** \brief Filter 4 modulator failed flag. */
#define DL_SDFM_FILTER_4_MOD_FAILED_FLAG (0x800U)

/** \brief Filter 1 new data flag. */
#define DL_SDFM_FILTER_1_NEW_DATA_FLAG (0x1000U)

/** \brief Filter 2 new data flag. */
#define DL_SDFM_FILTER_2_NEW_DATA_FLAG (0x2000U)

/** \brief Filter 3 new data flag. */
#define DL_SDFM_FILTER_3_NEW_DATA_FLAG (0x4000U)

/** \brief Filter 4 new data flag. */
#define DL_SDFM_FILTER_4_NEW_DATA_FLAG (0x8000U)

/** \brief Filter 1 FIFO overflow flag. */
#define DL_SDFM_FILTER_1_FIFO_OVERFLOW_FLAG (0x10000U)

/** \brief Filter 2 FIFO overflow flag. */
#define DL_SDFM_FILTER_2_FIFO_OVERFLOW_FLAG (0x20000U)

/** \brief Filter 3 FIFO overflow flag. */
#define DL_SDFM_FILTER_3_FIFO_OVERFLOW_FLAG (0x40000U)

/** \brief Filter 4 FIFO overflow flag. */
#define DL_SDFM_FILTER_4_FIFO_OVERFLOW_FLAG (0x80000U)

/** \brief Filter 1 FIFO interrupt flag. */
#define DL_SDFM_FILTER_1_FIFO_INTERRUPT_FLAG (0x100000U)

/** \brief Filter 2 FIFO interrupt flag. */
#define DL_SDFM_FILTER_2_FIFO_INTERRUPT_FLAG (0x200000U)

/** \brief Filter 3 FIFO interrupt flag. */
#define DL_SDFM_FILTER_3_FIFO_INTERRUPT_FLAG (0x400000U)

/** \brief Filter 4 FIFO interrupt flag. */
#define DL_SDFM_FILTER_4_FIFO_INTERRUPT_FLAG (0x800000U)

/** \brief Macro to get the low threshold. */
#define DL_SDFM_GET_LOW_THRESHOLD(C) ((uint16_t)(C))

/** \brief Macro to get the high threshold. */
#define DL_SDFM_GET_HIGH_THRESHOLD(C) ((uint16_t)((uint32_t)(C) >> 16U))

/** \brief Macro to get the low threshold 1 & 2 to be passed as lowThreshold parameter. */
#define DL_SDFM_GET_LOW_THRESHOLD_BOTH(C1, C2) \
    ((((uint32_t)(DL_SDFM_GET_LOW_THRESHOLD(C2))) << 16U) | ((uint32_t)(DL_SDFM_GET_LOW_THRESHOLD(C1))))

/** \brief Macro to get the high threshold 1 & 2 to be passed as highThreshold parameter. */
#define DL_SDFM_GET_HIGH_THRESHOLD_BOTH(C1, C2) \
    ((((uint32_t)(DL_SDFM_GET_HIGH_THRESHOLD(C2))) << 16U) | ((uint32_t)(DL_SDFM_GET_HIGH_THRESHOLD(C1))))

/** \brief Macro to combine high threshold and low threshold values. */
#define DL_SDFM_THRESHOLD(H, L) ((((uint32_t)(H)) << 16U) | (L))

/** \brief Macro to convert comparator over sampling ratio to acceptable bit location. */
#define DL_SDFM_SET_OSR(X) (((X) - 1U) << 8U)

/** \brief Macro to convert the data shift bit values to acceptable bit location. */
#define DL_SDFM_SHIFT_VALUE(X) ((X) << 2U)

/** \brief Macro to set the FIFO level to acceptable bit location. */
#define DL_SDFM_SET_FIFO_LEVEL(X) ((X) << 7U)

/** \brief Macro to set and enable the zero cross threshold value. */
#define DL_SDFM_SET_ZERO_CROSS_THRESH_VALUE(X) (0x8000U | (X))

/** \brief Macro to disable filter. */
#define DL_SDFM_FILTER_DISABLE (0x0U)

/** \brief Macro to enable filter. */
#define DL_SDFM_FILTER_ENABLE (0x2U)

/** \brief Get filter oversampling ratio. */
#define DL_SDFM_GET_OSR(C) ((C) >> 8U)

/** \brief Get the filter type. */
#define DL_SDFM_GET_FILTER_TYPE(C) ((C) & 0x30U)

/** \brief Get the filter number. */
#define DL_SDFM_GET_FILTER_NUMBER(C) ((C) & 0x3U)

/** \brief Get the zero-crossing high threshold. */
#define DL_SDFM_GET_ZHIGH_THRESHOLD(C) ((C) & 0x7FFFU)

/** \brief Zero-crossing high threshold mask. */
#define DL_SDFM_ZHIGH_ENABLE_MASK (0x8000U)

/** \brief Get data shift value. */
#define DL_SDFM_GET_SHIFT_VALUE(C) (((C) >> 2U) & 0x1FU)

/** \brief SD filter offset. */
#define DL_SDFM_SDFIL_OFFSET (SDFM_SDCTLPARM2 - SDFM_SDCTLPARM1)

/** \brief Event Digital filter offset. */
#define DL_SDFM_DIGFIL_OFFSET (SDFM_SDCOMP2CTL - SDFM_SDCOMP1CTL)

/** \brief Offset between high threshold 1 & 2 registers. */
#define DL_SDFM_SDFLT1CMPHx_OFFSET (SDFM_SDFLT1CMPH2 - SDFM_SDFLT1CMPH1)

/** \brief Offset between low threshold 1 & 2 registers. */
#define DL_SDFM_SDFLT1CMPLx_OFFSET (SDFM_SDFLT1CMPL2 - SDFM_SDFLT1CMPL1)

/** \brief Maximum acceptable comparator filter oversampling ratio. */
#define DL_SDFM_MAX_COMP_FILTER_OSR (31U)

/** \brief Maximum acceptable data filter oversampling ratio. */
#define DL_SDFM_MAX_DATA_FILTER_OSR (255U)

/** \brief Maximum acceptable data shift value. */
#define DL_SDFM_MAX_DATA_SHIFT_VALUE (31U)

/** \brief Maximum acceptable FIFO interrupt level. */
#define DL_SDFM_MAX_FIFO_LEVEL (16U)

/** \brief Mask of all valid SDIFLG/SDIFLGCLR interrupt flag bits. */
#define DL_SDFM_ALL_INTERRUPT_FLAGS_MASK                                                                             \
    (DL_SDFM_FILTER_1_HIGH_THRESHOLD_FLAG | DL_SDFM_FILTER_1_LOW_THRESHOLD_FLAG |                                    \
     DL_SDFM_FILTER_2_HIGH_THRESHOLD_FLAG | DL_SDFM_FILTER_2_LOW_THRESHOLD_FLAG |                                    \
     DL_SDFM_FILTER_3_HIGH_THRESHOLD_FLAG | DL_SDFM_FILTER_3_LOW_THRESHOLD_FLAG |                                    \
     DL_SDFM_FILTER_4_HIGH_THRESHOLD_FLAG | DL_SDFM_FILTER_4_LOW_THRESHOLD_FLAG | DL_SDFM_FILTER_1_MOD_FAILED_FLAG | \
     DL_SDFM_FILTER_2_MOD_FAILED_FLAG | DL_SDFM_FILTER_3_MOD_FAILED_FLAG | DL_SDFM_FILTER_4_MOD_FAILED_FLAG |        \
     DL_SDFM_FILTER_1_NEW_DATA_FLAG | DL_SDFM_FILTER_2_NEW_DATA_FLAG | DL_SDFM_FILTER_3_NEW_DATA_FLAG |              \
     DL_SDFM_FILTER_4_NEW_DATA_FLAG | DL_SDFM_FILTER_1_FIFO_OVERFLOW_FLAG | DL_SDFM_FILTER_2_FIFO_OVERFLOW_FLAG |    \
     DL_SDFM_FILTER_3_FIFO_OVERFLOW_FLAG | DL_SDFM_FILTER_4_FIFO_OVERFLOW_FLAG |                                     \
     DL_SDFM_FILTER_1_FIFO_INTERRUPT_FLAG | DL_SDFM_FILTER_2_FIFO_INTERRUPT_FLAG |                                   \
     DL_SDFM_FILTER_3_FIFO_INTERRUPT_FLAG | DL_SDFM_FILTER_4_FIFO_INTERRUPT_FLAG | DL_SDFM_MAIN_INTERRUPT_FLAG)

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */

/**
 * \brief SDFM Filter Number.
 */
typedef enum
{
    /** \brief Digital filter 1 */
    DL_SDFM_FILTER_1 = 0U,
    /** \brief Digital filter 2 */
    DL_SDFM_FILTER_2 = 1U,
    /** \brief Digital filter 3 */
    DL_SDFM_FILTER_3 = 2U,
    /** \brief Digital filter 4 */
    DL_SDFM_FILTER_4 = 3U,
} DL_SDFM_FILTER_NUMBER;

/**
 * \brief SDFM Filter Type.
 */
typedef enum
{
    /** \brief Digital filter with SincFast structure */
    DL_SDFM_FILTER_SINC_FAST = 0x00U,
    /** \brief Digital filter with Sinc1 structure */
    DL_SDFM_FILTER_SINC_1    = 0x10U,
    /** \brief Digital filter with Sinc3 structure */
    DL_SDFM_FILTER_SINC_2    = 0x20U,
    /** \brief Digital filter with Sinc4 structure */
    DL_SDFM_FILTER_SINC_3    = 0x30U,
} DL_SDFM_FILTER_TYPE;

/**
 * \brief SDFM Modulator Clock Mode.
 */
typedef enum
{
    /** \brief Modulator clock is identical to the data rate */
    DL_SDFM_MODULATOR_CLK_EQUAL_DATA_RATE = 0U,
} DL_SDFM_MODULATOR_CLOCK_MODE;

/**
 * \brief SDFM Output Data Format.
 */
typedef enum
{
    /** \brief Filter output is in 16 bits 2's complement format */
    DL_SDFM_DATA_FORMAT_16_BIT = 0U,
    /** \brief Filter output is in 32 bits 2's complement format */
    DL_SDFM_DATA_FORMAT_32_BIT = 1U,
} DL_SDFM_OUTPUT_DATA_FORMAT;

/**
 * \brief SDFM Clock Source.
 */
typedef enum
{
    /** \brief Source is respective channel clock */
    DL_SDFM_CHANNEL_CLK = 0U,
    /** \brief Source is SD1 channel clock */
    DL_SDFM_SD1_CLK     = 1U,
} DL_SDFM_CLOCK_SOURCE;

/**
 * \brief SDFM FIFO Clear Sync Mode.
 */
typedef enum
{
    /** \brief SDFM FIFO buffer is not cleared on Sync signal */
    DL_SDFM_FIFO_NOT_CLEARED_ON_SYNC = 0U,
    /** \brief SDFM FIFO buffer is cleared on Sync signal */
    DL_SDFM_FIFO_CLEARED_ON_SYNC     = 1U,
} DL_SDFM_FIFO_CLEAR_SYNC_MODE;

/**
 * \brief SDFM Output Threshold Status.
 */
typedef enum
{
    /** \brief SDFM output is within threshold */
    DL_SDFM_OUTPUT_THRESHOLD_STATUS_WITHIN_THRESHOLD = 0U,
    /** \brief SDFM output is above threshold */
    DL_SDFM_OUTPUT_THRESHOLD_STATUS_ABOVE_THRESHOLD  = 1U,
    /** \brief SDFM output is below threshold */
    DL_SDFM_OUTPUT_THRESHOLD_STATUS_BELOW_THRESHOLD  = 2U,
} DL_SDFM_OUTPUT_THRESHOLD_STATUS;

/**
 * \brief SDFM Comparator Event Number.
 */
typedef enum
{
    /** \brief Selects CEVT1 */
    DL_SDFM_COMP_EVENT_1 = 0U,
    /** \brief Selects CEVT2 */
    DL_SDFM_COMP_EVENT_2 = 2U,
} DL_SDFM_COMP_EVENT_NUMBER;

/**
 * \brief SDFM Comparator Event Source.
 */
typedef enum
{
    /** \brief COMPH1 event is the source */
    DL_SDFM_COMP_EVENT_SRC_COMPH1    = 0U,
    /** \brief Either of COMPH1 or COMPL1 event can be the source */
    DL_SDFM_COMP_EVENT_SRC_COMPH1_L1 = 1U,
    /** \brief COMPH2 event is the source */
    DL_SDFM_COMP_EVENT_SRC_COMPH2    = 2U,
    /** \brief Either of COMPH2 or COMPL2 event can be the source */
    DL_SDFM_COMP_EVENT_SRC_COMPH2_L2 = 3U,
    /** \brief COMPL1 event is the source */
    DL_SDFM_COMP_EVENT_SRC_COMPL1    = 0U,
    /** \brief COMPL2 event is the source */
    DL_SDFM_COMP_EVENT_SRC_COMPL2    = 2U,
} DL_SDFM_COMP_EVENT_SOURCE;

/**
 * \brief SDFM Comparator Event High Source.
 */
typedef enum
{
    /** \brief Comparator event high source is unfiltered event */
    DL_SDFM_COMPHOUT_SOURCE_COMPHIN = 0x0U,
    /** \brief Comparator event high source is filtered event */
    DL_SDFM_COMPHOUT_SOURCE_FILTER  = 0x8U,
} DL_SDFM_COMP_EVENT_HIGH_SOURCE;

/**
 * \brief SDFM Comparator Event Low Source.
 */
typedef enum
{
    /** \brief Comparator event low source is unfiltered event */
    DL_SDFM_COMPLOUT_SOURCE_COMPLIN = 0x000U,
    /** \brief Comparator event low source is filtered event */
    DL_SDFM_COMPLOUT_SOURCE_FILTER  = 0x800U,
} DL_SDFM_COMP_EVENT_LOW_SOURCE;

/**
 * \brief SDFM PWM Sync Source.
 */
typedef enum
{
    /** \brief SDFM sync source is MCPWM0 SOCA */
    DL_SDFM_SYNC_MCPWM0_SOCA   = 0U,
    /** \brief SDFM sync source is MCPWM0 SOCB */
    DL_SDFM_SYNC_MCPWM0_SOCB   = 1U,
    /** \brief SDFM sync source is MCPWM0 SOCC */
    DL_SDFM_SYNC_MCPWM0_SOCC   = 2U,
    /** \brief SDFM sync source is MCPWM0 SOCD */
    DL_SDFM_SYNC_MCPWM0_SOCD   = 3U,
    /** \brief SDFM sync source is MCPWM1 SOCA */
    DL_SDFM_SYNC_MCPWM1_SOCA   = 4U,
    /** \brief SDFM sync source is MCPWM1 SOCB */
    DL_SDFM_SYNC_MCPWM1_SOCB   = 5U,
    /** \brief SDFM sync source is MCPWM1 SOCC */
    DL_SDFM_SYNC_MCPWM1_SOCC   = 6U,
    /** \brief SDFM sync source is MCPWM1 SOCD */
    DL_SDFM_SYNC_MCPWM1_SOCD   = 7U,
    /** \brief SDFM sync source is MCPWM2 SOCA */
    DL_SDFM_SYNC_MCPWM2_SOCA   = 8U,
    /** \brief SDFM sync source is MCPWM2 SOCB */
    DL_SDFM_SYNC_MCPWM2_SOCB   = 9U,
    /** \brief SDFM sync source is MCPWM2 SOCC */
    DL_SDFM_SYNC_MCPWM2_SOCC   = 10U,
    /** \brief SDFM sync source is MCPWM2 SOCD */
    DL_SDFM_SYNC_MCPWM2_SOCD   = 11U,
    /** \brief SDFM sync source is EPWM0 SOCA */
    DL_SDFM_SYNC_EPWM0_SOCA    = 20U,
    /** \brief SDFM sync source is EPWM0 SOCB */
    DL_SDFM_SYNC_EPWM0_SOCB    = 21U,
    /** \brief SDFM sync source is EPWM1 SOCA */
    DL_SDFM_SYNC_EPWM1_SOCA    = 24U,
    /** \brief SDFM sync source is EPWM1 SOCB */
    DL_SDFM_SYNC_EPWM1_SOCB    = 25U,
    /** \brief SDFM sync source is EPWM2 SOCA */
    DL_SDFM_SYNC_EPWM2_SOCA    = 28U,
    /** \brief SDFM sync source is EPWM2 SOCB */
    DL_SDFM_SYNC_EPWM2_SOCB    = 29U,
    /** \brief SDFM sync source is EPWM3 SOCA */
    DL_SDFM_SYNC_EPWM3_SOCA    = 32U,
    /** \brief SDFM sync source is EPWM3 SOCB */
    DL_SDFM_SYNC_EPWM3_SOCB    = 33U,
    /** \brief SDFM sync source is EPWM4 SOCA */
    DL_SDFM_SYNC_EPWM4_SOCA    = 36U,
    /** \brief SDFM sync source is EPWM4 SOCB */
    DL_SDFM_SYNC_EPWM4_SOCB    = 37U,
    /** \brief SDFM sync source is EPWM5 SOCA */
    DL_SDFM_SYNC_EPWM5_SOCA    = 40U,
    /** \brief SDFM sync source is EPWM5 SOCB */
    DL_SDFM_SYNC_EPWM5_SOCB    = 41U,
    /** \brief SDFM sync source is EPWM5 CTR=CMP (SDSYNC1/SDSYNC2 use CMPC, SDSYNC3/SDSYNC4 use CMPD) */
    DL_SDFM_SYNC_EPWM5_CTR_CMP = 63U,
} DL_SDFM_PWM_SYNC_SOURCE;

/**
 * \brief SDFM Wait For Sync Clear Mode.
 */
typedef enum
{
    /** \brief Wait for sync cleared using software */
    DL_SDFM_MANUAL_CLEAR_WAIT_FOR_SYNC = 0U,
    /** \brief Wait for sync cleared automatically */
    DL_SDFM_AUTO_CLEAR_WAIT_FOR_SYNC   = 1U,
} DL_SDFM_WAIT_FOR_SYNC_CLEAR_MODE;

/**
 * \brief SDFM Data Ready Interrupt Source.
 */
typedef enum
{
    /** \brief Data ready interrupt source is direct (non-FIFO) */
    DL_SDFM_DATA_READY_SOURCE_DIRECT = 0U,
    /** \brief Data ready interrupt source is FIFO */
    DL_SDFM_DATA_READY_SOURCE_FIFO   = 1U,
} DL_SDFM_DATA_READY_INTERRUPT_SOURCE;

/**
 * \brief Comparator event filter configuration structure.
 *
 * Values that can be passed to DL_SDFM_configCompEventLowFilter() & DL_SDFM_configCompEventHighFilter().
 */
typedef struct
{
    uint16_t sampleWindow; /**< Sample window size */
    uint16_t threshold;    /**< Majority voting threshold */
    uint16_t clkPrescale;  /**< Sample clock pre-scale */
} DL_SDFM_CompEventFilterConfig;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/**
 * \brief Enable filter.
 *
 * This function enables the filter specified by the filterNumber variable.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 */
__STATIC_INLINE void DL_SDFM_enableFilter(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDDFPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Set the FEN bit */
    DL_Common_reg16SetBits(regPtr, SDFM_SDDFPARM1_FEN_MASK);
}

/**
 * \brief Disable filter.
 *
 * This function disables the filter specified by the filterNumber variable.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 */
__STATIC_INLINE void DL_SDFM_disableFilter(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDDFPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Clear the FEN bit */
    DL_Common_reg16ClearBits(regPtr, SDFM_SDDFPARM1_FEN_MASK);
}

/**
 * \brief Enable external reset.
 *
 * This function enables data filter to be reset by an external source (PWM compare output).
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 */
__STATIC_INLINE void DL_SDFM_enableExternalReset(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDDFPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Set the SDSYNCEN bit */
    DL_Common_reg16SetBits(regPtr, SDFM_SDDFPARM1_SDSYNCEN_MASK);
}

/**
 * \brief Disable external reset.
 *
 * This function disables data filter from being reset by an external source (PWM compare output).
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 */
__STATIC_INLINE void DL_SDFM_disableExternalReset(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDDFPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Clear the SDSYNCEN bit */
    DL_Common_reg16ClearBits(regPtr, SDFM_SDDFPARM1_SDSYNCEN_MASK);
}

/**
 * \brief Set filter type.
 *
 * This function sets the filter type or structure for the data filter.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] filterType is the filter type or structure.
 */
__STATIC_INLINE void DL_SDFM_setFilterType(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                           DL_SDFM_FILTER_TYPE filterType)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDDFPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Write to SST bits. filterType enum values are pre-shifted left by 4 (0x00/0x10/0x20/0x30),
     * so shift by (SST_OFS - 4) = 6 here to land the 2-bit code in the SST field, not by SST_OFS
     * directly (which would double-shift it out of the field). */
    DL_Common_reg16FldInsert(regPtr, (uint16_t)filterType, 6U, SDFM_SDDFPARM1_SST_MASK);
}

/**
 * \brief Set data filter over sampling ratio.
 *
 * This function sets the filter oversampling ratio for the filter specified by the filterNumber variable. Valid values
 * for overSamplingRatio are 0 to DL_SDFM_MAX_DATA_FILTER_OSR inclusive. The actual oversampling ratio will be this
 * value plus one.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] overSamplingRatio is the data filter over sampling ratio.
 *              Valid values are 0 to DL_SDFM_MAX_DATA_FILTER_OSR inclusive.
 */
__STATIC_INLINE void DL_SDFM_setFilterOverSamplingRatio(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                                        uint16_t overSamplingRatio)
{
    ASSERT(overSamplingRatio <= DL_SDFM_MAX_DATA_FILTER_OSR);

    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDDFPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Write to DOSR bits */
    DL_Common_reg16FldInsert(regPtr, overSamplingRatio, SDFM_SDDFPARM1_DOSR_OFS, SDFM_SDDFPARM1_DOSR_MASK);
}

/**
 * \brief Set modulator clock mode.
 *
 * This function sets the modulator clock mode and enables data and clock synchronizers for the specified filter.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] clockMode is the modulator clock mode.
 */
__STATIC_INLINE void DL_SDFM_setupModulatorClock(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                                 DL_SDFM_MODULATOR_CLOCK_MODE clockMode)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCTLPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Write to MOD bits */
    DL_Common_reg16FldInsert(regPtr, (uint16_t)clockMode, SDFM_SDCTLPARM1_MOD_OFS, SDFM_SDCTLPARM1_MOD_MASK);
    /* Enable data and clock synchronizer */
    DL_Common_reg16SetBits(regPtr, (DL_SDFM_CLOCK_SYNCHRONIZER | DL_SDFM_DATA_SYNCHRONIZER));
}

/**
 * \brief Set the output data format.
 *
 * This function sets the output data format for the filter specified by filterNumber.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] dataFormat is the output data format.
 */
__STATIC_INLINE void DL_SDFM_setOutputDataFormat(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                                 DL_SDFM_OUTPUT_DATA_FORMAT dataFormat)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDDPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Write to DR bit */
    DL_Common_reg16FldInsert(regPtr, (uint16_t)dataFormat, SDFM_SDDPARM1_DR_OFS, SDFM_SDDPARM1_DR_MASK);
}

/**
 * \brief Set data shift value.
 *
 * This function sets the shift value for the 16 bit 2's complement data format. The valid maximum value for shiftValue
 * is DL_SDFM_MAX_DATA_SHIFT_VALUE. Use this function with 16 bit 2's complement data format only.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] shiftValue is the data shift value.
 *              Valid values are 0 to DL_SDFM_MAX_DATA_SHIFT_VALUE.
 */
__STATIC_INLINE void DL_SDFM_setDataShiftValue(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                               uint16_t shiftValue)
{
    ASSERT(shiftValue <= DL_SDFM_MAX_DATA_SHIFT_VALUE);

    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDDPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Write to SH bit */
    DL_Common_reg16FldInsert(regPtr, shiftValue, SDFM_SDDPARM1_SH_OFS, SDFM_SDDPARM1_SH_MASK);
}

/**
 * \brief Selects clock source for SDFM channels.
 *
 * This function selects the clock for SDFM module filter channels.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] clkSource is the clock source.
 */
__STATIC_INLINE void DL_SDFM_selectClockSource(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                               DL_SDFM_CLOCK_SOURCE clkSource)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCTLPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Select SDFM clock source. */
    DL_Common_reg16FldInsert(regPtr, (uint16_t)clkSource, SDFM_SDCTLPARM1_SDCLKSEL_OFS, SDFM_SDCTLPARM1_SDCLKSEL_MASK);
}

/**
 * \brief Enables Input Synchronizer.
 *
 * This function enables either data or clock or both synchronizer.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] syncConfig defines which synchronizer to be enabled.
 */
__STATIC_INLINE void DL_SDFM_enableSynchronizer(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                                uint16_t syncConfig)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCTLPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Enable synchronizer(s). */
    DL_Common_reg16SetBits(regPtr, syncConfig);
}

/**
 * \brief Disables Input Synchronizer.
 *
 * This function disables either data or clock or both synchronizer.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] syncConfig defines which synchronizer to be disabled.
 */
__STATIC_INLINE void DL_SDFM_disableSynchronizer(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                                 uint16_t syncConfig)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCTLPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Disable synchronizer(s). */
    DL_Common_reg16ClearBits(regPtr, syncConfig);
}

/**
 * \brief Enable FIFO buffer.
 *
 * This function enables the filter FIFO buffer specified by the filterNumber variable.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 */
__STATIC_INLINE void DL_SDFM_enableFIFOBuffer(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDFIFOCTL1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Set the FFEN bit */
    DL_Common_reg16SetBits(regPtr, SDFM_SDFIFOCTL1_FFEN_MASK);
}

/**
 * \brief Disable FIFO buffer.
 *
 * This function disables the filter FIFO buffer specified by the filterNumber variable.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 */
__STATIC_INLINE void DL_SDFM_disableFIFOBuffer(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDFIFOCTL1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Clear the FFEN bit */
    DL_Common_reg16ClearBits(regPtr, SDFM_SDFIFOCTL1_FFEN_MASK);
}

/**
 * \brief Set the FIFO interrupt level.
 *
 * This function sets the FIFO interrupt level. Interrupt is generated when the FIFO buffer word count gets to or
 * exceeds the value of fifoLevel. Maximum value for fifoLevel is DL_SDFM_MAX_FIFO_LEVEL.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] fifoLevel is the FIFO interrupt level.
 *              Valid values are 0 to DL_SDFM_MAX_FIFO_LEVEL.
 */
__STATIC_INLINE void DL_SDFM_setFIFOInterruptLevel(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                                   uint16_t fifoLevel)
{
    ASSERT(fifoLevel <= DL_SDFM_MAX_FIFO_LEVEL);

    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDFIFOCTL1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Write to SDFFIL bit */
    DL_Common_reg16FldInsert(regPtr, fifoLevel, SDFM_SDFIFOCTL1_SDFFIL_OFS, SDFM_SDFIFOCTL1_SDFFIL_MASK);
}

/**
 * \brief Return the FIFO data count.
 *
 * This function returns the FIFO data count.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 *
 * \return Returns the number of data words available in FIFO buffer.
 */
__STATIC_INLINE uint16_t DL_SDFM_getFIFODataCount(const SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDFIFOCTL1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Read SDFFST */
    return (DL_Common_reg16FldExtract(regPtr, SDFM_SDFIFOCTL1_SDFFST_OFS, SDFM_SDFIFOCTL1_SDFFST_MASK));
}

/**
 * \brief Return the FIFO data.
 *
 * This function returns the latest FIFO data. Discard the upper 16 bits if the output data format is 16bits.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 *
 * \return Returns the latest FIFO data.
 */
__STATIC_INLINE uint32_t DL_SDFM_getFIFOData(const SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    const volatile uint32_t *regPtr = (const volatile uint32_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDDATFIFO1 +
                                                                  ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Read SDDATFIFO */
    return (DL_Common_regRd32(regPtr));
}

/**
 * \brief Check if FIFO buffer is overflowed.
 *
 * This function returns the status of the FIFO buffer overflow for the given filter value.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 *
 * \return Returns true if FIFO buffer is overflowed, false if FIFO buffer is not overflowed.
 */
__STATIC_INLINE bool DL_SDFM_getFIFOOverflowStatus(const SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    /* Read SDIFLG SDFFOVF1, SDFFOVF2, SDFFOVF3 OR SDFFOVF4 bits */
    return (DL_Common_reg32CheckBit(&(sdfmHwRegsPtr->SDIFLG), ((uint32_t)filterNumber + SDFM_SDIFLG_SDFFOVF1_OFS)));
}

/**
 * \brief Check FIFO buffer interrupt status.
 *
 * This function returns the status of the FIFO buffer interrupt for the given filter.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 *
 * \return Returns true if FIFO buffer interrupt has occurred, false if FIFO buffer interrupt has not occurred.
 */
__STATIC_INLINE bool DL_SDFM_getFIFOISRStatus(const SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    /* Read SDIFLG SDFFINT1, SDFFINT2, SDFFINT3 OR SDFFINT4 bits */
    return (DL_Common_reg32CheckBit(&(sdfmHwRegsPtr->SDIFLG), ((uint32_t)filterNumber + SDFM_SDIFLG_SDFFINT1_OFS)));
}

/**
 * \brief Set FIFO clear on sync mode.
 *
 * This function sets the FIFO clear mode for the specified filter when a sync happens depending on the value of
 * fifoClearSyncMode.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] fifoClearSyncMode is the FIFO clear on sync mode.
 */
__STATIC_INLINE void DL_SDFM_setFIFOClearOnSyncMode(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                                    DL_SDFM_FIFO_CLEAR_SYNC_MODE fifoClearSyncMode)
{
    volatile uint16_t *regPtr =
        (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDSYNC1 + ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Write to FFSYNCCLREN bit */
    DL_Common_reg16FldInsert(regPtr, (uint16_t)fifoClearSyncMode, SDFM_SDSYNC1_FFSYNCCLREN_OFS,
                             SDFM_SDSYNC1_FFSYNCCLREN_MASK);
}

/**
 * \brief Enable Comparator.
 *
 * This function enables the Comparator for the selected filter.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 */
__STATIC_INLINE void DL_SDFM_enableComparator(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Set CEN bit */
    DL_Common_reg16SetBits(regPtr, SDFM_SDCPARM1_CEN_MASK);
}

/**
 * \brief Disable Comparator.
 *
 * This function disables the Comparator for the selected filter.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 */
__STATIC_INLINE void DL_SDFM_disableComparator(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Clear CEN bit */
    DL_Common_reg16ClearBits(regPtr, SDFM_SDCPARM1_CEN_MASK);
}

/**
 * \brief Set the comparator filter type.
 *
 * This function sets the Comparator filter type or structure for the selected filter number.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] filterType is the comparator filter type or structure.
 */
__STATIC_INLINE void DL_SDFM_setComparatorFilterType(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                                     DL_SDFM_FILTER_TYPE filterType)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Write to CS1_CS0 bits. filterType enum values are pre-shifted left by 4, so shift by
     * (CS1_CS0_OFS - 4) = 3 here — see setFilterType() for the same compensation rationale. */
    DL_Common_reg16FldInsert(regPtr, (uint16_t)filterType, 3U, SDFM_SDCPARM1_CS1_CS0_MASK);
}

/**
 * \brief Set Comparator filter over sampling ratio.
 *
 * This function sets the comparator filter oversampling ratio for the filter specified by the filterNumber. Valid
 * values for overSamplingRatio are 0 to DL_SDFM_MAX_COMP_FILTER_OSR inclusive. The actual oversampling ratio will be
 * this value plus one.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] overSamplingRatio is the comparator filter over sampling ratio.
 *              Valid values are 0 to DL_SDFM_MAX_COMP_FILTER_OSR inclusive.
 */
__STATIC_INLINE void DL_SDFM_setCompFilterOverSamplingRatio(SDFM_Regs            *sdfmHwRegsPtr,
                                                            DL_SDFM_FILTER_NUMBER filterNumber,
                                                            uint16_t              overSamplingRatio)
{
    ASSERT(overSamplingRatio <= DL_SDFM_MAX_COMP_FILTER_OSR);

    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Write to COSR bits */
    DL_Common_reg16FldInsert(regPtr, overSamplingRatio, SDFM_SDCPARM1_COSR_OFS, SDFM_SDCPARM1_COSR_MASK);
}

/**
 * \brief Set Filter output high-level threshold.
 *
 * This function sets the unsigned high-level threshold value for the Comparator filter output. The param highThreshold
 * takes both high threshold 1 & 2 values. The upper 16-bits represent the high threshold 2 value while lower 16-bits
 * represent the threshold 1 values.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] highThreshold is the high-level threshold 1 & 2.
 */
__STATIC_INLINE void DL_SDFM_setCompFilterHighThreshold(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                                        uint32_t highThreshold)
{
    ASSERT(((uint16_t)highThreshold <= SDFM_SDFLT1CMPH1_HLT_MASK) &&
           ((uint16_t)(highThreshold >> 16U) <= SDFM_SDFLT1CMPH2_HLT2_MASK));

    volatile uint16_t *regPtr1 = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDFLT1CMPH1 +
                                                       ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    volatile uint16_t *regPtr2 = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDFLT1CMPH2 +
                                                       ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Write to HLT bit */
    DL_Common_reg16FldInsert(regPtr1, (uint16_t)highThreshold, SDFM_SDFLT1CMPH1_HLT_OFS, SDFM_SDFLT1CMPH1_HLT_MASK);
    DL_Common_reg16FldInsert(regPtr2, (uint16_t)(highThreshold >> 16U), SDFM_SDFLT1CMPH2_HLT2_OFS,
                             SDFM_SDFLT1CMPH2_HLT2_MASK);
}

/**
 * \brief Set Filter output low-level threshold.
 *
 * This function sets the unsigned low-level threshold value for the Comparator filter output. The param lowThreshold
 * takes both low threshold 1 & 2 values. The upper 16-bits represent the low threshold 2 value while lower 16-bits
 * represent the threshold 1 values.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] lowThreshold is the low-level threshold.
 */
__STATIC_INLINE void DL_SDFM_setCompFilterLowThreshold(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                                       uint32_t lowThreshold)
{
    ASSERT(((uint16_t)lowThreshold <= SDFM_SDFLT1CMPL1_LLT_MASK) &&
           ((uint16_t)(lowThreshold >> 16U) <= SDFM_SDFLT1CMPL2_LLT2_MASK));

    volatile uint16_t *regPtr1 = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDFLT1CMPL1 +
                                                       ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    volatile uint16_t *regPtr2 = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDFLT1CMPL2 +
                                                       ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Write to LLT bit. */
    DL_Common_reg16FldInsert(regPtr1, (uint16_t)lowThreshold, SDFM_SDFLT1CMPL1_LLT_OFS, SDFM_SDFLT1CMPL1_LLT_MASK);
    DL_Common_reg16FldInsert(regPtr2, (uint16_t)(lowThreshold >> 16U), SDFM_SDFLT1CMPL2_LLT2_OFS,
                             SDFM_SDFLT1CMPL2_LLT2_MASK);
}

/**
 * \brief Set Filter output zero-cross threshold.
 *
 * This function sets the unsigned zero-cross threshold value for the Comparator filter output.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] zeroCrossThreshold is the zero-cross threshold.
 */
__STATIC_INLINE void DL_SDFM_setCompFilterZeroCrossThreshold(SDFM_Regs            *sdfmHwRegsPtr,
                                                             DL_SDFM_FILTER_NUMBER filterNumber,
                                                             uint16_t              zeroCrossThreshold)
{
    ASSERT(zeroCrossThreshold < SDFM_SDFLT1CMPHZ_HLTZ_MASK);

    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDFLT1CMPHZ +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Write to ZCT bit */
    DL_Common_reg16FldInsert(regPtr, zeroCrossThreshold, SDFM_SDFLT1CMPHZ_HLTZ_OFS, SDFM_SDFLT1CMPHZ_HLTZ_MASK);
}

/**
 * \brief Selects Comparator Event Source.
 *
 * This function selects the comparator event source for a given filter and event number.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] compEventNum is the event number.
 * \param[in] compEventSource is the event source.
 */
__STATIC_INLINE void DL_SDFM_selectCompEventSource(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                                   DL_SDFM_COMP_EVENT_NUMBER compEventNum,
                                                   DL_SDFM_COMP_EVENT_SOURCE compEventSource)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    uint16_t shift = (compEventNum == DL_SDFM_COMP_EVENT_1) ? SDFM_SDCPARM1_CEVT1SEL_OFS : SDFM_SDCPARM1_CEVT2SEL_OFS;
    uint16_t mask  = (compEventNum == DL_SDFM_COMP_EVENT_1) ? SDFM_SDCPARM1_CEVT1SEL_MASK : SDFM_SDCPARM1_CEVT2SEL_MASK;

    /* Select source for selected comparator event */
    DL_Common_reg16FldInsert(regPtr, (uint16_t)compEventSource, shift, mask);
}

/**
 * \brief Selects comparator event high source.
 *
 * This function selects the source for comparator event high.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] source is the comparator event high source.
 */
__STATIC_INLINE void DL_SDFM_selectCompEventHighSource(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                                       DL_SDFM_COMP_EVENT_HIGH_SOURCE source)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCOMP1CTL +
                                                      ((uint32_t)filterNumber * DL_SDFM_DIGFIL_OFFSET));
    /* Set COMPHOUT source. source enum values (0x0/0x8) are already pre-shifted to their final
     * bit position within CEVT1DIGFILTSEL, so the insert shift is 0 here, not CEVT1DIGFILTSEL_OFS
     * (which would double-shift the value out of the field). */
    DL_Common_reg16FldInsert(regPtr, (uint16_t)source, 0U, SDFM_SDCOMP1CTL_CEVT1DIGFILTSEL_MASK);
}

/**
 * \brief Selects comparator event low source.
 *
 * This function selects the source for comparator event low.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] source is the comparator event low source.
 */
__STATIC_INLINE void DL_SDFM_selectCompEventLowSource(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                                      DL_SDFM_COMP_EVENT_LOW_SOURCE source)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCOMP1CTL +
                                                      ((uint32_t)filterNumber * DL_SDFM_DIGFIL_OFFSET));
    /* Set COMPLOUT source. source enum values (0x000/0x800) are already pre-shifted to their
     * final bit position within CEVT2DIGFILTSEL, so the insert shift is 0 here — see
     * selectCompEventHighSource() for the same rationale. */
    DL_Common_reg16FldInsert(regPtr, (uint16_t)source, 0U, SDFM_SDCOMP1CTL_CEVT2DIGFILTSEL_MASK);
}

/**
 * \brief Initializes Comparator Event Low Filter.
 *
 * This function initializes Comparator Event Low Filter.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 */
__STATIC_INLINE void DL_SDFM_initCompEventLowFilter(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCOMP1EVT2FLTCTL +
                                                      ((uint32_t)filterNumber * DL_SDFM_DIGFIL_OFFSET));
    /* Initialize comparator event low filter. */
    DL_Common_reg16SetBits(regPtr, (uint16_t)SDFM_SDCOMP1EVT2FLTCTL_FILINIT_MASK);
}

/**
 * \brief Initializes Comparator Event High Filter.
 *
 * This function initializes Comparator Event High Filter.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 */
__STATIC_INLINE void DL_SDFM_initCompEventHighFilter(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCOMP1EVT1FLTCTL +
                                                      ((uint32_t)filterNumber * DL_SDFM_DIGFIL_OFFSET));
    /* Initialize comparator event high filter. */
    DL_Common_reg16SetBits(regPtr, (uint16_t)SDFM_SDCOMP1EVT1FLTCTL_FILINIT_MASK);
}

/**
 * \brief Lock Comparator Event Filter Configurations.
 *
 * This function locks the comparator event filter configurations.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] lockConfig defines the configurations to be locked.
 */
__STATIC_INLINE void DL_SDFM_lockCompEventFilterConfig(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                                       uint16_t lockConfig)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCOMP1LOCK +
                                                      ((uint32_t)filterNumber * DL_SDFM_DIGFIL_OFFSET));
    /* Lock comparator event filter related configurations. */
    DL_Common_reg16SetBits(regPtr, lockConfig);
}

/**
 * \brief Enable zero crossing detection.
 *
 * This function enables zero crossing detection.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 */
__STATIC_INLINE void DL_SDFM_enableZeroCrossEdgeDetect(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Set HZEN bit */
    DL_Common_reg16SetBits(regPtr, SDFM_SDCPARM1_HZEN_MASK);
}

/**
 * \brief Disable zero crossing detection.
 *
 * This function disables zero crossing detection.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 */
__STATIC_INLINE void DL_SDFM_disableZeroCrossEdgeDetect(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCPARM1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Clear HZEN bit */
    DL_Common_reg16ClearBits(regPtr, SDFM_SDCPARM1_HZEN_MASK);
}

/**
 * \brief Return the Zero Cross Trip status.
 *
 * This function returns the Zero Cross Trip status for the filter specified by filterNumber variable.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 *
 * \return true if Comparator filter output >= High-level threshold (Z) false if Comparator filter output < High-level
 * threshold (Z).
 */
__STATIC_INLINE bool DL_SDFM_getZeroCrossTripStatus(const SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    return (DL_Common_reg16CheckBit(&(sdfmHwRegsPtr->SDSTATUS), (uint16_t)filterNumber));
}

/**
 * \brief Clear the Zero Cross Trip status.
 *
 * This function clears the Zero Cross Trip status for the filter specified by filterNumber variable.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 */
__STATIC_INLINE void DL_SDFM_clearZeroCrossTripStatus(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    /* Set SDCTL bit for filterNumber */
    DL_Common_reg16SetBits(&(sdfmHwRegsPtr->SDCTL), ((uint16_t)1U << (uint16_t)filterNumber));
}

/**
 * \brief Enable SDFM interrupts.
 *
 * This function enables the low threshold, high threshold or modulator failure interrupt as determined by intFlags for
 * the filter specified by filterNumber.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] intFlags is the interrupt source.
 *              Valid values are SDFM_MODULATOR_FAILURE_INTERRUPT, SDFM_LOW_LEVEL_THRESHOLD_INTERRUPT,
 * SDFM_HIGH_LEVEL_THRESHOLD_INTERRUPT, SDFM_FIFO_INTERRUPT, SDFM_FIFO_OVERFLOW_INTERRUPT,
 * SDFM_DATA_FILTER_ACKNOWLEDGE_INTERRUPT.
 */
__STATIC_INLINE void DL_SDFM_enableInterrupt(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                             uint16_t intFlags)
{
    volatile uint16_t *regPtr1 = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCPARM1 +
                                                       ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    volatile uint16_t *regPtr2 = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDDFPARM1 +
                                                       ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    volatile uint16_t *regPtr3 = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDFIFOCTL1 +
                                                       ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Low, high threshold, Modulator failure */
    if ((intFlags & (DL_SDFM_MODULATOR_FAILURE_INTERRUPT | DL_SDFM_LOW_LEVEL_THRESHOLD_INTERRUPT |
                     DL_SDFM_HIGH_LEVEL_THRESHOLD_INTERRUPT)) != 0U)
    {
        DL_Common_reg16SetBits(
            regPtr1, (intFlags & (DL_SDFM_MODULATOR_FAILURE_INTERRUPT | DL_SDFM_LOW_LEVEL_THRESHOLD_INTERRUPT |
                                  DL_SDFM_HIGH_LEVEL_THRESHOLD_INTERRUPT)));
    }
    /* Data filter acknowledge interrupt */
    if ((intFlags & DL_SDFM_DATA_FILTER_ACKNOWLEDGE_INTERRUPT) != 0U)
    {
        DL_Common_reg16SetBits(regPtr2, SDFM_SDDFPARM1_AE_MASK);
    }
    /* FIFO, FIFO overflow interrupt */
    if ((intFlags & (DL_SDFM_FIFO_INTERRUPT | DL_SDFM_FIFO_OVERFLOW_INTERRUPT)) != 0U)
    {
        DL_Common_reg16SetBits(regPtr3, (intFlags & (DL_SDFM_FIFO_INTERRUPT | DL_SDFM_FIFO_OVERFLOW_INTERRUPT)));
    }
}

/**
 * \brief Disable SDFM interrupts.
 *
 * This function disables the low threshold, high threshold or modulator failure interrupt as determined by intFlags for
 * the filter specified by filterNumber.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] intFlags is the interrupt source.
 *              Valid values are SDFM_MODULATOR_FAILURE_INTERRUPT, SDFM_LOW_LEVEL_THRESHOLD_INTERRUPT,
 * SDFM_HIGH_LEVEL_THRESHOLD_INTERRUPT, SDFM_FIFO_INTERRUPT, SDFM_FIFO_OVERFLOW_INTERRUPT,
 * SDFM_DATA_FILTER_ACKNOWLEDGE_INTERRUPT.
 */
__STATIC_INLINE void DL_SDFM_disableInterrupt(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                              uint16_t intFlags)
{
    volatile uint16_t *regPtr1 = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCPARM1 +
                                                       ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    volatile uint16_t *regPtr2 = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDDFPARM1 +
                                                       ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    volatile uint16_t *regPtr3 = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDFIFOCTL1 +
                                                       ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Low, high threshold, modulator failure interrupts */
    if ((intFlags & (DL_SDFM_MODULATOR_FAILURE_INTERRUPT | DL_SDFM_LOW_LEVEL_THRESHOLD_INTERRUPT |
                     DL_SDFM_HIGH_LEVEL_THRESHOLD_INTERRUPT)) != 0U)
    {
        DL_Common_reg16ClearBits(
            regPtr1, (intFlags & (DL_SDFM_MODULATOR_FAILURE_INTERRUPT | DL_SDFM_LOW_LEVEL_THRESHOLD_INTERRUPT |
                                  DL_SDFM_HIGH_LEVEL_THRESHOLD_INTERRUPT)));
    }
    /* Data filter acknowledge interrupt */
    if ((intFlags & DL_SDFM_DATA_FILTER_ACKNOWLEDGE_INTERRUPT) != 0U)
    {
        DL_Common_reg16ClearBits(regPtr2, SDFM_SDDFPARM1_AE_MASK);
    }
    /* FIFO, FIFO overflow interrupt */
    if ((intFlags & (DL_SDFM_FIFO_INTERRUPT | DL_SDFM_FIFO_OVERFLOW_INTERRUPT)) != 0U)
    {
        DL_Common_reg16ClearBits(regPtr3, (intFlags & (DL_SDFM_FIFO_INTERRUPT | DL_SDFM_FIFO_OVERFLOW_INTERRUPT)));
    }
}

/**
 * \brief Enable main interrupt.
 *
 * This function enables the main SDFM interrupt.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 */
__STATIC_INLINE void DL_SDFM_enableMainInterrupt(SDFM_Regs *sdfmHwRegsPtr)
{
    /* Set SDCTL MIE bit */
    DL_Common_reg16SetBits(&(sdfmHwRegsPtr->SDCTL), SDFM_SDCTL_MIE_MASK);
}

/**
 * \brief Disable main interrupt.
 *
 * This function disables the main SDFM interrupt.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 */
__STATIC_INLINE void DL_SDFM_disableMainInterrupt(SDFM_Regs *sdfmHwRegsPtr)
{
    /* Clear SDCTL MIE bit */
    DL_Common_reg16ClearBits(&(sdfmHwRegsPtr->SDCTL), SDFM_SDCTL_MIE_MASK);
}

/**
 * \brief Clear pending flags.
 *
 * This function clears the specified pending interrupt flag.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] flag is the SDFM status flag.
 */
__STATIC_INLINE void DL_SDFM_clearInterruptFlag(SDFM_Regs *sdfmHwRegsPtr, uint32_t flag)
{
    ASSERT(((flag & ~DL_SDFM_ALL_INTERRUPT_FLAGS_MASK) == 0U) && (flag != 0U));

    /* Write to SDIFLGCLR register */
    DL_Common_regWr32(&(sdfmHwRegsPtr->SDIFLGCLR), flag);
}

/**
 * \brief Get pending interrupt.
 *
 * This function returns any pending interrupt status.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 *
 * \return Returns true if there is a pending interrupt, false if no interrupt is pending.
 */
__STATIC_INLINE bool DL_SDFM_getIsrStatus(const SDFM_Regs *sdfmHwRegsPtr)
{
    /* Read SDIFLG MIF */
    return (DL_Common_reg32CheckBit(&(sdfmHwRegsPtr->SDIFLG), SDFM_SDIFLG_MIF_OFS));
}

/**
 * \brief Get the filter data output.
 *
 * This function returns the latest data filter output. Depending on the filter data output format selected, the valid
 * value will be the lower 16 bits or the whole 32 bits of the returned value.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 *
 * \return Returns the latest data filter output.
 */
__STATIC_INLINE uint32_t DL_SDFM_getFilterData(const SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    const volatile uint32_t *regPtr = (const volatile uint32_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDDATA1 +
                                                                  ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Read SDDATA bits */
    return (DL_Common_regRd32(regPtr));
}

/**
 * \brief Return the Comparator sinc filter data.
 *
 * This function returns the Comparator sinc filter data output.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 *
 * \return Returns the Comparator sinc filter data output.
 */
__STATIC_INLINE uint16_t DL_SDFM_getComparatorSincData(const SDFM_Regs      *sdfmHwRegsPtr,
                                                       DL_SDFM_FILTER_NUMBER filterNumber)
{
    const volatile uint16_t *regPtr = (const volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCDATA1 +
                                                                  ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Read SDCDATA */
    return (DL_Common_regRd16(regPtr));
}

/**
 * \brief Get the Comparator threshold status.
 *
 * This function returns the Comparator output threshold status for the given filterNumber.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 *
 * \return Returns SDFM_OUTPUT_WITHIN_THRESHOLD, SDFM_OUTPUT_ABOVE_THRESHOLD, or SDFM_OUTPUT_BELOW_THRESHOLD.
 */
__STATIC_INLINE DL_SDFM_OUTPUT_THRESHOLD_STATUS DL_SDFM_getThresholdStatus(const SDFM_Regs      *sdfmHwRegsPtr,
                                                                           DL_SDFM_FILTER_NUMBER filterNumber)
{
    /* Read SDIFLG high/low threshold bits */
    return ((DL_SDFM_OUTPUT_THRESHOLD_STATUS)(DL_Common_reg32FldExtract(
        &(sdfmHwRegsPtr->SDIFLG), (2U * (uint32_t)filterNumber), (0x3U << (2U * (uint32_t)filterNumber)))));
}

/**
 * \brief Get the Modulator status.
 *
 * This function returns the Modulator status.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 *
 * \return Returns true if the Modulator is operating normally, false if the Modulator has failed.
 */
__STATIC_INLINE bool DL_SDFM_getModulatorStatus(const SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    /* Read SDIFLG MF1, MF2, MF3 OR MF4 bits */
    return (!DL_Common_reg32CheckBit(&(sdfmHwRegsPtr->SDIFLG), ((uint32_t)filterNumber + SDFM_SDIFLG_MF1_OFS)));
}

/**
 * \brief Check if new Filter data is available.
 *
 * This function returns new filter data status.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 *
 * \return Returns true if new filter data is available, false if no new filter data is available.
 */
__STATIC_INLINE bool DL_SDFM_getNewFilterDataStatus(const SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    /* Read SDIFLG AF1, AF2, AF3 OR AF4 bits */
    return (DL_Common_reg32CheckBit(&(sdfmHwRegsPtr->SDIFLG), ((uint32_t)filterNumber + SDFM_SDIFLG_AF1_OFS)));
}

/**
 * \brief Enable wait for sync mode.
 *
 * This function enables the wait for sync mode. Data to FIFO will be written only after PWM sync event.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 */
__STATIC_INLINE void DL_SDFM_enableWaitForSync(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    volatile uint16_t *regPtr =
        (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDSYNC1 + ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Set WTSYNCEN bit */
    DL_Common_reg16SetBits(regPtr, SDFM_SDSYNC1_WTSYNCEN_MASK);
}

/**
 * \brief Disable wait for sync mode.
 *
 * This function disables the wait for sync mode. Data to FIFO will be written every Data ready event.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 */
__STATIC_INLINE void DL_SDFM_disableWaitForSync(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    volatile uint16_t *regPtr =
        (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDSYNC1 + ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Clear WTSYNCEN bit */
    DL_Common_reg16ClearBits(regPtr, SDFM_SDSYNC1_WTSYNCEN_MASK);
}

/**
 * \brief Get the wait-for-sync event status.
 *
 * This function returns the Wait-for-Sync event status.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 *
 * \return Returns true if sync event has occurred, false if sync event has not occurred.
 */
__STATIC_INLINE bool DL_SDFM_getWaitForSyncStatus(const SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    volatile uint16_t *regPtr =
        (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDSYNC1 + ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Read WTSYNFLG bit */
    return (DL_Common_reg16CheckBit(regPtr, SDFM_SDSYNC1_WTSYNFLG_OFS));
}

/**
 * \brief Clear the Wait-for-sync event status.
 *
 * This function clears the Wait-for-sync event status.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 */
__STATIC_INLINE void DL_SDFM_clearWaitForSyncFlag(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber)
{
    volatile uint16_t *regPtr =
        (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDSYNC1 + ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Clear WTSYNCLR bit */
    DL_Common_reg16SetBits(regPtr, SDFM_SDSYNC1_WTSYNCLR_MASK);
}

/**
 * \brief Set Wait-for-sync clear mode.
 *
 * This function sets the Wait-For-sync clear mode depending on the value of syncClearMode.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] syncClearMode is the wait-for-sync clear mode.
 */
__STATIC_INLINE void DL_SDFM_setWaitForSyncClearMode(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                                     DL_SDFM_WAIT_FOR_SYNC_CLEAR_MODE syncClearMode)
{
    volatile uint16_t *regPtr =
        (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDSYNC1 + ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Write to WTSCLREN  bit */
    DL_Common_reg16FldInsert(regPtr, (uint16_t)syncClearMode, SDFM_SDSYNC1_WTSCLREN_OFS, SDFM_SDSYNC1_WTSCLREN_MASK);
}

/**
 * \brief Set the PWM sync mode.
 *
 * This function sets the PWM sync source for the specific SDFM filter. Valid values for syncSource are defined in the
 * DL_SDFM_PWM_SYNC_SOURCE enumeration.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] syncSource is the PWM sync source.
 */
__STATIC_INLINE void DL_SDFM_setPWMSyncSource(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                              DL_SDFM_PWM_SYNC_SOURCE syncSource)
{
    volatile uint16_t *regPtr =
        (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDSYNC1 + ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Write to SYNCSEL bits */
    DL_Common_reg16FldInsert(regPtr, (uint16_t)syncSource, SDFM_SDSYNC1_SYNCSEL_OFS, SDFM_SDSYNC1_SYNCSEL_MASK);
    /* Enable SDSYNC reset to data filter */
    DL_SDFM_enableExternalReset(sdfmHwRegsPtr, filterNumber);
}

/**
 * \brief Enable main filter.
 *
 * This function enables main filter.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 */
__STATIC_INLINE void DL_SDFM_enableMainFilter(SDFM_Regs *sdfmHwRegsPtr)
{
    /* Set SDMFILEN MFE bit */
    DL_Common_reg16SetBits(&(sdfmHwRegsPtr->SDMFILEN), SDFM_SDMFILEN_MFE_MASK);
}

/**
 * \brief Disable main filter.
 *
 * This function disables main filter.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 */
__STATIC_INLINE void DL_SDFM_disableMainFilter(SDFM_Regs *sdfmHwRegsPtr)
{
    /* Clear SDMFILEN MFE bit */
    DL_Common_reg16ClearBits(&(sdfmHwRegsPtr->SDMFILEN), SDFM_SDMFILEN_MFE_MASK);
}

/**
 * \brief Set data ready interrupt source.
 *
 * This function sets the data ready interrupt source.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber is the filter number.
 * \param[in] dataReadySource is the data ready interrupt source.
 */
__STATIC_INLINE void DL_SDFM_setDataReadyInterruptSource(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                                         DL_SDFM_DATA_READY_INTERRUPT_SOURCE dataReadySource)
{
    volatile uint16_t *regPtr = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDFIFOCTL1 +
                                                      ((uint32_t)filterNumber * DL_SDFM_SDFIL_OFFSET));
    /* Write to DRINTSEL */
    DL_Common_reg16FldInsert(regPtr, (uint16_t)dataReadySource, SDFM_SDFIFOCTL1_DRINTSEL_OFS,
                             SDFM_SDFIFOCTL1_DRINTSEL_MASK);
}

/**
 * \brief Configures SDFM comparator for filter config & threshold values.
 *
 * This function configures the comparator filter for filter config and threshold values based on provided inputs. The
 * config1 parameter is the logical OR of the filter number, filter type and over sampling ratio. The bit definitions
 * for config1 are as follow: - config1.[3:0]  filter number - config1.[7:4]  filter type - config1.[15:8] Over sampling
 * Ratio Valid values for filter number and filter type are defined in SDFM_FilterNumber and SDFM_FilterType
 * enumerations respectively. SDFM_SET_OSR(X) macro can be used to set the value of the oversampling ratio ,which ranges
 * [1,32] inclusive, in the appropriate bit location. For example the value (SDFM_FILTER_1 | SDFM_FILTER_SINC_2 |
 * SDFM_SET_OSR(16)) will select Filter 1, SINC 2 type with an oversampling ratio of 16. The config2 parameter is the
 * logical OR of the filter high and low threshold 1 values. The bit definitions for config2 are as follow: -
 * config2.[15:0]  low threshold 1 - config2.[31:16] high threshold 1 The upper 16 bits define the high threshold 1 and
 * the lower 16 bits define the low threshold 1. SDFM_THRESHOLD(H,L) can be used to combine the high and low thresholds.
 * The config3 parameter is the logical OR of the zero cross threshold enable flag and the zero-cross threshold value.
 * The bit definitions for config3 are as follow: - config3.[15] - Enable or disable zero cross threshold. Valid values
 * are 1 or 0 to enable or disable the zero cross threshold respectively. -config3.[14:0] - Zero Cross Threshold value.
 * The SDFM_SET_ZERO_CROSS_THRESH_VALUE(X) macro can be used to specify the zero-cross threshold value and OR the 1 to
 * enable it.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] config1 filter number, filter type and over sampling ratio.
 * \param[in] config2 high-level and low-level threshold 1 values.
 * \param[in] config3 zero-cross threshold enable flag and zero-cross threshold value.
 */
void DL_SDFM_configComparator(SDFM_Regs *sdfmHwRegsPtr, uint16_t config1, uint32_t config2, uint16_t config3);

/**
 * \brief Configure SDFM enhanced comparator for filter config & threshold values.
 *
 * This function configures the comparator filter for filter config and threshold values based on input parameters. The
 * filterConfig parameter is the logical OR of the filter number, filter type and over sampling ratio. The bit
 * definitions for filterConfig are as follow: - filterConfig.[3:0]  filter number - filterConfig.[7:4]  filter type -
 * filterConfig.[15:8] Over sampling Ratio Valid values for filter number and filter type are defined in
 * SDFM_FilterNumber and SDFM_FilterType enumerations respectively. SDFM_SET_OSR(X) macro can be used to set the value
 * of the oversampling ratio ,which ranges [1,32] inclusive, in the appropriate bit location. For example the value
 * (SDFM_FILTER_1 | SDFM_FILTER_SINC_2 | SDFM_SET_OSR(16)) will select Filter 1, SINC 2 type with an oversampling ratio
 * of 16. The highLowThreshold1 parameter is the logical OR of the filter high & low threshold 1 values. The bit
 * definitions for highLowThreshold1 are as follow: - highLowThreshold1.[15:0]  low threshold 1 -
 * highLowThreshold1.[31:16] high threshold 1 The upper 16 bits define the high threshold and the lower 16 bits define
 * the low threshold. SDFM_THRESHOLD(H,L) can be used to combine the high and low thresholds. The highLowThreshold2
 * parameter is the logical OR of the filter high & low threshold 2 values. The bit definitions for highLowThreshold2
 * are as follow: - highLowThreshold2.[15:0]  low threshold 2 - highLowThreshold2.[31:16] high threshold 2 The upper 16
 * bits define the high threshold and the lower 16 bits define the low threshold. SDFM_THRESHOLD(H,L) can be used to
 * combine the high & low thresholds. The zeroCrossThreshold parameter is the logical OR of the zero cross threshold
 * enable flag and the zero-cross threshold value. The bit definitions for zeroCrossThreshold are as follows: -
 * zeroCrossThreshold.[15] - Enable or disable zero cross threshold. Valid values are 1 or 0 to enable or disable the
 * zero cross threshold respectively. - zeroCrossThreshold.[14:0] - Zero Cross Threshold value. The
 * SDFM_SET_ZERO_CROSS_THRESH_VALUE(X) macro can be used as parameter zeroCrossThreshold to enable & specify the
 * zero-cross threshold value.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterConfig filter number, filter type & over sampling ratio.
 * \param[in] highLowThreshold1 high-level and low-level threshold 1 values.
 * \param[in] highLowThreshold2 high-level and low-level threshold 2 values.
 * \param[in] zeroCrossThreshold zero-cross threshold value.
 */
void DL_SDFM_configEnhancedComparator(SDFM_Regs *sdfmHwRegsPtr, uint16_t filterConfig, uint32_t highLowThreshold1,
                                      uint32_t highLowThreshold2, uint16_t zeroCrossThreshold);

/**
 * \brief Configure SDFM data filter.
 *
 * This function configures the data filter based on configurations config1 and config2. The config1 parameter is the
 * logical OR of the filter number, filter type and over sampling ratio. The bit definitions for config1 are as follow:
 * - config1.[3:0]  Filter number - config1.[7:4]  Filter type - config1.[15:8] Over sampling Ratio Valid values for
 * filter number and filter type are defined in SDFM_FilterNumber and SDFM_FilterType enumerations respectively.
 * SDFM_SET_OSR(X) macro can be used to set the value of the oversampling ratio , which ranges [1,256] inclusive , in
 * the appropriate bit location for config1. For example the value (SDFM_FILTER_2 | SDFM_FILTER_SINC_3 |
 * SDFM_SET_OSR(64)) will select Filter 2 , SINC 3 type with an oversampling ratio of 64. The config2 parameter is the
 * logical OR of data representation, filter switch, and data shift values. The bit definitions for config2 are as
 * follow: - config2.[0]  Data representation - config2.[1]  Filter switch - config2.[15:2]  Shift values Valid values
 * for data representation are given in SDFM_OutputDataFormat enumeration. SDFM_FILTER_DISABLE or SDFM_FILTER_ENABLE
 * will define the filter switch values.SDFM_SHIFT_VALUE(X) macro can be used to set the value of the data shift
 * value,which ranges [0,31] inclusive, in the appropriate bit location for config2. The shift value is valid only in
 * SDFM_DATA_FORMAT_16_BIT data representation format.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] config1 filter number, filter type and over sampling ratio configuration.
 * \param[in] config2 data representation, filter switch, and data shift values configuration.
 */
void DL_SDFM_configDataFilter(SDFM_Regs *sdfmHwRegsPtr, uint16_t config1, uint16_t config2);

/**
 * \brief Configure SDFM data filter Zero Cross threshold.
 *
 * This function configures the comparator filter zero cross threshold values based on configurations config1 and
 * config2. The config1 parameter is the logical OR of the filter number, filter type and over sampling ratio. The bit
 * definitions for config1 are as follow: - config1.[3:0]  filter number - config1.[7:4]  filter type - config1.[15:8]
 * Over sampling Ratio Valid values for filter number and filter type are defined in SDFM_FilterNumber and
 * SDFM_FilterType enumerations respectively. SDFM_SET_OSR(X) macro can be used to set the value of the oversampling
 * ratio ,which ranges [1,32] inclusive, in the appropriate bit location. For example the value (SDFM_FILTER_1 |
 * SDFM_FILTER_SINC_2 | SDFM_SET_OSR(16)) will select Filter 1 , SINC 2 type with an oversampling ratio of 16. The
 * config2 parameter is the value of the zero cross threshold. The maximum acceptable value is
 * SDFM_SDFLT1CMPHZ_HLTZ_MASK.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] config1 filter number, filter type and over sampling ratio.
 * \param[in] config2 zero cross threshold value.
 */
void DL_SDFM_configZeroCrossComparator(SDFM_Regs *sdfmHwRegsPtr, uint16_t config1, uint16_t config2);

/**
 * \brief Configure SDFM data filter FIFO.
 *
 * This function enables and configures the data filter FIFO based on configurations config1 and config2. The config1
 * parameter is the logical OR of the filter number, filter type and over sampling ratio configuration. The bit
 * definitions for config1 are as follow: - config1.[3:0]  filter number - config1.[7:4]  filter type - config1.[15:8]
 * Over sampling Ratio Valid values for filter number and filter type are defined in SDFM_FilterNumber and
 * SDFM_FilterType enumerations respectively. SDFM_SET_OSR(X) macro can be used to set the value of the oversampling
 * ratio , which ranges [1,256] inclusive , in the appropriate bit location for config1. For example the value
 * (SDFM_FILTER_2 | SDFM_FILTER_SINC_3 | SDFM_SET_OSR(64)) will select Filter 2 , SINC 3 type with an oversampling ratio
 * of 64. The config2 parameter is the logical OR of data representation, filter switch, data shift value, and FIFO
 * level configuration. The bit definitions for config2 are as follow: - config2.[0]  Data representation - config2.[1]
 * filter switch. - config2.[6:2]  shift values. - config2.[15:7] FIFO level Valid values for data representation are
 * given in SDFM_OutputDataFormat enumeration. SDFM_FILTER_DISABLE or SDFM_FILTER_ENABLE will define the filter switch
 * values.SDFM_SHIFT_VALUE(X) macro can be used to set the value of the data shift value,which ranges [0,31] inclusive,
 * in the appropriate bit location for config2. The value of FIFO level ranges [1,16] inclusive. The macro
 * SDFM_SET_FIFO_LEVEL(X) can be used to set the value of the FIFO level.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] config1 filter number, filter type and over sampling ratio configuration.
 * \param[in] config2 data representation, filter switch, data shift value, and FIFO level configuration.
 */
void DL_SDFM_configDataFilterFIFO(SDFM_Regs *sdfmHwRegsPtr, uint16_t config1, uint16_t config2);

/**
 * \brief Configure Comparator Event Low Filter.
 *
 * This function configures the sample window, threshold and clock prescale configurations for the comparator event low
 * filter.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber filter number.
 * \param[in] *config comparator event low filter configuration.
 */
void DL_SDFM_configCompEventLowFilter(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                      const DL_SDFM_CompEventFilterConfig *config);

/**
 * \brief Configure Comparator Event High Filter.
 *
 * This function configures the sample window, threshold and clock prescale configurations for the comparator event high
 * filter.
 *
 * \param[in] *sdfmHwRegsPtr is the pointer to the base address of the SDFM module.
 * \param[in] filterNumber filter number.
 * \param[in] *config comparator event high filter configuration.
 */
void DL_SDFM_configCompEventHighFilter(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                       const DL_SDFM_CompEventFilterConfig *config);

#ifdef __cplusplus
}
#endif

#endif /* DL_SDFM_H */

/** @} */
