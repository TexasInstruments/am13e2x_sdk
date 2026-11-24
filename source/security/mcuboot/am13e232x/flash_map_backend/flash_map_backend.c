/*
 * Copyright (c) 2026, Texas Instruments Incorporated
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * \file flash_map_backend.c
 * \brief Flash map backend implementation for AM13E232X
 *
 * Provides MCUBoot flash area mapping and access functions
 * for AM13E232X device flash memory management.
 *
 * Note: The flash_area_erase() and flash_area_write() functions are currently
 * implemented as placeholders that return success without performing any
 * operations. This is because MCUBoot is configured to operate in Direct XIP
 * (Execute-In-Place) mode, which does not require flash erase and write
 * capabilities. These functions are retained to support future firmware update
 * strategies such as Overwrite-Only mode or swap modes, which will require
 * actual flash modification implementations.
 */

#include "flash_map_backend.h"
#include <string.h>
#include "sysflash/sysflash.h"

/* Flash areas configuration */
static const struct flash_area flash_areas[FLASH_AREA_COUNT] = {
    [FLASH_AREA_IMAGE_0]    = {.fa_id        = FLASH_AREA_IMAGE_PRIMARY(0),
                               .fa_device_id = FLASH_DEVICE_ID,
                               .fa_off       = FLASH_AREA_PRIMARY_SLOT_ADDRESS,
                               .fa_size      = FLASH_AREA_PRIMARY_SLOT_SIZE},
    [FLASH_AREA_IMAGE_1]    = {.fa_id        = FLASH_AREA_IMAGE_SECONDARY(0),
                               .fa_device_id = FLASH_DEVICE_ID,
                               .fa_off       = FLASH_AREA_SECONDARY_SLOT_ADDRESS,
                               .fa_size      = FLASH_AREA_SECONDARY_SLOT_SIZE},
    [FLASH_AREA_BOOTLOADER] = {.fa_id        = FLASH_AREA_BOOTLOADER,
                               .fa_device_id = FLASH_DEVICE_ID,
                               .fa_off       = FLASH_AREA_BOOTLOADER_ADDRESS,
                               .fa_size      = FLASH_AREA_BOOTLOADER_SIZE}};

int flash_area_open(uint8_t id, const struct flash_area **fa)
{
    int ret = -1;
    int i;

    for (i = 0; i < FLASH_AREA_COUNT; i++)
    {
        if (id == flash_areas[i].fa_id)
        {
            *fa = &flash_areas[i];
            ret = 0;
            break;
        }
    }
    return ret;
}

void flash_area_close(const struct flash_area *fa)
{
    (void)fa;
}

uint32_t flash_area_erased_val(const struct flash_area *fap)
{
    (void)fap;
    return FLASH_ERASE_VALUE;
}

int flash_area_read(const struct flash_area *fa, uint32_t off, void *dst, uint32_t len)
{
    (void)memcpy((void *)dst, (const void *)(fa->fa_off + off), (size_t)len);
    return 0;
}

int flash_area_write(const struct flash_area *fa, uint32_t off, const void *src, uint32_t len)
{
    (void)fa;
    (void)off;
    (void)src;
    (void)len;
    /* Placeholder: Not required for Direct XIP mode. To be implemented for future firmware update strategies. */
    return 0;
}

int flash_area_erase(const struct flash_area *fa, uint32_t off, uint32_t len)
{
    (void)fa;
    (void)off;
    (void)len;
    /* Placeholder: Not required for Direct XIP mode. To be implemented for future firmware update strategies. */
    return 0;
}

uint32_t flash_area_get_id(const struct flash_area *fap)
{
    if (fap != NULL_PTR)
    {
        return (uint32_t)fap->fa_id;
    }
    return 0U;
}

uint32_t flash_area_get_device_id(const struct flash_area *fap)
{
    if (fap != NULL_PTR)
    {
        return (uint32_t)fap->fa_device_id;
    }
    return 0U;
}

uint32_t flash_area_get_off(const struct flash_area *fap)
{
    if (fap != NULL_PTR)
    {
        return fap->fa_off;
    }
    return 0U;
}

uint32_t flash_area_get_size(const struct flash_area *fap)
{
    if (fap != NULL_PTR)
    {
        return fap->fa_size;
    }
    return 0U;
}

int flash_area_id_from_multi_image_slot(int image_index, int slot)
{
    switch (slot)
    {
        case 0:
            return FLASH_AREA_IMAGE_PRIMARY(image_index);
        case 1:
            return FLASH_AREA_IMAGE_SECONDARY(image_index);
    }

    return -1; /* flash_area_open will fail on that */
}

uint8_t flash_area_align(const struct flash_area *fa)
{
    (void)fa;
    return 8;
}

int flash_area_get_sectors(const struct flash_area *fa, uint32_t *num_sectors, struct flash_area *sectors)
{
    uint32_t sector_count;
    uint32_t i;

    if (fa == NULL_PTR || num_sectors == NULL_PTR || sectors == NULL_PTR)
    {
        return -1;
    }

    /* Calculate number of sectors in this flash area */
    sector_count = fa->fa_size / FLASH_SECTOR_SIZE;

    /* Limit to maximum sectors */
    if (sector_count > *num_sectors)
    {
        sector_count = *num_sectors;
    }

    /* Fill sector information */
    for (i = 0U; i < sector_count; i++)
    {
        sectors[i].fa_id        = fa->fa_id;
        sectors[i].fa_device_id = fa->fa_device_id;
        sectors[i].pad16        = 0U;
        sectors[i].fa_off       = fa->fa_off + (i * FLASH_SECTOR_SIZE);
        sectors[i].fa_size      = FLASH_SECTOR_SIZE;
    }

    *num_sectors = sector_count;

    return 0;
}

uint32_t flash_sector_get_off(const struct flash_sector *fs)
{
    if (fs != NULL_PTR)
    {
        return fs->fa_off;
    }
    return 0U;
}

uint32_t flash_sector_get_size(const struct flash_sector *fs)
{
    if (fs != NULL_PTR)
    {
        return fs->fa_size;
    }
    return 0U;
}

int flash_area_get_sector(const struct flash_area *fa, uint32_t off, struct flash_sector *sector)
{
    if (fa == NULL_PTR || sector == NULL_PTR)
    {
        return -1;
    }

    /* Check if offset is within the flash area */
    if (off >= fa->fa_size)
    {
        return -1;
    }

    /* Fill sector information for the sector containing this offset */
    sector->fa_id        = fa->fa_id;
    sector->fa_device_id = fa->fa_device_id;
    sector->pad16        = 0U;
    sector->fa_off       = fa->fa_off + ((off / FLASH_SECTOR_SIZE) * FLASH_SECTOR_SIZE);
    sector->fa_size      = FLASH_SECTOR_SIZE;

    return 0;
}
