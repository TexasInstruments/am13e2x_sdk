# Watchdog interval timer mode

This example configures WWDT0 in interval mode with an interval
of 1s. Interrupt is triggered every 1s and LED is toggled inside the ISR.
The device remains in SLEEP mode while waiting for the interrupt.
Sleep on Exit is enabled. This allows an interrupt driven application
to avoid returning to empty main application.

## External Connections

None
