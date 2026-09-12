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

#ifndef APP_MCUBOOT_BOOT_MANAGER_H_
#define APP_MCUBOOT_BOOT_MANAGER_H_

/* SDK includes */
#include "device.h"
#include "driverlib.h"
#include "bootutil/bootutil.h"
#include "flash_map_backend.h"
#include "bootutil/fault_injection_hardening.h"
#include <stdint.h>

/* ========================================================================== */
/*                 Common Definitions and Macros                              */
/* ========================================================================== */

/* Application entry point address in flash memory */
#define APP_MCUBOOT_APPLICATION_ENTRY_ADDR (0x00004100U)

/* MCUBoot validation success status code */
#define APP_MCUBOOT_VALIDATION_SUCCESS (0)

/* ========================================================================== */
/*                 Function Prototypes                                        */
/* ========================================================================== */

/**
 * @brief Initialize MCUBoot secure boot process
 *
 * Performs firmware image validation and optional flash bank swap for
 * firmware updates. On successful validation, jumps to application entry
 * point and notifies System Controller boot is complete.
 */
void App_McubootBootManager_Execute(void);

#endif /* APP_MCUBOOT_BOOT_MANAGER_H_ */
