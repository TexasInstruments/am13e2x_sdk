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

#include "log_priv.h"
#include "FreeRTOS.h"
#include "semphr.h"

#if LOG_ENABLE > 0U

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */
static StaticSemaphore_t Log_MsgLockMutexObj;
static SemaphoreHandle_t Log_MsgLockMutexHandle;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Local Functions                                             */
/* ========================================================================== */

int32_t Log_MsgCreateLock(void)
{
    int32_t retVal = LOG_ERROR_NONE;

    Log_MsgLockMutexHandle = xSemaphoreCreateMutexStatic(&Log_MsgLockMutexObj);
    if (Log_MsgLockMutexHandle == NULL)
    {
        retVal = LOG_ERROR_INIT_FAILED;
    }
    return retVal;
}

int32_t Log_MsgLock(void)
{
    int32_t retVal = LOG_ERROR_LOCK_FAILED;

    if (xSemaphoreTake(Log_MsgLockMutexHandle, pdMS_TO_TICKS(LOG_MSG_LOCK_TIMEOUT_MS)) == pdTRUE)
    {
        retVal = LOG_ERROR_NONE;
    }
    return retVal;
}

void Log_MsgUnLock(void)
{
    (void)xSemaphoreGive(Log_MsgLockMutexHandle);
}

#endif /* LOG_ENABLE > 0U */
