# Boot Config - NonMain Flash configuration

This example demonstrates how to write to the BCR and BSL configuration structures
that are in NONMAIN Flash Memory.

Both the BCR and BSL configuration data structures are protected by individual
32-bit CRCs to improve security. Sysconfig automatically computes the CRC and
is used in the generated structure.

The Linker file allocates these structures to the NONMAIN Flash memory address
and the Flash plugin loads these value to the respective memory region.

Note:
CCS Plugin disables the programming to NONMAIN flash region to avoid accidental
updates. Navigate to "Flash Settings" and enable "Program Non-Main Flash".

## External Connections

None
