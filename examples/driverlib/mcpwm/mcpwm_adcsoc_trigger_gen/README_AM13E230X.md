# MCPWM ADC SOC Trigger Generation

## Brief

Demonstrates periodic generation of ADCSOCA and ADCSOCB triggers from MCPWM to ADC

## Details

This example demonstrates how MCPWM can generate periodic ADC SOC triggers
using two independent event trigger channels (SOCA and SOCB) with different trigger rates.

<img src="./images/block_diagram.svg" alt="Block diagram" width="100%">

Signal Flow:

- MCPWM generates PWM signal on channel 1A
- Event Trigger SOCA fires on every CMPA event → triggers ADC0
- Event Trigger SOCB fires on every 4th Counter Zero event → triggers ADC1
- ADC interrupt handlers read back MCPWM counter value to verify trigger timing

Trigger Configuration:

- SOCA (Section 1): Triggers on CMPA event, SOCPERIOD=1 (no events skipped)
- SOCB (Section 2): Triggers on Counter Zero event, SOCPERIOD=4 (every 4th event)

Validation:

- Verifies trigger timing: ADC0 at CMPA event, ADC1 at Zero event (within tolerance)
- Verifies ADC0:ADC1 trigger ratio is 4:1 (within 5% tolerance)

## Peripherals used

    MCPWM
      Instance           : APP_MCPWM
        Channels Enabled : 1A

        Time Base
          TB Clk         : 250MHz
          Counter Mode   : UpCount
          PRD            : 4000 cycles
          Frequency      : 62.5 kHz

        PWM
          CMPA           : 1000 cycles (25% duty)
          Actions 1A     : High on Zero, Low on CMPA hit

        Event Trigger SOCA
          Source         : CMPA event
          SOC Period     : 1 (every event)
          Target         : ADC0

        Event Trigger SOCB
          Source         : Counter Zero event
          SOC Period     : 4 (every 4th event)
          Target         : ADC1
    ADC
      Instance 1        : APP_ADC0
        Trigger Source   : MCPWM SOCA
        Sequencers       : 1
        SEQ1             :
         SOCs            : SOC0 - CH15
        Interrupts       :
         INT1            : Enabled

      Instance 2         : APP_ADC1
        Trigger Source   : MCPWM SOCB
        Sequencers       : 1
        SEQ1             :
         SOCs            : SOC0 - CH15
        Interrupts       :
         INT1            : Enabled
    VREF
      Reference          : Internal
        Mode             : 3.3V range
    SoC
      SYSCTL
        TBCLK            : Disabled. To be enabled in app

      INTERRUPTS
        Instance         : APP_ADC0_INT1_INT
          Source         : ADC0 INT1
          Handler        : APP_ADC0_INT1_INT_Handler

        Instance         : APP_ADC1_INT1_INT
          Source         : ADC1 INT1
          Handler        : APP_ADC1_INT1_INT_Handler

## External connections

::::{tabs}
:::{group-tab} AM13E230X LAUNCHPAD

Monitor 1 channel of APP_MCPWM on scope/logic analyzer

- Connect: BoosterPack header J4 pin 40 (APP_MCPWM_1A) to Scope/Logic analyzer

LED Details:
PASS LED (LED5), FAIL LED (LED4)

:::
:::{group-tab} AM13E230X SOM

- Connect: HSEC PIN 58 (PB3) (APP_MCPWM_1A) to Scope/Logic analyzer

LED Details:
PASS LED (D4), FAIL LED (D3)

:::
::::
