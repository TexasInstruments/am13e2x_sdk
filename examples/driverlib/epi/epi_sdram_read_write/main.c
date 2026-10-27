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

/* STD include */
#include <string.h>

/* SDK includes */
#include "device.h"
#include "log.h"
#include "dl_epi.c"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/* Number of 32-bit words written and read back in the transfer test */
#define APP_TRANSFER_SIZE_WORD32 (4U)

/* Number of 32-bit words written by ExecuteFromSDRAM */
#define APP_SDRAM_BUF_SIZE (1024U)

/* ========================================================================== */
/*                         Private Typedefs                                   */
/* ========================================================================== */

/* ========================================================================== */
/*                        Private Function Prototype                          */
/* ========================================================================== */

void ExecuteFromSDRAM(void);

/* ========================================================================== */
/*                        Private Variable Declaration                        */
/* ========================================================================== */

/*
 * Source data written to SDRAM and read back for verification.
 */
static const uint32_t App_SrcData[APP_TRANSFER_SIZE_WORD32] = {0x12345678U, 0x88888888U, 0xCCCCCCCCU, 0x23232323U};

/*
 * Destination buffer that receives the data read back from SDRAM.
 */
volatile uint32_t App_DestData[APP_TRANSFER_SIZE_WORD32];

/*
 * Linker-generated symbols for the .sdram_code section.
 *
 * The linker script places this section with:
 *   LOAD = FLASH_BANK0    — bytes stored here at program time
 *   RUN  = EPI_SDRAM_CODE — address where the code executes from SDRAM
 *
 *   sdram_code_loadstart : Flash address of the first byte
 *   sdram_code_loadsize  : Size of the section in bytes
 *   sdram_code_runstart  : SDRAM run address (destination for memcpy)
 *   sdram_code_runsize   : Size of the section at run time
 *
 * memcpy() uses these symbols to copy the section from Flash to SDRAM
 * before calling ExecuteFromSDRAM().
 */
extern unsigned int sdram_code_loadstart;
extern unsigned int sdram_code_loadsize;
extern unsigned int sdram_code_runstart;
extern unsigned int sdram_code_runsize;

/*
 * Buffer placed by the linker in the EPI_SDRAM_DATA region (.sdram_data).
 */
__attribute__((section(".sdram_data"))) volatile uint32_t App_SdramTestBuf[APP_SDRAM_BUF_SIZE];

/* ========================================================================== */
/*                          Public Functions                                  */
/* ========================================================================== */

int main(void)
{
    uint32_t i;
    bool     pass;

    Device_Init();
    SYSCFG_DL_init();

    /*
     * Write APP_TRANSFER_SIZE_WORD32 words to SDRAM via App_SdramTestBuf.
     */
    for (i = 0U; i < APP_TRANSFER_SIZE_WORD32; i++)
    {
        App_SdramTestBuf[i] = App_SrcData[i];
    }

    /*
     * Read back APP_TRANSFER_SIZE_WORD32 words from SDRAM.
     */
    for (i = 0U; i < APP_TRANSFER_SIZE_WORD32; i++)
    {
        App_DestData[i] = App_SdramTestBuf[i];
    }

    /*
     * Verify that the read-back data matches the source data.
     */
    pass = true;
    for (i = 0U; i < APP_TRANSFER_SIZE_WORD32; i++)
    {
        if (App_SrcData[i] != App_DestData[i])
        {
            pass = false;
            break;
        }
    }
    LOG_ASSERT(pass, "SDRAM read/write data mismatch\r\n");
    LOG("SDRAM read/write data match \r\n");

    /*
     * Copy the .sdram_code section from Flash to its SDRAM run address.
     */
    memcpy(&sdram_code_runstart, &sdram_code_loadstart, (size_t)&sdram_code_loadsize);

    ExecuteFromSDRAM();

    /*
     * Verify data in App_SdramTestBuf
     */
    pass         = true;
    uint32_t key = 0x11111111U;
    for (i = 0U; i < APP_SDRAM_BUF_SIZE; i++)
    {
        if (App_SdramTestBuf[i] != (key + i))
        {
            pass = false;
            break;
        }
    }
    LOG_ASSERT(pass, "ExecuteFromSDRAM data mismatch in App_SdramTestBuf\r\n");
    LOG("ExecuteFromSDRAM read/write data match App_SdramTestBuf\r\n");

    LOG("Example PASS\r\n");
    return 0;
}

/* ========================================================================== */
/*                         Private Functions                                  */
/* ========================================================================== */

/*
 * Code that executes from EPI-mapped SDRAM.
 */
__attribute__((section(".sdram_code"), __noinline__)) void ExecuteFromSDRAM(void)
{
    uint32_t i;
    uint32_t key = 0x11111111U;

    for (i = 0U; i < APP_SDRAM_BUF_SIZE; i++)
    {
        App_SdramTestBuf[i] = key + i;
    }
}
