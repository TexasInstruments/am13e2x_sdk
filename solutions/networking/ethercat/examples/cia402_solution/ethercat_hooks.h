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
 * \defgroup ESC_api ESC HAL API
 * \ingroup HAL_AM13E232X
 * \brief Hardware Abstraction Layer for EtherCAT Slave Controller Subsystem (ESC)
 *
 * This module provides APIs for accessing the EtherCAT Slave Controller (ESC)
 * registers and DPRAM (Distributed Processor RAM) through the PDI (Process Data
 * Interface). The APIs support interrupt-safe and interrupt-disabled variants for
 * register read/write operations at byte, word (16-bit), and double-word (32-bit)
 * access sizes.
 *
 * @{
 */
#ifndef ETHERCAT_HOOKS_H
#define ETHERCAT_HOOKS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "device.h"
#include "Std_Types.h"
#include "dl_escss.h"
#include "dl_gpio.h"
#include "dl_sysctl.h"
#include "arch_interrupt.h"
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "ti_sdk_dl_config.h"

#ifdef ETHERCAT_STACK
#include "ecat_def.h"
#endif /* ETHERCAT_STACK */

/* ========================================================================== */
/*               Public Definitions and Macros                               */
/* ========================================================================== */

/** \brief ESC Base Address */
#define ESC_BASE_ADDR   ETHERCATA_BASE
/** \brief ESCSS Base Address */
#define ESCSS_BASE_ADDR ESCSS
/**
 * \anchor ESC_registers
 * \name ESC Register Offsets
 * @{
 */

/** \brief ESC DL Status register offset */
#define ESC_O_DL_STATUS     (0x0110U)
/** \brief ESC PDI Control register offset */
#define ESC_O_PDI_CONTROL   (0x0140U)
/** \brief ESC AL Event Mask register offset */
#define ESC_O_AL_EVENTMASK  (0x0204U)
/** \brief ESC EEPROM Status register offset */
#define ESC_O_EEPROM_STATUS (0x0502U)

/** @} */

/**
 * \anchor ESC_register_masks
 * \name ESC Register Masks
 * @{
 */

/** \brief ESC DL Status EEPROM loaded mask */
#define ESC_DL_STATUS_EEPROMLOAD_M     (0x1U)
/** \brief ESC EEPROM Status EEPROM loaded mask */
#define ESC_EEPROM_STATUS_EEPROMLOAD_M (0x1000U)

/** @} */

/**
 * \anchor ESC_hw_init_status
 * \name Hardware Initialization Status Codes
 * @{
 */

/** \brief Hardware initialization succeeded */
#define ESC_HW_INIT_SUCCESS     (0)
/** \brief Hardware initialization failed */
#define ESC_HW_INIT_FAIL        (1)
/** \brief Hardware initialization failed: ESCSS memory init timed out */
#define ESC_HW_INIT_FAIL_MEMORY (2)
/** \brief Hardware initialization failed: EEPROM load timed out */
#define ESC_HW_INIT_FAIL_EEPROM (3)

/** @} */

/** \brief Number of ESC registers tracked in the debug log */
#define ESC_TEST_DEBUG_REGS_LENGTH (32U)

/**
 * \anchor ESC_led_gpio
 * \name EtherCAT Run/Error LED GPIO Configuration
 *
 * Indirection point for the run/error LED GPIOs used by ESC_SetLed(). Points
 * at the SysConfig-generated macros for the current LED instance; update
 * these if the SysConfig instance name changes.
 * @{
 */

/** \brief GPIO port for the EtherCAT run LED */
#define ESC_RUN_LED_GPIO_PORT APP_ESCSS_0_LED_RUN_PORT
/** \brief GPIO pin mask for the EtherCAT run LED */
#define ESC_RUN_LED_GPIO_PIN  APP_ESCSS_0_LED_RUN_PIN
/** \brief GPIO port for the EtherCAT error LED */
#define ESC_ERR_LED_GPIO_PORT APP_ESCSS_0_LED_ERR_PORT
/** \brief GPIO pin mask for the EtherCAT error LED */
#define ESC_ERR_LED_GPIO_PIN  APP_ESCSS_0_LED_ERR_PIN

/** @} */

/** \brief Timer tick rate in Hz, used to compute the timer increment per
 *         millisecond in ESC_TimerIncPerMilliSec(). Reconfigure this to match
 *         the actual rate at which the interrupt calls ESC_TimerTick() -- e.g.
 *         if the SysTick period configured in SysConfig is changed from its
 *         default of 1 ms. The SysTick period must not exceed 1 ms */
#define ESC_TICK_RATE_HZ (1000U)

/**
 * \anchor ESC_init_timeouts
 * \name Hardware Initialization Timeouts
 * @{
 */

/** \brief EEPROM load timeout (iteration count) */
#define ESC_EEPROM_LOAD_TIMEOUT (0x1000U)
/** \brief Memory initialization timeout (iteration count) */
#define ESC_MEMORY_INIT_TIMEOUT (0x300U)
/** \brief Delay after ESC reset, in microseconds */
#define ESC_RESET_DELAY_US      (1000U)

/** @} */

/* ========================================================================== */
/*                         Public Typedefs                                   */
/* ========================================================================== */

/** \brief ESC memory address access size */
typedef uint8_t ESC_MemAddrType;

/** \brief Single entry of the ESC register debug log */
typedef struct
{
    uint16_t Address;
    uint16_t Data;
} ESC_DebugRegistersType;

/** \brief Watchable ESC register log (updated by ESC_DebugUpdateESCRegLogs) */
extern ESC_DebugRegistersType ESC_escRegs[ESC_TEST_DEBUG_REGS_LENGTH];

/**
 * \anchor ESC_eeprom_status
 * \name EEPROM Load Status Codes
 * @{
 */

/** \brief EEPROM loaded successfully */
#define ESC_EEPROM_SUCCESS    (0)
/** \brief EEPROM not loaded as per the ESC DL register status */
#define ESC_EEPROM_NOT_LOADED (3)
/** \brief EEPROM control status register indicates load error */
#define ESC_EEPROM_LOAD_ERROR (4)

/** @} */

/* ========================================================================== */
/*                      EtherCAT Stack Functions                             */
/* ========================================================================== */

#ifdef ETHERCAT_STACK
extern void Sync0_Isr(void);
extern void PDI_Isr(void);
extern void Sync1_Isr(void);
#endif /* ETHERCAT_STACK */

/* ========================================================================== */
/*                         Public Functions                                  */
/* ========================================================================== */

/**
 * \brief Increments the Timer Tick Count
 *
 * This function increments the timer counter. Intended to be called once per
 * tick from a periodic timer interrupt configured at \e ESC_TICK_RATE_HZ.
 */
void ESC_TimerTick(void);

/**
 * \brief Gets the Current Timer Value
 *
 * This function returns the current timer counter value.
 *
 * \return Current timer tick count
 */
uint32_t ESC_GetTimer(void);

/**
 * \brief Clears the Timer Value
 *
 * This function resets the timer counter to zero.
 */
void ESC_ClearTimer(void);

/**
 * \brief Get the Timer Increment Value
 *
 * This function returns the number of timer ticks per millisecond, computed
 * from \e ESC_TICK_RATE_HZ.
 *
 * \return Number of timer ticks per millisecond
 */
uint32_t ESC_TimerIncPerMilliSec(void);

/**
 * \brief Reads the ESC Data into Local Buffer
 *
 * This function is used to access the ESC registers and the DPRAM area. The
 * function reads the requested number of bytes from the ESC address and copies
 * the data into the data buffer specified.
 *
 * \param[out] pData Pointer to local destination buffer. Type depends on host
 *             controller architecture, detailed in ecat_def.h or the Slave
 *             Stack Code Tool
 * \param[in] address EtherCAT slave controller offset address in bytes
 * \param[in] lenBytes Access size in bytes
 */
void ESC_ReadBlockISR(ESC_MemAddrType *pData, uint16_t address, uint16_t lenBytes);

/**
 * \brief Reads the ESC Data into Local Buffer with interrupts disabled
 *
 * This function disables interrupts, reads the requested number of bytes
 * from the ESC address into the data buffer specified, and re-enables
 * interrupts.
 *
 * \param[out] pData Pointer to local destination buffer. Type depends on host
 *             controller architecture, detailed in ecat_def.h or the Slave
 *             Stack Code Tool
 * \param[in] address EtherCAT slave controller offset address in bytes
 * \param[in] lenBytes Access size in bytes
 */
void ESC_ReadBlock(ESC_MemAddrType *pData, uint16_t address, uint16_t lenBytes);

/**
 * \brief Writes the Local Buffer Data into the ESC Memory
 *
 * This function writes the requested number of bytes from the data buffer into
 * the specified ESC addresses.
 *
 * \param[in] pData Pointer to local source buffer. Type depends on host
 *            controller architecture, detailed in ecat_def.h or the Slave
 *            Stack Code Tool
 * \param[in] address EtherCAT slave controller offset address in bytes
 * \param[in] lenBytes Access size in bytes
 */
void ESC_WriteBlockISR(ESC_MemAddrType *pData, uint16_t address, uint16_t lenBytes);

/**
 * \brief Writes the Local Buffer Data into the ESC Memory with interrupts
 *        disabled
 *
 * This function disables interrupts, writes the requested number of bytes
 * from the data buffer into the specified ESC addresses, and re-enables
 * interrupts.
 *
 * \param[in] pData Pointer to local source buffer. Type depends on host
 *            controller architecture, detailed in ecat_def.h or the Slave
 *            Stack Code Tool
 * \param[in] address EtherCAT slave controller offset address in bytes
 * \param[in] lenBytes Access size in bytes
 */
void ESC_WriteBlock(ESC_MemAddrType *pData, uint16_t address, uint16_t lenBytes);

/**
 * \brief Updates the EtherCAT Run and Error LEDs
 *
 * This function updates the EtherCAT run and error LEDs, as defined by
 * the SysConfig macros.
 *
 * \param[in] runLed EtherCAT run LED state
 * \param[in] errLed EtherCAT error LED state
 */
void ESC_SetLed(uint8_t runLed, uint8_t errLed);

/**
 * \brief Checks if EEPROM was Loaded
 *
 * This function checks if the EEPROM load happened properly by reading the
 * EEPROM LOADED register bit in the DL register. Recommended to be called by
 * applications during startup and after an EEPROM reload. Note: ESC RAM access
 * via PDI is blocked until EEPROM is loaded correctly.
 *
 * \return Returns 0 on success, positive error code on failure
 */
sint32 ESC_LoadedCheckEEPROM(void);

/**
 * \brief Reset the ESC
 *
 * This function resets the ESC peripheral.
 */
void ESC_ResetESC(void);

/**
 * \brief Initializes the Device for EtherCAT
 *
 * This function initializes the host controller, interrupts, SYNC signals,
 * PDI, and other necessary peripherals.
 *
 * \return Returns 0 on success, negative error code on failure
 */
uint16 ESC_InitHW(void);

/**
 * \brief Releases the Device Resources
 *
 * This function releases the allocated device resources. Implementation is
 * left to the end user and currently performs no action.
 */
void ESC_ReleaseHW(void);

/**
 * \brief Reloads local RAM with ESC register values
 *
 * Updates the debug register log using the PDI interface.
 */
void ESC_DebugUpdateESCRegLogs(void);

/**
 * \brief Adds an ESC register address to the debug log
 *
 * \param[in] address ESC register or memory byte address to read
 */
void ESC_DebugAddESCRegsAddress(uint16_t address);

/**
 * \brief Initializes the ESC register read log array
 */
void ESC_DebugInitESCRegLogs(void);

/**
 * \brief Enables debug access and populates the ESC register debug log
 *
 * Enables ESC debug register access and adds the standard set of ESC
 * registers (device identification, DL control/status, MII/PHY status,
 * and the first DPRAM word) to the debug log for monitoring.
 */
void ESC_DebugSetupESCRegLogs(void);

#ifdef __cplusplus
}
#endif

#endif /* ETHERCAT_HOOKS_H */

/** @} */
