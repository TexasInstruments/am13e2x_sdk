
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

/**
 * @defgroup DL_GSC_AM13E230X  Driverlib GSC API
 * @ingroup DL_AM13E230X
 *
 *  The GSC DriverLib allows full configuration of the Global Security
 *  Controller (GSC) module. The GSC provides standard interfaces to configure:
 *      - Flash Protection (privilege access and write/erase protection)
 *      - SRAM Protection (privilege access)
 *      - Peripheral Protection (privilege access)
 *      - Hide Protection (HDP)
 *      - GSC Lock and Commit
 *
 *@{
 */

#ifndef DL_GSC_H
#define DL_GSC_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <soc.h>
#include <dl_common.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \name DL_GSC_KEYS
 * \anchor DL_GSC_KEYS
 * \brief Magic keys required to write the GSC_LOCK and GSC_COMMIT registers.
 * @{
 */
#define DL_GSC_LOCK_KEY   ((uint32_t)0xA551U) /*!< Key required to write GSC_LOCK register */
#define DL_GSC_COMMIT_KEY ((uint32_t)0xA442U) /*!< Key required to write GSC_COMMIT register */
/** @} */

/**
 * @brief Flash Bank identifiers for write protection
 */
typedef enum
{
    DL_GSC_MAIN_FLASH_BANK_0 = 0U, /*!< Main Flash Bank 0 (256 KB) */
    DL_GSC_MAIN_FLASH_BANK_1 = 1U  /*!< Main Flash Bank 1 (256 KB) */
} DL_GSC_MainFlashBank;

/**
 * \name DL_GSC_MAIN_FLASH_SECTOR_A
 * \anchor DL_GSC_MAIN_FLASH_SECTOR_A
 * AM13E2x has 128 sectors per bank (256 KB per bank), each sector is 2 KB.
 * These macros cover sectors 0-31 .
 * Bit N = sector N. Multiple macros can be ORed together without MISRA warnings.
 * @{
 */
#define DL_GSC_MAIN_FLASH_SECTOR_0      (0x00000001U) /*!< Sector 0  (bank offset 0x0000-0x07FF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_1      (0x00000002U) /*!< Sector 1  (bank offset 0x0800-0x0FFF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_2      (0x00000004U) /*!< Sector 2  (bank offset 0x1000-0x17FF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_3      (0x00000008U) /*!< Sector 3  (bank offset 0x1800-0x1FFF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_4      (0x00000010U) /*!< Sector 4  (bank offset 0x2000-0x27FF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_5      (0x00000020U) /*!< Sector 5  (bank offset 0x2800-0x2FFF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_6      (0x00000040U) /*!< Sector 6  (bank offset 0x3000-0x37FF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_7      (0x00000080U) /*!< Sector 7  (bank offset 0x3800-0x3FFF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_8      (0x00000100U) /*!< Sector 8  (bank offset 0x4000-0x47FF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_9      (0x00000200U) /*!< Sector 9  (bank offset 0x4800-0x4FFF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_10     (0x00000400U) /*!< Sector 10 (bank offset 0x5000-0x57FF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_11     (0x00000800U) /*!< Sector 11 (bank offset 0x5800-0x5FFF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_12     (0x00001000U) /*!< Sector 12 (bank offset 0x6000-0x67FF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_13     (0x00002000U) /*!< Sector 13 (bank offset 0x6800-0x6FFF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_14     (0x00004000U) /*!< Sector 14 (bank offset 0x7000-0x77FF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_15     (0x00008000U) /*!< Sector 15 (bank offset 0x7800-0x7FFF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_16     (0x00010000U) /*!< Sector 16 (bank offset 0x8000-0x87FF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_17     (0x00020000U) /*!< Sector 17 (bank offset 0x8800-0x8FFF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_18     (0x00040000U) /*!< Sector 18 (bank offset 0x9000-0x97FF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_19     (0x00080000U) /*!< Sector 19 (bank offset 0x9800-0x9FFF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_20     (0x00100000U) /*!< Sector 20 (bank offset 0xA000-0xA7FF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_21     (0x00200000U) /*!< Sector 21 (bank offset 0xA800-0xAFFF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_22     (0x00400000U) /*!< Sector 22 (bank offset 0xB000-0xB7FF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_23     (0x00800000U) /*!< Sector 23 (bank offset 0xB800-0xBFFF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_24     (0x01000000U) /*!< Sector 24 (bank offset 0xC000-0xC7FF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_25     (0x02000000U) /*!< Sector 25 (bank offset 0xC800-0xCFFF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_26     (0x04000000U) /*!< Sector 26 (bank offset 0xD000-0xD7FF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_27     (0x08000000U) /*!< Sector 27 (bank offset 0xD800-0xDFFF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_28     (0x10000000U) /*!< Sector 28 (bank offset 0xE000-0xE7FF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_29     (0x20000000U) /*!< Sector 29 (bank offset 0xE800-0xEFFF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_30     (0x40000000U) /*!< Sector 30 (bank offset 0xF000-0xF7FF, 2KB) */
#define DL_GSC_MAIN_FLASH_SECTOR_31     (0x80000000U) /*!< Sector 31 (bank offset 0xF800-0xFFFF, 2KB) */
#define DL_GSC_MAIN_FLASH_A_ALL_SECTORS (0xFFFFFFFFU) /*!< All 32 sectors (sectors 0-31) */
/** @} */

/**
 * \name DL_GSC_MAIN_FLASH_SECTOR_B
 * \anchor DL_GSC_MAIN_FLASH_SECTOR_B
 *
 * \brief Bitmasks for FPC_WEPROTB / FPC_PRIVATTRIBB registers.
 *
 * 1 bit = 8 sectors (bits 4-15 only). Multiple macros can be ORed together.
 * @{
 */
#define DL_GSC_MAIN_FLASH_SECTOR_32_39   (1U << 4U)    /*!< Sectors 32-39   (bank offset 0x10000-0x13FFF) */
#define DL_GSC_MAIN_FLASH_SECTOR_40_47   (1U << 5U)    /*!< Sectors 40-47   (bank offset 0x14000-0x17FFF) */
#define DL_GSC_MAIN_FLASH_SECTOR_48_55   (1U << 6U)    /*!< Sectors 48-55   (bank offset 0x18000-0x1BFFF) */
#define DL_GSC_MAIN_FLASH_SECTOR_56_63   (1U << 7U)    /*!< Sectors 56-63   (bank offset 0x1C000-0x1FFFF) */
#define DL_GSC_MAIN_FLASH_SECTOR_64_71   (1U << 8U)    /*!< Sectors 64-71   (bank offset 0x20000-0x23FFF) */
#define DL_GSC_MAIN_FLASH_SECTOR_72_79   (1U << 9U)    /*!< Sectors 72-79   (bank offset 0x24000-0x27FFF) */
#define DL_GSC_MAIN_FLASH_SECTOR_80_87   (1U << 10U)   /*!< Sectors 80-87   (bank offset 0x28000-0x2BFFF) */
#define DL_GSC_MAIN_FLASH_SECTOR_88_95   (1U << 11U)   /*!< Sectors 88-95   (bank offset 0x2C000-0x2FFFF) */
#define DL_GSC_MAIN_FLASH_SECTOR_96_103  (1U << 12U)   /*!< Sectors 96-103  (bank offset 0x30000-0x33FFF) */
#define DL_GSC_MAIN_FLASH_SECTOR_104_111 (1U << 13U)   /*!< Sectors 104-111 (bank offset 0x34000-0x37FFF) */
#define DL_GSC_MAIN_FLASH_SECTOR_112_119 (1U << 14U)   /*!< Sectors 112-119 (bank offset 0x38000-0x3BFFF) */
#define DL_GSC_MAIN_FLASH_SECTOR_120_127 (1U << 15U)   /*!< Sectors 120-127 (bank offset 0x3C000-0x3FFFF) */
#define DL_GSC_MAIN_FLASH_B_ALL_SECTORS  (0x0000FFF0U) /*!< All B-register sectors (sectors 32-127) */
/** @} */

/**
 * @brief Helper macro to create sector ranges (sectors 0-31)
 *
 * @param start  Starting sector number (0-31)
 * @param end    Ending sector number (0-31)
 * @return Mask representing the sector range (uint32_t)
 *
 * @note For sectors 32-127, use the \ref DL_GSC_MAIN_FLASH_SECTOR_B macros directly
 *       with the sector1 parameter of the configure functions.
 */
#define DL_GSC_MAIN_FLASH_SECTOR_RANGE(start, end) \
    ((uint32_t)(((uint64_t)0xFFFFFFFFULL << (start)) & ((uint64_t)0xFFFFFFFFULL >> (31U - (end)))))

/**
 * @brief Configure main flash write protection for specified bank
 *
 * Configures write protection for main flash memory sectors. Each sector is 2KB.
 * sector0 : write-protect mask for sectors 0-31 (1 bit = 1 sector)
 * sector1 : write-protect mask for sectors 32-127 (1 bit = 8 sectors, bits 4-15)
 *
 * @param[in] gsc       Pointer to the GSC peripheral register block
 * @param[in] bank      Main flash bank to configure (DL_GSC_MAIN_FLASH_BANK_0 or BANK_1)
 * @param[in] sector0   Write protection mask for sectors 0-31 (FPC_WEPROTA, R/W1S)
 * @param[in] sector1   Write protection mask for sectors 32-127 (FPC_WEPROTB, bits 4-15, R/W1S)
 *
 * Each bit in sector0 corresponds to one 2KB sector (bit 0 = sector 0, bit 31 = sector 31).
 * Each bit in sector1 corresponds to 8 sectors (bit 4 = sectors 32-39, bit 15 = sectors 120-127).
 * - 0: Sector is not write protected
 * - 1: Sector is write protected
 *
 * @note FPC_WEPROTA/B are R/W1S registers: once set, bits cannot be cleared without reset.
 *
 * Example usage:
 * @code
 * // Protect sectors 0 and 1 of Bank 0
 * uint32_t lower = DL_GSC_MAIN_FLASH_SECTOR_0 | DL_GSC_MAIN_FLASH_SECTOR_1;
 * DL_GSC_configureMainFlashWriteProtect(gsc, DL_GSC_MAIN_FLASH_BANK_0, lower, 0);
 * @endcode
 */
void DL_GSC_configureMainFlashWriteProtect(GSC_Regs* gsc, DL_GSC_MainFlashBank bank, uint32_t sector0,
                                           uint32_t sector1);

/**
 * @brief Get main flash write protection status for specified bank
 *
 * @param[in] gsc       Pointer to the GSC peripheral register block
 * @param[in] bank      Main flash bank to check (DL_GSC_MAIN_FLASH_BANK_0 or BANK_1)
 * @param[out] sector0  Current FPC_WEPROTA value (sectors 0-31, 1 bit = 1 sector)
 * @param[out] sector1  Current FPC_WEPROTB value (sectors 32-127, 1 bit = 8 sectors)
 *
 * For returned sector masks:
 * - 0: Sector is not write protected
 * - 1: Sector is write protected
 */
void DL_GSC_getMainFlashWriteProtectStatus(GSC_Regs* gsc, DL_GSC_MainFlashBank bank, uint32_t* sector0,
                                           uint32_t* sector1);

/**
 * @brief Configure write protection for NONMAIN flash region
 *
 * Only bits 1-0 are active (bit 0 = sector 0, bit 1 = sector 1).
 *
 * @param[in] gsc       Pointer to the GSC peripheral register block
 * @param[in] bank      Flash bank to configure (DL_GSC_MAIN_FLASH_BANK_0 or BANK_1)
 * @param[in] sector0   Write protection mask (bits 1-0 active, R/W1S)
 * @param[in] sector1   Unused (NONMAIN has only 2 sectors per bank, pass 0)
 *
 * @note FPC_WEPROTNONMAIN is R/W1S: once set, bits cannot be cleared without reset.
 *
 * Example usage:
 * @code
 * // Protect both NONMAIN sectors of Bank 0
 * DL_GSC_configureNONMAINWriteProtect(gsc, DL_GSC_MAIN_FLASH_BANK_0, 0x3U, 0);
 * @endcode
 */
void DL_GSC_configureNONMAINWriteProtect(GSC_Regs* gsc, DL_GSC_MainFlashBank bank, uint32_t sector0, uint32_t sector1);

/**
 * @brief Get write protection status for NONMAIN flash region
 *
 * @param[in] gsc       Pointer to the GSC peripheral register block
 * @param[in] bank      Flash bank to check (DL_GSC_MAIN_FLASH_BANK_0 or BANK_1)
 * @param[out] sector0  Current FPC_WEPROTNONMAIN value (bits 1-0 active)
 * @param[out] sector1  Always returns 0 (NONMAIN has only 2 sectors per bank)
 *
 * For returned sector0 mask:
 * - 0: Sector is not write protected
 * - 1: Sector is write protected
 */
void DL_GSC_getNONMAINWriteProtectStatus(GSC_Regs* gsc, DL_GSC_MainFlashBank bank, uint32_t* sector0,
                                         uint32_t* sector1);

/**
 * @brief Configure privilege access for Non-Main Flash (Bank 0)
 *
 * AM13E2x NONMAIN flash has 2 sectors per bank (4 KB total per bank).
 * Uses (Bank 0 only). Only bits 1-0 are active.
 * Reset value = 0x3 (both sectors privileged by default).
 *
 * @param[in] gsc       Pointer to the GSC peripheral register block
 * @param[in] privMask  Privilege mask (bits 1-0): 1 = privileged only, 0 = non-privileged allowed
 */
__STATIC_INLINE void DL_GSC_configureNonMainFlashPrivilege(GSC_Regs* gsc, uint32_t privMask)
{
    // Only lowest 2 bits are used since NONMAIN Flash has 2 sectors per bank
    gsc->FPC_NONMAIN_PRIVATTRIB0 = privMask & 0x3U;
}

/**
 * @brief Configure privilege attributes for main flash regions
 *
 * Configures FPC_PRIVATTRIBA (sectors 0-31)
 * and FPC_PRIVATTRIBB (sectors 32-127) for the specified bank.
 *
 * @param[in] gsc       Pointer to the GSC peripheral register block
 * @param[in] bank      Main flash bank to configure (DL_GSC_MAIN_FLASH_BANK_0 or BANK_1)
 * @param[in] sector0   Privilege mask for sectors 0-31 (FPC_PRIVATTRIBA)
 * @param[in] sector1   Privilege mask for sectors 32-127 (FPC_PRIVATTRIBB, bits 4-15)
 *
 * - 0: Non-privileged access allowed
 * - 1: Privileged access only
 */
void DL_GSC_configureMainFlashPrivilege(GSC_Regs* gsc, DL_GSC_MainFlashBank bank, uint32_t sector0, uint32_t sector1);

/**
 * @brief Get privilege attributes status for main flash regions
 *
 * @param[in] gsc       Pointer to the GSC peripheral register block
 * @param[in] bank      Main flash bank to check (DL_GSC_MAIN_FLASH_BANK_0 or BANK_1)
 * @param[out] sector0  Current FPC_PRIVATTRIBA value (sectors 0-31)
 * @param[out] sector1  Current FPC_PRIVATTRIBB value (sectors 32-127, bits 4-15)
 */
void DL_GSC_getMainFlashPrivilegeStatus(GSC_Regs* gsc, DL_GSC_MainFlashBank bank, uint32_t* sector0, uint32_t* sector1);

/**
 * \name DL_GSC_LOCK_BITS
 * \anchor DL_GSC_LOCK_BITS
 * \brief Bitmasks for the GSC_LOCK register. OR these together and pass to
 *        DL_GSC_lockRegisters() or DL_GSC_commitRegisters().
 * @{
 */
#define DL_GSC_LOCK_ATTRIBVIOL_CONFIG \
    (GSC_GSC_LOCK_ATTRIBVIOL_CONFIG_MASK)                       /*!< Lock attribute violation configuration */
#define DL_GSC_LOCK_PPC_ATTRIB  (GSC_GSC_LOCK_PPC_AATRIB_MASK)  /*!< Lock PPC attribute configuration */
#define DL_GSC_LOCK_SPC_ATTRIB  (GSC_GSC_LOCK_SPC_AATRIB_MASK)  /*!< Lock SPC attribute configuration */
#define DL_GSC_LOCK_FPPC_ATTRIB (GSC_GSC_LOCK_FPPC_AATRIB_MASK) /*!< Lock FPPC attribute configuration */
#define DL_GSC_LOCK_VTOR        (GSC_GSC_LOCK_VTOR_MASK)        /*!< Lock Vector Table Offset Register */
#define DL_GSC_LOCK_DTB_MUXSEL  (GSC_GSC_LOCK_DTB_MUXSEL_MASK)  /*!< Lock DTB MUX selection */
/** All lock bits ORed together */
#define DL_GSC_LOCK_ALL                                                                                          \
    (DL_GSC_LOCK_ATTRIBVIOL_CONFIG | DL_GSC_LOCK_PPC_ATTRIB | DL_GSC_LOCK_SPC_ATTRIB | DL_GSC_LOCK_FPPC_ATTRIB | \
     DL_GSC_LOCK_VTOR | DL_GSC_LOCK_DTB_MUXSEL)
/** @} */

/**
 * \name DL_GSC_COMMIT_BITS
 * \anchor DL_GSC_COMMIT_BITS
 * \brief Bitmasks for the GSC_COMMIT register. OR these together and pass to
 *        DL_GSC_commitRegisters(). Committed bits can only be cleared by BOOTRST.
 * @{
 */
#define DL_GSC_COMMIT_ATTRIBVIOL_CONFIG \
    (GSC_GSC_COMMIT_ATTRIBVIOL_CONFIG_MASK)                         /*!< Commit attribute violation configuration */
#define DL_GSC_COMMIT_PPC_ATTRIB  (GSC_GSC_COMMIT_PPC_AATRIB_MASK)  /*!< Commit PPC attribute configuration */
#define DL_GSC_COMMIT_SPC_ATTRIB  (GSC_GSC_COMMIT_SPC_AATRIB_MASK)  /*!< Commit SPC attribute configuration */
#define DL_GSC_COMMIT_FPPC_ATTRIB (GSC_GSC_COMMIT_FPPC_AATRIB_MASK) /*!< Commit FPPC attribute configuration */
#define DL_GSC_COMMIT_VTOR        (GSC_GSC_COMMIT_VTOR_MASK)        /*!< Commit Vector Table Offset Register */
#define DL_GSC_COMMIT_DTB_MUXSEL  (GSC_GSC_COMMIT_DTB_MUXSEL_MASK)  /*!< Commit DTB MUX selection */
/** All commit bits ORed together */
#define DL_GSC_COMMIT_ALL                                                                    \
    (DL_GSC_COMMIT_ATTRIBVIOL_CONFIG | DL_GSC_COMMIT_PPC_ATTRIB | DL_GSC_COMMIT_SPC_ATTRIB | \
     DL_GSC_COMMIT_FPPC_ATTRIB | DL_GSC_COMMIT_VTOR | DL_GSC_COMMIT_DTB_MUXSEL)
/** @} */

/**
 * @brief Configure hide protection region for flash
 *
 * Configures hide protection for a region of flash sectors.
 *
 * Each sector is 2KB. AM13E2x has 128 sectors per bank (sectors 0-127).
 * HDP registers are write-once (WOnce); a BOOTRST is required to reconfigure.
 *
 * @param[in] gsc       Pointer to the GSC peripheral
 * @param[in] startSec  Starting sector number (0-127) for hide protection
 * @param[in] endSec    Ending sector number (0-127) for hide protection
 * @param[in] bank      0: Configure Bank 0 (FPC_HDPPROT0_CONFIG)
 *                      1: Configure Bank 1 (FPC_HDPPROT1_CONFIG)
 *
 * @note HDPSTART must be <= HDPEND for a valid configuration.
 * @note HDP registers are write-once. A BOOTRST is required to reconfigure.
 *
 * @return bool Returns true if configuration is valid (startSec <= endSec), false otherwise
 */
bool DL_GSC_configureHideProtectionRegion(GSC_Regs* gsc, uint8_t startSec, uint8_t endSec, uint8_t bank);

/**
 * @brief Enable/Disable HDP access for flash
 *
 * Controls access to hide protected regions
 *
 * @param[in] gsc     Pointer to the GSC peripheral
 * @param[in] enable  true: Enable HDP region access, false: Disable HDP region access
 * @param[in] bank    0: Configure Bank 0 (HDPPROT0ACCDIS), 1: Configure Bank 1 (HDPPROT1ACCDIS)
 */
void DL_GSC_setHideProtectionAccess(GSC_Regs* gsc, bool enable, uint8_t bank);

/**
 * @brief Enable Flash Hide Protection (HDP) mode
 *
 * @param[in] gsc  Pointer to the GSC peripheral
 */
__STATIC_INLINE void DL_GSC_enableHideProtectionMode(GSC_Regs* gsc)
{
    gsc->FPC_HDPEN_CONTROL |= GSC_FPC_HDPEN_CONTROL_HDPEN_MASK;
}

/**
 * @brief Enable HDP access to NONMAIN region in Bank 0
 *
 * @param[in] gsc  Pointer to the GSC peripheral
 */
__STATIC_INLINE void DL_GSC_enableNONMAINBank0HideProtectionAccess(GSC_Regs* gsc)
{
    gsc->FPC_NONMAIN0_HDPPROT_CONTROL &= ~GSC_FPC_NONMAIN0_HDPPROT_CONTROL_HDPROTACCDIS_MASK;
}

/**
 * @brief Disable HDP access to NONMAIN region in Bank 0
 *
 * @param[in] gsc  Pointer to the GSC peripheral
 */
__STATIC_INLINE void DL_GSC_disableNONMAINBank0HideProtectionAccess(GSC_Regs* gsc)
{
    gsc->FPC_NONMAIN0_HDPPROT_CONTROL |= GSC_FPC_NONMAIN0_HDPPROT_CONTROL_HDPROTACCDIS_MASK;
}

/**
 * @brief Enable HDP access to NONMAIN region in Bank 1
 *
 * @param[in] gsc  Pointer to the GSC peripheral
 */
__STATIC_INLINE void DL_GSC_enableNONMAINBank1HideProtectionAccess(GSC_Regs* gsc)
{
    gsc->FPC_NONMAIN1_HDPPROT_CONTROL &= ~GSC_FPC_NONMAIN1_HDPPROT_CONTROL_HDPROTACCDIS_MASK;
}

/**
 * @brief Disable HDP access to NONMAIN region in Bank 1
 *
 * @param[in] gsc  Pointer to the GSC peripheral
 */
__STATIC_INLINE void DL_GSC_disableNONMAINBank1HideProtectionAccess(GSC_Regs* gsc)
{
    gsc->FPC_NONMAIN1_HDPPROT_CONTROL |= GSC_FPC_NONMAIN1_HDPPROT_CONTROL_HDPROTACCDIS_MASK;
}

/**
 * @brief Set the Vector Table Offset Register (VTOR_NS)
 *
 * Configures the VTOR_NS register which holds the address of the
 * application vector table. This register can be locked via GSC_LOCK.VTOR.
 *
 * @param[in] gsc      Pointer to the register overlay for the peripheral
 * @param[in] addr_ns  Address where the application Vector Table resides
 */
__STATIC_INLINE void DL_GSC_setVTOR_NS(GSC_Regs* gsc, uint32_t addr_ns)
{
    (gsc->VTOR_NS = addr_ns);
    __DMB();
    __ISB();
}

/**
 * @brief Allow privileged access to non-privileged SRAM regions
 *
 * Configures SRAM protection control to allow privileged code to access
 * non-privileged SRAM regions by disabling bus fault generation on violations.
 *
 * @param[in] gsc  Pointer to the GSC peripheral
 */
__STATIC_INLINE void DL_GSC_allowPrivilegeAccessToNonPrivilegedSRAM(GSC_Regs* gsc)
{
    gsc->SPC_ATTRIBVIOLP_CONFIG &= ~GSC_SPC_ATTRIBVIOLP_CONFIG_PRIVVIOL_MASK;
}

/**
 * @brief Block privileged access to non-privileged SRAM regions
 *
 * Configures SRAM protection control to block privileged code from accessing
 * non-privileged SRAM regions by enabling bus fault generation on violations.
 *
 * @param[in] gsc  Pointer to the GSC peripheral
 */
__STATIC_INLINE void DL_GSC_blockPrivilegeAccessToNonPrivilegeSRAM(GSC_Regs* gsc)
{
    gsc->SPC_ATTRIBVIOLP_CONFIG |= GSC_SPC_ATTRIBVIOLP_CONFIG_PRIVVIOL_MASK;
}

/**
 * @brief Allow privileged access to non-privileged flash regions
 *
 * Configures flash protection control to allow privileged code to access
 * non-privileged flash regions by disabling bus fault generation on violations.
 *
 * @param[in] gsc  Pointer to the GSC peripheral
 */
__STATIC_INLINE void DL_GSC_allowPrivilegeAccessToNonPrivilegeFlash(GSC_Regs* gsc)
{
    gsc->FPC_ATTRIBVIOLP_CONFIG &= ~GSC_FPC_ATTRIBVIOLP_CONFIG_PRIVVIOL_MASK;
}

/**
 * @brief Block privileged access to non-privileged flash regions
 *
 * Configures flash protection control to block privileged code from accessing
 * non-privileged flash regions by enabling bus fault generation on violations.
 *
 * @param[in] gsc  Pointer to the GSC peripheral
 */
__STATIC_INLINE void DL_GSC_blockPrivilegeAccessToNonPrivilegeFlash(GSC_Regs* gsc)
{
    gsc->FPC_ATTRIBVIOLP_CONFIG |= GSC_FPC_ATTRIBVIOLP_CONFIG_PRIVVIOL_MASK;
}

/**
 * @brief Allow privileged access to non-privileged peripherals
 *
 * Configures peripheral protection control to allow privileged code to access
 * non-privileged peripherals by disabling bus fault generation on violations.
 *
 * @param[in] gsc  Pointer to the GSC peripheral
 */
__STATIC_INLINE void DL_GSC_allowPrivilegeAccessToNonPrivilegePeripheral(GSC_Regs* gsc)
{
    gsc->PPC_ATTRIBVIOLP_CONFIG &= ~GSC_PPC_ATTRIBVIOLP_CONFIG_PRIVVIOL_MASK;
}

/**
 * @brief Block privileged access to non-privileged peripherals
 *
 * Configures peripheral protection control to block privileged code from accessing
 * non-privileged peripherals by enabling bus fault generation on violations.
 *
 * @param[in] gsc  Pointer to the GSC peripheral
 */
__STATIC_INLINE void DL_GSC_blockPrivilegeAccessToNonPrivilegePeripheral(GSC_Regs* gsc)
{
    gsc->PPC_ATTRIBVIOLP_CONFIG |= GSC_PPC_ATTRIBVIOLP_CONFIG_PRIVVIOL_MASK;
}

/**
 * @brief Peripheral identifiers for unified GSC PPC privilege access control.
 *
 * Each value encodes the register offset (upper 16 bits) and bit position
 * (lower 16 bits) for the corresponding register.
 *
 * @anchor DL_GSC_PRIV_ACCESS
 */
typedef enum
{
    /*! @brief Privilege access for ADC0 */
    DL_GSC_PRIV_ACCESS_ADC0              = 0x11040000U,
    /*! @brief Privilege access for ADC1 */
    DL_GSC_PRIV_ACCESS_ADC1              = 0x11040001U,
    /*! @brief Privilege access for ADC2 */
    DL_GSC_PRIV_ACCESS_ADC2              = 0x11040002U,
    /*! @brief Privilege access for PWM0 */
    DL_GSC_PRIV_ACCESS_PWM0              = 0x110C0000U,
    /*! @brief Privilege access for PWM1 */
    DL_GSC_PRIV_ACCESS_PWM1              = 0x110C0001U,
    /*! @brief Privilege access for PWM2 */
    DL_GSC_PRIV_ACCESS_PWM2              = 0x110C0002U,
    /*! @brief Privilege access for PWM3 */
    DL_GSC_PRIV_ACCESS_PWM3              = 0x110C0003U,
    /*! @brief Privilege access for PWM4 */
    DL_GSC_PRIV_ACCESS_PWM4              = 0x110C0004U,
    /*! @brief Privilege access for ECAP0 */
    DL_GSC_PRIV_ACCESS_ECAP0             = 0x110C0008U,
    /*! @brief Privilege access for ECAP1 */
    DL_GSC_PRIV_ACCESS_ECAP1             = 0x110C0009U,
    /*! @brief Privilege access for EQEP0 */
    DL_GSC_PRIV_ACCESS_EQEP0             = 0x110C0010U,
    /*! @brief Privilege access for EQEP1 */
    DL_GSC_PRIV_ACCESS_EQEP1             = 0x110C0011U,
    /*! @brief Privilege access for EQEP2 */
    DL_GSC_PRIV_ACCESS_EQEP2             = 0x110C0012U,
    /*! @brief Privilege access for TIMG4_0 */
    DL_GSC_PRIV_ACCESS_TIMG4_0           = 0x110C0018U,
    /*! @brief Privilege access for TIMG12_0 */
    DL_GSC_PRIV_ACCESS_TIMG12_0          = 0x110C0019U,
    /*! @brief Privilege access for UniComm S0U0 */
    DL_GSC_PRIV_ACCESS_S0U0              = 0x11140000U,
    /*! @brief Privilege access for UniComm S0U1 */
    DL_GSC_PRIV_ACCESS_S0U1              = 0x11140001U,
    /*! @brief Privilege access for UniComm S0U2 */
    DL_GSC_PRIV_ACCESS_S0U2              = 0x11140002U,
    /*! @brief Privilege access for UniComm S1U3 */
    DL_GSC_PRIV_ACCESS_S1U3              = 0x11140003U,
    /*! @brief Privilege access for UniComm S1U4 */
    DL_GSC_PRIV_ACCESS_S1U4              = 0x11140004U,
    /*! @brief Privilege access for UniComm S1U5 */
    DL_GSC_PRIV_ACCESS_S1U5              = 0x11140005U,
    /*! @brief Privilege access for UniComm S0 common region */
    DL_GSC_PRIV_ACCESS_S0_COMMON         = 0x11140018U,
    /*! @brief Privilege access for UniComm S1 common region */
    DL_GSC_PRIV_ACCESS_S1_COMMON         = 0x11140019U,
    /*! @brief Privilege access for GPIO0 */
    DL_GSC_PRIV_ACCESS_GPIO0             = 0x111C0000U,
    /*! @brief Privilege access for GPIO1 */
    DL_GSC_PRIV_ACCESS_GPIO1             = 0x111C0001U,
    /*! @brief Privilege access for GPIO2 */
    DL_GSC_PRIV_ACCESS_GPIO2             = 0x111C0002U,
    /*! @brief Privilege access for GPIO3 */
    DL_GSC_PRIV_ACCESS_GPIO3             = 0x111C0003U,
    /*! @brief Privilege access for MCAN */
    DL_GSC_PRIV_ACCESS_MCAN              = 0x11240000U,
    /*! @brief Privilege access for CMPSS0 */
    DL_GSC_PRIV_ACCESS_CMPSS0            = 0x11340000U,
    /*! @brief Privilege access for CMPSS1 */
    DL_GSC_PRIV_ACCESS_CMPSS1            = 0x11340001U,
    /*! @brief Privilege access for CMPSS2 */
    DL_GSC_PRIV_ACCESS_CMPSS2            = 0x11340002U,
    /*! @brief Privilege access for CMPSS3 */
    DL_GSC_PRIV_ACCESS_CMPSS3            = 0x11340003U,
    /*! @brief Privilege access for Windowed Watchdog */
    DL_GSC_PRIV_ACCESS_WWDT              = 0x113C0000U,
    /*! @brief Privilege access for CRC */
    DL_GSC_PRIV_ACCESS_CRC               = 0x114C0000U,
    /*! @brief Privilege access for AES */
    DL_GSC_PRIV_ACCESS_AES               = 0x11540000U,
    /*! @brief Privilege access for IOMUX */
    DL_GSC_PRIV_ACCESS_IOMUX             = 0x116C0000U,
    /*! @brief Privilege access for DEBUGSS */
    DL_GSC_PRIV_ACCESS_DEBUGSS           = 0x11840000U,
    /*! @brief Privilege access for KEYSTORECTL */
    DL_GSC_PRIV_ACCESS_KEYSTORECTL       = 0x11940000U,
    /*! @brief Privilege access for EAM */
    DL_GSC_PRIV_ACCESS_EAM               = 0x119C0000U,
    /*! @brief Privilege access for WUC */
    DL_GSC_PRIV_ACCESS_WUC               = 0x11A40000U,
    /*! @brief Privilege access for FRIREGS */
    DL_GSC_PRIV_ACCESS_FRIREGS           = 0x11AC0000U,
    /*! @brief Privilege access for MEMCFG */
    DL_GSC_PRIV_ACCESS_MEMCFG            = 0x11B40000U,
    /*! @brief Privilege access for SYSCTL */
    DL_GSC_PRIV_ACCESS_SYSCTL            = 0x120C0000U,
    /*! @brief Privilege access for DMA */
    DL_GSC_PRIV_ACCESS_DMA               = 0x12140000U,
    /*! @brief Privilege access for GSC */
    DL_GSC_PRIV_ACCESS_GSC               = 0x121C0000U,
    /*! @brief Privilege access for TINIE */
    DL_GSC_PRIV_ACCESS_TINIE             = 0x12240000U,
    /*! @brief Privilege access for EPI */
    DL_GSC_PRIV_ACCESS_EPI               = 0x122C0000U,
    /*! @brief Privilege access for PGA0 */
    DL_GSC_PRIV_ACCESS_PGA0              = 0x12340000U,
    /*! @brief Privilege access for PGA1 */
    DL_GSC_PRIV_ACCESS_PGA1              = 0x12340001U,
    /*! @brief Privilege access for PGA2 */
    DL_GSC_PRIV_ACCESS_PGA2              = 0x12340002U,
    /*! @brief Privilege access for ALL_XBAR_CONFIG */
    DL_GSC_PRIV_ACCESS_ALL_XBAR_CONFIG   = 0x123C0000U,
    /*! @brief Privilege access for XBAR_INPUT_FLAGS */
    DL_GSC_PRIV_ACCESS_XBAR_INPUT_FLAGS  = 0x123C0001U,
    /*! @brief Privilege access for OUTPUT_XBAR_FLAGS */
    DL_GSC_PRIV_ACCESS_OUTPUT_XBAR_FLAGS = 0x123C0002U,
} DL_GSC_PRIV_ACCESS;

/**
 * @brief Configure a peripheral as privileged-only via GSC PPC
 *
 * @param[in] gsc         Pointer to GSC register base
 * @param[in] peripheral  Peripheral to configure, one of @ref DL_GSC_PRIV_ACCESS
 */
__STATIC_INLINE void DL_GSC_allowPrivilegeAccess(GSC_Regs* gsc, DL_GSC_PRIV_ACCESS peripheral)
{
    uint32_t regOffset                = (uint32_t)peripheral >> 16U;
    uint32_t bitPos                   = (uint32_t)peripheral & 0xFFFFU;
    HWREG((uint32_t)gsc + regOffset) |= (1U << bitPos);
}

/**
 * @brief Configure a peripheral as non-privileged (accessible from any mode)
 *
 * @param[in] gsc         Pointer to GSC register base
 * @param[in] peripheral  Peripheral to configure, one of @ref DL_GSC_PRIV_ACCESS
 */
__STATIC_INLINE void DL_GSC_blockPrivilegeAccess(GSC_Regs* gsc, DL_GSC_PRIV_ACCESS peripheral)
{
    uint32_t regOffset                = (uint32_t)peripheral >> 16U;
    uint32_t bitPos                   = (uint32_t)peripheral & 0xFFFFU;
    HWREG((uint32_t)gsc + regOffset) &= ~(1U << bitPos);
}

/* =========================================================================
 * SRAM Privilege Attribute Register Helpers (SPC)
 * ========================================================================= */

/**
 * \name DL_GSC_SPC_PRIVATTRIB
 * \anchor DL_GSC_SPC_PRIVATTRIB
 *
 * \brief Named macros for the val parameter of DL_GSC_setSRAMPrivilegeAttrib0/1.
 *
 * Each SPC_PRIVATTRIB register controls 4 SRAM pages (one byte per page).
 * Bits 6:0 of each byte control the 7 chunks of that page.
 * @{
 */

/** All pages privileged */
#define DL_GSC_SPC_PRIVATTRIB_ALL_PRIVILEGED (0x7F7F7F7FU)

/** All pages non-privileged */
#define DL_GSC_SPC_PRIVATTRIB_ALL_NONPRIVILEGED (0x00000000U)

/** Per-page chunk bitmasks (bits 0-6 within each page byte) */
#define DL_GSC_SPC_PAGE_CHUNK_512B_0 (1U << 0U) /*!< First 512B chunk  (offset 0x000-0x1FF) */
#define DL_GSC_SPC_PAGE_CHUNK_512B_1 (1U << 1U) /*!< Second 512B chunk (offset 0x200-0x3FF) */
#define DL_GSC_SPC_PAGE_CHUNK_1KB    (1U << 2U) /*!< 1KB chunk         (offset 0x400-0x7FF) */
#define DL_GSC_SPC_PAGE_CHUNK_2KB    (1U << 3U) /*!< 2KB chunk         (offset 0x800-0xFFF) */
#define DL_GSC_SPC_PAGE_CHUNK_4KB_0  (1U << 4U) /*!< First 4KB chunk   (offset 0x1000-0x1FFF) */
#define DL_GSC_SPC_PAGE_CHUNK_4KB_1  (1U << 5U) /*!< Second 4KB chunk  (offset 0x2000-0x2FFF) */
#define DL_GSC_SPC_PAGE_CHUNK_4KB_2  (1U << 6U) /*!< Third 4KB chunk   (offset 0x3000-0x3FFF) */
#define DL_GSC_SPC_PAGE_ALL_CHUNKS   (0x7FU)    /*!< All 7 chunks of a page */

/**
 * @brief Build a PRIVATTRIB register value for a specific page.
 *
 * @param pageNum   Page number within the register (0-3 for PRIVATTRIB0, 0-3 for PRIVATTRIB1)
 * @param chunkMask Bitmask of chunks to mark privileged (use DL_GSC_SPC_PAGE_CHUNK_xxx)
 *
 * Example — mark all chunks of page 1 as privileged in PRIVATTRIB0:
 * @code
 * DL_GSC_setSRAMPrivilegeAttrib0(GSC, DL_GSC_SPC_PAGE_MASK(1, DL_GSC_SPC_PAGE_ALL_CHUNKS));
 * @endcode
 */
#define DL_GSC_SPC_PAGE_MASK(pageNum, chunkMask) ((uint32_t)(chunkMask) << ((pageNum) * 8U))

/** @} */

/**
 * @brief Set SRAM privilege attributes for pages 0-3 (SPC_PRIVATTRIB0)
 *
 * @param[in] gsc  Pointer to the GSC peripheral register block
 * @param[in] val  Privilege attribute bitmask. Use \ref DL_GSC_SPC_PRIVATTRIB macros
 *                 or \ref DL_GSC_SPC_PAGE_MASK to build the value.
 *                 Reset value: \ref DL_GSC_SPC_PRIVATTRIB_ALL_PRIVILEGED (0x7F7F7F7F)
 */
__STATIC_INLINE void DL_GSC_setSRAMPrivilegeAttrib0(GSC_Regs* gsc, uint32_t val)
{
    gsc->SPC_PRIVATTRIB0 = val;
}

/**
 * @brief Set SRAM privilege attributes for pages 4-7 (SPC_PRIVATTRIB1)
 *
 * @param[in] gsc  Pointer to the GSC peripheral register block
 * @param[in] val  Privilege attribute bitmask. Use \ref DL_GSC_SPC_PRIVATTRIB macros
 *                 or \ref DL_GSC_SPC_PAGE_MASK to build the value.
 *                 Reset value: \ref DL_GSC_SPC_PRIVATTRIB_ALL_PRIVILEGED (0x7F7F7F7F)
 */
__STATIC_INLINE void DL_GSC_setSRAMPrivilegeAttrib1(GSC_Regs* gsc, uint32_t val)
{
    gsc->SPC_PRIVATTRIB1 = val;
}

/* =========================================================================
 * HDP Bank Configuration Helpers (FPC)
 * ========================================================================= */

/**
 * @brief Configure the Hide Data Protection (HDP) region for Flash Bank 0
 *
 * Sets the start and end sector of the HDP region in Bank 0.
 * This register is write-once — once set it cannot be changed without reset.
 *
 * @param[in] gsc       Pointer to the GSC peripheral register block
 * @param[in] startSec  First sector of the HDP region (0-127)
 * @param[in] endSec    Last sector of the HDP region (0-127, must be >= startSec)
 */
__STATIC_INLINE void DL_GSC_setHideProtectionBank0Config(GSC_Regs* gsc, uint8_t startSec, uint8_t endSec)
{
    gsc->FPC_HDPPROT0_CONFIG = ((uint32_t)startSec << GSC_FPC_HDPPROT0_CONFIG_HDPSTART_OFS) |
                               ((uint32_t)endSec << GSC_FPC_HDPPROT0_CONFIG_HDPEND_OFS);
}

/**
 * @brief Configure the Hide Data Protection (HDP) region for Flash Bank 1
 *
 * Sets the start and end sector of the HDP region in Bank 1.
 * This register is write-once — once set it cannot be changed without reset.
 *
 * @param[in] gsc       Pointer to the GSC peripheral register block
 * @param[in] startSec  First sector of the HDP region (0-127)
 * @param[in] endSec    Last sector of the HDP region (0-127, must be >= startSec)
 */
__STATIC_INLINE void DL_GSC_setHideProtectionBank1Config(GSC_Regs* gsc, uint8_t startSec, uint8_t endSec)
{
    gsc->FPC_HDPPROT1_CONFIG = ((uint32_t)startSec << GSC_FPC_HDPPROT1_CONFIG_HDPSTART_OFS) |
                               ((uint32_t)endSec << GSC_FPC_HDPPROT1_CONFIG_HDPEND_OFS);
}

/**
 * @brief Lock GSC registers by writing the GSC_LOCK register
 *
 * Writes GSC_LOCK with KEY=0xA551 and the specified lock bits ORed together.
 * Once locked, the corresponding registers cannot be modified.
 * To unlock, call this function again with the bit cleared (lockMask = 0).
 * If committed (via DL_GSC_commitRegisters), only BOOTRST can undo.
 *
 * @param[in] gsc       Pointer to the GSC peripheral register block
 * @param[in] lockMask  Bitmask of registers to lock. Use \ref DL_GSC_LOCK_BITS
 *                      macros ORed together.
 *
 * @note Writing lock requires valid key (0xA551)
 *
 * Example usage:
 * @code
 * DL_GSC_lockRegisters(gsc, DL_GSC_LOCK_VTOR | DL_GSC_LOCK_PPC_ATTRIB);
 * @endcode
 */
__STATIC_INLINE void DL_GSC_lockRegisters(GSC_Regs* gsc, uint32_t lockMask)
{
    gsc->GSC_LOCK =
        ((DL_GSC_LOCK_KEY << GSC_GSC_LOCK_KEY_OFS) & GSC_GSC_LOCK_KEY_MASK) | (lockMask & ~GSC_GSC_LOCK_KEY_MASK);
}

/**
 * @brief Get current lock configuration as a bitmask
 *
 * Returns the current GSC_LOCK register value (key bits masked out).
 * Compare against \ref DL_GSC_LOCK_BITS macros to check individual bits.
 *
 * @param[in] gsc  Pointer to the GSC peripheral register block
 * @return uint32_t  Current lock bitmask (use DL_GSC_LOCK_xxx macros to check)
 *
 * Example usage:
 * @code
 * uint32_t lockMask = DL_GSC_getLockConfiguration(gsc);
 * if (lockMask & DL_GSC_LOCK_VTOR) { }
 * @endcode
 */
__STATIC_INLINE uint32_t DL_GSC_getLockConfiguration(GSC_Regs* gsc)
{
    return gsc->GSC_LOCK & ~GSC_GSC_LOCK_KEY_MASK;
}

/**
 * @brief Commit GSC registers permanently by writing the GSC_COMMIT register
 *
 * Writes GSC_COMMIT with KEY=0xA442 and the specified commit bits ORed together.
 * Once committed, the corresponding registers cannot be modified until BOOTRST.
 *
 * @param[in] gsc         Pointer to the GSC peripheral register block
 * @param[in] commitMask  Bitmask of registers to commit. Use \ref DL_GSC_COMMIT_BITS
 *                        macros ORed together.
 *
 * @note Writing commit requires valid key (0xA442)
 * @note Committed bits can only be cleared by BOOTRST
 *
 * Example usage:
 * @code
 * DL_GSC_commitRegisters(gsc, DL_GSC_COMMIT_VTOR | DL_GSC_COMMIT_PPC_ATTRIB);
 * @endcode
 */
__STATIC_INLINE void DL_GSC_commitRegisters(GSC_Regs* gsc, uint32_t commitMask)
{
    gsc->GSC_COMMIT = ((DL_GSC_COMMIT_KEY << GSC_GSC_COMMIT_KEY_OFS) & GSC_GSC_COMMIT_KEY_MASK) |
                      (commitMask & ~GSC_GSC_COMMIT_KEY_MASK);
}

/**
 * @brief Get current commit configuration as a bitmask
 *
 * @param[in] gsc  Pointer to the GSC peripheral register block
 * @return uint32_t  Current commit bitmask (use DL_GSC_COMMIT_xxx macros to check)
 *
 * Example usage:
 * @code
 * uint32_t commitMask = DL_GSC_getCommitConfiguration(gsc);
 * if (commitMask & DL_GSC_COMMIT_VTOR) { }
 * @endcode
 */
__STATIC_INLINE uint32_t DL_GSC_getCommitConfiguration(GSC_Regs* gsc)
{
    return gsc->GSC_COMMIT & ~GSC_GSC_COMMIT_KEY_MASK;
}

#ifdef __cplusplus
}
#endif

#endif /* DL_GSC_H */

/** @} */
