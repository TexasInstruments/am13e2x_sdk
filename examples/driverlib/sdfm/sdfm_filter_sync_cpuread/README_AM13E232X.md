# SDFM Filter Sync CPU Read

## Brief

Configure all 4 SDFM data filters, read filter output from CPU in SDFM ISR

## Details

This example demonstrates SDFM (Sigma-Delta Filter Module) filter
synchronization and CPU-read functionality

Powers up the SDFM converter core and configures an EPWM output
as the on-chip modulator clock source

Signal Routing: Sigma-Delta modulator data bitstreams input to
SDFM data pins; EPWM clock output looped back to SDFM shared
clock input pin

Test Cases:

- Configures and enables all SDFM data filters, then synchronizes
them via the main filter enable bit
- Enables modulator failure and data filter acknowledge
interrupts on all filters
- Waits for the SDFM ISR to capture a fixed number of filter
samples, with a timeout to prevent indefinite blocking
- Reads filter results from the CPU inside the SDFM interrupt
handler and stores them in a local buffer

Validation:

- Performs a pass/fail test by checking that sample capture
completed before the timeout
- Prints captured filter results to the console

## Peripherals used

    SDFM
        Instance             : APP_SDFM
         Filters enabled      : 1, 2, 3, 4
         Filter 1 clock       : SD1_C1
         Filter 2 clock       : SD1_C1; share filter 1's clock
         Filter 3 clock       : SD1_C1; share filter 1's clock
         Filter 4 clock       : SD1_C1; share filter 1's clock
         Data filter          : Sinc3, OSR = 128, 16-bit output, shift = 7
         Interrupts           : For all 4 filters
                              : Data filter acknowledge - enabled
                              : Modulator failure - enabled
    EPWM
         MODE      : UpCount
         PRD       : 20 cycles
         Actions   : Toggle output A on Period hit.
         Output    : PWM_A
    SoC
        INTERRUPTS
           Instance  : SDFM0_INT
           Handler   : SDFM0_IRQHandler
           Priority  : Default

## External connections

### LAUNCHPAD

External Sigma-Delta modulator data bitstreams, modulator clock loopback from EPWM)

- Connect: PA18 (EPWM4_1A) to PA9 (SDFM0 C1)
- Connect: PA10 (SDFM0 D1) to External Sigma-Delta modulator 1 data bitstream
- Connect: PA5 (SDFM0 D2) to External Sigma-Delta modulator 2 data bitstream
- Connect: PA25 (SDFM0 D3) to External Sigma-Delta modulator 3 data bitstream
- Connect: PA8 (SDFM0 D4) to External Sigma-Delta modulator 4 data bitstream
