/*
 * Copyright (c) 2024, Texas Instruments Incorporated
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

#include <string.h>
#include "eeprom_itf_crc.h"
#include "dl_crcp.h"

static CRCP_Regs *gEE_ITF_CRC_HwRegs = NULL;

ee_itf_crc_status EE_ITF_CRC_Init(void *crc_object)
{
    gEE_ITF_CRC_HwRegs = (CRCP_Regs *)crc_object;
    return EE_ITF_CRC_OK;
}

ee_itf_crc_status EE_ITF_CRC_Calcul16Bit(uint8_t *crc_data, uint16_t data_size_byte, uint16_t *crc_value)
{
    uint16_t          i;
    const uint8_t    *ptr    = crc_data;
    ee_itf_crc_status status = EE_ITF_CRC_ERROR;

    if (gEE_ITF_CRC_HwRegs != NULL)
    {
        DL_CRCP_init(gEE_ITF_CRC_HwRegs, DL_CRCP_POLYNOMIAL_SIZE_16, DL_CRCP_BIT_NOT_REVERSED,
                     DL_CRCP_INPUT_ENDIANESS_LITTLE_ENDIAN, DL_CRCP_OUTPUT_BYTESWAP_DISABLED);
        DL_CRCP_setPolynomial(gEE_ITF_CRC_HwRegs, DL_CRCP_CRCPOLY_POLYNOMIAL_16_BUYPASS);
        DL_CRCP_setSeed16(gEE_ITF_CRC_HwRegs, (uint16_t)DL_CRCP_CRCSEED_SEED_16_BUYPASS);
        for (i = 0U; i < data_size_byte; i++)
        {
            DL_CRCP_feedData8(gEE_ITF_CRC_HwRegs, *ptr);
            ptr++;
        }
        *crc_value = DL_CRCP_getResult16(gEE_ITF_CRC_HwRegs);
        status     = EE_ITF_CRC_OK;
    }
    return status;
}

ee_itf_crc_status EE_ITF_CRC_Calcul8Bit(uint8_t *crc_data, uint16_t data_size_byte, uint8_t *crc_value)
{
    (void)crc_data;
    (void)data_size_byte;
    (void)crc_value;
    return EE_ITF_CRC_ERROR;
}
