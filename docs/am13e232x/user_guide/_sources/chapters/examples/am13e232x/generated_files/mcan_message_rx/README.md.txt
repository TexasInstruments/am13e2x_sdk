
# MCAN RX Only

This example shows how to receive Standard CAN frame format and CAN FD frame format.

## Hardware Setup

- MCAN TX: PA12, MCAN RX: PA11 (MCAN0)
- UART TX: PA0, UART RX: PA1 (UC4 - on-board UART-USB converter)
- Terminal settings: `115200 baud, 8N1`

## Example Usage

### Board Setup

FILL ME

### Host Computer Setup

- Connect external CAN logging tool.
- Configure the external CAN logging tool for CAN-FD mode, Nominal Bit rate of 250kbps and data bit rate of 1mbps.
- Open serial terminal and connect to the XDS110 user UART with config of `115200 8N1`.
<img src="./images/serial_terminal.png" alt="serial terminal config" width="100%">
- On serial terminal, status of application is seen.

## NOTES

1. Default MCAN pins selected from the syscfg is PA24 and PA25. Do not use these pins. Use PA11 and PA12 pins.
2. This app only accepts CAN ID of 0x04 and 0x05.
3. On every successful packet received the following is seen:

```text
    CAN RX started
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 100008     XTD = 0 Data Size = 8 Bytes     Standard Frame Format
    01 02 03 34 04 05 06 07
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 100008     XTD = 0 Data Size = 8 Bytes     Standard Frame Format
    01 02 03 34 04 05 06 07
    ==== MCAN RX FIFO FRAME ====
    ID = 100008     XTD = 0 Data Size = 8 Bytes     Standard Frame Format
    01 02 03 34 04 05 06 07
    ==== MCAN RX FIFO FRAME ====
    ID = 0  XTD = 0 Data Size = 0 Bytes     Standard Frame Format
    ==== MCAN RX FIFO FRAME ====
    ID = 0  XTD = 0 Data Size = 0 Bytes     Standard Frame Format
    ==== MCAN RX FIFO FRAME ====
    ID = 0  XTD = 0 Data Size = 0 Bytes     Standard Frame Format
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 100008     XTD = 0 Data Size = 8 Bytes     Standard Frame Format
    01 02 03 34 04 05 06 07
    ==== MCAN RX FIFO FRAME ====
    ID = 100008     XTD = 0 Data Size = 8 Bytes     Standard Frame Format
    01 02 03 34 04 05 06 07
    ==== MCAN RX FIFO FRAME ====
    ID = 100008     XTD = 0 Data Size = 8 Bytes     Standard Frame Format
    01 02 03 34 04 05 06 07
    ==== MCAN RX FIFO FRAME ====
    ID = 0  XTD = 0 Data Size = 0 Bytes     Standard Frame Format
    ==== MCAN RX FIFO FRAME ====
    ID = 0  XTD = 0 Data Size = 0 Bytes     Standard Frame Format
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 100008     XTD = 0 Data Size = 8 Bytes     Standard Frame Format
    01 02 03 34 04 05 06 07
    ==== MCAN RX FIFO FRAME ====
    ID = 100008     XTD = 0 Data Size = 8 Bytes     Standard Frame Format
    01 02 03 34 04 05 06 07
    ==== MCAN RX FIFO FRAME ====
    ID = 100008     XTD = 0 Data Size = 8 Bytes     Standard Frame Format
    01 02 03 34 04 05 06 07
    ==== MCAN RX FIFO FRAME ====
    ID = 100008     XTD = 0 Data Size = 8 Bytes     Standard Frame Format
    01 02 03 34 04 05 06 07
    ==== MCAN RX FIFO FRAME ====
    ID = 0  XTD = 0 Data Size = 0 Bytes     Standard Frame Format
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    ==== MCAN RX FIFO FRAME ====
    ID = 100008     XTD = 0 Data Size = 8 Bytes     Standard Frame Format
    01 02 03 34 04 05 06 07
    ==== MCAN RX FIFO FRAME ====
    ID = 100008     XTD = 0 Data Size = 8 Bytes     Standard Frame Format
    01 02 03 34 04 05 06 07
    ==== MCAN RX FIFO FRAME ====
    ID = 100008     XTD = 0 Data Size = 8 Bytes     Standard Frame Format
    01 02 03 34 04 05 06 07
    ==== MCAN RX FIFO FRAME ====
    ID = 100008     XTD = 0 Data Size = 8 Bytes     Standard Frame Format
    01 02 03 34 04 05 06 07
    ==== MCAN RX FIFO FRAME ====
    ID = 100008     XTD = 0 Data Size = 8 Bytes     Standard Frame Format
    01 02 03 34 04 05 06 07
    ==== MCAN RX FIFO FRAME ====
    ID = 14000a     XTD = 0 Data Size = 8 Bytes     CAN FD Frame Format
    01 00 00 00 00 00 00 00
    PASS
```

However, if there is an error, application logs error message, for example:

```text
    [ERROR] PROTOCOL ERROR DURING DATA PHASE

    ============ MCAN Protocol Status ============
    LEC (Last Error Code)    : 0 (No Error)
    ACT (Activity)           : 1 (Idle)
    EP  (Error Passive)      : 0 (Error_Active)
    EW  (Warning Status)     : 0 (Below warning limit)
    BO  (Bus_Off Status)     : 0 (Not Bus_Off)
    DLEC (Data Phase LEC)    : 3
    RESI (RX ESI flag)       : 0 (ESI not set)
    RBRS (RX BRS flag)       : 0 (BRS not set)
    RFDF (RX FD Format)      : 0 (No CAN FD received)
    PXE  (Protocol Exception): 0 (No exception)
    TDCV (TX Delay Comp)     : 17

    ============ MCAN Error Counters =============
    TEC (TX Error Counter)   : 8
    REC (RX Error Counter)   : 0
    RP  (RX Error Passive)   : 0 (REC < 128)
    CEL (CAN Error Logging)  : 1
    ==============================================
```
