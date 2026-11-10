# Watchdog window mode

This example configures WWDT0 in watchdog mode with a period of
500ms. Reset window 0 is set to be closed for 25% of the total period (125ms).
Watchdog is restarted every 500ms for some duration. An LED is toggled after
every watchdog reset. Once the watchdog expires, the device will be reset.

## External Connections

None
