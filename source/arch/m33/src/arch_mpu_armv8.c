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

/* SDK includes */
#include "arch_mpu_armv8.h"
#include "arch_cmsis_cfg.h"
#include "arch_mpu_armv8_cfg.h"

/* CMSIS includes */
#include "core_cm33.h"

/* Standard Includes */
#include "stddef.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define ARCH_MPU_ARMV8_NUM_MAIR_REGS          (sizeof(MPU->MAIR) / sizeof(MPU->MAIR[0]))
/* Each MAIR reg is 32-bit, each attribute is 8 bit */
#define ARCH_MPU_ARMV8_NUM_MEM_ATTRS_PER_MAIR (sizeof(uint32_t) / sizeof(uint8_t))
#define ARCH_MPU_ARMV8_MAX_MEM_ATTRS          (ARCH_MPU_ARMV8_NUM_MAIR_REGS * ARCH_MPU_ARMV8_NUM_MEM_ATTRS_PER_MAIR)

#define ARCH_MPU_ARMV8_PRBAR(baseAddr, shareability, accessPerm, isExecuteNever)                                      \
    (((baseAddr) & (uint32_t)MPU_RBAR_BASE_Msk) | (((shareability) << MPU_RBAR_SH_Pos) & (uint32_t)MPU_RBAR_SH_Msk) | \
     (((accessPerm) << MPU_RBAR_AP_Pos) & (uint32_t)MPU_RBAR_AP_Msk) |                                                \
     ((isExecuteNever) ? (uint32_t)MPU_RBAR_XN_Msk : 0U))

#define ARCH_MPU_ARMV8_PRLAR(limitAddr, memoryAttrIndx)                                \
    (((limitAddr) & (uint32_t)MPU_RLAR_LIMIT_Msk) |                                    \
     (((memoryAttrIndx) << MPU_RLAR_AttrIndx_Pos) & (uint32_t)MPU_RLAR_AttrIndx_Msk) | \
     (uint32_t)MPU_RLAR_EN_Msk /* Enable region */)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

#if ARCH_MPU_ARMV8_CFG_ERROR_CHECK_ENABLE > 0U
static inline int32_t Arch_MpuArmv8_ConfigMemoryAttributesCheckParamsM33(const uint8_t* attributeArrPtr,
                                                                         uint8_t        numAttributes);
static inline int32_t Arch_MpuArmv8_ConfigRegionsCheckParamsM33(const Arch_MpuArmv8_RegionType* regionArrPtr,
                                                                uint32_t                        numRegions);
static inline int32_t Arch_MpuArmv8_CheckRegionParamsM33(const Arch_MpuArmv8_RegionType* regionPtr);
#endif

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int32_t Arch_MpuArmv8_ConfigMemoryAttributes(const uint8_t* attributeArrPtr, uint8_t numAttributes)
{
    int32_t retVal = ARCH_MPU_ARMV8_ERROR_NONE;

#if ARCH_MPU_ARMV8_CFG_ERROR_CHECK_ENABLE > 0U
    retVal = Arch_MpuArmv8_ConfigMemoryAttributesCheckParamsM33(attributeArrPtr, numAttributes);
#endif

    if (retVal == ARCH_MPU_ARMV8_ERROR_NONE)
    {
        for (uint8_t idx = 0U; idx < numAttributes; idx++)
        {
            ARM_MPU_SetMemAttr(idx, attributeArrPtr[idx]);
        }
    }

    return retVal;
}

int32_t Arch_MpuArmv8_ConfigRegions(const Arch_MpuArmv8_RegionType* regionArrPtr, uint32_t numRegions)
{
    int32_t retVal = ARCH_MPU_ARMV8_ERROR_NONE;

#if ARCH_MPU_ARMV8_CFG_ERROR_CHECK_ENABLE > 0U
    retVal = Arch_MpuArmv8_ConfigRegionsCheckParamsM33(regionArrPtr, numRegions);
#endif

    if (retVal == ARCH_MPU_ARMV8_ERROR_NONE)
    {
        for (uint32_t idx = 0U; idx < numRegions; idx++)
        {
            const Arch_MpuArmv8_RegionType* regionPtr = &regionArrPtr[idx];

            ARM_MPU_Region_t region;

            uint32_t limitAddr = regionPtr->BaseAddr + regionPtr->SizeBytes - 1U;

            region.RBAR = ARCH_MPU_ARMV8_PRBAR(regionPtr->BaseAddr, regionPtr->Shareability, regionPtr->AccessPerm,
                                               regionPtr->IsExecuteNever);

            region.RLAR = ARCH_MPU_ARMV8_PRLAR(limitAddr, regionPtr->MemoryAttrIndx);

            ARM_MPU_SetRegion(idx, region.RBAR, region.RLAR);
        }
    }

    return retVal;
}

void Arch_MpuArmv8_Enable(bool enableBackgroundRegion)
{
    uint32_t defaultPrivMemMap = enableBackgroundRegion ? MPU_CTRL_PRIVDEFENA_Msk : 0U;

    ARM_MPU_Enable(defaultPrivMemMap);
}

void Arch_MpuArmv8_Disable(void)
{
    ARM_MPU_Disable();
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

#if ARCH_MPU_ARMV8_CFG_ERROR_CHECK_ENABLE > 0U
static inline int32_t Arch_MpuArmv8_ConfigMemoryAttributesCheckParamsM33(const uint8_t* attributeArrPtr,
                                                                         uint8_t        numAttributes)
{
    return ((attributeArrPtr == NULL) || (numAttributes == 0U) || (numAttributes > ARCH_MPU_ARMV8_MAX_MEM_ATTRS))
               ? ARCH_MPU_ARMV8_ERROR_INVALID_PARAMS
               : ARCH_MPU_ARMV8_ERROR_NONE;
}

static inline int32_t Arch_MpuArmv8_ConfigRegionsCheckParamsM33(const Arch_MpuArmv8_RegionType* regionArrPtr,
                                                                uint32_t                        numRegions)
{
    int32_t retVal = (regionArrPtr == NULL) ? ARCH_MPU_ARMV8_ERROR_INVALID_PARAMS : ARCH_MPU_ARMV8_ERROR_NONE;

    if (retVal == ARCH_MPU_ARMV8_ERROR_NONE)
    {
        uint32_t maxNumRegions = (MPU->TYPE & MPU_TYPE_DREGION_Msk) >> MPU_TYPE_DREGION_Pos;

        if ((numRegions == 0U) || (numRegions > maxNumRegions))
        {
            retVal = ARCH_MPU_ARMV8_ERROR_INVALID_NUM_REGIONS;
        }
    }
    if (retVal == ARCH_MPU_ARMV8_ERROR_NONE)
    {
        for (uint32_t idx = 0U; idx < numRegions; idx++)
        {
            retVal = Arch_MpuArmv8_CheckRegionParamsM33(&regionArrPtr[idx]);
            if (retVal != ARCH_MPU_ARMV8_ERROR_NONE)
            {
                break;
            }
        }
    }

    return retVal;
}

static inline int32_t Arch_MpuArmv8_CheckRegionParamsM33(const Arch_MpuArmv8_RegionType* regionPtr)
{
    int32_t retVal = ARCH_MPU_ARMV8_ERROR_NONE;

    if ((regionPtr->BaseAddr & ~MPU_RBAR_BASE_Msk) != 0U) /* 32-byte alignment for base address */
    {
        retVal = ARCH_MPU_ARMV8_ERROR_UNALIGNED_ADDRESS;
    }
    if ((regionPtr->SizeBytes == 0U) ||
        /* size multiple of 32 bytes */
        ((regionPtr->SizeBytes % (uint32_t)((uint32_t)1U << MPU_RBAR_BASE_Pos)) != 0U) ||
        (regionPtr->BaseAddr > (0xFFFFFFFFU - (regionPtr->SizeBytes - 1U)))) /* limit address overflow check */
    {
        retVal = ARCH_MPU_ARMV8_ERROR_INVALID_REGION_SIZE;
    }
    if (regionPtr->AccessPerm > ARCH_MPU_ARMV8_ACCESS_PERM_MAX)
    {
        retVal = ARCH_MPU_ARMV8_ERROR_INVALID_ACCESS_PERM;
    }
    if ((regionPtr->Shareability != ARCH_MPU_ARMV8_SHAREABILITY_NONE) &&
        (regionPtr->Shareability != ARCH_MPU_ARMV8_SHAREABILITY_OUTER) &&
        (regionPtr->Shareability != ARCH_MPU_ARMV8_SHAREABILITY_INNER))
    {
        retVal = ARCH_MPU_ARMV8_ERROR_INVALID_SHAREABILITY;
    }
    if (regionPtr->MemoryAttrIndx >= ARCH_MPU_ARMV8_MAX_MEM_ATTRS)
    {
        retVal = ARCH_MPU_ARMV8_ERROR_INVALID_MEM_ATTR_IDX;
    }

    return retVal;
}
#endif /* #if ARCH_MPU_ARMV8_CFG_ERROR_CHECK_ENABLE > 0U */

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
