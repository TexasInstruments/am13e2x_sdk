/*
 *  Copyright (C) 2026 Texas Instruments Incorporated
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

/*
 * FreeRTOS MPU Demo
 *
 * Demonstrates unprivileged task execution using the FreeRTOS MPU port.
 */

/* FreeRTOS includes */
#include "FreeRTOS.h"
#include "task.h"

/* Standard includes */
#include <string.h>

/* SDK includes */
#include "ti_sdk_sysconfig.h"
#include "app_cfg.h"
#include "Uart_Hal.h"
#include "log.h"
#include "app_gpio.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_MPU_DEMO_TEXT_USER1    __attribute__((section(".text.mpu_demo.user1"), noinline))
#define APP_MPU_DEMO_TEXT_USER2    __attribute__((section(".text.mpu_demo.user2"), noinline))
#define APP_MPU_DEMO_STACK_SECTION __attribute__((section(".mpu_demo_stacks")))
#define APP_MPU_DEMO_ALIGN(size)   __attribute__((aligned((size))))

/* Task stack sizes */
#define APP_MPU_DEMO_USER1_STACK_SIZE_BYTES (1024U)
#define APP_MPU_DEMO_USER2_STACK_SIZE_BYTES (1024U)
#define APP_MPU_DEMO_SYS_STACK_SIZE_BYTES   (2048U)

/* Task priorities (0 = lowest, configMAX_PRIORITIES-1 = highest) */
#define APP_MPU_DEMO_USER1_TASK_PRI (1U)
#define APP_MPU_DEMO_USER2_TASK_PRI (1U)
#define APP_MPU_DEMO_SYS_TASK_PRI   (2U)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* Shared counters accessed by user task. */
typedef struct
{
    uint32_t PrintCount;
    uint32_t ToggleCount;
} App_MpuDemo_ObjType;

/* Task control blocks and handles — only accessed in privileged mode. */
typedef struct
{
    StaticTask_t User1TaskObj;
    StaticTask_t User2TaskObj;
    StaticTask_t SysTaskObj;
    TaskHandle_t User1TaskHandle;
    TaskHandle_t User2TaskHandle;
} App_MpuDemo_PrivilegedObjType;

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

APP_MPU_DEMO_TEXT_USER1 static void App_MpuDemo_User1UartTask(void *argsPtr);
APP_MPU_DEMO_TEXT_USER2 static void App_MpuDemo_User2GpioTask(void *argsPtr);
PRIVILEGED_FUNCTION static void     App_MpuDemo_SysTask(void *argsPtr);

PRIVILEGED_FUNCTION static void App_MpuDemo_Init(void);
PRIVILEGED_FUNCTION static void App_MpuDemo_CreateUser1Task(void);
PRIVILEGED_FUNCTION static void App_MpuDemo_CreateUser2Task(void);

static void App_MpuDemo_UartSend(Uart_Hal_InstanceType *instPtr, const uint8 *bufPtr, uint32 lenBytes);
static void App_MpuDemo_LogStringOutput(const char *strPtr);
static void App_MpuDemo_LogCharOutput(const char ch);

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

APP_MPU_DEMO_ALIGN(32U) static App_MpuDemo_ObjType App_MpuDemo_Obj;
PRIVILEGED_DATA static App_MpuDemo_PrivilegedObjType App_MpuDemo_PrivilegedObj;

/* User stacks are in .mpu_demo_stacks (outside unprivileged SRAM) so the
 * auto-assigned stack region does not overlap the unprivileged SRAM region. */
APP_MPU_DEMO_ALIGN(32U)
APP_MPU_DEMO_STACK_SECTION static StackType_t
    App_MpuDemo_User1Stack[APP_MPU_DEMO_USER1_STACK_SIZE_BYTES / sizeof(StackType_t)];
APP_MPU_DEMO_ALIGN(32U)
APP_MPU_DEMO_STACK_SECTION static StackType_t
    App_MpuDemo_User2Stack[APP_MPU_DEMO_USER2_STACK_SIZE_BYTES / sizeof(StackType_t)];
/* Sys task stack is in PRIVILEGED_DATA; FreeRTOS does not auto-assign an MPU stack
 * region for privileged tasks if it falls under PRIVILEGED_DATA, so this stack is not mapped again at task creation. */
PRIVILEGED_DATA
APP_MPU_DEMO_ALIGN(APP_MPU_DEMO_SYS_STACK_SIZE_BYTES)
static StackType_t App_MpuDemo_SysStack[APP_MPU_DEMO_SYS_STACK_SIZE_BYTES / sizeof(StackType_t)];

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

PRIVILEGED_FUNCTION int main(void)
{
    App_Init();

    /* Create all tasks and FreeRTOS objects needed for this demo. */
    App_MpuDemo_Init();

    /* Start the scheduler to start task execution.
     * This also enables the tick timer and interrupts.
     * Starts executing from `App_MpuDemo_SysTask`.
     */
    vTaskStartScheduler();

    /* Should not reach here */
    configASSERT(0);

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

PRIVILEGED_FUNCTION static void App_MpuDemo_SysTask(void *argsPtr)
{
    (void)argsPtr;

    App_MpuDemo_CreateUser1Task();
    App_MpuDemo_CreateUser2Task();

    for (;;)
    {
        LOG("SYS: running | uart_print=%u, led_toggle=%u\r\n", App_MpuDemo_Obj.PrintCount, App_MpuDemo_Obj.ToggleCount);
        vTaskDelay(pdMS_TO_TICKS(2000U));
    }
}

APP_MPU_DEMO_TEXT_USER1 static void App_MpuDemo_User1UartTask(void *argsPtr)
{
    (void)argsPtr;
    const uint8_t kMsg[] = "USER1: hello from unprivileged UART\r\n";

    for (;;)
    {
        App_MpuDemo_UartSend(&SYSCFG_HAL_APP_UART_Instance, kMsg, (uint32)(sizeof(kMsg) - 1U));
        App_MpuDemo_Obj.PrintCount++;
        vTaskDelay(pdMS_TO_TICKS(1000U));
    }
}

APP_MPU_DEMO_TEXT_USER2 static void App_MpuDemo_User2GpioTask(void *argsPtr)
{
    (void)argsPtr;

    for (;;)
    {
        App_Gpio_ToggleLed();
        App_MpuDemo_Obj.ToggleCount++;
        vTaskDelay(pdMS_TO_TICKS(500U));
    }
}

PRIVILEGED_FUNCTION static void App_MpuDemo_Init(void)
{
    TaskHandle_t sysHandle;

    /* Redirect LOG output from CIO to UART. */
    (void)LOG_REGISTER_OUTPUT(App_MpuDemo_LogStringOutput, App_MpuDemo_LogCharOutput);

    sysHandle = xTaskCreateStatic(
        App_MpuDemo_SysTask, "mpuSys", APP_MPU_DEMO_SYS_STACK_SIZE_BYTES / sizeof(StackType_t), NULL,
        APP_MPU_DEMO_SYS_TASK_PRI | portPRIVILEGE_BIT, App_MpuDemo_SysStack, &App_MpuDemo_PrivilegedObj.SysTaskObj);
    configASSERT(sysHandle != NULL);
    (void)sysHandle;
}

PRIVILEGED_FUNCTION static void App_MpuDemo_CreateUser1Task(void)
{
    extern uint32_t __TEXT_MPU_DEMO_USER1_START[];
    extern uint32_t __TEXT_MPU_DEMO_USER1_END[];
    extern uint32_t __unprivileged_sram_start__[];
    extern uint32_t __unprivileged_sram_end__[];

    uint32_t textStart = (uint32_t)__TEXT_MPU_DEMO_USER1_START;
    uint32_t textSize  = (uint32_t)__TEXT_MPU_DEMO_USER1_END - textStart;
    uint32_t sramBase  = (uint32_t)__unprivileged_sram_start__;
    uint32_t sramSize  = (uint32_t)__unprivileged_sram_end__ - sramBase + 1U;

    TaskParameters_t taskParams = {
        .pvTaskCode     = App_MpuDemo_User1UartTask,
        .pcName         = "user1",
        .usStackDepth   = APP_MPU_DEMO_USER1_STACK_SIZE_BYTES / sizeof(StackType_t),
        .pvParameters   = NULL,
        .uxPriority     = APP_MPU_DEMO_USER1_TASK_PRI,
        .puxStackBuffer = App_MpuDemo_User1Stack,
        .xRegions =
            {
                /* Region 1: UART registers - device memory, RW, execute-never */
                [0U] =
                    {
                        .pvBaseAddress   = (void *)APP_MPU_DEMO_CFG_UART_BASE,
                        .ulLengthInBytes = APP_MPU_DEMO_CFG_UART_REGION_SIZE_BYTES,
                        .ulParameters =
                            (tskMPU_REGION_READ_WRITE | tskMPU_REGION_EXECUTE_NEVER | tskMPU_REGION_DEVICE_MEMORY),
                    },
                /* Region 2: unprivileged SRAM */
                [1U] =
                    {
                        .pvBaseAddress   = (void *)sramBase,
                        .ulLengthInBytes = sramSize,
                        .ulParameters =
                            (tskMPU_REGION_READ_WRITE | tskMPU_REGION_EXECUTE_NEVER | tskMPU_REGION_NORMAL_MEMORY),
                    },
                /* Region 3: user1 text section - normal memory, read-only, execute */
                [2U] =
                    {
                        .pvBaseAddress   = (void *)textStart,
                        .ulLengthInBytes = textSize,
                        .ulParameters    = (tskMPU_REGION_READ_ONLY | tskMPU_REGION_NORMAL_MEMORY),
                    },
            },
        .pxTaskBuffer = &App_MpuDemo_PrivilegedObj.User1TaskObj,
    };

    BaseType_t status = xTaskCreateRestrictedStatic(&taskParams, &App_MpuDemo_PrivilegedObj.User1TaskHandle);
    configASSERT(status == pdPASS);
    (void)status;
}

PRIVILEGED_FUNCTION static void App_MpuDemo_CreateUser2Task(void)
{
    extern uint32_t __TEXT_MPU_DEMO_USER2_START[];
    extern uint32_t __TEXT_MPU_DEMO_USER2_END[];
    extern uint32_t __unprivileged_sram_start__[];
    extern uint32_t __unprivileged_sram_end__[];

    uint32_t textStart = (uint32_t)__TEXT_MPU_DEMO_USER2_START;
    uint32_t textSize  = (uint32_t)__TEXT_MPU_DEMO_USER2_END - textStart;
    uint32_t sramBase  = (uint32_t)__unprivileged_sram_start__;
    uint32_t sramSize  = (uint32_t)__unprivileged_sram_end__ - sramBase + 1U;

    TaskParameters_t taskParams = {
        .pvTaskCode     = App_MpuDemo_User2GpioTask,
        .pcName         = "user2",
        .usStackDepth   = APP_MPU_DEMO_USER2_STACK_SIZE_BYTES / sizeof(StackType_t),
        .pvParameters   = NULL,
        .uxPriority     = APP_MPU_DEMO_USER2_TASK_PRI,
        .puxStackBuffer = App_MpuDemo_User2Stack,
        .xRegions =
            {
                /* Region 1: GPIO registers - device memory, RW, execute-never */
                [0U] =
                    {
                        .pvBaseAddress   = (void *)APP_MPU_DEMO_CFG_LED_GPIO_BASE,
                        .ulLengthInBytes = APP_MPU_DEMO_CFG_GPIO_REGION_SIZE_BYTES,
                        .ulParameters =
                            (tskMPU_REGION_READ_WRITE | tskMPU_REGION_EXECUTE_NEVER | tskMPU_REGION_DEVICE_MEMORY),
                    },
                /* Region 2: unprivileged SRAM */
                [1U] =
                    {
                        .pvBaseAddress   = (void *)sramBase,
                        .ulLengthInBytes = sramSize,
                        .ulParameters =
                            (tskMPU_REGION_READ_WRITE | tskMPU_REGION_EXECUTE_NEVER | tskMPU_REGION_NORMAL_MEMORY),
                    },
                /* Region 3: user2 text section - normal memory, read-only, execute */
                [2U] =
                    {
                        .pvBaseAddress   = (void *)textStart,
                        .ulLengthInBytes = textSize,
                        .ulParameters    = (tskMPU_REGION_READ_ONLY | tskMPU_REGION_NORMAL_MEMORY),
                    },
            },
        .pxTaskBuffer = &App_MpuDemo_PrivilegedObj.User2TaskObj,
    };

    BaseType_t status = xTaskCreateRestrictedStatic(&taskParams, &App_MpuDemo_PrivilegedObj.User2TaskHandle);
    configASSERT(status == pdPASS);
    (void)status;
}

static void App_MpuDemo_UartSend(Uart_Hal_InstanceType *instPtr, const uint8 *bufPtr, uint32 lenBytes)
{
    sint32                apiStatus;
    Uart_Hal_TxStatusType txStatus;

    if ((bufPtr != NULL_PTR) && (lenBytes > 0U))
    {
        apiStatus = Uart_Hal_TxPolling(instPtr, bufPtr, lenBytes);
        if (UART_HAL_ERROR_NONE == apiStatus)
        {
            do
            {
                apiStatus = Uart_Hal_TxContinuePolling(instPtr, &txStatus);
            } while ((UART_HAL_ERROR_NONE == apiStatus) && (FALSE == txStatus.IsTxComplete) &&
                     (0U == txStatus.ErrorCodeMask));
        }
    }
}

static void App_MpuDemo_LogStringOutput(const char *strPtr)
{
    if (strPtr != NULL_PTR)
    {
        App_MpuDemo_UartSend(&SYSCFG_HAL_APP_UART_Instance, (const uint8 *)strPtr, (uint32)strlen(strPtr));
    }
}

static void App_MpuDemo_LogCharOutput(const char ch)
{
    uint8 txByte = (uint8)ch;
    App_MpuDemo_UartSend(&SYSCFG_HAL_APP_UART_Instance, &txByte, 1U);
}
