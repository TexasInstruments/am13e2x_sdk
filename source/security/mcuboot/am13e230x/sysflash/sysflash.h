/*
 * Copyright (c) 2024, Texas Instruments Incorporated
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * TODO: System Flash Layout (AM13E230X)
 *
 * DEVELOPMENT IN PROGRESS - This file defines the flash area IDs and layout
 * for MCUBoot on AM13E230X. The following items require production
 * implementation:
 *
 * - Define actual flash area IDs based on device memory map
 * - Configure primary/secondary slot addresses
 * - Specify scratch area (if using swap-based update modes)
 * - Add boot trailer definitions
 * - Include device-specific sector alignment requirements
 *
 * Current definitions are placeholders:
 * - PRIMARY(x) = x (needs actual flash address)
 * - SECONDARY(x) = x + 1 (needs actual offset calculation)
 * - SCRATCH(x) = x + 2 (not used in DIRECT_XIP mode)
 *
 * For DIRECT_XIP mode, scratch area is not needed. For swap modes,
 * proper flash layout with sector-aligned addresses is required.
 *
 * References:
 * - AM13E230X Hardware Manual: Flash Memory Organization
 * - boot/bootutil/src/bootutil_public.h: FLASH_AREA_* macros
 */

#ifndef __SYSFLASH_H__
#define __SYSFLASH_H__

/* Flash Area ID Definitions for AM13E230X */
#define FLASH_AREA_IMAGE_PRIMARY(x) (x)
#define FLASH_AREA_IMAGE_SECONDARY(x) ((x) + 1)
#define FLASH_AREA_IMAGE_SCRATCH 2

#endif /* __SYSFLASH_H__ */
