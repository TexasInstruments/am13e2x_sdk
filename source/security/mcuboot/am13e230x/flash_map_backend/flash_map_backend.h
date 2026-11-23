/*
 * Copyright (c) 2026, Texas Instruments Incorporated
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * \file flash_map_backend.h
 * \brief Flash map backend interface for AM13E230X
 *
 * Defines MCUBoot flash area structures and function prototypes
 * for AM13E230X device flash memory management.
 */

#ifndef __FLASH_MAP_BACKEND_H__
#define __FLASH_MAP_BACKEND_H__

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef NULL_PTR
#define NULL_PTR ((void *)0)
#endif

#define FLASH_AREA_BOOTLOADER_ADDRESS     0x00000000U
#define FLASH_AREA_BOOTLOADER_SIZE        0x10000U
#define FLASH_AREA_COUNT                  3
#define FLASH_AREA_PRIMARY_SLOT_ADDRESS   0x00010000U
#define FLASH_AREA_PRIMARY_SLOT_SIZE      0x30000U
#define FLASH_AREA_SECONDARY_SLOT_ADDRESS 0x00050000U
#define FLASH_AREA_SECONDARY_SLOT_SIZE    0x30000U
#define FLASH_DEVICE_ID                   0U
#define FLASH_ERASE_VALUE                 (0xFFFFFFFFU)
#define FLASH_SECTOR_SIZE                                                                 \
    (0x800U) /* This value should be same as the value of FLASHAPI_SECTOR_SIZE defined in \
                source/libraries/flashapi/am13e230x/flashapi.h */

struct flash_area
{
    uint8_t  fa_id;
    uint8_t  fa_device_id;
    uint16_t pad16;
    uint32_t fa_off;
    uint32_t fa_size;
};

struct flash_sector
{
    uint8_t  fa_id;
    uint8_t  fa_device_id;
    uint16_t pad16;
    uint32_t fa_off;
    uint32_t fa_size;
};

int      flash_area_open(uint8_t id, const struct flash_area **fa);
void     flash_area_close(const struct flash_area *fa);
uint32_t flash_area_erased_val(const struct flash_area *fap);
int      flash_area_read(const struct flash_area *fa, uint32_t off, void *dst, uint32_t len);
int      flash_area_write(const struct flash_area *fa, uint32_t off, const void *src, uint32_t len);
int      flash_area_erase(const struct flash_area *fa, uint32_t off, uint32_t len);
uint32_t flash_area_get_size(const struct flash_area *fap);
uint32_t flash_area_get_device_id(const struct flash_area *fap);
uint32_t flash_area_get_off(const struct flash_area *fap);
uint32_t flash_area_get_id(const struct flash_area *fap);
int      flash_area_id_from_multi_image_slot(int image_index, int slot);
uint8_t  flash_area_align(const struct flash_area *fa);
int      flash_area_get_sectors(const struct flash_area *fa, uint32_t *num_sectors, struct flash_area *sectors);
int      flash_area_get_sector(const struct flash_area *fa, uint32_t off, struct flash_sector *sector);
uint32_t flash_sector_get_off(const struct flash_sector *fs);
uint32_t flash_sector_get_size(const struct flash_sector *fs);

#ifdef __cplusplus
}
#endif

#endif /* __FLASH_MAP_BACKEND_H__ */
