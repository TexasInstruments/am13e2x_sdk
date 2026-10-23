# Security Empty example with signing support

This example demonstrates secure boot signing support. It enters a C program
<code>main()</code>, initializes the device and logs <code>Hello, World!</code>.

In addition to the standard Debug and Release configurations, this example
includes a <code>ReleaseSigned</code> configuration in the CCS project. The
<code>ReleaseSigned</code> configuration builds the binary and runs a post-build
step to sign it using the MCUBoot signing flow.

**Note:** Signing support is currently enabled for the CCS project with the
tiarmclang toolchain only. Support for other toolchains will be added in a
future update.

## External Connections

None
