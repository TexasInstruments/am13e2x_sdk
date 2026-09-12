/*
 * Copyright (c) 2024, Texas Instruments Incorporated
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * MCUBoot Configuration (AM13E230X)
 *
 * Device-specific MCUBoot configuration for AM13E230X.
 *
 * References:
 * - See: source/security/mcuboot/README.md
 * - See: boot/bootutil/include/bootutil/bootutil_public.h
 */

#ifndef __MCUBOOT_CONFIG_H__
#define __MCUBOOT_CONFIG_H__

#define MCUBOOT_DIRECT_XIP
#define MCUBOOT_CMAC_128      1
#define MCUBOOT_CMAC_KEY_SIZE 16
#define MCUBOOT_CMAC_KEY \
    {0x1e, 0xb0, 0x8f, 0xbd, 0x7b, 0x4e, 0x94, 0xe8, 0x1a, 0x14, 0x68, 0x13, 0x49, 0x4c, 0xa9, 0x6d}

#define MCUBOOT_USE_FLASH_AREA_GET_SECTORS
#define MCUBOOT_FIH_PROFILE_MEDIUM

#define MCUBOOT_MAX_IMG_SECTORS (120)
#define MCUBOOT_IMAGE_NUMBER    1

#define MCUBOOT_WATCHDOG_FEED()

#endif /* __MCUBOOT_CONFIG_H__ */
