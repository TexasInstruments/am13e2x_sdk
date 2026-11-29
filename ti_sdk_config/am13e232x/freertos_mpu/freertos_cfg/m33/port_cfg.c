// This file is AUTO GENERATED, DO NOT EDIT manually

/*
 * Copyright (c) 2024, Texas Instruments Incorporated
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

/*
 * This file implements missing FreeRTOS-Kernel port functions,
 * which are device and config dependent
 */

#include "FreeRTOS.h"
#include "task.h"

#include "stdbool.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/* If 'configSYSTICK_CLOCK_HZ' is not defined, 'port.c' will set this to 'configCPU_CLOCK_HZ'
 * and the CLK bit is set in SysTick configuration register (to clock at same frequency as the core).
 * Hence do the same here to get the right SysTick frequency. */
#ifndef configSYSTICK_CLOCK_HZ
#define configSYSTICK_CLOCK_HZ (configCPU_CLOCK_HZ)
#endif

#define PORT_SYSTICK_PERIOD_COUNTS (uint32_t)((configSYSTICK_CLOCK_HZ / configTICK_RATE_HZ))

/* Following is a copy of required portNVIC macros defined 'port.c'
 * to use for 64-bit run time counter value measurement. */
#define portNVIC_SYSTICK_CTRL_REG          (*((volatile uint32_t *)0xe000e010))
#define portNVIC_SYSTICK_CURRENT_VALUE_REG (*((volatile uint32_t *)0xe000e018))
#define portNVIC_SYSTICK_COUNT_FLAG_BIT    (1UL << 16UL)

/* SysTick current value register is a 24-bit counter; mask upper reserved bits to sanitize HW register reads */
#define PORT_SYSTICK_CURRENT_VALUE_MASK (0x00FFFFFFU)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

#if (configSUPPORT_STATIC_ALLOCATION == 1)

static StaticTask_t xIdleTaskTCB;
static StackType_t  uxIdleTaskStack[configMINIMAL_STACK_SIZE] __attribute__((aligned(portBYTE_ALIGNMENT)));

#if (configUSE_TIMERS == 1)

static StaticTask_t xTimerTaskTCB;
static StackType_t  uxTimerTaskStack[configTIMER_TASK_STACK_DEPTH] __attribute__((aligned(portBYTE_ALIGNMENT)));

#endif /* configUSE_TIMERS == 1 */
#endif /* configSUPPORT_STATIC_ALLOCATION == 1 */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/*
 * Get current time in units of timer cycles, 64b resolution
 *
 * This function is used to calculate CPU load in FreeRTOS.
 * This is a relatively expensive function since we want to return a
 * 64b cycle count. We could return a 32b cycle count, however
 * FreeRTOS load calculation gives wrong results when used with 32b
 * counter
 *
 * Recommend to keep configGENERATE_RUN_TIME_STATS as 0 to avoid
 * this call in FreeRTOS Kernel and improve task switch latency
 * in general
 *
 */
uint64_t ullPortGetRunTimeCounterValue(void)
{
    uint64_t ts64;
    uint32_t tick1, tick2, sysTickCount1, sysTickCount2;
    bool     isSysTickOverflow;

    // TODO: Make sure reading the SysTick counter value as well reading the SysTick control & status register
    //       (to check count flag) doesn't conflict with 'vPortSuppressTicksAndSleep' (when 'configUSE_TICKLESS_IDLE'
    //       is enabled) which also checks for the count flag as well as reset the SysTick counter value in some cases.
    //       Also the count flag is cleared automatically when SysTick control & status register is read (Since it
    //       indicates whether the counter has counted to zero since the last read of the register)
    do
    {
        /* Read the current tick count and SysTick count value */
        tick1         = xTaskGetTickCountFromISR();
        sysTickCount1 = portNVIC_SYSTICK_CURRENT_VALUE_REG & PORT_SYSTICK_CURRENT_VALUE_MASK;

        /*
         * Check if the SysTick has overflowed.
         * This is to handle cases in which this function is invoked from critical sections with
         * interrupts disabled and hence tick count won't increment even in case of
         * overflow in SysTick count.
         *
         * When interrupts are enabled later, SysTick_Handler will update the tick count and will explicitly clear the
         * count flag by a dummy read of portNVIC_SYSTICK_CTRL_REG. This is to avoid the case of this flag bit being set
         * even after the SysTick ISR have incremented the tick count.
         */
        isSysTickOverflow = (portNVIC_SYSTICK_CTRL_REG & portNVIC_SYSTICK_COUNT_FLAG_BIT) != 0;

        /* Read the timer count and SysTick count value again for consistency */
        sysTickCount2 = portNVIC_SYSTICK_CURRENT_VALUE_REG & PORT_SYSTICK_CURRENT_VALUE_MASK;
        tick2         = xTaskGetTickCountFromISR();
    } while ((tick1 != tick2) || (sysTickCount1 < sysTickCount2));

    /* Handle the overflow case */
    if (isSysTickOverflow != 0U)
    {
        tick2++;
    }

    /* Get the current time in SysTick cycles */
    ts64 = (tick2 * (uint64_t)PORT_SYSTICK_PERIOD_COUNTS) + (PORT_SYSTICK_PERIOD_COUNTS - sysTickCount2);

    return ts64;
}

void vPortConfigureTimerForRunTimeStats(void)
{
    /* nothing to do, tick timer is used for run time stats as well */
}

uint64_t ullPortRunTimeCounterValueToUsec(uint64_t counterValue)
{
    uint64_t usec = 0;

    /* 64 bit counterValue multiplied by 1000000U for conversion to us may result in overflow.
     * Hence instead multiply by 1000U and divide configSYSTICK_CLOCK_HZ by 1000U.
     * Assumption is configSYSTICK_CLOCK_HZ is a multiple of 1KHz  */
    usec = (counterValue * 1000U) / (configSYSTICK_CLOCK_HZ / 1000U);

    return usec;
}

#if (configCHECK_FOR_STACK_OVERFLOW > 0)

/* configCHECK_FOR_STACK_OVERFLOW is set to 1, so the application must provide an
 * implementation of vApplicationStackOverflowHook()
 */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName);
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask;
    (void)pcTaskName;
    configASSERT(0);
}

#endif

#if (configSUPPORT_STATIC_ALLOCATION == 1)

/* configSUPPORT_STATIC_ALLOCATION is set to 1, so the application must provide an
 * implementation of vApplicationGetIdleTaskMemory() to provide the memory that is
 * used by the Idle task.
 */

void vApplicationGetIdleTaskMemory(StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer,
                                   configSTACK_DEPTH_TYPE *puxIdleTaskStackSize)
{
    /* Pass out a pointer to the StaticTask_t structure in which the Idle task’s
     * state will be stored.
     */
    *ppxIdleTaskTCBBuffer = &xIdleTaskTCB;

    /* Pass out the array that will be used as the Idle task’s stack. */
    *ppxIdleTaskStackBuffer = uxIdleTaskStack;

    /* Pass out the size of the array pointed to by *ppxIdleTaskStackBuffer.
     * Note that, as the array is necessarily of type StackType_t,
     * configMINIMAL_STACK_SIZE is specified in words, not bytes.
     */
    *puxIdleTaskStackSize = configMINIMAL_STACK_SIZE;
}

#endif

#if (configSUPPORT_STATIC_ALLOCATION == 1) && (configUSE_TIMERS == 1)

/* configSUPPORT_STATIC_ALLOCATION and configUSE_TIMERS are both set to 1, so the
 * application must provide an implementation of vApplicationGetTimerTaskMemory()
 * to provide the memory that is used by the Timer service task.
 */
void vApplicationGetTimerTaskMemory(StaticTask_t **ppxTimerTaskTCBBuffer, StackType_t **ppxTimerTaskStackBuffer,
                                    configSTACK_DEPTH_TYPE *pulTimerTaskStackSize);
void vApplicationGetTimerTaskMemory(StaticTask_t **ppxTimerTaskTCBBuffer, StackType_t **ppxTimerTaskStackBuffer,
                                    configSTACK_DEPTH_TYPE *pulTimerTaskStackSize)
{
    /* Pass out a pointer to the StaticTask_t structure in which the Timer
     * task’s state will be stored.
     */
    *ppxTimerTaskTCBBuffer = &xTimerTaskTCB;

    /* Pass out the array that will be used as the Timer task’s stack. */
    *ppxTimerTaskStackBuffer = uxTimerTaskStack;

    /* Pass out the size of the array pointed to by *ppxTimerTaskStackBuffer.
     * Note that, as the array is necessarily of type StackType_t,
     * configTIMER_TASK_STACK_DEPTH is specified in words, not bytes.
     */
    *pulTimerTaskStackSize = configTIMER_TASK_STACK_DEPTH;
}

#endif

#if (configUSE_MALLOC_FAILED_HOOK == 1)

void vApplicationMallocFailedHook(void)
{
    configASSERT(0);
}

#endif

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
