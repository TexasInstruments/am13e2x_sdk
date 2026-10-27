/*
 *  Copyright (C) 2025 Texas Instruments Incorporated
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

/* SDK includes */
#include "device.h"
#include "log.h"
#include "arch_interrupt.h"
#include "arch_cpu.h"

/* FreeRTOS includes */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* Standard includes */
#include "inttypes.h"

/* App includes */
#include "app_cfg.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_TASK_SWITCH_MAIN_TASK_STACK_SIZE_STACK_WORDS (2048U / sizeof(configSTACK_DEPTH_TYPE))
#define APP_TASK_SWITCH_PONG_TASK_STACK_SIZE_STACK_WORDS (1024U / sizeof(configSTACK_DEPTH_TYPE))

#define APP_TASK_SWITCH_MAIN_TASK_PRIORITY (configMAX_PRIORITIES - 1)
#define APP_TASK_SWITCH_PONG_TASK_PRIORITY (configMAX_PRIORITIES - 2) /* Priority lower than main task */

#define APP_TASK_SWITCH_LOOP_COUNT (1000U)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

static void App_TaskSwitch_MainTask(void *argsPtr);
static void App_TaskSwitch_PongTask(void *argsPtr);

static void    App_TaskSwitch_Init(void);
static int32_t App_TaskSwitch_RegisterInterrupt(uint32_t intrNum, uint32_t intrPriority,
                                                Arch_Interrupt_HandlerType handler);
static void    App_TaskSwitch_UnRegisterInterrupt(uint32_t intrNum);

ARCH_CPU_INTERRUPT_ATTRIBUTE static void App_TaskSwitch_MainIsr(void);
ARCH_CPU_INTERRUPT_ATTRIBUTE static void App_TaskSwitch_PongIsr(void);

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

static StackType_t App_TaskSwitch_MainTaskStack[APP_TASK_SWITCH_MAIN_TASK_STACK_SIZE_STACK_WORDS]
    __attribute__((aligned(portBYTE_ALIGNMENT)));
static StackType_t App_TaskSwitch_PongTaskStack[APP_TASK_SWITCH_PONG_TASK_STACK_SIZE_STACK_WORDS]
    __attribute__((aligned(portBYTE_ALIGNMENT)));

static StaticTask_t App_TaskSwitch_MainTaskObj;
static StaticTask_t App_TaskSwitch_PongTaskObj;

static TaskHandle_t App_TaskSwitch_MainTaskHandle;
static TaskHandle_t App_TaskSwitch_PongTaskHandle;

static StaticSemaphore_t App_TaskSwitch_MainSemObj;
static StaticSemaphore_t App_TaskSwitch_PongSemObj;

static SemaphoreHandle_t App_TaskSwitch_MainSemHandle;
static SemaphoreHandle_t App_TaskSwitch_PongSemHandle;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main()
{
    App_Init();

    /* create all tasks and FreeRTOS objects needed for this test,
     * including the `App_TaskSwitch_MainTask`
     */
    App_TaskSwitch_Init();

    /* Start the scheduler to start the task execution,
     * this also enables tick timer and interrupts.
     *
     * Starts executing from `App_TaskSwitch_MainTask`
     */
    vTaskStartScheduler();

    /* it should not come here */
    configASSERT(0);

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* -------------------------------------------------------------------------- */
/*                 Main Task Function                                         */
/* -------------------------------------------------------------------------- */

static void App_TaskSwitch_MainTask(void *argsPtr)
{
    int32_t    status;
    BaseType_t xStatus;
    int32_t    mainIntrNum = (int32_t)argsPtr;

    LOG("FreeRTOS Task Switch Example: Main Task start...!\r\n");

    status = App_TaskSwitch_RegisterInterrupt(mainIntrNum, APP_TASK_SWITCH_INTERRUPT_PRIORITY, App_TaskSwitch_MainIsr);
    LOG_ASSERT(status == 0, "Failed to register main task interrupt \r\n");

    for (uint32_t loopCnt = 0; loopCnt < APP_TASK_SWITCH_LOOP_COUNT; loopCnt++)
    {
        status = Arch_Interrupt_Trigger(mainIntrNum);
        LOG_ASSERT(status == 0, "Failed to trigger main interrupt (loopCnt = %" PRIu32 ")\r\n", loopCnt);

        /* - main ISR will post pong semaphore
         * - pong task which will be waiting on pong semaphore will be unblocked
         * - pong task then triggers pong interrupt
         * - pong ISR will post main semaphore */

        xStatus = xSemaphoreTake(App_TaskSwitch_MainSemHandle, pdMS_TO_TICKS(10));
        LOG_ASSERT(xStatus == pdTRUE, "Timeout waiting for main semaphore (loopCnt = %" PRIu32 ")\r\n", loopCnt);
    }

    App_TaskSwitch_UnRegisterInterrupt(mainIntrNum);

    LOG("FreeRTOS Task Switch Example PASSED!\r\n");

    vTaskDelete(App_TaskSwitch_MainTaskHandle);
}

/* -------------------------------------------------------------------------- */
/*                 Pong Task Function                                         */
/* -------------------------------------------------------------------------- */

static void App_TaskSwitch_PongTask(void *argsPtr)
{
    int32_t    status;
    BaseType_t xStatus;
    int32_t    pongIntrNum = (int32_t)argsPtr;

    LOG("FreeRTOS Task Switch Example: Pong Task start...!\r\n");

    status = App_TaskSwitch_RegisterInterrupt(pongIntrNum, APP_TASK_SWITCH_INTERRUPT_PRIORITY, App_TaskSwitch_PongIsr);
    LOG_ASSERT(status == 0, "Failed to register pong task interrupt \r\n");

    for (uint32_t loopCnt = 0; loopCnt < APP_TASK_SWITCH_LOOP_COUNT; loopCnt++)
    {
        /* - main task (higher priority) will trigger main interrupt
         * - main ISR will post pong semaphore */

        xStatus = xSemaphoreTake(App_TaskSwitch_PongSemHandle, pdMS_TO_TICKS(10));
        LOG_ASSERT(xStatus == pdTRUE, "Timeout waiting for pong semaphore (loopCnt = %" PRIu32 ")\r\n", loopCnt);

        status = Arch_Interrupt_Trigger(pongIntrNum);
        LOG_ASSERT(status == 0, "Failed to trigger pong interrupt (loopCnt = %" PRIu32 ")\r\n", loopCnt);

        /* - pong ISR will post main semaphore
         * - main task which is waiting on main semaphore will be unblocked */
    }

    App_TaskSwitch_UnRegisterInterrupt(pongIntrNum);

    vTaskDelete(App_TaskSwitch_PongTaskHandle);
}

/* -------------------------------------------------------------------------- */
/*                 Other Utility Functions                                    */
/* -------------------------------------------------------------------------- */

static void App_TaskSwitch_Init(void)
{
    App_TaskSwitch_MainTaskHandle =
        xTaskCreateStatic(App_TaskSwitch_MainTask, "Main", APP_TASK_SWITCH_MAIN_TASK_STACK_SIZE_STACK_WORDS,
                          (void *)APP_TASK_SWITCH_MAIN_INTERRUPT_NUM, APP_TASK_SWITCH_MAIN_TASK_PRIORITY,
                          App_TaskSwitch_MainTaskStack, &App_TaskSwitch_MainTaskObj);
    configASSERT(App_TaskSwitch_MainTaskHandle != NULL);

    App_TaskSwitch_PongTaskHandle =
        xTaskCreateStatic(App_TaskSwitch_PongTask, "Pong", APP_TASK_SWITCH_PONG_TASK_STACK_SIZE_STACK_WORDS,
                          (void *)APP_TASK_SWITCH_PONG_INTERRUPT_NUM, APP_TASK_SWITCH_PONG_TASK_PRIORITY,
                          App_TaskSwitch_PongTaskStack, &App_TaskSwitch_PongTaskObj);
    configASSERT(App_TaskSwitch_PongTaskHandle != NULL);

    App_TaskSwitch_MainSemHandle = xSemaphoreCreateBinaryStatic(&App_TaskSwitch_MainSemObj);
    configASSERT(App_TaskSwitch_MainSemHandle != NULL);

    App_TaskSwitch_PongSemHandle = xSemaphoreCreateBinaryStatic(&App_TaskSwitch_PongSemObj);
    configASSERT(App_TaskSwitch_PongSemHandle != NULL);
}

static int32_t App_TaskSwitch_RegisterInterrupt(uint32_t intrNum, uint32_t intrPriority,
                                                Arch_Interrupt_HandlerType handler)
{
    int32_t status = ARCH_INTERRUPT_ERROR_NONE;

    status = (status == ARCH_INTERRUPT_ERROR_NONE) ? Arch_Interrupt_Disable(intrNum) : status;
    status = (status == ARCH_INTERRUPT_ERROR_NONE) ? Arch_Interrupt_Clear(intrNum) : status;
    status = (status == ARCH_INTERRUPT_ERROR_NONE) ? Arch_Interrupt_SetPriority(intrNum, intrPriority) : status;
#if APP_TASK_SWITCH_INTERRUPT_TRIGGER_TYPE_SUPPORTED > 0U
    status = (status == ARCH_INTERRUPT_ERROR_NONE) ? Arch_Interrupt_SetTriggerType(intrNum, true /* isEdge */) : status;
#endif
    status = (status == ARCH_INTERRUPT_ERROR_NONE) ? Arch_Interrupt_RegisterHandler(intrNum, handler) : status;
    status = (status == ARCH_INTERRUPT_ERROR_NONE) ? Arch_Interrupt_Enable(intrNum) : status;

    return status;
}

static void App_TaskSwitch_UnRegisterInterrupt(uint32_t intrNum)
{
    Arch_Interrupt_Disable(intrNum);
    Arch_Interrupt_Clear(intrNum);
    Arch_Interrupt_UnRegisterHandler(intrNum);
}

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

ARCH_CPU_INTERRUPT_ATTRIBUTE static void App_TaskSwitch_MainIsr(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    xSemaphoreGiveFromISR(App_TaskSwitch_PongSemHandle, &xHigherPriorityTaskWoken);

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

ARCH_CPU_INTERRUPT_ATTRIBUTE static void App_TaskSwitch_PongIsr(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    xSemaphoreGiveFromISR(App_TaskSwitch_MainSemHandle, &xHigherPriorityTaskWoken);

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
