# Sysctl frequency clock counter

This example demonstrates Frequency Clock Counter (FCC).
The FCC is configured to count the number of SYSPLLCLK0 periods that have
occurred between two LFCLK rising-edge to rising-edge periods.

Once the FCC is done counting the period, the number of measured counts is
compared against pre-computed max and min expected values to determine if
SYSPLLCLK0 is within the expected frequency range.

The measured FCC count and expected range is logged on the console.

## External Connections

None
