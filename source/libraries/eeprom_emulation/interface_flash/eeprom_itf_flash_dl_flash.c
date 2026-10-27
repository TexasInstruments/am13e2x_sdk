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
#include "eeprom_itf_flash.h"
#include "dl_flash.h"

/* Flash will be initialized as part of syscfg init */
ee_itf_flash_status EE_ITF_FLASH_Init(void *f_object, ee_itf_flash_callback_t ee_callback)
{
    (void)f_object;
    (void)ee_callback;

    return EE_ITF_FLASH_OK;
}

ee_itf_flash_status EE_ITF_FLASH_WriteData(uint32_t address, uint8_t *p_data, uint16_t size)
{
    DL_FLASH_EraseProgramParams eraseProgramParams;
    ee_itf_flash_status         status = EE_ITF_FLASH_OK;

    DL_Flash_eraseProgramParamsSetDefault(&eraseProgramParams);
    if (DL_Flash_program(address, p_data, (uint32_t)size, &eraseProgramParams) != DL_FLASH_SUCCESS)
    {
        status = EE_ITF_FLASH_ERROR_WRITE;
    }
    return status;
}

ee_itf_flash_status EE_ITF_FLASH_ReadData(uint32_t address, uint8_t *p_data, uint16_t size)
{
    memcpy(p_data, (const void *)address, (size_t)size);
    return EE_ITF_FLASH_OK;
}

ee_itf_flash_status EE_ITF_FLASH_PageErase(uint32_t address, uint16_t nb_pages)
{
    DL_FLASH_EraseProgramParams eraseProgramParams;
    ee_itf_flash_status         status = EE_ITF_FLASH_OK;

    DL_Flash_eraseProgramParamsSetDefault(&eraseProgramParams);

    for (uint16_t i = 0U; i < nb_pages; i++)
    {
        uint32_t sector_addr = address + ((uint32_t)i * DL_FLASH_SECTOR_SIZE);
        if (DL_Flash_eraseSector(sector_addr, &eraseProgramParams) != DL_FLASH_SUCCESS)
        {
            status = EE_ITF_FLASH_ERROR_ERASE;
            break;
        }
    }
    return status;
}

ee_itf_flash_status EE_ITF_FLASH_PageErase_IT(uint32_t page, uint16_t nb_pages)
{
    (void)page;
    (void)nb_pages;
    return EE_ITF_FLASH_NOTSUPPORTED;
}

ee_itf_flash_status EE_ITF_FLASH_GetLastOperationStatus(uint32_t *address)
{
    (void)address;
    return EE_ITF_FLASH_OK;
}

ee_itf_flash_status EE_ITF_FLASH_ClearError(void)
{
    return EE_ITF_FLASH_OK;
}
