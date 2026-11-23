# HAL SPI DMA loopback

This example demonstrates SPI communication using the SPI HAL DMA APIs in a loopback configuration.
One SPI instance acts as Controller (DMA transmit) and another as Target (DMA receive).

## External Connections

This example uses the SPGSS inter-module internal loopback between unicomms, so no external
wiring is required by default.

If the unicomm instance used for the Controller or Target is changed, update the loopback
macros in app_cfg.h to match. Alternatively, external loopback can
be used instead by externally connecting the Controller and Target SPI pins.
