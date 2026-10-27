/*
 * Copyright (c) 2024, Texas Instruments Incorporated
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * System Flash Layout (AM13E230X)
 *
 * This file defines the flash area IDs and layout for MCUBoot on AM13E230X.
 *
 * References:
 * - AM13E230X Hardware Manual: Flash Memory Organization
 * - boot/bootutil/src/bootutil_public.h: FLASH_AREA_* macros
 */

#ifndef __SYSFLASH_H__
#define __SYSFLASH_H__

#include "mcuboot_config/mcuboot_config.h"

#define FLASH_AREA_BOOTLOADER    0
#define FLASH_AREA_IMAGE_0       1
#define FLASH_AREA_IMAGE_1       2
#define FLASH_AREA_IMAGE_SCRATCH 3
#define FLASH_AREA_IMAGE_2       5
#define FLASH_AREA_IMAGE_3       6

#if (MCUBOOT_IMAGE_NUMBER == 1)
#define FLASH_AREA_IMAGE_PRIMARY(x)   (((x) == 0) ? FLASH_AREA_IMAGE_0 : FLASH_AREA_IMAGE_0)
#define FLASH_AREA_IMAGE_SECONDARY(x) (((x) == 0) ? FLASH_AREA_IMAGE_1 : FLASH_AREA_IMAGE_1)

#elif (MCUBOOT_IMAGE_NUMBER == 2)

#define FLASH_AREA_IMAGE_PRIMARY(x)   (((x) == 0) ? FLASH_AREA_IMAGE_0 : ((x) == 1) ? FLASH_AREA_IMAGE_2 : 255)
#define FLASH_AREA_IMAGE_SECONDARY(x) (((x) == 0) ? FLASH_AREA_IMAGE_1 : ((x) == 1) ? FLASH_AREA_IMAGE_3 : 255)

#else
#warning "Image slot and flash area mapping is not defined"
#endif

#endif /* __SYSFLASH_H__ */
