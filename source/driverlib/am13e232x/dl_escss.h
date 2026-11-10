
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
 * @defgroup DL_ESCSS_AM13E232X  Driverlib ESCSS API
 * @ingroup DL_AM13E232X
 *
 *  The ESCSS Driver Library configures the EtherCAT Subdevice SubSystem peripheral.
 *  It provides APIs for interrupt routing, SYNC/LATCH signal mapping, PHY
 *  interface configuration, GPI/GPO control, and PDI access management for
 *  EtherCAT Subdevice applications.
 *
 * @{
 */

#ifndef DL_ESCSS_H
#define DL_ESCSS_H

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <soc.h>
#include <dl_common.h>
#include <hw_escss.h>
#include <dl_sysctl.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/*                             Macros & Typedefs                              */
/* ========================================================================== */

/*!
 * @brief Write-key value written to bits[15:8] of all write-key-protected
 *        registers (key value 0xA5)
 */
#define DL_ESCSS_WRITE_KEY_UNLOCK ((uint32_t)0x0000A500U)

/*! @brief Set value for LOCK_ENABLE field in CONFIG_LOCK register */
#define DL_ESCSS_CONFIG_LOCK_LOCK_ENABLE_SET      (ESCSS_CONFIG_LOCK_LOCK_ENABLE_MASK)
/*! @brief Set value for IO_CONFIG_ENABLE field in CONFIG_LOCK register */
#define DL_ESCSS_CONFIG_LOCK_IO_CONFIG_ENABLE_SET (ESCSS_CONFIG_LOCK_IO_CONFIG_ENABLE_MASK)

/*! @brief Set value to connect EEPROM I2C to I/O pads (MISC_IO_CONFIG) */
#define DL_ESCSS_MISC_IO_CONFIG_EEPROM_I2C_IO_EN_SET (ESCSS_MISC_IO_CONFIG_EEPROM_I2C_IO_EN_MASK)

/*! @brief Set value to enable TX_CLK I/O pad auto-compensation (PHY_IO_CONFIG) */
#define DL_ESCSS_PHY_IO_CONFIG_TX_CLK_AUTO_COMP_SET (ESCSS_PHY_IO_CONFIG_TX_CLK_AUTO_COMP_MASK)

/*! @brief Set value to enable PDI bus timeout detection (ACCESS_CTRL) */
#define DL_ESCSS_ACCESS_CTRL_EN_TIMEOUT_SET          (ESCSS_ACCESS_CTRL_EN_TIMEOUT_MASK)
/*! @brief Clear value to disable PDI bus timeout detection (ACCESS_CTRL) */
#define DL_ESCSS_ACCESS_CTRL_EN_TIMEOUT_CLR          (0U)
/*! @brief Set value to enable ESC debug register access via PDI (ACCESS_CTRL) */
#define DL_ESCSS_ACCESS_CTRL_ENABLE_DEBUG_ACCESS_SET (ESCSS_ACCESS_CTRL_ENABLE_DEBUG_ACCESS_MASK)
/*! @brief Clear value to disable ESC debug register access via PDI (ACCESS_CTRL) */
#define DL_ESCSS_ACCESS_CTRL_ENABLE_DEBUG_ACCESS_CLR (0U)

/*! @brief Set value indicating ESC memory initialization is complete (MEM_TEST) */
#define DL_ESCSS_MEM_TEST_MEM_INIT_DONE_SET       (ESCSS_MEM_TEST_MEM_INIT_DONE_MASK)
/*! @brief Write value to start ESC internal memory initialization (MEM_TEST) */
#define DL_ESCSS_MEM_TEST_INITIATE_MEM_INIT_START (ESCSS_MEM_TEST_INITIATE_MEM_INIT_MASK)

/*! @brief Beckhoff ESC ESC_DL_STATUS register offset (EEPROM load complete indicator) */
#define DL_ESCSS_ESC_DL_STATUS_OFFSET      ((uint32_t)0x0110U)
/*! @brief Beckhoff ESC EEPROM load complete bit mask (ESC_DL_STATUS[0]) */
#define DL_ESCSS_EEPROM_LOAD_COMPLETE_MASK ((uint32_t)0x0001U)

/*! @brief ESCSS_CONFIG registers offset from ESCSS base (relative to ESCSS_Regs) */
#define DL_ESCSS_CONFIG_REGS_OFFSET ((uint32_t)0x200U)

/*! @brief Size of the ESC process data RAM in bytes */
#define DL_ESCSS_PDRAM_SIZE_BYTES ((uint32_t)16384U)

/*! @brief Size of the ESC PDI address space in bytes (registers + process data RAM) */
#define DL_ESCSS_PDI_ADDR_SPACE_SIZE_BYTES ((uint32_t)20480U)

/*! @brief Maximum PDI bus wait state count (ACCESS_CTRL WAIT_STATES) */
#define DL_ESCSS_WAIT_STATES_MAX (ESCSS_ACCESS_CTRL_WAIT_STATES_MASK >> ESCSS_ACCESS_CTRL_WAIT_STATES_OFS)

/*! @brief Set value to route SYNC0 to CPU interrupt (SYNC0_CONFIG CPUX_INT_EN) */
#define DL_ESCSS_SYNC0_CONFIG_CPUX_INT_EN_SET  (ESCSS_SYNC0_CONFIG_CPUX_INT_EN_MASK)
/*! @brief Set value to route SYNC0 to DMA trigger (SYNC0_CONFIG DMAX_TRIG_EN) */
#define DL_ESCSS_SYNC0_CONFIG_DMAX_TRIG_EN_SET (ESCSS_SYNC0_CONFIG_DMAX_TRIG_EN_MASK)
/*! @brief Set value to route SYNC1 to CPU interrupt (SYNC1_CONFIG CPUX_INT_EN) */
#define DL_ESCSS_SYNC1_CONFIG_CPUX_INT_EN_SET  (ESCSS_SYNC1_CONFIG_CPUX_INT_EN_MASK)
/*! @brief Set value to route SYNC1 to DMA trigger (SYNC1_CONFIG DMAX_TRIG_EN) */
#define DL_ESCSS_SYNC1_CONFIG_DMAX_TRIG_EN_SET (ESCSS_SYNC1_CONFIG_DMAX_TRIG_EN_MASK)

/**
 * @name DL_ESCSS_INTERRUPT
 * @anchor DL_ESCSS_INTERRUPT
 * @{
 */
/*!
 * @brief ESCSS SYNC0 interrupt
 */
#define DL_ESCSS_INTERRUPT_SYNC0 (ESCSS_INTR_MASK_SYNC0_MASK_MASK)

/*!
 * @brief ESCSS SYNC1 interrupt
 */
#define DL_ESCSS_INTERRUPT_SYNC1 (ESCSS_INTR_MASK_SYNC1_MASK_MASK)

/*!
 * @brief ESCSS PDI/AL IRQ interrupt
 */
#define DL_ESCSS_INTERRUPT_PDI_IRQ (ESCSS_INTR_MASK_IRQ_MASK_MASK)

/*!
 * @brief ESCSS DMA transfer complete interrupt
 */
#define DL_ESCSS_INTERRUPT_DMA_DONE (ESCSS_INTR_MASK_DMA_DONE_MASK_MASK)

/*!
 * @brief ESCSS PDI bus timeout error interrupt
 */
#define DL_ESCSS_INTERRUPT_TIMEOUT_ERR (ESCSS_INTR_MASK_TIMEOUT_ERR_MASK_MASK)

/*!
 * @brief ESCSS EtherCAT master reset interrupt
 */
#define DL_ESCSS_INTERRUPT_MASTER_RESET (ESCSS_INTR_MASK_MASTER_RESET_MASK_MASK)

/*!
 * @brief Bitmask of all ESCSS interrupt sources
 */
#define DL_ESCSS_INTERRUPT_ALL                                                                                        \
    (DL_ESCSS_INTERRUPT_SYNC0 | DL_ESCSS_INTERRUPT_SYNC1 | DL_ESCSS_INTERRUPT_PDI_IRQ | DL_ESCSS_INTERRUPT_DMA_DONE | \
     DL_ESCSS_INTERRUPT_TIMEOUT_ERR | DL_ESCSS_INTERRUPT_MASTER_RESET)

/** @} */

/**
 * @name DL_ESCSS_RESET_DEST
 * @anchor DL_ESCSS_RESET_DEST
 * @{
 */
/*!
 * @brief Route EtherCAT ResetOut to CPU reset
 */
#define DL_ESCSS_RESET_DEST_CPU_RESET (ESCSS_RESET_DEST_CONFIG_CPU_RESET_EN_MASK)

/*!
 * @brief Route EtherCAT ResetOut to CPU NMI
 */
#define DL_ESCSS_RESET_DEST_CPU_NMI (ESCSS_RESET_DEST_CONFIG_CPU_NMI_EN_MASK)

/*!
 * @brief Route EtherCAT ResetOut to CPU interrupt
 */
#define DL_ESCSS_RESET_DEST_CPU_INT (ESCSS_RESET_DEST_CONFIG_CPU_INT_EN_MASK)

/*!
 * @brief Route EtherCAT ResetOut to device reset
 */
#define DL_ESCSS_RESET_DEST_DEVICE_RESET (ESCSS_RESET_DEST_CONFIG_DEVICE_RESET_EN_MASK)

/** @} */

/**
 * @name DL_ESCSS_GPIN_PIN
 * @anchor DL_ESCSS_GPIN_PIN
 * @{
 */
/*!
 * @brief GPI pin 0 bitmask
 */
#define DL_ESCSS_GPIN_PIN_0   ((uint32_t)0x00000001U)
/*!
 * @brief GPI pin 1 bitmask
 */
#define DL_ESCSS_GPIN_PIN_1   ((uint32_t)0x00000002U)
/*!
 * @brief GPI pin 2 bitmask
 */
#define DL_ESCSS_GPIN_PIN_2   ((uint32_t)0x00000004U)
/*!
 * @brief GPI pin 3 bitmask
 */
#define DL_ESCSS_GPIN_PIN_3   ((uint32_t)0x00000008U)
/*!
 * @brief Bitmask of all GPI pins allocated on this device
 */
#define DL_ESCSS_GPIN_PIN_ALL (DL_ESCSS_GPIN_PIN_0 | DL_ESCSS_GPIN_PIN_1 | DL_ESCSS_GPIN_PIN_2 | DL_ESCSS_GPIN_PIN_3)

/** @} */

/**
 * @name DL_ESCSS_GPOUT_PIN
 * @anchor DL_ESCSS_GPOUT_PIN
 * @{
 */
/*!
 * @brief GPO pin 0 bitmask
 */
#define DL_ESCSS_GPOUT_PIN_0 ((uint32_t)0x00000001U)
/*!
 * @brief GPO pin 1 bitmask
 */
#define DL_ESCSS_GPOUT_PIN_1 ((uint32_t)0x00000002U)
/*!
 * @brief GPO pin 2 bitmask
 */
#define DL_ESCSS_GPOUT_PIN_2 ((uint32_t)0x00000004U)
/*!
 * @brief GPO pin 3 bitmask
 */
#define DL_ESCSS_GPOUT_PIN_3 ((uint32_t)0x00000008U)
/*!
 * @brief Bitmask of all GPO pins allocated on this device
 */
#define DL_ESCSS_GPOUT_PIN_ALL \
    (DL_ESCSS_GPOUT_PIN_0 | DL_ESCSS_GPOUT_PIN_1 | DL_ESCSS_GPOUT_PIN_2 | DL_ESCSS_GPOUT_PIN_3)

/** @} */

/*!
 * @brief GPI group pipeline capture trigger select.
 *
 *  Selects the event that latches GPI data into the pipelined capture register.
 *  Used with @ref DL_ESCSS_setGPINGroupCaptureTrigger.
 */
typedef enum
{
    /*! No capture trigger (register follows GPIN directly) */
    DL_ESCSS_GPIN_GRP_CAP_TRIGGER_NONE   = 0U,
    /*! Capture on SYNC0 pulse */
    DL_ESCSS_GPIN_GRP_CAP_TRIGGER_SYNC0  = 1U,
    /*! Capture on SYNC1 pulse */
    DL_ESCSS_GPIN_GRP_CAP_TRIGGER_SYNC1  = 2U,
    /*! Capture on LATCH0 event */
    DL_ESCSS_GPIN_GRP_CAP_TRIGGER_LATCH0 = 3U,
    /*! Capture on LATCH1 event */
    DL_ESCSS_GPIN_GRP_CAP_TRIGGER_LATCH1 = 4U,
    /*! Capture on SOF (Start-of-Frame) */
    DL_ESCSS_GPIN_GRP_CAP_TRIGGER_SOF    = 5U,
    /*! Capture on EOF (End-of-Frame) */
    DL_ESCSS_GPIN_GRP_CAP_TRIGGER_EOF    = 6U,
} DL_ESCSS_GPIN_GRP_CAP_TRIGGER;

/*! @brief Number of GPIN group capture trigger options */
#define DL_ESCSS_GPIN_GRP_CAP_TRIGGER_TYPE_COUNT ((uint32_t)DL_ESCSS_GPIN_GRP_CAP_TRIGGER_EOF + 1U)

/*!
 * @brief GPO group pipeline capture trigger select.
 *
 *  Used with @ref DL_ESCSS_setGPOUTGroupCaptureTrigger.
 */
typedef enum
{
    /*! No capture trigger (GPO follows EtherCAT master writes directly) */
    DL_ESCSS_GPOUT_GRP_CAP_TRIGGER_NONE   = 0U,
    /*! Capture on SYNC0 pulse */
    DL_ESCSS_GPOUT_GRP_CAP_TRIGGER_SYNC0  = 1U,
    /*! Capture on SYNC1 pulse */
    DL_ESCSS_GPOUT_GRP_CAP_TRIGGER_SYNC1  = 2U,
    /*! Capture on LATCH0 event */
    DL_ESCSS_GPOUT_GRP_CAP_TRIGGER_LATCH0 = 3U,
} DL_ESCSS_GPOUT_GRP_CAP_TRIGGER;

/*! @brief Number of GPOUT group capture trigger options */
#define DL_ESCSS_GPOUT_GRP_CAP_TRIGGER_TYPE_COUNT ((uint32_t)DL_ESCSS_GPOUT_GRP_CAP_TRIGGER_LATCH0 + 1U)

/*!
 * @brief GPI pipeline capture group selection.
 *
 *  GPIN_GRP_CAP_SEL has four independent 3-bit fields, one per byte group of
 *  the 32-bit GPI bus: SEL0 for GPI[7:0], SEL1 for GPI[15:8], SEL2 for
 *  GPI[23:16], SEL3 for GPI[31:24]. Only GPI[3:0] are available on this
 *  device, which belong to group 0.
 */
typedef enum
{
    /*! Configure capture trigger for GPI[7:0] (SEL0, bits[2:0]) */
    DL_ESCSS_GPIN_GRP_CAP_GROUP_0 = 0U,
    /*! Configure capture trigger for GPI[15:8] (SEL1, bits[6:4]) */
    DL_ESCSS_GPIN_GRP_CAP_GROUP_1 = 1U,
    /*! Configure capture trigger for GPI[23:16] (SEL2, bits[10:8]) */
    DL_ESCSS_GPIN_GRP_CAP_GROUP_2 = 2U,
    /*! Configure capture trigger for GPI[31:24] (SEL3, bits[14:12]) */
    DL_ESCSS_GPIN_GRP_CAP_GROUP_3 = 3U,
} DL_ESCSS_GPIN_GRP_CAP_GROUP;

/*! @brief Number of GPI group capture group options */
#define DL_ESCSS_GPIN_GRP_CAP_GROUP_TYPE_COUNT ((uint32_t)DL_ESCSS_GPIN_GRP_CAP_GROUP_3 + 1U)

/*!
 * @brief GPO pipeline capture group selection.
 *
 *  GPOUT_GRP_CAP_SEL has four independent 2-bit fields, one per byte group of
 *  the 32-bit GPO bus: SEL0 for GPO[7:0], SEL1 for GPO[15:8], SEL2 for
 *  GPO[23:16], SEL3 for GPO[31:24]. Only GPO[3:0] are available on this
 *  device, which belong to group 0.
 */
typedef enum
{
    /*! Configure capture trigger for GPO[7:0] (SEL0, bits[1:0]) */
    DL_ESCSS_GPOUT_GRP_CAP_GROUP_0 = 0U,
    /*! Configure capture trigger for GPO[15:8] (SEL1, bits[5:4]) */
    DL_ESCSS_GPOUT_GRP_CAP_GROUP_1 = 1U,
    /*! Configure capture trigger for GPO[23:16] (SEL2, bits[9:8]) */
    DL_ESCSS_GPOUT_GRP_CAP_GROUP_2 = 2U,
    /*! Configure capture trigger for GPO[31:24] (SEL3, bits[13:12]) */
    DL_ESCSS_GPOUT_GRP_CAP_GROUP_3 = 3U,
} DL_ESCSS_GPOUT_GRP_CAP_GROUP;

/*! @brief Number of GPO group capture group options */
#define DL_ESCSS_GPOUT_GRP_CAP_GROUP_TYPE_COUNT ((uint32_t)DL_ESCSS_GPOUT_GRP_CAP_GROUP_3 + 1U)

/*!
 * @brief LATCH input signal source selection.
 *
 *  Selects the signal routed to ECAT_LATCH0 or ECAT_LATCH1 through the 5-bit
 *  LATCH_SEL multiplexer.
 */
typedef enum
{
    /*! ECAT_LATCH0 physical input pad */
    DL_ESCSS_LATCH_SOURCE_PIN_LATCH0   = 0U,
    /*! ECAT_LATCH1 physical input pad */
    DL_ESCSS_LATCH_SOURCE_PIN_LATCH1   = 1U,
    /*! CPU NMI signal */
    DL_ESCSS_LATCH_SOURCE_CPU_NMI      = 2U,
    /*! Input XBAR output 1 */
    DL_ESCSS_LATCH_SOURCE_INPUTXBAR_1  = 3U,
    /*! Input XBAR output 2 */
    DL_ESCSS_LATCH_SOURCE_INPUTXBAR_2  = 4U,
    /*! Input XBAR output 3 */
    DL_ESCSS_LATCH_SOURCE_INPUTXBAR_3  = 5U,
    /*! Input XBAR output 4 */
    DL_ESCSS_LATCH_SOURCE_INPUTXBAR_4  = 6U,
    /*! Input XBAR output 5 */
    DL_ESCSS_LATCH_SOURCE_INPUTXBAR_5  = 7U,
    /*! Input XBAR output 6 */
    DL_ESCSS_LATCH_SOURCE_INPUTXBAR_6  = 8U,
    /*! Input XBAR output 7 */
    DL_ESCSS_LATCH_SOURCE_INPUTXBAR_7  = 9U,
    /*! Input XBAR output 8 */
    DL_ESCSS_LATCH_SOURCE_INPUTXBAR_8  = 10U,
    /*! Input XBAR output 9 */
    DL_ESCSS_LATCH_SOURCE_INPUTXBAR_9  = 11U,
    /*! Input XBAR output 10 */
    DL_ESCSS_LATCH_SOURCE_INPUTXBAR_10 = 12U,
    /*! Input XBAR output 11 */
    DL_ESCSS_LATCH_SOURCE_INPUTXBAR_11 = 13U,
    /*! Input XBAR output 12 */
    DL_ESCSS_LATCH_SOURCE_INPUTXBAR_12 = 14U,
    /*! Input XBAR output 13 */
    DL_ESCSS_LATCH_SOURCE_INPUTXBAR_13 = 15U,
    /*! Input XBAR output 14 */
    DL_ESCSS_LATCH_SOURCE_INPUTXBAR_14 = 16U,
    /*! Input XBAR output 15 */
    DL_ESCSS_LATCH_SOURCE_INPUTXBAR_15 = 17U,
    /*! Input XBAR output 16 */
    DL_ESCSS_LATCH_SOURCE_INPUTXBAR_16 = 18U,
    /*! PWM XBAR output 1 */
    DL_ESCSS_LATCH_SOURCE_PWMXBAR_1    = 19U,
    /*! PWM XBAR output 2 */
    DL_ESCSS_LATCH_SOURCE_PWMXBAR_2    = 20U,
    /*! PWM XBAR output 3 */
    DL_ESCSS_LATCH_SOURCE_PWMXBAR_3    = 21U,
    /*! PWM XBAR output 4 */
    DL_ESCSS_LATCH_SOURCE_PWMXBAR_4    = 22U,
    /*! PWM XBAR output 5 */
    DL_ESCSS_LATCH_SOURCE_PWMXBAR_5    = 23U,
    /*! PWM XBAR output 6 */
    DL_ESCSS_LATCH_SOURCE_PWMXBAR_6    = 24U,
    /*! PWM XBAR output 7 */
    DL_ESCSS_LATCH_SOURCE_PWMXBAR_7    = 25U,
    /*! PWM XBAR output 8 */
    DL_ESCSS_LATCH_SOURCE_PWMXBAR_8    = 26U,
} DL_ESCSS_LATCH_SOURCE;

/*! @brief Number of LATCH source options */
#define DL_ESCSS_LATCH_SOURCE_TYPE_COUNT ((uint32_t)DL_ESCSS_LATCH_SOURCE_PWMXBAR_8 + 1U)

/*!
 * @brief EEPROM size bound selection.
 */
typedef enum
{
    /*! EEPROM size is less than 16 Kbit */
    DL_ESCSS_EEPROM_SIZE_LESS_THAN_16K  = 0U,
    /*! EEPROM size is 16 Kbit or greater */
    DL_ESCSS_EEPROM_SIZE_16K_OR_GREATER = 1U,
} DL_ESCSS_EEPROM_SIZE;

/*! @brief Number of EEPROM size options */
#define DL_ESCSS_EEPROM_SIZE_TYPE_COUNT ((uint32_t)DL_ESCSS_EEPROM_SIZE_16K_OR_GREATER + 1U)

/*!
 * @brief Number of PHY ports in operation.
 *
 *  Informational; the value does not change the port configuration. The
 *  three-port and four-port encodings of PHY_PORT_CNT are reserved and are
 *  not available.
 */
typedef enum
{
    /*! One port operation (Port0) */
    DL_ESCSS_PHY_PORT_COUNT_ONE = 0U,
    /*! Two port operation (Port0, Port1) */
    DL_ESCSS_PHY_PORT_COUNT_TWO = 1U,
} DL_ESCSS_PHY_PORT_COUNT;

/*! @brief Number of PHY port count options */
#define DL_ESCSS_PHY_PORT_COUNT_TYPE_COUNT ((uint32_t)DL_ESCSS_PHY_PORT_COUNT_TWO + 1U)

/*!
 * @brief Configuration structure for ESCSS runtime parameters.
 *
 *  Pass to @ref DL_ESCSS_init after calling @ref DL_ESCSS_initParamsSetDefault.
 */
typedef struct
{
    /*!
     * Minimum PDI bus wait states. Range: 0 to @ref DL_ESCSS_WAIT_STATES_MAX.
     */
    uint32_t waitStates;

    /*!
     * Enable PDI bus timeout error detection.
     */
    bool enableTimeout;

    /*!
     * PDI bus timeout count threshold. Range: 0-4095.
     * Relevant only when enableTimeout is true.
     */
    uint32_t timeoutCount;

    /*!
     * Signal source for ECAT_LATCH0.
     * One of @ref DL_ESCSS_LATCH_SOURCE.
     */
    DL_ESCSS_LATCH_SOURCE latch0Source;

    /*!
     * Signal source for ECAT_LATCH1.
     * One of @ref DL_ESCSS_LATCH_SOURCE.
     */
    DL_ESCSS_LATCH_SOURCE latch1Source;

    /*!
     * Interrupt sources to enable at init time.
     * Bitwise OR of @ref DL_ESCSS_INTERRUPT.
     */
    uint32_t interruptMask;

    /*!
     * EtherCAT ResetOut routing destinations.
     * Bitwise OR of @ref DL_ESCSS_RESET_DEST, or 0 to disable all.
     */
    uint32_t resetDestMask;

    /*!
     * Route SYNC0 pulse to the CPU NVIC.
     */
    bool enableSync0NVIC;

    /*!
     * Route SYNC1 pulse to the CPU NVIC.
     */
    bool enableSync1NVIC;

    /*!
     * Enable SYNC0 as a DMA trigger.
     */
    bool enableSync0DMA;

    /*!
     * Enable SYNC1 as a DMA trigger.
     */
    bool enableSync1DMA;
} DL_ESCSS_Config;

/*!
 * @brief Configuration structure for ESCSS I/O parameters.
 *
 *  Pass to @ref DL_ESCSS_ioConfigInit. All fields must be set before
 *  @ref DL_ESCSS_lockConfig is called, as the lock-protected registers cannot
 *  be changed until the next ECAT.XRSn reset.
 */
typedef struct
{
    /*!
     * Number of PHY ports in operation.
     * One of @ref DL_ESCSS_PHY_PORT_COUNT.
     */
    DL_ESCSS_PHY_PORT_COUNT phyPortCount;

    /*!
     * Enable TX_CLK I/O pad auto-compensation.
     */
    bool enableTXClkAutoComp;

    /*!
     * Enable EEPROM I2C connection to I/O pads.
     * true  = EEPROM I2C connected to I/O pads.
     * false = EEPROM I2C not connected to I/O pads.
     */
    bool enableEEPROMI2C;

    /*!
     * EEPROM size bound.
     * One of @ref DL_ESCSS_EEPROM_SIZE.
     */
    DL_ESCSS_EEPROM_SIZE eepromSize;

    /*!
     * PHY address offset for MII management. Range: 0-31.
     */
    uint32_t phyAddress;

    /*!
     * TX shift configuration for MII Port 0. Range: 0-3.
     */
    uint32_t tx0ShiftConfig;

    /*!
     * TX shift configuration for MII Port 1. Range: 0-3.
     */
    uint32_t tx1ShiftConfig;
} DL_ESCSS_IOConfig;

/* ========================================================================== */
/*  Init and Configuration                                                    */
/* ========================================================================== */

/**
 *  @brief      Get the ESCSS_CONFIG register overlay of an ESCSS instance
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *
 *  @return     Pointer to the ESCSS_CONFIG register overlay
 */
__STATIC_INLINE ESCSS_CONFIG_Regs *DL_ESCSS_getConfigRegs(ESCSS_Regs *escss)
{
    return (ESCSS_CONFIG_Regs *)((uint8_t *)(escss) + DL_ESCSS_CONFIG_REGS_OFFSET);
}

/**
 *  @brief      Get the read-only ESCSS_CONFIG register overlay of an ESCSS instance
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *
 *  @return     Pointer to the ESCSS_CONFIG register overlay
 */
__STATIC_INLINE const ESCSS_CONFIG_Regs *DL_ESCSS_getConfigRegsConst(const ESCSS_Regs *escss)
{
    return (const ESCSS_CONFIG_Regs *)((const uint8_t *)(escss) + DL_ESCSS_CONFIG_REGS_OFFSET);
}

/**
 *  @brief      Set ESCSS runtime configuration to safe defaults
 *
 *  @param[out] config  Pointer to the ESCSS configuration structure
 */
void DL_ESCSS_initParamsSetDefault(DL_ESCSS_Config *config);

/**
 *  @brief      Initialize ESCSS with runtime configuration
 *
 *  Programs PDI access control, LATCH source selection, the interrupt mask,
 *  ResetOut routing and SYNC routing from @p config. ACCESS_CTRL is updated with
 *  read-modify-write, so the debug access enable is preserved. LATCH_SEL,
 *  INTR_MASK, RESET_DEST_CONFIG, SYNC0_CONFIG and SYNC1_CONFIG are written in
 *  full, so any bit not requested in @p config is cleared.
 *
 *  Writes to RESET_DEST_CONFIG, SYNC0_CONFIG and SYNC1_CONFIG require the write
 *  key, which this function supplies.
 *
 *  @param[in]  escss   Pointer to the register overlay for the peripheral
 *  @param[in]  config  Pointer to the populated ESCSS configuration structure
 */
void DL_ESCSS_init(ESCSS_Regs *escss, const DL_ESCSS_Config *config);

/**
 *  @brief      Set ESCSS I/O configuration to safe defaults
 *
 *  @param[out] config  Pointer to the ESCSS I/O configuration structure
 */
void DL_ESCSS_ioConfigParamsSetDefault(DL_ESCSS_IOConfig *config);

/**
 *  @brief      Initialize ESCSS I/O configuration (one-time)
 *
 *  Applies all fields of @p config to PHY_IO_CONFIG, MISC_IO_CONFIG and
 *  MISC_CONFIG.
 *
 *  These registers are protected by the configuration lock: writes are ignored
 *  once @ref DL_ESCSS_lockConfig has been called, until the next ECAT.XRSn
 *  reset. Call this function before locking; it asserts if called while
 *  locked. Use @ref DL_ESCSS_isConfigRegistersLocked to check the lock state.
 *
 *  @param[in]  escss   Pointer to the register overlay for the peripheral
 *  @param[in]  config  Pointer to the populated ESCSS I/O configuration
 */
void DL_ESCSS_ioConfigInit(ESCSS_Regs *escss, const DL_ESCSS_IOConfig *config);

/**
 *  @brief      Lock the ESCSS configuration registers
 *
 *  Sets CONFIG_LOCK LOCK_ENABLE using the write key. The bit can be set only
 *  once and is cleared only by the next ECAT.XRSn reset.
 *  IO_CONFIG_ENABLE is not modified; see @ref DL_ESCSS_enableIOConfig.
 *
 *  Complete all configuration register writes before calling this function.
 *  Writes to the following registers are ignored while locked:
 *  - MISC_IO_CONFIG
 *  - PHY_IO_CONFIG
 *  - GPIN_SEL
 *  - MISC_CONFIG
 *
 *  The ESCSS APIs that write these registers assert that the lock is not set.
 *
 *  All other ESCSS registers remain writable. Use
 *  @ref DL_ESCSS_isConfigRegistersLocked to query the lock state.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 */
void DL_ESCSS_lockConfig(ESCSS_Regs *escss);

/**
 *  @brief      Connect the EtherCAT ports to the IO pads
 *
 *  Sets CONFIG_LOCK IO_CONFIG_ENABLE using the write key. Until this bit is
 *  set the EtherCAT ports are not connected to the IO pads. Complete all IO
 *  selection and IO configuration writes (MISC_IO_CONFIG, PHY_IO_CONFIG,
 *  GPIN_SEL) before calling this function; changing them afterwards can
 *  cause unpredictable IO behavior on the device IOs.
 *
 *  This bit is not affected by @ref DL_ESCSS_lockConfig.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 */
void DL_ESCSS_enableIOConfig(ESCSS_Regs *escss);

/**
 *  @brief      Disconnect the EtherCAT ports from the IO pads
 *
 *  Clears CONFIG_LOCK IO_CONFIG_ENABLE using the write key.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 */
void DL_ESCSS_disableIOConfig(ESCSS_Regs *escss);

/**
 *  @brief      Initiate ESC internal memory initialization
 *
 *  Initiate memory initialization after the ESC EEPROM load has completed; see
 *  @ref DL_ESCSS_waitEepromLoad. Completion is reported by
 *  @ref DL_ESCSS_isMemoryInitDone.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 */
__STATIC_INLINE void DL_ESCSS_initiateMemoryInit(ESCSS_Regs *escss)
{
    DL_Common_regWr32(&escss->MEM_TEST, DL_ESCSS_MEM_TEST_INITIATE_MEM_INIT_START);
}

/**
 *  @brief      Check if ESC memory initialization is complete (non-blocking)
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *
 *  @return     true if memory initialization is complete, false otherwise
 */
__STATIC_INLINE bool DL_ESCSS_isMemoryInitDone(const ESCSS_Regs *escss)
{
    return ((escss->MEM_TEST & ESCSS_MEM_TEST_MEM_INIT_DONE_MASK) == DL_ESCSS_MEM_TEST_MEM_INIT_DONE_SET);
}

/**
 *  @brief      Poll for ESC memory initialization with timeout (blocking)
 *
 *  @param[in]  escss   Pointer to the register overlay for the peripheral
 *  @param[in]  timeout  Maximum number of poll iterations (not a time value);
 *                       0 returns false immediately
 *
 *  @return     true if initialization completed within timeout, false otherwise
 */
__STATIC_INLINE bool DL_ESCSS_waitMemoryInitDone(const ESCSS_Regs *escss, uint32_t timeout)
{
    uint32_t count  = 0U;
    bool     status = false;

    while (count < timeout)
    {
        if ((escss->MEM_TEST & ESCSS_MEM_TEST_MEM_INIT_DONE_MASK) == DL_ESCSS_MEM_TEST_MEM_INIT_DONE_SET)
        {
            status = true;
            break;
        }
        count++;
    }

    return status;
}

/**
 *  @brief      Read a 32-bit value from the Beckhoff ESC register space
 *
 *  @param[in]  escBaseAddr  Base address of the Beckhoff ESC register space
 *                           (ETHERCATA_BASE)
 *  @param[in]  regOffset    Offset of the register from the base address
 *
 *  @return     32-bit value at the specified offset
 */
__STATIC_INLINE uint32_t DL_ESCSS_readEscReg(uint32_t escBaseAddr, uint32_t regOffset)
{
    return HWREG(escBaseAddr + regOffset);
}

/**
 *  @brief      Write a 32-bit value to the Beckhoff ESC register space
 *
 *  @param[in]  escBaseAddr  Base address of the Beckhoff ESC register space
 *                           (ETHERCATA_BASE)
 *  @param[in]  regOffset    Offset of the register from the base address
 *  @param[in]  value        32-bit value to write
 */
__STATIC_INLINE void DL_ESCSS_writeEscReg(uint32_t escBaseAddr, uint32_t regOffset, uint32_t value)
{
    HWREG(escBaseAddr + regOffset) = value;
}

/**
 *  @brief      Check if Beckhoff ESC EEPROM (SII) load is complete
 *
 *  @param[in]  escBaseAddr  Base address of the Beckhoff ESC register space
 *
 *  @return     true if EEPROM load completed, false otherwise
 *
 *  @note       Non-blocking; use DL_ESCSS_waitEepromLoad() for blocking wait
 *  @see        DL_ESCSS_waitEepromLoad
 */
__STATIC_INLINE bool DL_ESCSS_isEepromLoadComplete(uint32_t escBaseAddr)
{
    uint16_t status = DL_Common_regRd16((const volatile uint16_t *)(escBaseAddr + DL_ESCSS_ESC_DL_STATUS_OFFSET));
    return (((uint32_t)status & DL_ESCSS_EEPROM_LOAD_COMPLETE_MASK) != 0U);
}

/**
 *  @brief      Wait for Beckhoff ESC EEPROM (SII) load to complete with timeout
 *
 *  @param[in]  escBaseAddr        Base address of the Beckhoff ESC register
 *  @param[in]  timeoutIterations  Maximum number of poll iterations (not a time
 *                                 value); 0 returns false
 *
 *  @return     true if EEPROM load completed within timeout, false if timeout
 */
__STATIC_INLINE bool DL_ESCSS_waitEepromLoad(uint32_t escBaseAddr, uint32_t timeoutIterations)
{
    uint32_t count  = 0U;
    bool     status = false;

    while (count < timeoutIterations)
    {
        uint16_t regStatus =
            DL_Common_regRd16((const volatile uint16_t *)(escBaseAddr + DL_ESCSS_ESC_DL_STATUS_OFFSET));
        if (((uint32_t)regStatus & DL_ESCSS_EEPROM_LOAD_COMPLETE_MASK) != 0U)
        {
            status = true;
            break;
        }
        count++;
    }

    return status;
}

/**
 *  @brief      Check if ESCSS configuration registers are locked
 *
 *  Reports the CONFIG_LOCK LOCK_ENABLE bit only; IO_CONFIG_ENABLE is not
 *  considered.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *
 *  @return     true if configuration registers are locked, false otherwise
 */
__STATIC_INLINE bool DL_ESCSS_isConfigRegistersLocked(const ESCSS_Regs *escss)
{
    const ESCSS_CONFIG_Regs *const cfgRegs = DL_ESCSS_getConfigRegsConst(escss);

    return ((cfgRegs->CONFIG_LOCK & ESCSS_CONFIG_LOCK_LOCK_ENABLE_MASK) == DL_ESCSS_CONFIG_LOCK_LOCK_ENABLE_SET);
}

/**
 *  @brief      Check if the EtherCAT ports are connected to the IO pads
 *
 *  Reports the CONFIG_LOCK IO_CONFIG_ENABLE bit.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *
 *  @return     true if IO_CONFIG_ENABLE is set, false otherwise
 */
__STATIC_INLINE bool DL_ESCSS_isIOConfigEnabled(const ESCSS_Regs *escss)
{
    const ESCSS_CONFIG_Regs *const cfgRegs = DL_ESCSS_getConfigRegsConst(escss);

    return ((cfgRegs->CONFIG_LOCK & ESCSS_CONFIG_LOCK_IO_CONFIG_ENABLE_MASK) ==
            DL_ESCSS_CONFIG_LOCK_IO_CONFIG_ENABLE_SET);
}

/* ========================================================================== */
/*  PDI Access Control                                                        */
/* ========================================================================== */

/**
 *  @brief      Set the minimum PDI wait states
 *
 *  @param[in]  escss     Pointer to the register overlay for the peripheral
 *  @param[in]  waitStates  Wait state count, 0 to @ref DL_ESCSS_WAIT_STATES_MAX
 */
__STATIC_INLINE void DL_ESCSS_setAccessWaitStates(ESCSS_Regs *escss, uint32_t waitStates)
{
    ASSERT(waitStates <= DL_ESCSS_WAIT_STATES_MAX);

    DL_Common_updateReg(&escss->ACCESS_CTRL, waitStates, ESCSS_ACCESS_CTRL_WAIT_STATES_MASK);
}

/**
 *  @brief      Enable PDI bus timeout detection
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 */
__STATIC_INLINE void DL_ESCSS_enableAccessTimeout(ESCSS_Regs *escss)
{
    DL_Common_updateReg(&escss->ACCESS_CTRL, DL_ESCSS_ACCESS_CTRL_EN_TIMEOUT_SET, ESCSS_ACCESS_CTRL_EN_TIMEOUT_MASK);
}

/**
 *  @brief      Disable PDI bus timeout detection
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 */
__STATIC_INLINE void DL_ESCSS_disableAccessTimeout(ESCSS_Regs *escss)
{
    DL_Common_updateReg(&escss->ACCESS_CTRL, DL_ESCSS_ACCESS_CTRL_EN_TIMEOUT_CLR, ESCSS_ACCESS_CTRL_EN_TIMEOUT_MASK);
}

/**
 *  @brief      Check if PDI bus timeout detection is enabled
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *
 *  @return     true if PDI bus timeout detection is enabled, false otherwise
 */
__STATIC_INLINE bool DL_ESCSS_isAccessTimeoutEnabled(const ESCSS_Regs *escss)
{
    return ((escss->ACCESS_CTRL & ESCSS_ACCESS_CTRL_EN_TIMEOUT_MASK) == DL_ESCSS_ACCESS_CTRL_EN_TIMEOUT_SET);
}

/**
 *  @brief      Check if ESC debug register access via PDI is enabled
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *
 *  @return     true if ESC debug register access is enabled, false otherwise
 */
__STATIC_INLINE bool DL_ESCSS_isDebugAccessEnabled(const ESCSS_Regs *escss)
{
    return ((escss->ACCESS_CTRL & ESCSS_ACCESS_CTRL_ENABLE_DEBUG_ACCESS_MASK) ==
            DL_ESCSS_ACCESS_CTRL_ENABLE_DEBUG_ACCESS_SET);
}

/**
 *  @brief      Enable ESC debug register access via PDI (blocking, no timeout)
 *
 *  Writes the ENABLE_DEBUG_ACCESS bit and polls until hardware confirms it is
 *  set. Blocks indefinitely until successful. Use this for initialization where
 *  failure is not recoverable.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *
 *  @see DL_ESCSS_enableDebugAccessWithTimeout, DL_ESCSS_isDebugAccessEnabled,
 *       DL_ESCSS_disableDebugAccess
 */
__STATIC_INLINE void DL_ESCSS_enableDebugAccess(ESCSS_Regs *escss)
{
    while (!DL_ESCSS_isDebugAccessEnabled(escss))
    {
        DL_Common_updateReg(&escss->ACCESS_CTRL, DL_ESCSS_ACCESS_CTRL_ENABLE_DEBUG_ACCESS_SET,
                            ESCSS_ACCESS_CTRL_ENABLE_DEBUG_ACCESS_MASK);
    }
}

/**
 *  @brief      Enable ESC debug register access with timeout (blocking)
 *
 *  Writes the ENABLE_DEBUG_ACCESS bit and polls until hardware confirms it is
 *  set, with a bounded timeout for safety. Returns false if hardware does not
 *  acknowledge within the specified timeout iterations. Use this for production
 *  code where timeout verification is required.
 *
 *  @param[in]  escss               Pointer to the register overlay for the peripheral
 *  @param[in]  timeoutIterations   Maximum number of poll iterations (not a time
 *                                  value); 0 returns false
 *
 *  @return     true if debug access enabled within timeout, false if timeout
 *
 *  @see DL_ESCSS_enableDebugAccess, DL_ESCSS_isDebugAccessEnabled,
 *       DL_ESCSS_disableDebugAccess
 */
__STATIC_INLINE bool DL_ESCSS_enableDebugAccessWithTimeout(ESCSS_Regs *escss, uint32_t timeoutIterations)
{
    uint32_t count  = 0U;
    bool     status = false;

    while (count < timeoutIterations)
    {
        DL_Common_updateReg(&escss->ACCESS_CTRL, DL_ESCSS_ACCESS_CTRL_ENABLE_DEBUG_ACCESS_SET,
                            ESCSS_ACCESS_CTRL_ENABLE_DEBUG_ACCESS_MASK);
        if (DL_ESCSS_isDebugAccessEnabled(escss))
        {
            status = true;
            break;
        }
        count++;
    }

    return status;
}

/**
 *  @brief      Disable ESC debug register access via PDI
 *
 *  Clears the ENABLE_DEBUG_ACCESS bit. No verification is performed.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 */
__STATIC_INLINE void DL_ESCSS_disableDebugAccess(ESCSS_Regs *escss)
{
    DL_Common_updateReg(&escss->ACCESS_CTRL, DL_ESCSS_ACCESS_CTRL_ENABLE_DEBUG_ACCESS_CLR,
                        ESCSS_ACCESS_CTRL_ENABLE_DEBUG_ACCESS_MASK);
}

/* ========================================================================== */
/*  Interrupt Management                                                      */
/* ========================================================================== */

/**
 *  @brief      Enable ESCSS interrupts
 *
 *  @param[in]  escss        Pointer to the register overlay for the peripheral
 *  @param[in]  interruptMask  Bitwise OR of @ref DL_ESCSS_INTERRUPT
 */
__STATIC_INLINE void DL_ESCSS_enableInterrupt(ESCSS_Regs *escss, uint32_t interruptMask)
{
    ASSERT((interruptMask & ~DL_ESCSS_INTERRUPT_ALL) == 0U);

    DL_Common_updateReg(&escss->INTR_MASK, interruptMask, interruptMask);
}

/**
 *  @brief      Disable ESCSS interrupts
 *
 *  @param[in]  escss        Pointer to the register overlay for the peripheral
 *  @param[in]  interruptMask  Bitwise OR of @ref DL_ESCSS_INTERRUPT
 */
__STATIC_INLINE void DL_ESCSS_disableInterrupt(ESCSS_Regs *escss, uint32_t interruptMask)
{
    ASSERT((interruptMask & ~DL_ESCSS_INTERRUPT_ALL) == 0U);

    DL_Common_updateReg(&escss->INTR_MASK, 0U, interruptMask);
}

/**
 *  @brief      Check which ESCSS interrupts are currently enabled
 *
 *  @param[in]  escss        Pointer to the register overlay for the peripheral
 *  @param[in]  interruptMask  Bitwise OR of @ref DL_ESCSS_INTERRUPT
 *
 *  @return     Bitwise OR of enabled @ref DL_ESCSS_INTERRUPT values
 */
__STATIC_INLINE uint32_t DL_ESCSS_getEnabledInterrupts(const ESCSS_Regs *escss, uint32_t interruptMask)
{
    ASSERT((interruptMask & ~DL_ESCSS_INTERRUPT_ALL) == 0U);

    return (DL_Common_regRd32(&escss->INTR_MASK) & interruptMask);
}

/**
 *  @brief      Check raw (unmasked) interrupt status
 *
 *  @param[in]  escss        Pointer to the register overlay for the peripheral
 *  @param[in]  interruptMask  Bitwise OR of @ref DL_ESCSS_INTERRUPT
 *
 *  @return     Bitwise OR of pending @ref DL_ESCSS_INTERRUPT values
 */
__STATIC_INLINE uint32_t DL_ESCSS_getRawInterruptStatus(const ESCSS_Regs *escss, uint32_t interruptMask)
{
    ASSERT((interruptMask & ~DL_ESCSS_INTERRUPT_ALL) == 0U);

    return (DL_Common_regRd32(&escss->INTR_RIS) & interruptMask);
}

/**
 *  @brief      Check masked interrupt status
 *
 *  @param[in]  escss        Pointer to the register overlay for the peripheral
 *  @param[in]  interruptMask  Bitwise OR of @ref DL_ESCSS_INTERRUPT
 *
 *  @return     Bitwise OR of pending and enabled @ref DL_ESCSS_INTERRUPT values
 */
__STATIC_INLINE uint32_t DL_ESCSS_getEnabledInterruptStatus(const ESCSS_Regs *escss, uint32_t interruptMask)
{
    ASSERT((interruptMask & ~DL_ESCSS_INTERRUPT_ALL) == 0U);

    return (DL_Common_regRd32(&escss->INTR_MIS) & interruptMask);
}

/**
 *  @brief      Clear pending ESCSS interrupt flags
 *
 *  @param[in]  escss        Pointer to the register overlay for the peripheral
 *  @param[in]  interruptMask  Bitwise OR of @ref DL_ESCSS_INTERRUPT
 */
__STATIC_INLINE void DL_ESCSS_clearInterruptStatus(ESCSS_Regs *escss, uint32_t interruptMask)
{
    ASSERT((interruptMask & ~DL_ESCSS_INTERRUPT_ALL) == 0U);

    DL_Common_regWr32(&escss->INTR_CLR, interruptMask);
}

/**
 *  @brief      Force ESCSS interrupt flags (write-key protected)
 *
 *  A forced flag is treated like a hardware event. If the source is enabled,
 *  install the corresponding interrupt handler before forcing it.
 *
 *  @param[in]  escss        Pointer to the register overlay for the peripheral
 *  @param[in]  interruptMask  Bitwise OR of @ref DL_ESCSS_INTERRUPT
 */
void DL_ESCSS_forceInterruptStatus(ESCSS_Regs *escss, uint32_t interruptMask);

/* ========================================================================== */
/*  Latch Source Selection                                                    */
/* ========================================================================== */

/**
 *  @brief      Set the LATCH0 input signal source
 *
 *  Selects the signal routed to the ECAT_LATCH0 input via a 5-bit mux.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *  @param[in]  source  LATCH0 source. One of @ref DL_ESCSS_LATCH_SOURCE.
 */
__STATIC_INLINE void DL_ESCSS_setLatch0Source(ESCSS_Regs *escss, DL_ESCSS_LATCH_SOURCE source)
{
    ASSERT((uint32_t)source < DL_ESCSS_LATCH_SOURCE_TYPE_COUNT);

    DL_Common_updateReg(&escss->LATCH_SEL, ((uint32_t)source << ESCSS_LATCH_SEL_LATCH0_SELECT_OFS),
                        ESCSS_LATCH_SEL_LATCH0_SELECT_MASK);
}

/**
 *  @brief      Set the LATCH1 input signal source
 *
 *  Selects the signal routed to the ECAT_LATCH1 input via a 5-bit mux.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *  @param[in]  source  LATCH1 source. One of @ref DL_ESCSS_LATCH_SOURCE.
 */
__STATIC_INLINE void DL_ESCSS_setLatch1Source(ESCSS_Regs *escss, DL_ESCSS_LATCH_SOURCE source)
{
    ASSERT((uint32_t)source < DL_ESCSS_LATCH_SOURCE_TYPE_COUNT);

    DL_Common_updateReg(&escss->LATCH_SEL, ((uint32_t)source << ESCSS_LATCH_SEL_LATCH1_SELECT_OFS),
                        ESCSS_LATCH_SEL_LATCH1_SELECT_MASK);
}

/* ========================================================================== */
/*  General Purpose Input Data                                                */
/* ========================================================================== */

/**
 *  @brief      Read the GPI data captured by the ESC
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *
 *  @return     Current GPIN_DAT register value
 */
__STATIC_INLINE uint32_t DL_ESCSS_getGPINData(const ESCSS_Regs *escss)
{
    return DL_Common_regRd32(&escss->GPIN_DAT);
}

/**
 *  @brief      Write the GPI data register
 *
 *  The written value drives only the GPI pins whose GPIN_SEL bit is 0; see
 *  @ref DL_ESCSS_setGPINIOSelect.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *  @param[in]  data    GPI data value to write
 */
__STATIC_INLINE void DL_ESCSS_setGPINData(ESCSS_Regs *escss, uint32_t data)
{
    DL_Common_regWr32(&escss->GPIN_DAT, data);
}

/**
 *  @brief      Clear specific GPI data bits
 *
 *  @param[in]  escss   Pointer to the register overlay for the peripheral
 *  @param[in]  pinMask  Bitmask of GPI pins to clear
 */
__STATIC_INLINE void DL_ESCSS_clearGPINData(ESCSS_Regs *escss, uint32_t pinMask)
{
    DL_Common_updateReg(&escss->GPIN_DAT, 0U, pinMask);
}

/**
 *  @brief      Enable GPI pipelined register capture on event
 *
 *  @param[in]  escss        Pointer to the register overlay for the peripheral
 *  @param[in]  pipelineMask  Bitmask of GPI pins to enable pipeline capture
 */
__STATIC_INLINE void DL_ESCSS_enableGPINPipelineCapture(ESCSS_Regs *escss, uint32_t pipelineMask)
{
    DL_Common_updateReg(&escss->GPIN_PIPE, pipelineMask, pipelineMask);
}

/**
 *  @brief      Disable GPI pipelined register capture on event
 *
 *  @param[in]  escss        Pointer to the register overlay for the peripheral
 *  @param[in]  pipelineMask  Bitmask of GPI pins to disable pipeline capture
 */
__STATIC_INLINE void DL_ESCSS_disableGPINPipelineCapture(ESCSS_Regs *escss, uint32_t pipelineMask)
{
    DL_Common_updateReg(&escss->GPIN_PIPE, 0U, pipelineMask);
}

/**
 *  @brief      Set the GPI pipeline capture trigger for a specific byte group
 *
 *  Configures which event latches GPI data into the pipeline capture register
 *  for the selected group. GPIN_GRP_CAP_SEL has four 3-bit fields:
 *  SEL0 for GPI[7:0], SEL1 for GPI[15:8], SEL2 for GPI[23:16],
 *  SEL3 for GPI[31:24].
 *
 *  @param[in]  escss   Pointer to the register overlay for the peripheral
 *  @param[in]  group    Which GPI byte group to configure. One of
 *                       @ref DL_ESCSS_GPIN_GRP_CAP_GROUP.
 *  @param[in]  trigger  Capture trigger. One of @ref DL_ESCSS_GPIN_GRP_CAP_TRIGGER.
 */
void DL_ESCSS_setGPINGroupCaptureTrigger(ESCSS_Regs *escss, DL_ESCSS_GPIN_GRP_CAP_GROUP group,
                                         DL_ESCSS_GPIN_GRP_CAP_TRIGGER trigger);

/* ========================================================================== */
/*  General Purpose Output Data                                               */
/* ========================================================================== */

/**
 *  @brief      Read the GPO data driven by the ESC
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *
 *  @return     Current GPOUT_DAT register value
 */
__STATIC_INLINE uint32_t DL_ESCSS_getGPOUTData(const ESCSS_Regs *escss)
{
    return DL_Common_regRd32(&escss->GPOUT_DAT);
}

/**
 *  @brief      Enable GPO pipelined register capture on event
 *
 *  @param[in]  escss        Pointer to the register overlay for the peripheral
 *  @param[in]  pipelineMask  Bitmask of GPO pins to enable pipeline capture
 */
__STATIC_INLINE void DL_ESCSS_enableGPOUTPipelineCapture(ESCSS_Regs *escss, uint32_t pipelineMask)
{
    DL_Common_updateReg(&escss->GPOUT_PIPE, pipelineMask, pipelineMask);
}

/**
 *  @brief      Disable GPO pipelined register capture on event
 *
 *  @param[in]  escss        Pointer to the register overlay for the peripheral
 *  @param[in]  pipelineMask  Bitmask of GPO pins to disable pipeline capture
 */
__STATIC_INLINE void DL_ESCSS_disableGPOUTPipelineCapture(ESCSS_Regs *escss, uint32_t pipelineMask)
{
    DL_Common_updateReg(&escss->GPOUT_PIPE, 0U, pipelineMask);
}

/**
 *  @brief      Set the GPO pipeline capture trigger for a specific byte group
 *
 *  Configures which event latches GPO data into the pipeline capture register
 *  for the selected group. GPOUT_GRP_CAP_SEL has four 2-bit fields:
 *  SEL0 for GPO[7:0], SEL1 for GPO[15:8], SEL2 for GPO[23:16],
 *  SEL3 for GPO[31:24].
 *
 *  @param[in]  escss   Pointer to the register overlay for the peripheral
 *  @param[in]  group    Which GPO byte group to configure. One of
 *                       @ref DL_ESCSS_GPOUT_GRP_CAP_GROUP.
 *  @param[in]  trigger  Capture trigger. One of @ref DL_ESCSS_GPOUT_GRP_CAP_TRIGGER.
 */
void DL_ESCSS_setGPOUTGroupCaptureTrigger(ESCSS_Regs *escss, DL_ESCSS_GPOUT_GRP_CAP_GROUP group,
                                          DL_ESCSS_GPOUT_GRP_CAP_TRIGGER trigger);

/* ========================================================================== */
/*  Reset Destination Configuration                                           */
/* ========================================================================== */

/**
 *  @brief      Configure EtherCAT ResetOut routing destinations
 *
 *  RESET_DEST_CONFIG writes require the write key, which this function supplies.
 *
 *  @param[in]  escss   Pointer to the register overlay for the peripheral
 *  @param[in]  destMask  Bitwise OR of @ref DL_ESCSS_RESET_DEST values, or
 *                        0 to disable all reset routing
 */
void DL_ESCSS_configureResetDestination(ESCSS_Regs *escss, uint32_t destMask);

/**
 *  @brief      Get current EtherCAT ResetOut routing configuration
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *
 *  @return     Bitwise OR of @ref DL_ESCSS_RESET_DEST values currently enabled
 */
__STATIC_INLINE uint32_t DL_ESCSS_getResetDestinationConfig(const ESCSS_Regs *escss)
{
    return (DL_Common_regRd32(&escss->RESET_DEST_CONFIG) &
            (ESCSS_RESET_DEST_CONFIG_CPU_RESET_EN_MASK | ESCSS_RESET_DEST_CONFIG_CPU_NMI_EN_MASK |
             ESCSS_RESET_DEST_CONFIG_CPU_INT_EN_MASK | ESCSS_RESET_DEST_CONFIG_DEVICE_RESET_EN_MASK));
}

/* ========================================================================== */
/*  SYNC Routing                                                              */
/* ========================================================================== */

/**
 *  @brief      Enable routing of SYNC0 to the CPU NVIC
 *
 *  SYNC0_CONFIG writes require the write key, which this function supplies.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 */
void DL_ESCSS_enableSync0NVICRoute(ESCSS_Regs *escss);

/**
 *  @brief      Enable routing of SYNC1 to the CPU NVIC
 *
 *  SYNC1_CONFIG writes require the write key, which this function supplies.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 */
void DL_ESCSS_enableSync1NVICRoute(ESCSS_Regs *escss);

/**
 *  @brief      Enable SYNC0 as a DMA trigger
 *
 *  SYNC0_CONFIG writes require the write key, which this function supplies.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 */
void DL_ESCSS_enableSync0DMATrigger(ESCSS_Regs *escss);

/**
 *  @brief      Enable SYNC1 as a DMA trigger
 *
 *  SYNC1_CONFIG writes require the write key, which this function supplies.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 */
void DL_ESCSS_enableSync1DMATrigger(ESCSS_Regs *escss);

/**
 *  @brief      Disable routing of SYNC0 to the CPU NVIC
 *
 *  SYNC0_CONFIG writes require the write key, which this function supplies.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 */
void DL_ESCSS_disableSync0NVICRoute(ESCSS_Regs *escss);

/**
 *  @brief      Disable routing of SYNC1 to the CPU NVIC
 *
 *  SYNC1_CONFIG writes require the write key, which this function supplies.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 */
void DL_ESCSS_disableSync1NVICRoute(ESCSS_Regs *escss);

/**
 *  @brief      Disable SYNC0 as a DMA trigger
 *
 *  SYNC0_CONFIG writes require the write key, which this function supplies.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 */
void DL_ESCSS_disableSync0DMATrigger(ESCSS_Regs *escss);

/**
 *  @brief      Disable SYNC1 as a DMA trigger
 *
 *  SYNC1_CONFIG writes require the write key, which this function supplies.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 */
void DL_ESCSS_disableSync1DMATrigger(ESCSS_Regs *escss);

/**
 *  @brief      Check whether SYNC0 is routed to CPU NVIC
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *
 *  @return     true if SYNC0 NVIC routing is enabled, false otherwise
 */
__STATIC_INLINE bool DL_ESCSS_isSync0NVICRouteEnabled(const ESCSS_Regs *escss)
{
    return ((escss->SYNC0_CONFIG & ESCSS_SYNC0_CONFIG_CPUX_INT_EN_MASK) == DL_ESCSS_SYNC0_CONFIG_CPUX_INT_EN_SET);
}

/**
 *  @brief      Check whether SYNC1 is routed to CPU NVIC
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *
 *  @return     true if SYNC1 NVIC routing is enabled, false otherwise
 */
__STATIC_INLINE bool DL_ESCSS_isSync1NVICRouteEnabled(const ESCSS_Regs *escss)
{
    return ((escss->SYNC1_CONFIG & ESCSS_SYNC1_CONFIG_CPUX_INT_EN_MASK) == DL_ESCSS_SYNC1_CONFIG_CPUX_INT_EN_SET);
}

/**
 *  @brief      Check whether SYNC0 is enabled as a DMA trigger
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *
 *  @return     true if SYNC0 DMA trigger is enabled, false otherwise
 */
__STATIC_INLINE bool DL_ESCSS_isSync0DMATriggerEnabled(const ESCSS_Regs *escss)
{
    return ((escss->SYNC0_CONFIG & ESCSS_SYNC0_CONFIG_DMAX_TRIG_EN_MASK) == DL_ESCSS_SYNC0_CONFIG_DMAX_TRIG_EN_SET);
}

/**
 *  @brief      Check whether SYNC1 is enabled as a DMA trigger
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *
 *  @return     true if SYNC1 DMA trigger is enabled, false otherwise
 */
__STATIC_INLINE bool DL_ESCSS_isSync1DMATriggerEnabled(const ESCSS_Regs *escss)
{
    return ((escss->SYNC1_CONFIG & ESCSS_SYNC1_CONFIG_DMAX_TRIG_EN_MASK) == DL_ESCSS_SYNC1_CONFIG_DMAX_TRIG_EN_SET);
}

/* ========================================================================== */
/*  I/O Configuration                                                         */
/* ========================================================================== */

/**
 *  @brief      Set TX shift configuration for MII Port 0
 *
 *  MISC_CONFIG is protected by the configuration lock: writes are ignored once
 *  @ref DL_ESCSS_lockConfig has been called, until the next ECAT.XRSn reset.
 *  The function asserts if called while locked.
 *
 *  @param[in]  escss       Pointer to the register overlay for the peripheral
 *  @param[in]  shiftConfig  TX0 shift value (2-bit, range 0-3)
 */
void DL_ESCSS_setTX0ShiftConfig(ESCSS_Regs *escss, uint32_t shiftConfig);

/**
 *  @brief      Set TX shift configuration for MII Port 1
 *
 *  MISC_CONFIG is protected by the configuration lock: writes are ignored once
 *  @ref DL_ESCSS_lockConfig has been called, until the next ECAT.XRSn reset.
 *  The function asserts if called while locked.
 *
 *  @param[in]  escss       Pointer to the register overlay for the peripheral
 *  @param[in]  shiftConfig  TX1 shift value (2-bit, range 0-3)
 */
void DL_ESCSS_setTX1ShiftConfig(ESCSS_Regs *escss, uint32_t shiftConfig);

/**
 *  @brief      Set the EEPROM size bound
 *
 *  MISC_CONFIG is protected by the configuration lock: writes are ignored once
 *  @ref DL_ESCSS_lockConfig has been called, until the next ECAT.XRSn reset.
 *  The function asserts if called while locked.
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *  @param[in]  size    EEPROM size bound. One of @ref DL_ESCSS_EEPROM_SIZE.
 */
void DL_ESCSS_setEEPROMSize(ESCSS_Regs *escss, DL_ESCSS_EEPROM_SIZE size);

/**
 *  @brief      Set the PHY address offset for MII management
 *
 *  MISC_CONFIG is protected by the configuration lock: writes are ignored once
 *  @ref DL_ESCSS_lockConfig has been called, until the next ECAT.XRSn reset.
 *  The function asserts if called while locked.
 *
 *  @param[in]  escss   Pointer to the register overlay for the peripheral
 *  @param[in]  phyAddr  PHY address offset (5-bit, range 0-31)
 */
void DL_ESCSS_setPHYAddress(ESCSS_Regs *escss, uint32_t phyAddr);

/* ========================================================================== */
/*  Status                                                                    */
/* ========================================================================== */

/**
 *  @brief      Read the ESCSS IP revision register
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *
 *  @return     Masked IPREVNUM value. Major revision in bits[7:4], minor in
 *              bits[3:0].
 */
__STATIC_INLINE uint32_t DL_ESCSS_getIPRevision(const ESCSS_Regs *escss)
{
    return (DL_Common_regRd32(&escss->IPREVNUM) &
            (ESCSS_IPREVNUM_IP_REV_MAJOR_MASK | ESCSS_IPREVNUM_IP_REV_MINOR_MASK));
}

/* ========================================================================== */
/*  PDI Read/Write (Process Data Interface Access)                            */
/* ========================================================================== */

/**
 *  @brief      Read a single byte from the ESC address space via PDI
 *
 *  Accesses the ESC address space (registers and DPRAM) through the PDI
 *  interface.
 *
 *  @param[in]  address  ESC address space offset from ETHERCATA_BASE
 *
 *  @return     Byte value read from the ESC address space
 */
__STATIC_INLINE uint8_t DL_ESCSS_readByte(uint16_t address)
{
    ASSERT(address < DL_ESCSS_PDI_ADDR_SPACE_SIZE_BYTES);

    uint32_t escAddress = ETHERCATA_BASE + address;
    return DL_Common_regRd8((volatile uint8_t *)escAddress);
}

/**
 *  @brief      Read a 16-bit word from the ESC address space via PDI
 *
 *  Accesses the ESC address space through the PDI interface (must be 2-byte aligned).
 *
 *  @param[in]  address  ESC address space offset from ETHERCATA_BASE (must be 2-byte aligned)
 *
 *  @return     16-bit word value read from the ESC address space
 */
__STATIC_INLINE uint16_t DL_ESCSS_readWord(uint16_t address)
{
    ASSERT(address < DL_ESCSS_PDI_ADDR_SPACE_SIZE_BYTES);

    uint32_t escAddress = ETHERCATA_BASE + address;
    return DL_Common_regRd16((volatile uint16_t *)escAddress);
}

/**
 *  @brief      Read a 32-bit double-word from the ESC address space via PDI
 *
 *  Accesses the ESC address space through the PDI interface (must be 4-byte aligned).
 *
 *  @param[in]  address  ESC address space offset from ETHERCATA_BASE (must be 4-byte aligned)
 *
 *  @return     32-bit double-word value read from the ESC address space
 */
__STATIC_INLINE uint32_t DL_ESCSS_readDWord(uint16_t address)
{
    ASSERT(address < DL_ESCSS_PDI_ADDR_SPACE_SIZE_BYTES);

    uint32_t escAddress = ETHERCATA_BASE + address;
    return DL_Common_regRd32((volatile uint32_t *)escAddress);
}

/**
 *  @brief      Write a single byte to the ESC address space via PDI
 *
 *  Accesses the ESC address space through the PDI interface.
 *
 *  @param[in]  byteVal  Byte value to write
 *  @param[in]  address  ESC address space offset from ETHERCATA_BASE
 */
__STATIC_INLINE void DL_ESCSS_writeByte(uint8_t byteVal, uint16_t address)
{
    ASSERT(address < DL_ESCSS_PDI_ADDR_SPACE_SIZE_BYTES);

    uint32_t escAddress = ETHERCATA_BASE + address;
    DL_Common_regWr8((volatile uint8_t *)escAddress, byteVal);
}

/**
 *  @brief      Write a 16-bit word to the ESC address space via PDI
 *
 *  Accesses the ESC address space through the PDI interface (must be 2-byte aligned).
 *
 *  @param[in]  wordVal  16-bit word value to write
 *  @param[in]  address  ESC address space offset from ETHERCATA_BASE (must be 2-byte aligned)
 */
__STATIC_INLINE void DL_ESCSS_writeWord(uint16_t wordVal, uint16_t address)
{
    ASSERT(address < DL_ESCSS_PDI_ADDR_SPACE_SIZE_BYTES);

    uint32_t escAddress = ETHERCATA_BASE + address;
    DL_Common_regWr16((volatile uint16_t *)escAddress, wordVal);
}

/**
 *  @brief      Write a 32-bit double-word to the ESC address space via PDI
 *
 *  Accesses the ESC address space through the PDI interface (must be 4-byte aligned).
 *
 *  @param[in]  dwordVal  32-bit double-word value to write
 *  @param[in]  address   ESC address space offset from ETHERCATA_BASE (must be 4-byte aligned)
 */
__STATIC_INLINE void DL_ESCSS_writeDWord(uint32_t dwordVal, uint16_t address)
{
    ASSERT(address < DL_ESCSS_PDI_ADDR_SPACE_SIZE_BYTES);

    uint32_t escAddress = ETHERCATA_BASE + address;
    DL_Common_regWr32((volatile uint32_t *)escAddress, dwordVal);
}

/* ========================================================================== */
/*  GPI IO Pad Selection                                                      */
/* ========================================================================== */

/**
 *  @brief      Configure which GPI pins connect to external IO pads
 *
 *  Each bit in the mask selects whether the corresponding GPI pin connects to
 *  an external IO pad (1) or is driven by GPIN_DAT (0). Only the pins set in
 *  @p pinMask are modified. Bits outside @ref DL_ESCSS_GPIN_PIN_ALL are
 *  ignored and remain 0, as required for unallocated GPI pads.
 *
 *  GPIN_SEL is protected by the configuration lock: writes are ignored once
 *  @ref DL_ESCSS_lockConfig has been called, until the next ECAT.XRSn reset.
 *  The function asserts if called while locked.
 *
 *  @param[in]  escss    Pointer to the register overlay for the peripheral
 *  @param[in]  pinMask  Bitmap of GPI pins to modify.
 *                       Bitwise OR of @ref DL_ESCSS_GPIN_PIN
 *  @param[in]  enable   true to connect the selected pins to IO pads,
 *                       false to drive them from GPIN_DAT
 */
void DL_ESCSS_setGPINIOSelect(ESCSS_Regs *escss, uint32_t pinMask, bool enable);

/**
 *  @brief      Read current GPI to IO pad selection
 *
 *  @param[in]  escss  Pointer to the register overlay for the peripheral
 *
 *  @return     Bitmap of GPI pins connected to IO pads (1) or driven by
 *              GPIN_DAT (0)
 */
__STATIC_INLINE uint32_t DL_ESCSS_getGPINIOSelect(const ESCSS_Regs *escss)
{
    const ESCSS_CONFIG_Regs *const cfgRegs = DL_ESCSS_getConfigRegsConst(escss);

    return DL_Common_regRd32(&cfgRegs->GPIN_SEL);
}

/**
 *  @brief      Connect specific GPI pins to external IO pads
 *
 *  Sets the GPIN_SEL bits in @p pinMask; other pins are unchanged. Bits
 *  outside @ref DL_ESCSS_GPIN_PIN_ALL are ignored.
 *
 *  GPIN_SEL is protected by the configuration lock: writes are ignored once
 *  @ref DL_ESCSS_lockConfig has been called, until the next ECAT.XRSn reset.
 *  The function asserts if called while locked.
 *
 *  @param[in]  escss    Pointer to the register overlay for the peripheral
 *  @param[in]  pinMask  Bitmap of GPI pins to connect to IO pads.
 *                       Bitwise OR of @ref DL_ESCSS_GPIN_PIN
 */
__STATIC_INLINE void DL_ESCSS_enableGPINIOPad(ESCSS_Regs *escss, uint32_t pinMask)
{
    ASSERT(!DL_ESCSS_isConfigRegistersLocked(escss));

    ESCSS_CONFIG_Regs *const cfgRegs = DL_ESCSS_getConfigRegs(escss);

    const uint32_t selMask = pinMask & DL_ESCSS_GPIN_PIN_ALL;

    DL_Common_updateReg(&cfgRegs->GPIN_SEL, selMask, selMask);
}

/**
 *  @brief      Drive specific GPI pins from GPIN_DAT instead of IO pads
 *
 *  Clears the GPIN_SEL bits in @p pinMask; other pins are unchanged. Bits
 *  outside @ref DL_ESCSS_GPIN_PIN_ALL are ignored.
 *
 *  GPIN_SEL is protected by the configuration lock: writes are ignored once
 *  @ref DL_ESCSS_lockConfig has been called, until the next ECAT.XRSn reset.
 *  The function asserts if called while locked.
 *
 *  @param[in]  escss    Pointer to the register overlay for the peripheral
 *  @param[in]  pinMask  Bitmap of GPI pins to disconnect from IO pads.
 *                       Bitwise OR of @ref DL_ESCSS_GPIN_PIN
 */
__STATIC_INLINE void DL_ESCSS_disableGPINIOPad(ESCSS_Regs *escss, uint32_t pinMask)
{
    ASSERT(!DL_ESCSS_isConfigRegistersLocked(escss));

    ESCSS_CONFIG_Regs *const cfgRegs = DL_ESCSS_getConfigRegs(escss);

    DL_Common_updateReg(&cfgRegs->GPIN_SEL, 0U, pinMask & DL_ESCSS_GPIN_PIN_ALL);
}

/* ========================================================================== */
/*  EtherCAT Interrupt Control                                                */
/* ========================================================================== */

/**
 *  @brief      Enable EtherCAT CPU interrupts
 *
 *  Enables the following interrupt sources at the NVIC level:
 *  - ECAT_INTn_INT_IRQn (PDI IRQ)
 *  - ECAT_SYNC0_INT_IRQn (SYNC0 pulse)
 *  - ECAT_SYNC1_INT_IRQn (SYNC1 pulse)
 *
 *  Install handlers for these interrupts before calling this function.
 *  Pending requests are not cleared, so a request that is already pending is
 *  taken as soon as the interrupt is enabled.
 *
 *  ECAT_RST_INT_IRQn is not controlled by this API.
 */
void DL_ESCSS_enableEcatInterrupts(void);

/**
 *  @brief      Disable EtherCAT CPU interrupts
 *
 *  Disables the following interrupt sources at the NVIC level:
 *  - ECAT_INTn_INT_IRQn (PDI IRQ)
 *  - ECAT_SYNC0_INT_IRQn (SYNC0 pulse)
 *  - ECAT_SYNC1_INT_IRQn (SYNC1 pulse)
 *
 *  ECAT_RST_INT_IRQn is not controlled by this API.
 */
void DL_ESCSS_disableEcatInterrupts(void);

/* ========================================================================== */
/*  EtherCAT Clock Configuration                                              */
/* ========================================================================== */

/**
 *  @brief      Configure EtherCAT clock sources and divider
 *
 *  Enables or disables the two EtherCAT-specific clock enables and sets the
 *  EtherCAT clock divider in a single call.
 *
 *  - The PHY clock gates the 25 MHz MII PHY reference clock.
 *  - The 100 MHz clock gates the EtherCAT core clock derived from MCLK.
 *  - The divider sets how MCLK is divided to produce the EtherCAT core clock;
 *    use @ref DL_SYSCTL_ETHERCAT_CLK_DIV_2 when MCLK is 200 MHz to obtain the
 *    required 100 MHz.
 *
 *  All three settings are applied in a single function to ensure they are
 *  always configured together and to reduce the chance of partially enabled
 *  clock states.
 *
 *  @param[in]  enablePhyClk     true to enable the EtherCAT PHY clock,
 *                               false to disable it
 *  @param[in]  enableEcat100Clk true to enable the 100 MHz EtherCAT core clock,
 *                               false to disable it
 *  @param[in]  divider          EtherCAT clock divider.
 *                               One of @ref DL_SYSCTL_ETHERCAT_CLK_DIV
 */
void DL_ESCSS_setEcatClock(bool enablePhyClk, bool enableEcat100Clk, DL_SYSCTL_ETHERCAT_CLK_DIV divider);

#ifdef __cplusplus
}
#endif

#endif /* DL_ESCSS_H */

/** @} */
