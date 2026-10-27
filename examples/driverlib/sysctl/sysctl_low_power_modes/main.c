/*
 * Copyright (c) 2025, Texas Instruments Incorporated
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

#include "string.h"

/* SDK includes */
#include "device.h"
#include "log.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */
void App_EnterLPM(void);
void App_Log_Uart_StringOutput(const char *str);
void App_Log_Uart_CharOutput(const char ch);

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */
volatile bool    App_Timer_ISR_Flag = false;
volatile bool    App_WWDT_ISR_Flag  = false;
volatile bool    App_GPIO_ISR_Flag  = false;
volatile uint8_t App_Error_Count    = 0;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main(void)
{
    /* **NOTE**
       This example should be run with debug session closed or target disconnected.
       Refer to README for more details.
    */

    /* Initialize all peripherals */
    Device_Init();
    SYSCFG_DL_init();

    /* Disable Watchdog. Start only before entering LPM mode */
    DL_WWDT_reset(APP_WWDT_0_INST);

    /* Register the LOG output to UART*/
    LOG_REGISTER_OUTPUT(App_Log_Uart_StringOutput, App_Log_Uart_CharOutput);

    LOG("\n[Main] Press Wake button to start the example ..\n");
    while (!App_GPIO_ISR_Flag)
        ;

    /*----------------------------------------------------*/
    /* Enter Sleep Mode and wake up using Timer interrupt */
    /*----------------------------------------------------*/
    LOG("\n[Main] Entering SLEEP Mode\n");
    DL_SYSCTL_setPowerPolicyRUNSLEEP();
    App_EnterLPM();

    if (App_Timer_ISR_Flag)
    {
        LOG("[Main] Device woken up by Timer Interrupt\n");
    }
    else
    {
        LOG("[Main] Error!!\n");
        App_Error_Count++;
    }
    while (!App_WWDT_ISR_Flag)
        ;

    /*----------------------------------------------------*/
    /* Enter Stop Mode and wake up using Watchdog interrupt */
    /*----------------------------------------------------*/
    LOG("\n[Main] Entering STOP Mode\n");
    DL_SYSCTL_setPowerPolicySTOP();
    App_EnterLPM();

    if (App_WWDT_ISR_Flag)
    {
        LOG("[Main] Device woken up by Watchdog Interrupt\n");
    }
    else
    {
        LOG("[Main] Error!!\n");
        App_Error_Count++;
    }

    while (!App_Timer_ISR_Flag)
        ;

    /*----------------------------------------------------*/
    /* Enter Standby0 Mode and wake up using GPIO interrupt */
    /*----------------------------------------------------*/
    LOG("\n[Main] Entering STANDBY0 Mode\n");
    LOG("[Main] Press Wake button to wake up ..\n");
    DL_SYSCTL_setPowerPolicySTANDBY0();
    App_EnterLPM();

    if (App_GPIO_ISR_Flag)
    {
        LOG("[Main] Device woken up by GPIO Interrupt\n");
    }
    else
    {
        LOG("[Main] Error!!\n");
        App_Error_Count++;
    }

    while (!App_Timer_ISR_Flag)
        ;
    while (!App_WWDT_ISR_Flag)
        ;

    /*----------------------------------------------------*/
    /* Enter Standby1 Mode and wake up using GPIO interrupt */
    /*----------------------------------------------------*/
    LOG("\n[Main] Entering STANDBY1 Mode\n");
    LOG("[Main] Press Wake button to wake up ..\n");
    DL_SYSCTL_setPowerPolicySTANDBY1();
    App_EnterLPM();

    if (App_GPIO_ISR_Flag)
    {
        LOG("[Main] Device woken up by GPIO Interrupt\n");
    }
    else
    {
        LOG("[Main] Error!!\n");
        App_Error_Count++;
    }

    while (!App_Timer_ISR_Flag)
        ;
    while (!App_WWDT_ISR_Flag)
        ;

    if (App_Error_Count == 0)
    {
        LOG("\nExample PASS!\n");
    }
    else
    {
        LOG("\nExample FAIL!\n");
    }

    DL_WWDT_reset(APP_WWDT_0_INST);
    DL_TimerG_reset(APP_TIMER_0_INST);

    return 0;
}

void App_EnterLPM(void)
{
    /* Delay to ensure LOGs are complete */
    DEVICE_DELAY_MS(100);

    /* Clear the ISR Flags*/
    App_Timer_ISR_Flag = false;
    App_WWDT_ISR_Flag  = false;
    App_GPIO_ISR_Flag  = false;

    /* Enable Watchdog */
    DL_WWDT_reset(APP_WWDT_0_INST);
    DL_WWDT_enablePower(APP_WWDT_0_INST);
    while (DL_WWDT_isPowerEnabled(APP_WWDT_0_INST) == false)
        ;
    SYSCFG_DL_APP_WWDT_0_init();

    /* Start the Timer.
       Timer can only wakeup the device from Sleep mode.
       Keeping this enabled in all modes to showcase timer is non functional in other modes*/
    DL_TimerG_startCounter(APP_TIMER_0_INST);

    __WFI();
}

/* Watchdog ISR */
void APP_WWDT_0_INT_Handler()
{
    LOG("[Watchdog ISR]\n");
    App_WWDT_ISR_Flag = true;
}

/* Timer ISR */
void APP_TIMER_0_INT_Handler()
{
    LOG("[Timer ISR]\n");
    App_Timer_ISR_Flag = true;
}

/* GPIO ISR */
void GPIO_PORT1_INT_Handler()
{
    LOG("[GPIO ISR]\n");
    App_GPIO_ISR_Flag = true;
}

/* Output a string to UART */
void App_Log_Uart_StringOutput(const char *str)
{
    size_t i;
    size_t length = strlen(str);

    for (i = 0; i < length; i++)
    {
        DL_UART_transmitDataBlocking(APP_UART_0_INST, str[i]);
    }
}

/* Output a single character to UART */
void App_Log_Uart_CharOutput(const char ch)
{
    DL_UART_transmitDataBlocking(APP_UART_0_INST, ch);
}
