# README

## EEPROM Emulation

Software library that emulates EEPROM storage on internal flash. Variables are stored and
retrieved by a virtual address with CRC integrity checking. The library handles page
management and wear leveling transparently.

Intended for use cases that require persistent storage of configuration or state data
across power cycles on devices without dedicated EEPROM hardware.

## Original code location

[STMicroelectronics Github](https://github.com/STMicroelectronics/stm32-util-eeprom-emulation/commit/6e2bc46)

Only the following folders were taken from upstream:

- `core` - Public API and page management algorithm
- `interface_crc` - CRC hardware abstraction
- `interface_flash` - Flash hardware abstraction

## Summary of changes done

- Integrated TI driverlib FLASH and CRCP APIs in `interface_flash` and `interface_crc`
- Adjusted includes to make `core` and `interface` independent of ST HAL includes

## Notes

- Per-device configuration is in `ti_sdk_config/{device}/default/libraries_cfg/eeprom_emul_conf.h`
- `EE_CleanUp_IT()` (interrupt-based cleanup) is **NOT SUPPORTED** - use `EE_CleanUp()` instead
