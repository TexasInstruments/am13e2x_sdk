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

/* SDK includes */
#include "device.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* FreeRTOS includes */
#include "FreeRTOS.h"
#include "task.h"

/* App includes */
#include "ethercat_hooks_freertos.h"

/* EtherCAT stack includes
 * USE_DEFAULT_MAIN is set to 0 for this build (see ecat_def.h), so the SSC
 * tool does not generate main() in cia402appl.c -- this file supplies the
 * FreeRTOS entry point and the single task that drives MainInit()/MainLoop().
 */
#include "applInterface.h"
#include "ecatappl.h"
#include "ecatslv.h"
#include "cia402appl.h"

/* ========================================================================== */
/*               Private Definitions and Macros                              */
/* ========================================================================== */

#define ETHERCAT_MAIN_TASK_STACK_SIZE_WORDS (4096U / sizeof(configSTACK_DEPTH_TYPE))

#define ETHERCAT_MAIN_TASK_PRIORITY (configMAX_PRIORITIES - 2)

/* ========================================================================== */
/*                  Private Function Prototypes                              */
/* ========================================================================== */

/* Defined in the SSC generated cia402appl.c but not declared in cia402appl.h,
 * since only the generated main() used them. Declared here to avoid editing the
 * generated stack files. */
extern UINT16 CiA402_Init(void);
extern void   CiA402_DeallocateAxis(void);

static void EtherCAT_MainTask(void *argsPtr);

/* ========================================================================== */
/*                  Private Variable Declaration                             */
/* ========================================================================== */

static StackType_t EtherCAT_MainTaskStack[ETHERCAT_MAIN_TASK_STACK_SIZE_WORDS]
    __attribute__((aligned(portBYTE_ALIGNMENT)));

static StaticTask_t EtherCAT_MainTaskObj;

static TaskHandle_t EtherCAT_MainTaskHandle;

/* ========================================================================== */
/*                         Public Functions                                  */
/* ========================================================================== */

int main(void)
{
    /* Clocks must be configured before the scheduler starts, since FreeRTOS
     * derives the SysTick reload value from configCPU_CLOCK_HZ. */
    SYSCFG_DL_init();

    EtherCAT_MainTaskHandle =
        xTaskCreateStatic(EtherCAT_MainTask, "EcatMain", ETHERCAT_MAIN_TASK_STACK_SIZE_WORDS, NULL,
                          ETHERCAT_MAIN_TASK_PRIORITY, EtherCAT_MainTaskStack, &EtherCAT_MainTaskObj);
    configASSERT(EtherCAT_MainTaskHandle != NULL);

    vTaskStartScheduler();

    /* it should not come here */
    configASSERT(0);

    return 0;
}

/* ========================================================================== */
/*                         Private Functions                                 */
/* ========================================================================== */

static void EtherCAT_MainTask(void *argsPtr)
{
    (void)argsPtr;

    /* initialize the Hardware and the EtherCAT Slave Controller */
    configASSERT(HW_Init() == ESC_HW_INIT_SUCCESS);

    MainInit();

    /* Initialize Axes structures */
    CiA402_Init();

    /* Create basic mapping */
    (void)APPL_GenerateMapping(&nPdInputSize, &nPdOutputSize);

    bRunApplication = TRUE;
    while (bRunApplication == TRUE)
    {
        MainLoop();

        /* Process data is handled in the PDI/Sync ISRs; MainLoop() only covers
         * mailbox, ESM and the CiA402 state machine, so give lower-priority
         * tasks a chance to run each tick. */
        vTaskDelay(1U);
    }

    CiA402_DeallocateAxis();

    HW_Release();

    vTaskDelete(EtherCAT_MainTaskHandle);
}
