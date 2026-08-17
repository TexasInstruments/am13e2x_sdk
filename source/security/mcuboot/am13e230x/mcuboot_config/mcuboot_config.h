/*
 * Copyright (c) 2024, Texas Instruments Incorporated
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * TODO: MCUBoot Configuration (AM13E230X)
 *
 * DEVELOPMENT IN PROGRESS - This file contains device-specific MCUBoot
 * configuration for AM13E230X. The following parameters require review and
 * production implementation:
 *
 * - MCUBOOT_DIRECT_XIP: Enable/disable direct execute-in-place mode
 * - MCUBOOT_SIGN_*: Signature algorithm selection (ECDSA/RSA/ED25519)
 * - MCUBOOT_HW_ROLLBACK_PROT: Hardware rollback protection settings
 * - MCUBOOT_FAULT_INJECTION_HARDENING: FIH profile selection
 * - Image sector configuration and limits
 * - Device-specific flash constraints
 *
 * References:
 * - See: source/security/mcuboot/README.md
 * - See: boot/bootutil/include/bootutil/bootutil_public.h
 */

#ifndef __MCUBOOT_CONFIG_H__
#define __MCUBOOT_CONFIG_H__

/* MCUBoot Operational Mode */
#define MCUBOOT_DIRECT_XIP

/* Custom Crypto Backend - CMAC only (TI Custom Implementation) */
#define MCUBOOT_USE_CUSTOM_CMAC

/* NOTE: Standard crypto backends (MBED_TLS, TINYCRYPT, PSA_CRYPTO, CC310) are disabled
 * for this device. We use a custom CMAC-based authentication instead.
 * See: MODIFICATIONS.md for details on custom implementation
 */

/* Image Signing Configuration - All disabled for custom CMAC approach */
/* #define MCUBOOT_SIGN_RSA */
/* #define MCUBOOT_SIGN_EC256 */
/* #define MCUBOOT_SIGN_EC384 */
/* #define MCUBOOT_SIGN_ED25519 */
/* #define MCUBOOT_SIGN_ECDSA256 */

/* Security Features */
#define MCUBOOT_VALIDATE_PRIMARY_SLOT

/* Fault Injection Hardening - Currently Disabled for custom CMAC build
 * FIH with delay RNG requires mbedTLS entropy sources. For production deployment
 * with FIH enabled, implement a custom entropy/RNG backend.
 * TODO: Add TI-specific entropy source for production FIH support
 */
#define MCUBOOT_FIH_PROFILE_OFF

/* Image Configuration */
#define MCUBOOT_MAX_IMG_SECTORS (128)

#endif /* __MCUBOOT_CONFIG_H__ */
