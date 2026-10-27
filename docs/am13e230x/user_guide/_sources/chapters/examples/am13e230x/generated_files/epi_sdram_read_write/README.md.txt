# EPI SDRAM READ WRITE

## Brief

Basic SDRAM read/write application and code execution from external SDRAM via the EPI (External Peripheral Interface).

## EPI SDRAM Configuration

  | Parameter | Value |
  |-----------|-------|
  | SDRAM device | AS4C32M16SB-7TCN (512Mbit x16) |
  | EPIADDRMAP | RAM mapped at 0x80000000, 16 MB window |
  | CAS latency | 2 (hardware fixed, LOAD MODE REG = 0x27) |

## External connections

EPI Base Board -
<img src="./images/BaseBoard_diagram.svg" alt="Base Board diagram" width="100%">

Refer the below diagram for the connections -
Note- TI XDS110 Debug probe is required

<img src="./images/connections_diagram.svg" alt="connections diagram" width="100%">
