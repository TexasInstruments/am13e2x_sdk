# Systick periodic timer

This example configures SysTick to generate an interrupt every 50ms.
An LED is toggled inside the the ISR after every 10 counts. One can observe
the LED toggling every 500ms. There is also a global variable named isrCount
which is incremented inside the ISR.

Device remains in Sleep operating mode while waiting for the interrupt.

## External Connections

None
