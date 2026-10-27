# TIMER CAPTURE PULSE WIDTH

This example configures timer TIMG12_0 to measure the pulse width of a PWM signal.

Timer is configured in Pulse width capture mode, Down counting mode with period of 5s.
Interrupts is configured to be generated on edge capture and zero event.

This example uses GPIO Output pins to generate PWM pulse.
Connections to Timer Capture/Compare pins to GPIO Output pins documented in External Connections.

## External Connections

::::{tabs}
:::{group-tab} AM13E230X LAUNCHPAD

| Timer Capture Pin | GPIO Output Pin |
|-------------------|-----------------|
| PA3               | PA27            |

:::
:::{group-tab} AM13E230X SOM

| Timer Capture Pin | GPIO Output Pin   |
|-------------------|-------------------|
| HSECDOCK-31 (PA28) | HSECDOCK-25 (PA27)|

:::
::::
