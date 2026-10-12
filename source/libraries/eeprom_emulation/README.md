# README

## EEPROM Emulation

### Original code location

https://github.com/STMicroelectronics/stm32-util-eeprom-emulation/commit/6e2bc46

Only below folder taken

- core
- interface_crc
- interface_flash

Refer to link above for more details about this library

### Summary of changes done

- Integrated driverlib FLASH and CRCP APIs in interface_flash and interface_crc
- Adjusted includes to make core/ and interface_*/ independent of ST HAL includes

NOTE: Interupt based API calls are 'NOT SUPPORTED' - [EE_CleanUp_IT()]
