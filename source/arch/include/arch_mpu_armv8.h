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
 * \defgroup ARCH_MPU_ARMV8 CPU Architecture Armv8 Memory Protection Unit (MPU) API
 * \ingroup ARCH
 *
 * This includes APIs for initializing, configuring and enabling Armv8 Protected Memory System Architecture (PMSAv8)
 * Memory Protection Unit (MPU).
 *
 * Notes,
 *
 * - \ref Arch_MpuArmv8_ConfigMemoryAttributes can be used to setup various memory attributes to be used for the
 *    MPU regions.
 *   - Various defines under \ref Arch_MpuArmv8_MairType can be used to form the MAIR attribute value.
 *     Also \ref Arch_MpuArmv8_PredefinedMemoryType can be used directly for common memory types.
 *   - Each attribute value is 8-bits wide and up to 8 attributes can be defined.
 *
 *   Example usage:
 *
 *   \code{.c}
 *       uint8_t attributesArr[4] = {
 *           ARCH_MPU_ARMV8_MEMORY_PERIPHERALS, // Attr indx 0
 *           ARCH_MPU_ARMV8_MEMORY_NON_CACHED,  // Attr indx 1
 *           ARCH_MPU_ARMV8_MEMORY_CACHED,      // Attr indx 2
 *           // Attr indx 3: Normal, Outer Write-Back Transient Read Write alloc,
 *           //                      Inner Write-Back Transient Read Write alloc
 *           (ARCH_MPU_ARMV8_MAIR_OUTER_WB_TRANSIENT | ARCH_MPU_ARMV8_MAIR_OUTER_ALLOC_READ_WRITE) |
 *           (ARCH_MPU_ARMV8_MAIR_INNER_WB_TRANSIENT | ARCH_MPU_ARMV8_MAIR_INNER_ALLOC_READ_WRITE)
 *       };
 *
 *       Arch_MpuArmv8_ConfigMemoryAttributes(attributesArr, 4U);
 *   \endcode
 *
 *   \note For cacheable transient memory types, either or both Read/Write allocation policy bits should be used.
 *         Otherwise, undesired side effects may occur.
 *
 * - \ref Arch_MpuArmv8_ConfigRegions can be used to configure multiple MPU regions by providing an array of region
 *   configurations of type \ref Arch_MpuArmv8_RegionType
 *   - \ref Arch_MpuArmv8_RegionType::MemoryAttrIndx corresponds to the attributes index that was pre-configured via
 *     \ref Arch_MpuArmv8_ConfigMemoryAttributes
 *   - A region is a contiguous range of addresses starting at a base address, extending up to and including a limit
 *     address.
 *     \note The region can not overlap other regions.
 *
 * **CPU architecture specific notes,**
 *
 * - **R52**,
 *   - Uses Armv8-R PMSAv8-32 Memory protection units:-
 *     - EL1-controlled MPU (protection regions for accesses from EL1 and from EL0)
 *     - EL2-controlled MPU (protection regions for accesses from EL2.
 *                           Also for accesses from EL1 and from EL0, if virtualization is enabled)
 *   - The region base address should be aligned on a **64-byte** boundary.
 *     The minimum size for a region is **64 bytes** and the size should be a multiple of **64-bytes**.
 *   - The write behavior for the data cache is always write-through whatever the region attribute is write-back or
 *     write-through
 *   - TCMs always behave as Non-cacheable Non-shareable Normal memory.
 *     This is irrespective of the memory type attributes defined in the MPU.
 *   - User mode (not-privileged) refers to EL0.
 *   - Following APIs should be used only from a privileged mode.
 *     This is due to access restrictions in User mode to read/modify various MPU system registers.
 *     - \ref Arch_MpuArmv8_ConfigMemoryAttributes & \ref Arch_MpuArmv8_El1ConfigMemoryAttributes
 *     - \ref Arch_MpuArmv8_ConfigRegions & \ref Arch_MpuArmv8_El1ConfigRegions
 *     - \ref Arch_MpuArmv8_Enable & \ref Arch_MpuArmv8_El1Enable
 *     - \ref Arch_MpuArmv8_Disable & \ref Arch_MpuArmv8_El1Disable
 *   - Following APIs should be used only from EL2.
 *     This is due to access restrictions in EL0/EL1 to read/modify various Hyp MPU system registers.
 *     - \ref Arch_MpuArmv8_El2ConfigMemoryAttributes
 *     - \ref Arch_MpuArmv8_El2ConfigRegions
 *     - \ref Arch_MpuArmv8_El2Enable
 *     - \ref Arch_MpuArmv8_El2Disable
 *
 * - **M33**,
 *   - Uses Armv8-M PMSAv8 Memory protection unit
 *   - The region base address should be aligned on a **32-byte** boundary.
 *     The minimum size for a region is **32 bytes** and the size should be a multiple of **32-bytes**.
 *   - EL2 specific APIs are not supported and typedefs are NA.
 *     - Usage of the APIs will cause linking errors.
 *   - All APIs should be used only from privileged mode.
 *     - This is due to MPU register access restrictions - Privileged access only.
 * @{
 */

#ifndef ARCH_MPU_ARMV8_H
#define ARCH_MPU_ARMV8_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"
#include "stdbool.h"

/* ========================================================================== */
/*                 Public Definitions and Macros                              */
/* ========================================================================== */

/**
 * \anchor Arch_MpuArmv8_ErrorType
 * \name Error code for this module
 * @{
 */
/** \brief No error */
#define ARCH_MPU_ARMV8_ERROR_NONE                 (0)
/** \brief Invalid instance */
#define ARCH_MPU_ARMV8_ERROR_INVALID_INSTANCE     (1)
/** \brief Invalid params */
#define ARCH_MPU_ARMV8_ERROR_INVALID_PARAMS       (2)
/** \brief Feature not supported by underlying architecture */
#define ARCH_MPU_ARMV8_ERROR_UNSUPPORTED_FEATURE  (3)
/** \brief Address alignment requirements not met */
#define ARCH_MPU_ARMV8_ERROR_UNALIGNED_ADDRESS    (4)
/** \brief Invalid region size */
#define ARCH_MPU_ARMV8_ERROR_INVALID_REGION_SIZE  (5)
/** \brief Invalid access permission */
#define ARCH_MPU_ARMV8_ERROR_INVALID_ACCESS_PERM  (6)
/** \brief Invalid shareability */
#define ARCH_MPU_ARMV8_ERROR_INVALID_SHAREABILITY (7)
/** \brief Invalid mem attribute index */
#define ARCH_MPU_ARMV8_ERROR_INVALID_MEM_ATTR_IDX (8)
/** \brief Invalid no. of regions */
#define ARCH_MPU_ARMV8_ERROR_INVALID_NUM_REGIONS  (9)
/** @} */

/**
 * \anchor Arch_MpuArmv8_MairType
 * \name Memory attributes for MPU regions
 *
 * For R52 refer,
 * - MAIR -
 * https://developer.arm.com/documentation/102199/0001/System-Control/AArch32-register-descriptions/Memory-Attribute-Indirection-Registers-0-and-1
 * - HMAIR -
 * https://developer.arm.com/documentation/102199/0001/System-Control/AArch32-register-descriptions/Hyp-Memory-Attribute-Indirection-Register-0-and-1
 *
 * For Armv8-M (M33) refer,
 * "D1.2.165 - MAIR_ATTR, Memory Attribute Indirection Register Attributes" in
 * Armv8-M Architecture Reference Manual - https://developer.arm.com/documentation/ddi0553/by
 *
 * @{
 */
/**
 * \name OUTER attribute type bits [7:4]
 */
/** \brief (0b0000) Device  */
#define ARCH_MPU_ARMV8_MAIR_DEVICE                 (uint32_t)((uint32_t)0x0U << 4U)
/** \brief (0b00RW) Normal Outer Write-Through transient (RW != 00) */
#define ARCH_MPU_ARMV8_MAIR_OUTER_WT_TRANSIENT     (uint32_t)((uint32_t)0x0U << 4U)
/** \brief (0b0100) Normal Outer Non-Cacheable */
#define ARCH_MPU_ARMV8_MAIR_OUTER_NON_CACHEABLE    (uint32_t)((uint32_t)0x4U << 4U)
/** \brief (0b01RW) Normal Outer Write-Back transient (RW != 00) */
#define ARCH_MPU_ARMV8_MAIR_OUTER_WB_TRANSIENT     (uint32_t)((uint32_t)0x4U << 4U)
/** \brief (0b10RW) Normal Outer Write-Through non-transient */
#define ARCH_MPU_ARMV8_MAIR_OUTER_WT_NON_TRANSIENT (uint32_t)((uint32_t)0x8U << 4U)
/** \brief (0b11RW) Normal Outer Write-Back non-transient */
#define ARCH_MPU_ARMV8_MAIR_OUTER_WB_NON_TRANSIENT (uint32_t)((uint32_t)0xCU << 4U)
/**
 * \name DEVICE attribute bits [3:2]
 *
 * \note valid only with \ref ARCH_MPU_ARMV8_MAIR_DEVICE
 *
 * 1. Gathering (G/nG)
 *     Determines whether multiple accesses can be merged into a single bus transaction.
 *     nG: Number/size of accesses on the bus = number/size of accesses in code.
 *
 * 2. Reordering (R/nR)
 *     Determines whether accesses to the same device can be reordered.
 *     nR: Accesses to the same IMPLEMENTATION DEFINED block size will appear on the bus in program order.
 *
 * 3. Early Write Acknowledgment (E/nE)
 *     Indicates to the memory system whether a buffer can send acknowledgements.
 *     nE: The response should come from the end slave, not buffering in the interconnect.
 *
 * For R52 refer,
 * https://developer.arm.com/documentation/102199/0001/Programmers-Model/Armv8-R-AArch32-architecture-concepts/Support-for-v8-memory-types

 * For Armv8-M (M33) refer,
 * "B7.12 Device memory attributes" in
 * Armv8-M Architecture Reference Manual - https://developer.arm.com/documentation/ddi0553/by
 */
/** \brief (0b00) Device-nGnRnE memory */
#define ARCH_MPU_ARMV8_MAIR_DEVICE_NGNRNE          (uint32_t)((uint32_t)0x0U << 2U)
/** \brief (0b01) Device-nGnRE memory*/
#define ARCH_MPU_ARMV8_MAIR_DEVICE_NGNRE           (uint32_t)((uint32_t)0x1U << 2U)
/** \brief (0b10) Device-nGRE memory */
#define ARCH_MPU_ARMV8_MAIR_DEVICE_NGRE            (uint32_t)((uint32_t)0x2U << 2U)
/** \brief (0b11) Device-GRE memory */
#define ARCH_MPU_ARMV8_MAIR_DEVICE_GRE             (uint32_t)((uint32_t)0x3U << 2U)
/**
 * \name INNER attribute type bits [3:0]
 *
 * \note Valid only if **NOT** \ref ARCH_MPU_ARMV8_MAIR_DEVICE
 */
/** \brief (0b00RW) Normal Inner Write-Through transient (RW != 00) */
#define ARCH_MPU_ARMV8_MAIR_INNER_WT_TRANSIENT     (0x0U)
/** \brief (0b0100) Normal Inner Non-Cacheable */
#define ARCH_MPU_ARMV8_MAIR_INNER_NON_CACHEABLE    (0x4U)
/** \brief (0b01RW) Normal Inner Write-Back transient (RW != 00) */
#define ARCH_MPU_ARMV8_MAIR_INNER_WB_TRANSIENT     (0x4U)
/** \brief (0b10RW) Normal Inner Write-Through non-transient */
#define ARCH_MPU_ARMV8_MAIR_INNER_WT_NON_TRANSIENT (0x8U)
/** \brief (0b11RW) Normal Inner Write-Back non-transient */
#define ARCH_MPU_ARMV8_MAIR_INNER_WB_NON_TRANSIENT (0xCU)
/**
 * \name OUTER allocation policy bits [5:4]
 *
 * \note To be used with OUTER type if cacheable
 */
/** \brief (0b01) Write allocate only (R=0, W=1) */
#define ARCH_MPU_ARMV8_MAIR_OUTER_ALLOC_WRITE      (uint32_t)((uint32_t)0x1U << 4U)
/** \brief (0b10) Read allocate only (R=1, W=0) */
#define ARCH_MPU_ARMV8_MAIR_OUTER_ALLOC_READ       (uint32_t)((uint32_t)0x2U << 4U)
/** \brief (0b11) Read/Write allocate (R=1, W=1) */
#define ARCH_MPU_ARMV8_MAIR_OUTER_ALLOC_READ_WRITE (uint32_t)((uint32_t)0x3U << 4U)
/**
 * \name INNER allocation policy bits [1:0]
 *
 * \note To be used with INNER type if cacheable
 */
/** \brief (0b01) Write allocate only (R=0, W=1) */
#define ARCH_MPU_ARMV8_MAIR_INNER_ALLOC_WRITE      (0x1U)
/** \brief (0b10) Read allocate only (R=1, W=0) */
#define ARCH_MPU_ARMV8_MAIR_INNER_ALLOC_READ       (0x2U)
/** \brief (0b11) Read/Write allocate (R=1, W=1) */
#define ARCH_MPU_ARMV8_MAIR_INNER_ALLOC_READ_WRITE (0x3U)
/** @} */

/**
 * \anchor Arch_MpuArmv8_PredefinedMemoryType
 * \name Memory attributes for pre-defined memory types
 *
 * These provide some commonly used memory attributes by combining various
 * inner and outer memory attributes.
 *
 * @{
 */
/** \brief  Peripheral MMRs */
#define ARCH_MPU_ARMV8_MEMORY_PERIPHERALS (ARCH_MPU_ARMV8_MAIR_DEVICE | ARCH_MPU_ARMV8_MAIR_DEVICE_NGNRNE)
/** \brief  Cached Memory */
#define ARCH_MPU_ARMV8_MEMORY_CACHED                                                            \
    (ARCH_MPU_ARMV8_MAIR_OUTER_WB_NON_TRANSIENT | ARCH_MPU_ARMV8_MAIR_OUTER_ALLOC_READ_WRITE) | \
        (ARCH_MPU_ARMV8_MAIR_INNER_WB_NON_TRANSIENT | ARCH_MPU_ARMV8_MAIR_INNER_ALLOC_READ_WRITE)
/** \brief  Non-cached Memory */
#define ARCH_MPU_ARMV8_MEMORY_NON_CACHED \
    (ARCH_MPU_ARMV8_MAIR_OUTER_NON_CACHEABLE | ARCH_MPU_ARMV8_MAIR_INNER_NON_CACHEABLE)
/** @} */

/**
 * \anchor Arch_MpuArmv8_AccessPermType_
 * \name Access permission attribute for MPU regions
 *
 * For R52 refer,
 * "Table 4. AP[2:1] Data access permissions for EL1-controlled MPU" in
 * https://developer.arm.com/documentation/102199/0001/System-Control/AArch32-register-descriptions/Protection-Region-Base-Address-Register
 *
 * For Armv8-M (M33) refer,
 * "D1.2.171 - MPU_RBAR, MPU Region Base Address Register - Field descriptions - AP[2:1], bits [2:1]" in
 * Armv8-M Architecture Reference Manual - https://developer.arm.com/documentation/ddi0553/by
 *
 * @{
 */
/** \brief (0b00) Read/write by privileged code only */
#define ARCH_MPU_ARMV8_ACCESS_PERM_RW_PRIV (0x0U)
/** \brief (0b01) Read/write by any privilege level */
#define ARCH_MPU_ARMV8_ACCESS_PERM_RW_ANY  (0x1U)
/** \brief (0b10) Read-only by privileged code only */
#define ARCH_MPU_ARMV8_ACCESS_PERM_RO_PRIV (0x2U)
/** \brief (0b11) Read-only by any privilege level */
#define ARCH_MPU_ARMV8_ACCESS_PERM_RO_ANY  (0x3U)
/** @} */

/**
 * \anchor Arch_MpuArmv8_El2AccessPermType_
 * \name Access permission attribute for EL2-controlled MPU regions
 *
 * For R52 refer,
 * "Table 4. AP[2:1] Data access permissions for EL2-controlled MPU" in
 * https://developer.arm.com/documentation/102199/0001/System-Control/AArch32-register-descriptions/Hyp-Protection-Region-Base-Address-Register
 *
 * \note NA for Armv8-M (M33)
 *
 * @{
 */
/** \brief (0b00) Read/write at EL2, no access at EL1 or EL0 */
#define ARCH_MPU_ARMV8_EL2_ACCESS_PERM_RW_EL2 (0x0U)
/** \brief (0b01) Read/write at EL2, EL1 and EL0 */
#define ARCH_MPU_ARMV8_EL2_ACCESS_PERM_RW_ANY (0x1U)
/** \brief (0b10) Read-only at EL2, no access at EL1 or EL0 */
#define ARCH_MPU_ARMV8_EL2_ACCESS_PERM_RO_EL2 (0x2U)
/** \brief (0b11) Read-only at EL2, EL1 and EL0 */
#define ARCH_MPU_ARMV8_EL2_ACCESS_PERM_RO_ANY (0x3U)
/** @} */

/** \brief Max value for \ref Arch_MpuArmv8_AccessPermType */
#define ARCH_MPU_ARMV8_ACCESS_PERM_MAX (0x3U)

/**
 * \anchor Arch_MpuArmv8_ShareabilityType_
 * \name Shareability attribute for Normal memory regions
 *
 * For R52 refer,
 * "Table 3. SH[1:0] field encoding for Normal memory" in :-
 *   -
 * https://developer.arm.com/documentation/102199/0001/System-Control/AArch32-register-descriptions/Protection-Region-Base-Address-Register
 *   -
 * https://developer.arm.com/documentation/102199/0001/System-Control/AArch32-register-descriptions/Hyp-Protection-Region-Base-Address-Register
 *
 * For Armv8-M (M33) refer,
 *   "D1.2.171 - MPU_RBAR, MPU Region Base Address Register - Field descriptions - SH, bits [4:3]" in
 *   Armv8-M Architecture Reference Manual - https://developer.arm.com/documentation/ddi0553/by
 *
 * \note Locations that are marked as Inner or Outer Shareable are treated as Non-cacheable,
 *       regardless of their cacheability attributes.
 *
 * @{
 */
/** \brief Non-shareable (0b00) */
#define ARCH_MPU_ARMV8_SHAREABILITY_NONE  (0x0U)
/** \brief Outer shareable (0b10) */
#define ARCH_MPU_ARMV8_SHAREABILITY_OUTER (0x2U)
/** \brief Inner shareable (0b11) */
#define ARCH_MPU_ARMV8_SHAREABILITY_INNER (0x3U)
/** @} */

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */

/**
 * \brief Access permission attribute for MPU regions
 * See \ref Arch_MpuArmv8_AccessPermType_ or \ref Arch_MpuArmv8_El2AccessPermType_ (for EL2-controlled MPU regions)
 * for list of possible values.
 */
typedef uint32_t Arch_MpuArmv8_AccessPermType;

/**
 * \brief Shareability attribute for Normal memory regions
 * See \ref Arch_MpuArmv8_ShareabilityType_ for list of possible values.
 */
typedef uint32_t Arch_MpuArmv8_ShareabilityType;

/**
 * \brief MPU region configuration
 *
 * For R52 refer,
 * - PRBAR -
 * https://developer.arm.com/documentation/102199/0001/System-Control/AArch32-register-descriptions/Protection-Region-Base-Address-Register
 * - PRLAR -
 * https://developer.arm.com/documentation/102199/0001/System-Control/AArch32-register-descriptions/Protection-Region-Limit-Address-Register
 *
 * - HPRBAR -
 * https://developer.arm.com/documentation/102199/0001/System-Control/AArch32-register-descriptions/Hyp-Protection-Region-Base-Address-Register
 * - HPRLAR -
 * https://developer.arm.com/documentation/102199/0001/System-Control/AArch32-register-descriptions/Hyp-Protection-Region-Limit-Address-Register
 *
 * For Armv8-M (M33) refer,
 * "D1.2.171 - MPU_RBAR, MPU Region Base Address Register" & "D1.2.173 - MPU_RLAR, MPU Region Limit Address Register" in
 * Armv8-M Architecture Reference Manual - https://developer.arm.com/documentation/ddi0553/by
 */
typedef struct
{
    /** \brief Base address of the region.
     *
     * \note Refer CPU specific notes for alignment requirements.
     */
    uint32_t                       BaseAddr;
    /** \brief Size of the region in bytes.
     *
     * \note Refer CPU specific notes for restrictions like minimum value and alignment requirements.
     */
    uint32_t                       SizeBytes;
    /** \brief Access permissions for the region. */
    Arch_MpuArmv8_AccessPermType   AccessPerm;
    /** \brief Shareability attributes for the region. */
    Arch_MpuArmv8_ShareabilityType Shareability;
    /** \brief XN bit */
    bool                           IsExecuteNever;
    /** \brief Memory attribute index for the region. */
    uint32_t                       MemoryAttrIndx;
} Arch_MpuArmv8_RegionType;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/**
 * \brief Configure memory attribute values.
 *
 * Programs the MAIR registers with the provided array of attribute values.
 *
 * \param attributeArrPtr Pointer to array containing MAIR attribute values.
 * \param numAttributes   Number of attribute entries in the array.
 *
 * \return \ref Arch_MpuArmv8_ErrorType
 */
int32_t Arch_MpuArmv8_ConfigMemoryAttributes(const uint8_t* attributeArrPtr, uint8_t numAttributes);

/**
 * \brief Configure MPU regions.
 *
 * Programs all MPU regions using the provided array of region configuration structures.
 *
 * \pre \ref Arch_MpuArmv8_ConfigMemoryAttributes
 *
 * \param regionArrPtr Pointer to array of region configuration structures.
 * \param numRegions   Number of regions to configure.
 *
 * \return \ref Arch_MpuArmv8_ErrorType
 */
int32_t Arch_MpuArmv8_ConfigRegions(const Arch_MpuArmv8_RegionType* regionArrPtr, uint32_t numRegions);

/**
 * \brief Enable the MPU.
 *
 * \param enableBackgroundRegion Flag to enable background region (default memory map for privileged access)
 */
void Arch_MpuArmv8_Enable(bool enableBackgroundRegion);

/**
 * \brief Disable the MPU.
 */
void Arch_MpuArmv8_Disable(void);

/**
 * \name Armv8-R specific Functions
 * @{
 */

/**
 * \brief Configure memory attribute values for EL2-controlled MPU.
 *
 * Programs the HMAIR registers with the provided array of attribute values.
 *
 * \param attributeArrPtr Pointer to array containing HMAIR attribute values.
 * \param numAttributes   Number of attribute entries in the array.
 *
 * \return \ref Arch_MpuArmv8_ErrorType
 */
int32_t Arch_MpuArmv8_El2ConfigMemoryAttributes(const uint8_t* attributeArrPtr, uint8_t numAttributes);

/**
 * \brief Configure EL2-controlled MPU regions.
 *
 * Programs all EL2-controlled MPU regions using the provided array of region configuration structures.
 *
 * \param regionArrPtr Pointer to array of EL2 region configuration structures.
 * \param numRegions   Number of regions to configure.
 *
 * \return \ref Arch_MpuArmv8_ErrorType
 */
int32_t Arch_MpuArmv8_El2ConfigRegions(const Arch_MpuArmv8_RegionType* regionArrPtr, uint32_t numRegions);

/**
 * \brief Enable the EL2-controlled MPU.
 *
 * \param enableBackgroundRegion Flag to enable background region (default memory map for EL2 access)
 */
void Arch_MpuArmv8_El2Enable(bool enableBackgroundRegion);

/**
 * \brief Disable the EL2-controlled MPU.
 */
void Arch_MpuArmv8_El2Disable(void);

/**
 * \brief Configure memory attribute values for EL1-controlled MPU.
 *
 * Programs the MAIR registers with the provided array of attribute values.
 *
 * \param attributeArrPtr Pointer to array containing MAIR attribute values.
 * \param numAttributes   Number of attribute entries in the array.
 *
 * \return \ref Arch_MpuArmv8_ErrorType
 */
#define Arch_MpuArmv8_El1ConfigMemoryAttributes(attributeArrPtr, numAttributes) \
    Arch_MpuArmv8_ConfigMemoryAttributes((attributeArrPtr), (numAttributes))

/**
 * \brief Configure MPU regions for EL1-controlled MPU.
 *
 * Programs all EL1-controlled MPU regions using the provided array of region configuration structures.
 *
 * \param regionArrPtr Pointer to array of EL1 region configuration structures.
 * \param numRegions   Number of regions to configure.
 *
 * \return \ref Arch_MpuArmv8_ErrorType
 */
#define Arch_MpuArmv8_El1ConfigRegions(regionArrPtr, numRegions) \
    Arch_MpuArmv8_ConfigRegions((regionArrPtr), (numRegions))

/**
 * \brief Enable the EL1-controlled MPU.
 *
 * \param enableBackgroundRegion Flag to enable background region (default memory map for EL1 access)
 */
#define Arch_MpuArmv8_El1Enable(enableBackgroundRegion) Arch_MpuArmv8_Enable((enableBackgroundRegion))

/**
 * \brief Disable the EL1-controlled MPU.
 */
#define Arch_MpuArmv8_El1Disable() Arch_MpuArmv8_Disable()
/** @} */

#ifdef __cplusplus
}
#endif

#endif /* ARCH_MPU_ARMV8_H */

/** @} */
