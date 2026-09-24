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

#ifndef EEPROM_EMUL_CONF_H
#define EEPROM_EMUL_CONF_H

#ifdef __cplusplus
extern "C" {
#endif

#include "dl_flash.h"

/* ========================================================================== */
/*                 Public Definitions and Macros                              */
/* ========================================================================== */

/* Algorithm selection */
#define EE_ALGO_FLITF

/* Flash frame line size in bytes */
#define EE_FRAME_LINE_SIZE (8)

/* Base address for page-index arithmetic */
#define EE_FLASH_BASE_ADDRESS (NVMNW_BANK1_MAIN_ADDRESS)

/* Flash sector size in bytes */
#define EE_FLASH_PAGE_SIZE (DL_FLASH_SECTOR_SIZE)

/* First sector address used for EEPROM emulation */
#define EE_START_PAGE_ADDRESS (NVMNW_BANK1_MAIN_ADDRESS)

/* Maximum number of virtual variables */
#define EE_NB_OF_VARIABLES (100U)

/* Write-erase cycle threshold before cleanup */
#define EE_CYCLES_NUMBER (1U)

/* Extra sectors reserved to ensure a free sector is always available */
#define EE_GUARD_PAGES_NUMBER (2U)

/* CRC polynomial */
#define EE_CRC_POLYNOMIAL_VALUE (0x8005U)

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

#ifdef __cplusplus
}
#endif

#endif /* EEPROM_EMUL_CONF_H */
