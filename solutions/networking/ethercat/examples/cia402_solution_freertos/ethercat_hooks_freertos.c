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

/* ========================================================================== */
/*                         Included Files                                    */
/* ========================================================================== */

#include "ethercat_hooks_freertos.h"

/* FreeRTOS includes
 * Used to drive the ESC 1ms timer from the kernel's own tick count instead of
 * a dedicated SysTick ISR -- avoids a conflict with the FreeRTOS port, which
 * owns the SysTick_Handler vector directly (see port.c). configTICK_RATE_HZ
 * must equal ESC_TICK_RATE_HZ for this to stay a 1:1 mapping. */
#include "FreeRTOS.h"
#include "task.h"

/* ========================================================================== */
/*               Private Definitions and Macros                              */
/* ========================================================================== */

/* ========================================================================== */
/*                         Private Typedefs                                  */
/* ========================================================================== */

/* ========================================================================== */
/*                  Private Function Prototypes                              */
/* ========================================================================== */

/* ========================================================================== */
/*                  Private Variable Declaration                             */
/* ========================================================================== */

static TickType_t      ESC_TimerBase;
ESC_DebugRegistersType ESC_escRegs[ESC_TEST_DEBUG_REGS_LENGTH];

/* ========================================================================== */
/*                         Public Functions                                  */
/* ========================================================================== */

uint32_t ESC_GetTimer(void)
{
    /* unsigned subtraction stays correct across tick-count wraparound */
    return (uint32_t)(xTaskGetTickCount() - ESC_TimerBase);
}

void ESC_ClearTimer(void)
{
    ESC_TimerBase = xTaskGetTickCount();
}

uint32_t ESC_TimerIncPerMilliSec(void)
{
    return (ESC_TICK_RATE_HZ / 1000U);
}

void ESC_ReadBlockISR(ESC_MemAddrType *pData, uint16_t address, uint16_t lenBytes)
{
    /* ethercat_hooks: create pointer to ESC Address */
    const void *pEscSource = (void *)(ESC_BASE_ADDR + (uint32_t)address);

    /* Copy ESC data to buffer */
    memcpy(pData, pEscSource, (size_t)lenBytes);
}

void ESC_ReadBlock(ESC_MemAddrType *pData, uint16_t address, uint16_t lenBytes)
{
    DL_ESCSS_disableEcatInterrupts();

    ESC_ReadBlockISR(pData, address, lenBytes);

    DL_ESCSS_enableEcatInterrupts();
}

void ESC_WriteBlockISR(ESC_MemAddrType *pData, uint16_t address, uint16_t lenBytes)
{
    void *pEscDest = (void *)(ESC_BASE_ADDR + (uint32_t)address);

    memcpy(pEscDest, pData, (size_t)lenBytes);
}

void ESC_WriteBlock(ESC_MemAddrType *pData, uint16_t address, uint16_t lenBytes)
{
    DL_ESCSS_disableEcatInterrupts();

    ESC_WriteBlockISR(pData, address, lenBytes);

    DL_ESCSS_enableEcatInterrupts();
}

void ESC_SetLed(uint8_t runLed, uint8_t errLed)
{
    DL_GPIO_writePinsVal(ESC_RUN_LED_GPIO_PORT, ESC_RUN_LED_GPIO_PIN, (uint32_t)(runLed));

    DL_GPIO_writePinsVal(ESC_ERR_LED_GPIO_PORT, ESC_ERR_LED_GPIO_PIN, (uint32_t)(errLed));
}

sint32 ESC_LoadedCheckEEPROM(void)
{
    sint32   retVal;
    uint16_t status;

    /* Get ESC DL Status register */
    status = DL_ESCSS_readWord(ESC_O_DL_STATUS);

    /* Check if EEPROM is loaded */
    if ((status & ESC_DL_STATUS_EEPROMLOAD_M) == ESC_DL_STATUS_EEPROMLOAD_M)
    {
        /* Get ESC EEPROM Status register */
        status = DL_ESCSS_readWord(ESC_O_EEPROM_STATUS);

        /* Check if EEPROM is loaded and device information is okay */
        if ((status & ESC_EEPROM_STATUS_EEPROMLOAD_M) == ESC_EEPROM_SUCCESS)
        {
            retVal = ESC_EEPROM_SUCCESS;
        }
        else
        {
            retVal = ESC_EEPROM_LOAD_ERROR;
        }
    }
    else
    {
        /* DL Status indicated EEPROM is not loaded */
        retVal = ESC_EEPROM_NOT_LOADED;
    }

    return retVal;
}

void ESC_ResetESC(void)
{
    DL_SYSCTL_resetPeripheral(DL_SYSCTL_RESET_ETHERCAT_CORE0);
    DL_SYSCTL_enablePower(DL_SYSCTL_PWREN_ETHERCAT_CORE0);
    DEVICE_DELAY_US(ESC_RESET_DELAY_US);
}

void ECAT_INTn_IRQHandler(void)
{
#ifdef ETHERCAT_STACK
#if AL_EVENT_ENABLED
    /* When stack is included and application event enabled, call stack PDI ISR */
    PDI_Isr();
#endif /* AL_EVENT_ENABLED */
#endif /* ETHERCAT_STACK */

    /* Acknowledge and clear interrupt */
    DL_ESCSS_clearInterruptStatus(ESCSS_BASE_ADDR, ESCSS_INTR_CLR_IRQ_CLR_MASK);
}

void ECAT_SYNC0_IRQHandler(void)
{
#ifdef ETHERCAT_STACK
#if DC_SUPPORTED
    /* When stack is included and DC is enabled, call stack Sync0 ISR */
    Sync0_Isr();
#endif /* DC_SUPPORTED */
#endif /* ETHERCAT_STACK */

    /* Acknowledge and clear interrupt */
    DL_ESCSS_clearInterruptStatus(ESCSS_BASE_ADDR, ESCSS_INTR_CLR_SYNC0_CLR_MASK);
}

void ECAT_SYNC1_IRQHandler(void)
{
#ifdef ETHERCAT_STACK
#if DC_SUPPORTED
    /* When stack is included and DC is enabled, call stack Sync1 ISR */
    Sync1_Isr();
#endif /* DC_SUPPORTED */
#endif /* ETHERCAT_STACK */

    /* Acknowledge and clear interrupt */
    DL_ESCSS_clearInterruptStatus(ESCSS_BASE_ADDR, ESCSS_INTR_CLR_SYNC1_CLR_MASK);
}

uint16 ESC_InitHW(void)
{
    uint16 retVal = 0;

    /*
     * Set application-specific timeout for waiting for EEPROM to load
     * and one for waiting for memory initialization
     */
    uint16_t eepromTimeOut = ESC_EEPROM_LOAD_TIMEOUT;
    uint16_t memoryTimeOut = ESC_MEMORY_INIT_TIMEOUT;

    DL_ESCSS_setEcatClock(APP_ESCSS_0_ECAT_PHY_CLK_ENABLE, APP_ESCSS_0_ECAT_100_CLK_ENABLE,
                          APP_ESCSS_0_ECAT_CLK_DIVIDER);

    DL_SYSCTL_enablePower(DL_SYSCTL_PWREN_ETHERCAT_SS0);
    /* Delay required before accessing ESCSS registers after enabling power */
    __asm("NOP");

    DL_ESCSS_setEEPROMSize(ESCSS_BASE_ADDR, DL_ESCSS_EEPROM_SIZE_LESS_THAN_16K);

    ESC_ResetESC();

    /* Initiate ESCSS Memory initialization */
    DL_ESCSS_initiateMemoryInit(ESCSS_BASE_ADDR);

    /* Wait for ESCSS memory initialization to complete */
    if (!DL_ESCSS_waitMemoryInitDone(ESCSS_BASE_ADDR, memoryTimeOut))
    {
        return ESC_HW_INIT_FAIL_MEMORY;
    }
    /* Wait (with time out) for EEPROM to be loaded */
    while (ESC_LoadedCheckEEPROM() != ESC_EEPROM_SUCCESS)
    {
        eepromTimeOut--;

        /* On time out, return fail */
        if (eepromTimeOut == 0U)
        {
            return ESC_HW_INIT_FAIL_EEPROM;
        }
    }

    /*
     * Initialize AL Event Mask to zero to prevent ESC interrupts until
     * set during stack state transition to SAFEOP
     */
    DL_ESCSS_writeDWord(0UL, ESC_O_AL_EVENTMASK);

    /* Enable ECAT/PDI, Sync0, and Sync1 interrupts in ESCSS */

    DL_ESCSS_enableInterrupt(ESCSS_BASE_ADDR,
                             DL_ESCSS_INTERRUPT_PDI_IRQ | DL_ESCSS_INTERRUPT_SYNC0 | DL_ESCSS_INTERRUPT_SYNC1);

    /* Connect ESCSS Sync0/1 signals to respective interrupts in NVIC */
    DL_ESCSS_enableSync0NVICRoute(ESCSS_BASE_ADDR);
    DL_ESCSS_enableSync1NVICRoute(ESCSS_BASE_ADDR);

    DL_ESCSS_enableEcatInterrupts();

    return retVal;
}

void ESC_ReleaseHW(void)
{
    /* Intentionally empty - Implementation is left to the end user */
}

void ESC_DebugUpdateESCRegLogs(void)
{
    uint16_t i = 0U;

    while ((i < ESC_TEST_DEBUG_REGS_LENGTH) && (ESC_escRegs[i].Address != 0xFFFFU))
    {
        ESC_escRegs[i].Data = DL_ESCSS_readWord(ESC_escRegs[i].Address);
        i++;
    }
}

void ESC_DebugAddESCRegsAddress(uint16_t address)
{
    uint16_t i;

    for (i = 0U; i < ESC_TEST_DEBUG_REGS_LENGTH; i++)
    {
        if (ESC_escRegs[i].Address == 0xFFFFU)
        {
            ESC_escRegs[i].Address = address;
            break;
        }
    }
}

void ESC_DebugInitESCRegLogs(void)
{
    uint16_t i = 0U;

    for (i = 0U; i < ESC_TEST_DEBUG_REGS_LENGTH; i++)
    {
        ESC_escRegs[i].Address = 0xFFFFU;
        ESC_escRegs[i].Data    = 0xFFFFU;
    }
}

void ESC_DebugSetupESCRegLogs(void)
{
    DL_ESCSS_enableDebugAccess(ESCSS);

    ESC_DebugInitESCRegLogs();
    ESC_DebugAddESCRegsAddress(0x0U);    /* Type, Revision */
    ESC_DebugAddESCRegsAddress(0x2U);    /* Build */
    ESC_DebugAddESCRegsAddress(0x4U);    /* FMMUs, SyncManagers Supported */
    ESC_DebugAddESCRegsAddress(0x8U);    /* ESC Supported Features */
    ESC_DebugAddESCRegsAddress(0x100U);  /* DL Control */
    ESC_DebugAddESCRegsAddress(0x102U);  /* DL Control (Extended) */
    ESC_DebugAddESCRegsAddress(0x110U);  /* DL Status */
    ESC_DebugAddESCRegsAddress(0x134U);  /* AL Status Code */
    ESC_DebugAddESCRegsAddress(0x300U);  /* RX Error Counter Port 0 (Invalid Frame/RX Err) */
    ESC_DebugAddESCRegsAddress(0x302U);  /* RX Error Counter Port 1 (Invalid Frame/RX Err) */
    ESC_DebugAddESCRegsAddress(0x304U);  /* RX Error Counter Port 2 (Invalid Frame/RX Err) */
    ESC_DebugAddESCRegsAddress(0x306U);  /* RX Error Counter Port 3 (Invalid Frame/RX Err) */
    ESC_DebugAddESCRegsAddress(0x30CU);  /* ECAT Processing Unit Error Counter */
    ESC_DebugAddESCRegsAddress(0x310U);  /* Lost Link Counter 1 */
    ESC_DebugAddESCRegsAddress(0x312U);  /* Lost Link Counter 2 */
    ESC_DebugAddESCRegsAddress(0x510U);  /* MII Control/Status */
    ESC_DebugAddESCRegsAddress(0x512U);  /* PHY Address */
    ESC_DebugAddESCRegsAddress(0x514U);  /* PHY Data */
    ESC_DebugAddESCRegsAddress(0x516U);  /* MII ECAT Access State */
    ESC_DebugAddESCRegsAddress(0x518U);  /* PHY Port Status (1) */
    ESC_DebugAddESCRegsAddress(0x51AU);  /* PHY Port Status (2) */
    ESC_DebugAddESCRegsAddress(0x1000U); /* First data word of ESC RAM */
}

/* End of File */
