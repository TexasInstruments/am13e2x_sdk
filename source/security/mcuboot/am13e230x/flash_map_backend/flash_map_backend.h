/*
 * Copyright (c) 2024, Texas Instruments Incorporated
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * TODO: Flash Map Backend Implementation
 *
 * DEVELOPMENT IN PROGRESS - This file contains stub implementations for the
 * MCUBoot flash map backend for AM13E230X device. The following items are
 * placeholders and require production implementation:
 *
 * - Flash area definitions (primary/secondary slots)
 * - Flash sector layout and sizing
 * - Device-specific flash parameters
 * - Flash area abstraction layer functions
 *
 * See: boot/bootutil/src/bootutil_area.c for usage
 */

#ifndef __FLASH_MAP_BACKEND_H__
#define __FLASH_MAP_BACKEND_H__

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct flash_sector {
    uint32_t fs_off;
    uint32_t fs_size;
} flash_sector_t;

typedef struct flash_area {
    uint8_t fa_id;
    uint8_t fa_device_id;
    uint16_t pad16;
    uint32_t fa_off;
    uint32_t fa_size;
    struct flash_area *next;
} flash_area_t;

#define FLASH_AREA_NOINIT

#define flash_area_open(id, fap) ((void)(id), (void)(fap), 0)
#define flash_area_close(fap) ((void)(fap))
#define flash_area_read(fap, off, dst, len) ((void)(fap), (void)(off), (void)(dst), (void)(len), 0)
#define flash_area_write(fap, off, src, len) ((void)(fap), (void)(off), (void)(src), (void)(len), 0)
#define flash_area_erase(fap, off, len) ((void)(fap), (void)(off), (void)(len), 0)
#define flash_area_get_off(fap) ((fap)->fa_off)
#define flash_area_get_size(fap) ((fap)->fa_size)
#define flash_area_get_id(fap) ((fap)->fa_id)
#define flash_area_get_device_id(fap) (0)
#define flash_area_align(fap) 1

static inline uint32_t flash_area_get_align(const flash_area_t *fap) {
    return 1;
}

static inline int flash_area_id_from_multi_image_slot(int image_index, int slot) {
    return 0;
}

static inline int flash_area_to_sectors(int area_id, uint32_t *sectors,
                                        uint32_t *sector_count) {
    /* Stub implementation - returns 0 for now */
    if (sector_count) {
        *sector_count = 0;
    }
    return 0;
}

static inline int flash_area_get_sector(const flash_area_t *fap, uint32_t sector_num,
                                       flash_sector_t *out) {
    if (out != NULL) {
        out->fs_off = 0;
        out->fs_size = 0;
    }
    (void)fap;
    (void)sector_num;
    return 0;
}

static inline uint32_t flash_sector_get_off(const flash_sector_t *fs) {
    return fs ? fs->fs_off : 0;
}

static inline uint32_t flash_sector_get_size(const flash_sector_t *fs) {
    return fs ? fs->fs_size : 0;
}

static inline uint8_t flash_area_erased_val(const flash_area_t *fap) {
    return 0xFF;
}

#define MCUBOOT_WATCHDOG_FEED() do {} while(0)

#endif /* __FLASH_MAP_BACKEND_H__ */
