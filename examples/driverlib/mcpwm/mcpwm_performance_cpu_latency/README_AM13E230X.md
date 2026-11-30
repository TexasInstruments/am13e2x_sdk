# MCPWM Performance CPU Latency

## Brief

Measure MCPWM CMP write latency from CPU

## Details

This example demonstrates CPU latency when writing to MCPWM Compare registers.
The application performs multiple writes to Compare registers and measures the average
number of CPU cycles required for each write, validating that the write latency falls within acceptable bounds.

<img src="./images/block_diagram.svg" alt="Block diagram" width="100%">

Test cases:

- Runs several iterations of 6 consecutive CMP register writes.
- For each iteration
  - Performs APP_MCPWM_WRITES_PER_CMP iterations of 6 consecutive writes (1A, 1B, 2A, 2B, 3A, 3B)
  - Measures total cycles for all 6 writes and calculates average per write
- Uses hardware counters to measure write latency, accounting for counter overhead
  - overheadCycles: Calculated once upfront by measuring two consecutive counter reads
  - startCycles: Timestamp captured before the multiple-write loop
  - CMP Write Operations: Performs APP_MCPWM_WRITES_PER_CMP iterations of 6 consecutive writes
  - endCycles: Timestamp captured after completing all writes
  - Average Calculation: Subtracts overhead, then divides total cycles by (APP_MCPWM_WRITES_PER_CMP * 6)
    to get average cycles per CMP write

Validation:

- The example validates that write latency falls within an acceptable range
  - 2-8 CPU cycles.

## Peripherals used

    MCPWM
      Instance          : APP_MCPWM
        Channels Enabled: 1A,1B,2A,2B,3A,3B

        Time Base
          TB Clk        : 250MHz
          Counter Mode  : UpCount
          PRD           : 19999. Freq: 12.5KHz

## External connections

::::{tabs}
:::{group-tab} AM13E230X LAUNCHPAD

No external connections required.

LED Details:
PASS LED (LED5), FAIL LED (LED4)

:::
:::{group-tab} AM13E230X SOM

No external connections required.

LED Details:
PASS LED (D4), FAIL LED (D3)

:::
::::
