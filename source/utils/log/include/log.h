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

/**
 * \defgroup UTILS_LOG Logging API
 * \ingroup UTILS
 *
 * @{
 */

#ifndef LOG_H
#define LOG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"
#include "stdbool.h"
#include "log_cfg.h"

/* ========================================================================== */
/*                 Public Definitions and Macros                              */
/* ========================================================================== */

/**
 * \anchor Log_ErrorType
 * \name Error code for this module
 * @{
 */

/** \brief No error */
#define LOG_ERROR_NONE           (0)
/** \brief Log module not initialized */
#define LOG_ERROR_NOT_INIT       (1)
/** \brief Invalid callback function, e.g. NULL handler */
#define LOG_ERROR_INVALID_CB_FXN (2)
/** \brief Log module initialization failed */
#define LOG_ERROR_INIT_FAILED    (3)
/** \brief Log module lock failed */
#define LOG_ERROR_LOCK_FAILED    (4)

/** @} */

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */

/**
 * \brief Callback function to direct string log output to a user-defined console
 *
 * \param[in] str string to be sent to the console
 */
typedef void (*Log_StringOutputType)(const char* str);

/**
 * \brief Callback function to direct single character log output to a user-defined console
 *
 * \param[in] ch character to be sent to the console
 */
typedef void (*Log_CharOutputType)(const char ch);

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

#if LOG_ENABLE > 0U
/* API documentation is added under #else part of this #if */

#define LOG_INIT() Log_Init()

#define LOG_REGISTER_OUTPUT(stringOutputCb, charOutputCb) Log_RegisterOutput((stringOutputCb), (charOutputCb))

#define LOG_ASSERT(cond, format, ...)              \
    if (!(cond))                                   \
    {                                              \
        Log_Msg("ASSERT: " format, ##__VA_ARGS__); \
        while (1)                                  \
            ;                                      \
    }

#define LOG(format, ...)                  \
    do                                    \
    {                                     \
        Log_Msg((format), ##__VA_ARGS__); \
    } while (0)

#define LOG_CHAR(ch) Log_Char(ch)

/* init log module */
void Log_Init(void);

/* registers callback function */
int32_t Log_RegisterOutput(Log_StringOutputType stringOutputCb, Log_CharOutputType charOutputCb);

/* output msg to registered log output*/
void Log_Msg(const char* format, ...);

/* output a char to registered log output*/
void Log_Char(const char ch);

#else /* #if LOG_ENABLE > 0U */
/**
 * \brief Initializes the logging module
 *
 * This function sets up the logging module for use. It must be called
 * before any other logging functions are used.
 */
#define LOG_INIT()                    (void)0

/** \brief Registers a callback function for log output
 *
 * This API is not thread safe and recommended to be called during system initialization.
 *
 * \param[in] outputCb The callback function to handle log output
 *
 * \returns \ref Log_ErrorType
 */
#define LOG_REGISTER_OUTPUT(outputCb) (void)0

/**
 * \brief Outputs a message to the registered log output
 */
#define LOG(format, ...)              (void)0

/**
 * \brief Outputs a character to the registered log output
 */
#define LOG_CHAR(ch)                  (void)0

/** \brief Assert check with Logs */

#define LOG_ASSERT(cond, format, ...) \
    if (!(cond))                      \
    {                                 \
        while (1)                     \
            ;                         \
    }

#endif /* #else LOG_ENABLE > 0U */

#ifdef __cplusplus
}
#endif

#endif /* LOG_H */

/** @} */
