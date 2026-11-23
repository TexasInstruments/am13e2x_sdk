/*This file is AUTO GENERATED, DO NOT EDIT manually*/

/*
 * Copyright (c) 2026, Texas Instruments Incorporated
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

/**
 * \defgroup FLASHAPI_AM13E230X  FLASHAPI (AM13E230X)
 * \brief Flash API for AM13E230X device
 *
 * The module gives APIs to erase and program flash banks and sectors in
 * the AM13E230X Non-Volatile memory system.
 *
 * Recommend users to use this API vs the low-level DL_FlashCTL driver
 * @{
 */

#ifndef FLASHAPI_H
#define FLASHAPI_H

#include <stdbool.h>
#include <stdint.h>

#include <soc.h>
#include <dl_common.h>
#include <dl_factoryregion.h>
#include <dl_sysctl.h>
#include <dl_flashctl.h>

#ifdef __cplusplus
extern "C" {
#endif

/*!
 * @brief Size of Flash Bank in bytes
 */
#define FLASHAPI_BANK_SIZE (0x40000U)

/*!
 * @brief Size of Flash Sector in bytes
 */
#define FLASHAPI_SECTOR_SIZE (0x800U)

/*!
 * @brief Size of Non-Main Flash Bank in bytes
 */
#define FLASHAPI_NONMAIN_BANK_SIZE (0x1000U)

/*!
 * @brief The Flash API operation completed successfully
 */
#define FLASHAPI_SUCCESS (0x0U)

/*!
 * @brief The Flash address is not 128-bit aligned
 */
#define FLASHAPI_ADDR_INVALID_ALIGN (0x1U)

/*!
 * @brief The Flash address is not sector aligned
 */
#define FLASHAPI_ADDR_INVALID_SECTOR (0x2U)

/*!
 * @brief The Flash address is not bank aligned
 */
#define FLASHAPI_ADDR_INVALID_BANK    (0x3U)
/*!
 * @brief Failure in execution of Flash Program command
 */
#define FLASHAPI_COMMAND_FAIL_PROGRAM (0x4U)

/*!
 * @brief Failure in execution of Flash Erase command
 */
#define FLASHAPI_COMMAND_FAIL_ERASE (0x5U)

/*!
 * @brief Failure in execution of Flash Read Verify command
 */
#define FLASHAPI_COMMAND_FAIL_READ_VERIFY (0x6U)

/*!
 * @brief Failure in execution of Blank Verify command
 */
#define FLASHAPI_COMMAND_FAIL_BLANK_VERIFY (0x7U)

/*!
 * @brief The programming buffer is a NULL pointer
 */
#define FLASHAPI_INVALID_BUFFER (0x8U)

/*!
 * @brief The number of bytes to be programmed is either zero or exceeds bank boundaries
 */
#define FLASHAPI_INVALID_NUMBYTES (0x9U)

/*!
 * @brief The params pointer is a NULL pointer
 */
#define FLASHAPI_INVALID_PARAMS (0xEU)

/*!
 * @brief The Flash address is not in Flash memory region
 */
#define FLASHAPI_ADDR_INVALID (0xAU)
/*!
 * @brief The Flash address is in non main Flash memory region
 */
#define FLASHAPI_ADDR_NONMAIN (0xBU)
/*!
 * @brief The acquire flash semaphore failed
 */
#define FLASHAPI_SEM_ACQ_FAIL (0xCU)
/*!
 * @brief The release flash semaphore failed
 */
#define FLASHAPI_SEM_REL_FAIL (0xDU)

/*!
 * @brief Flash API initialisation parameters
 */
typedef struct
{
    /** \brief Flash operation verify check */
    uint16_t doVerify;
} FLASHAPI_EraseProgramParams;

/**
 *  @brief      Initialises the FLASHAPI_EraseProgramParams structure to default values.
 *
 *  @param[in,out]  paramsPtr  Pointer to the flash initialisation parameters structure
 *
 *  @return     uint32_t indicating the operation status:
 *              - FLASHAPI_SUCCESS: Parameters initialised successfully
 *              - FLASHAPI_INVALID_PARAMS: paramsPtr is NULL
 */
uint32_t FLASHAPI_eraseProgramParamsSetDefault(FLASHAPI_EraseProgramParams *paramsPtr);

/**
 *  @brief      Performs bank erase of the given bank address
 *
 *  @param[in]  flashAddr  The flash bank memory address (must be bank-aligned)
 *  @param[in]  paramsPtr  Pointer to initialisation parameters
 *
 *  @return     uint32_t indicating the operation status:
 *              - FLASHAPI_SUCCESS: Operation completed successfully
 *              - FLASHAPI_ADDR_INVALID: Address is not in Flash
 *              - FLASHAPI_ADDR_INVALID_BANK: Address is not bank-aligned
 *              - FLASHAPI_COMMAND_FAIL_ERASE: Erase command failed
 *              - FLASHAPI_COMMAND_FAIL_BLANK_VERIFY: Blank verify failed after erase (only when doVerify != 0)
 *
 *  @note       The FRI cache is automatically flushed after operation
 */
uint32_t FLASHAPI_eraseBank(uint32_t flashAddr, const FLASHAPI_EraseProgramParams *paramsPtr);

/**
 *  @brief      Performs sector erase of the given sector address
 *
 *  @param[in]  flashAddr  The flash sector memory address (must be sector-aligned)
 *  @param[in]  paramsPtr  Pointer to initialisation parameters
 *
 *  @return     uint32_t indicating the operation status:
 *              - FLASHAPI_SUCCESS: Operation completed successfully
 *              - FLASHAPI_ADDR_INVALID: Address is not in Flash
 *              - FLASHAPI_ADDR_INVALID_SECTOR: Address is not sector-aligned
 *              - FLASHAPI_COMMAND_FAIL_ERASE: Erase command failed
 *              - FLASHAPI_COMMAND_FAIL_BLANK_VERIFY: Blank verify failed after erase (only when doVerify != 0)
 *
 *  @note       The FRI cache is automatically flushed after operation
 */
uint32_t FLASHAPI_eraseSector(uint32_t flashAddr, const FLASHAPI_EraseProgramParams *paramsPtr);

/**
 *  @brief      Programs the given buffer at the supplied address with automatic ECC generation
 *
 *  @param[in]  flashAddr    The starting flash address for the program operation (must be 8-byte aligned)
 *  @param[in]  buffer       Pointer to the data buffer to be programmed
 *  @param[in]  sizeInBytes  The number of bytes to be programmed
 *  @param[in]  paramsPtr    Pointer to initialisation parameters
 *
 *  @return     uint32_t indicating the operation status:
 *              - FLASHAPI_SUCCESS: Operation completed successfully
 *              - FLASHAPI_ADDR_INVALID: Address is not in Flash
 *              - FLASHAPI_ADDR_INVALID_ALIGN: Address is not 8-byte aligned
 *              - FLASHAPI_INVALID_BUFFER: Buffer pointer is NULL
 *              - FLASHAPI_INVALID_NUMBYTES: Invalid byte count (zero or exceeds bank boundary)
 *              - FLASHAPI_COMMAND_FAIL_PROGRAM: Program command failed
 *              - FLASHAPI_COMMAND_FAIL_READ_VERIFY: Read verify command failed (only when doVerify != 0)
 *
 *  @note       The address must be 8-byte aligned for ECC generation
 *  @note       Data less than 8 bytes will be padded with 0xFF to complete the 8-byte write
 *  @note       The FRI cache is automatically disabled before programming and re-enabled afterwards
 */
uint32_t FLASHAPI_program(uint32_t flashAddr, uint8_t *buffer, uint32_t sizeInBytes,
                          const FLASHAPI_EraseProgramParams *paramsPtr);

#ifdef __cplusplus
}
#endif

#endif /* FLASHAPI_H */

/** @} */ /* end of FLASHAPI_AM13E230X */
