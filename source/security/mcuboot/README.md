# README

## MCUboot

**Source:** <https://github.com/mcu-tools/mcuboot/releases/tag/v2.4.0>  
**Folders:** bootutil/include, bootutil/src

## TI Custom Changes

| File | Lines | Changes |
| --- | --- | --- |
| bootutil_img_hash.c | 38-43, 47-211, 213-238 | SHA include guard, wrapped function, stub CMAC |
| image_validate.c | 39-47, 238-243 | SHA include guard, signature buffer conditional |
| boot_record.c | 26-32 | SHA include guard |
| bootutil_public.c | 246, 248, 289, 692 | Initialize magic, swap_info, fap (2×) |
