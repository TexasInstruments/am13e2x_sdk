# README

## MCUboot

**Source:** <https://github.com/mcu-tools/mcuboot/releases/tag/v2.4.0>
**Folders:** bootutil/include, bootutil/src

## TI Custom Changes - CMAC Support

Changes made to add AES-CMAC-128 image authentication support to MCUboot bootutil.

**Feature Flag:** `MCUBOOT_CMAC_128`

| File | Lines | Changes |
| --- | --- | --- |
| include/bootutil/crypto/cmac.h | NEW | New file (122 lines) - AES-CMAC-128 abstraction layer with backend-agnostic API |
| include/bootutil/image.h | 137, 254-260 | Add IMAGE_TLV_CMAC_128 (0xa0) TLV definition, add bootutil_img_mac() function declaration |
| src/bootutil_img_mac.c | NEW | New file (420 lines) - CMAC computation for image header and body authentication |
| src/boot_record.c | 26-32 | Add conditional SHA/CMAC header inclusion based on MCUBOOT_CMAC_128 flag |
| src/bootutil_img_hash.c | 41, 46-48 | Update guard condition to exclude function when CMAC enabled; add note about CMAC fallback |
| src/image_validate.c | 40-44, 104-115 | Add conditional CMAC/SHA headers; add compile-time validation for CMAC/SIGN_PURE configurations |

## Fault Injection Hardening - Pa082 Pragma

**Location:** `include/bootutil/fault_injection_hardening.h` (lines 135-137)

FIH macros use paired volatile accesses (`x.val && x.msk`) where read order doesn't
affect correctness. The `#pragma diag_suppress = Pa082` silences IAR's false positive
warning. No `diag_pop` is used because FIH macros expand at call sites in other files,
requiring the suppression to remain globally active.
