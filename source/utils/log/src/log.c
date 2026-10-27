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

#include "stdarg.h"
#include "stdio.h"
#include "inttypes.h"
#include "log_priv.h"

#if LOG_ENABLE > 0U

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    Log_StringOutputType StringOutputCb;
    Log_CharOutputType   CharOutputCb;
    bool                 IsInit;
} Log_ObjType;

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

static Log_ObjType Log_Obj = {0};

static char Log_MsgBuf[LOG_MSG_BUF_MAX_SIZE];

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

void Log_Init(void)
{
    /* Do not allow init multiple times */
    if (Log_Obj.IsInit == false)
    {
        if (Log_MsgCreateLock() == LOG_ERROR_NONE)
        {
            /* Set init as true only in case of no errors */
            Log_Obj.IsInit = true;
        }
    }
}

int32_t Log_RegisterOutput(Log_StringOutputType stringOutputCb, Log_CharOutputType charOutputCb)
{
    int32_t ret_val = LOG_ERROR_NONE;

    /* Verify that the log module has been initialized */
    if (!Log_Obj.IsInit)
    {
        ret_val = LOG_ERROR_NOT_INIT;
    }
    if (ret_val == LOG_ERROR_NONE)
    {
        /* Verify that the callback function is valid */
        if ((stringOutputCb == NULL) || (charOutputCb == NULL))
        {
            ret_val = LOG_ERROR_INVALID_CB_FXN;
        }
    }
    if (ret_val == LOG_ERROR_NONE)
    {
        /* Register the provided output callback function if no errors occurred */
        Log_Obj.StringOutputCb = stringOutputCb;
        Log_Obj.CharOutputCb   = charOutputCb;
    }

    return ret_val;
}

void Log_Msg(const char* format, ...)
{
    /* Ensure the log module is initialized */
    if (Log_Obj.IsInit)
    {
        // TODO: Add check for call from ISR and handle the same.

        /* Acquire lock to ensure thread safety */
        if (Log_MsgLock() == LOG_ERROR_NONE)
        {
            va_list      va;
            int32_t      len;
            const size_t maxlen = LOG_MSG_BUF_MAX_SIZE - 1U;

            /* Build the string to output */
            va_start(va, format);
            len = vsnprintf(Log_MsgBuf, maxlen, format, va);
            va_end(va);

            /* Validate the length of the message */
            if ((len < 0) || (len > (int32_t)maxlen))
            {
                /* Generate error message for log message exceeding maximum length */
                (void)snprintf(Log_MsgBuf, maxlen, "ERR: log len=%" PRIu32 " > lim=%" PRIu32 "\r\n", len, maxlen);
            }
            else
            {
                /* Append null terminator */
                Log_MsgBuf[len] = '\0';
            }

            /* If an output callback is registered, pass the constructed log message to it */
            if (Log_Obj.StringOutputCb != NULL)
            {
                Log_Obj.StringOutputCb(Log_MsgBuf);
            }
            Log_MsgUnLock();
        }
    }
}

void Log_Char(const char ch)
{
    /* Ensure the log module is initialized */
    if (Log_Obj.IsInit)
    {
        // TODO: Add check for call from ISR and handle the same.

        /* If an output callback is registered, pass the character to it */
        if (Log_Obj.CharOutputCb != NULL)
        {
            Log_Obj.CharOutputCb(ch);
        }
    }
}
#endif /* LOG_ENABLE > 0U */
