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

#ifndef APP_CFG_H
#define APP_CFG_H

#include "dl_spgss.h"

/* ========================================================================== */
/*                 Common App Definitions                                    */
/* ========================================================================== */

#define APP_I2C_TARGET_ADDRESS        0x50
#define APP_I2C_CONTROLLER_INSTANCE   UC2_INST_PTR
#define APP_I2C_TARGET_INSTANCE       UC1_INST_PTR
#define APP_I2C_SPGSS_BASE            SPG0
#define APP_I2C_SPGSS_LPBK_CONTROLLER (DL_SPGSS_LPBK0_CONTROLLER_UC2_)
#define APP_I2C_SPGSS_LPBK_PERIPHERAL (DL_SPGSS_LPBK0_TARGET_UC1_)
#define APP_I2C_CONTROLLER_IRQ        UC2_INT_IRQn
#define APP_I2C_TARGET_IRQ            UC1_INT_IRQn

#define App_I2c_ControllerIRQHandler(void) UC2_IRQHandler(void)
#define App_I2c_TargetIRQHandler(void)     UC1_IRQHandler(void)

/* ========================================================================== */
/*                 Common App Structures                                     */
/* ========================================================================== */

/* ========================================================================== */
/*                 Common App Buffers                                        */
/* ========================================================================== */

/* ========================================================================== */
/*                 Common Function Prototypes                                 */
/* ========================================================================== */

static inline void App_I2c_ExternalLoopbackInit()
{
    DL_SPGSS_LoopbackConfig loopbackConfig;
    loopbackConfig.controller = APP_I2C_SPGSS_LPBK_CONTROLLER;
    loopbackConfig.target     = APP_I2C_SPGSS_LPBK_PERIPHERAL;
    DL_SPGSS_enableLoopback(APP_I2C_SPGSS_BASE);
    DL_SPGSS_setLoopbackConfig(APP_I2C_SPGSS_BASE, &loopbackConfig);
}

static inline void App_I2c_ExternalLoopbackDeInit(void)
{
    DL_SPGSS_disableLoopback(APP_I2C_SPGSS_BASE);
}

#endif  // APP_CFG_H
