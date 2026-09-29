# README

## lwIP TCP/IP Stack

This is the lwIP TCP/IP stack integrated as a git submodule for the TI MCU SDK.

## Original code location

[lwIP GitHub](https://github.com/lwip-tcpip/lwip/tree/STABLE-2_2_1_RELEASE)

## Summary of changes done on top of the upstream

- lwIP port layer for FreeRTOS (in `../lwip_port/freertos/`):
  - Fully static allocation using lwIP memory pools (`LWIP_MEMPOOL`)
  - Tiered memory pools for mailboxes (8, 16, 32, 64, 128 items) and thread stacks (512, 1024, 2048, 4096, 8192 words)
  - Fallback to larger tiers when exact-fit pool exhausted
  - Application defines pool counts via `LWIP_MEMPOOL_DECLARE()` in main.c

- Configuration headers (in `ti_sdk_config/{device}/default/lwip_cfg`):
  - `lwipopts.h` - Master lwIP configuration
  - `lwippools.h` - Memory pool definitions for mem_malloc replacement

## Build integration

Built as static library:

- `lwipstack_freertos_${TI_SDK_CONFIG}`
