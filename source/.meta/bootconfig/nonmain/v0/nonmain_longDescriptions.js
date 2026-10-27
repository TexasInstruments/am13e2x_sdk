let longDescription = {}

longDescription["nonmainWarning"] = `
For security purposes, AM13 devices require a valid NONMAIN Flash image
at all times. When updating NONMAIN, the old NONMAIN configuration is erased,
and the new configuration is programmed. Any interruption during the erase
or re-program operations i.e., unplugging device, removing SWD jumpers,
hitting reset by accident, cancelling the code download, an IDE crash, etc.
can brick the device permanently. Improper configuration of
NONMAIN Flash can also lead to permanent locking of the device.

To minimize these risks, TI ** highly recommends ** adding and configuring
this module only when one is ready to go to production. Click the checkbox to
acknowledge the risks when using NONMAIN Flash, and refer to the relevant
IDE guides in the Tools documentation directory in the SDK on how to properly
program NONMAIN Flash.
`

longDescription["GROUP_BCR"] = `
The BCR is the first firmware to run on the device after a BOOTRST. The BCR manages the
following at boot time:

* Configuring the debug interface security policy
* Configuring the flash memory static write protection policy
* Optionally:
    * Executing a mass erase
    * Executing a factory reset
    * Verifying the integrity of some/all of the application firmware with 32-bit CRC
    * Enabling fast boot mode
    * Starting the BSL
`

longDescription["swdEnable"] = `
When this field is disabled, the physical debug port (SW-DP) is completely
disabled, and **all** of the SWD-accessible functions (application debug, mass
erase, factory reset, and TI failure analysis) are not accessible through SWD,
regardless of their individual configuration.

**Note**: If the BSL is enabled, the mass erase and factory reset configuration
fields are still used by the BSL to authorize mass erase or factory reset
commands originating from the BSL interface.

This is the **fully restrictive** state or **SWD Security Level 2**.
Level 2 should be used for mass production when no further access to any SWD
functions is required and a fully secure state is desired for the device.
`

longDescription["debugAccessEnable"] = `
Application debug access includes:

* Full access to the processor, memory map, and peripherals through the AHB-AP
* Access to the device EnergyTrace+ state information through the ET-AP
* Access to the device power state controls for debug through the PWR-AP

This field can be modified to implement **SWD Security Level 1**, which allows
for a customized security configuration. Level 1 is well suited for restricted
prototyping/development scenarios and for mass production scenarios where the
desire is to retain certain SWD functions such as factory reset and TI
failure analysis while disabling other functions (such as application debug).
`

longDescription["factoryResetMode"] = `
The BCR provides factory reset functionality through commands sent to the
device over SWD from a debug probe using the debug subsystem mailbox (DSSM).
This command is not available in SWD security level 2 but is optionally
available in security levels 0 and 1.

The factory reset command can be configured to be enabled, enabled with a
password, or disabled.

A SWD factory reset is an erase of the MAIN flash regions followed by a reset
of the NONMAIN flash region to default values. This erase is useful for
completely resetting the BCR and BSL device boot policies while also erasing
application code and data.
`

longDescription["massEraseMode"] = `
The BCR provides mass erase functionality through commands sent to the
device over SWD from a debug probe using the debug subsystem mailbox (DSSM).
This command is not available in SWD security level 2 but is optionally
available in security levels 0 and 1.

The mass erase command can be configured to be enabled, enabled with a
password, or disabled.

A SWD mass erase is an erase of the MAIN flash regions only, which typically
includes the user application. The BCR and BSL policies stored in NONMAIN
flash are not affected. This erase is useful for erasing all application code
and data while leaving the device configuration intact.
`

longDescription["GROUP_FLASH_SECURITY"] = `
Flash memory in AM13 devices can be protected at multiple levels:

- **Write/Erase Protection:**
   - Prevents modification of flash contents
   - Can be configured per sector/block
   - Critical for protecting bootloader and application code
   - Cannot be bypassed by application code

- **Privilege Protection:**
   - Controls access based on privilege level
   - Privileged code can access all regions
   - Unprivileged code can only access non-privileged regions
   - Used for separation of OS and application code

**Flash Organization:**
- Bank 0 and Bank 1 are main application flash banks
- Each bank has:
  * 32 x 2KB sectors (0-31)
  * 32 x 16KB blocks (32-63)
- Protection can be set independently for each sector/block

**Note:**
Mass erase and factory reset commands sent to the BCR via the
DSSM will override the specified static write protection policy.
If this behavior is not desired, configure the mass erase and
factory reset commands to be enabled with password or disabled.
Note that mass erase and factory reset commands sent to the BSL
will respect the static write protection policy as the BSL has the
same permissions as application code.
`

longDescription["GROUP_APP_AUTH_CHECK_CONFIG"] = `
IMPORTANT DEVICE STATE CONSIDERATIONS:
------------------------------------
These authentication settings are only effective for devices in High Security - Field
Secured (HS-FS) state. For HS-SE (Security Enforced), These settings are ignored as
the device uses its own security mechanisms

Note: Device state cannot be detected by the configuration tool as it is stored in
SOC flash. Ensure you know your device state before configuring these options.

Authentication Methods Available:
- Disabled: No authentication check
- CRC Check: Verify application integrity using CRC-32
- Hash Check: Verify application integrity using SHA-256

WARNING: Configuring these settings on non-HS-FS devices will not cause any errors
but the settings will have no effect.
`

longDescription["bootCRC"] = `
The BCR configuration data structure is protected by a 32-bit CRC to improve
security. The BCR configuration CRC is stored in the BOOTCRC field of NONMAIN.

If the stored CRC of the BCR configuration doesn't match the calculated CRC
during boot, the result is a boot error, and the device assumes a
**fully restrictive** state. In this state, commands sent to the debug
mailbox are ignored, the BSL and the main application aren't started, and **it's
not possible to recover the device**
`

longDescription["bslCRC"] = `
The BSL configuration data structure is protected by a 32-bit CRC to improve
security. The BSL configuration CRC is stored in the BSLCRC field of NONMAIN.

If the stored CRC of the BSL configuration doesn't match the calculated CRC
during boot, the BSL will not start and a boot error is signaled. SysConfig
calculates and fills this field automatically based on the current BSL
configuration.
`

longDescription["bslMode"] = `
**Note:** When the BSL is disabled, it is not possible to enter the BSL through
any invocation mechanism
`

longDescription["GROUP_BSL"] = `
The BSL provides a method to program and / or verify the device memory through a
standard serial interface (UART, I2C, or MCAN).

Key features of the BSL which are accessible through the serial interface include:
  - Programming and erase of flash memory
  - Ability to return a firmware version number through a pointer to the MAIN flash
  - Ability to specify a hardware invoke GPIO
  - Ability to enable code/data read-out
  - Ability to return a 32-bit CRC of a code / data region (1kB minimum region size)
    to verify programming
  - Access is always protected with a 256-bit password
  - Configurable security alert handling for resisting brute force attacks

For a complete description of the BSL features, see the device Bootloader User Guide.
The BSL can be completely disabled if desired by properly configuring the BSL
mode in the BCR configuration in NONMAIN flash.
`

longDescription["bslAppVersion"] = `
The BSL supports returning an application version number through the BSL serial
interface. This allows the BSL host to interrogate the firmware version without
being able to read the firmware.

To link the application version command to a version number programmed in the
main flash, program the address of the version number in this field.

The version data is only returned if the specified address corresponds to a
valid flash memory address.
`

longDescription["bslSecurityConfig"] = `
A brute force attack security alert occurs if three consecutive invalid passwords
are provided to the BSL in an attempt to gain access to the BSL. The BSL can be
configured to respond to the security alert in one of the following ways:
    - Issue a factory reset where MAIN and NONMAIN flash regions are erased.
      Only memory regions which are not protected by static write protection
      settings will be erased/reset.
    - Disable the bootloader (leaves MAIN intact but reconfigures NONMAIN to
      block BSL access). This option is only available if NONMAIN is not statically
      write protected.
    - Ignore (do not modify the configuration and allow password attempts to continue).
`

longDescription["bslEnableReadOut"] = `
The BSL can be configured to allow read-out of memory locations through the BSL
serial interface.
`

longDescription["debugHold"] = `
Controls the release of debug access until INITDONE is issued.
If enabled, debug of customer startup code is not allowed.
If disabled, debug of customer startup code is allowed.
`

exports = {
    longDescription
}
