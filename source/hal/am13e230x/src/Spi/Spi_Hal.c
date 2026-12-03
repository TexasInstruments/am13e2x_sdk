
/*
 * Copyright (c) 2024, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "Spi_Hal.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define SPI_HAL_FIFO_SIZE              (16U)
#define SPI_HAL_TX_DUMMY_DATA          (0x00U)
// Kept hardcoded intentionally to serve as the default fallback value when no override is provided.
#define SPI_HAL_DEFAULT_INPUT_CLOCK_HZ (125000000U) /* 125 MHz */

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */
/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

static sint32 Spi_Hal_StartTransfer(Spi_Hal_InstanceType *instancePtr, void *txBufferPtr, void *rxBufferPtr,
                                    uint32 size);
static void   Spi_Hal_ReadWriteFIFO(Spi_Hal_InstanceType *instancePtr);
static DL_DMA_TRIGGER_SOURCE Spi_Hal_GetDmaTxTriggerSrc(Spi_Hal_InstanceType *instancePtr);
static DL_DMA_TRIGGER_SOURCE Spi_Hal_GetDmaRxTriggerSrc(Spi_Hal_InstanceType *instancePtr);

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

sint32 Spi_Hal_InitParamsSetDefault(Spi_Hal_InitParamsType *paramsPtr)
{
    sint32 status;

    status = SPI_HAL_ERROR_NONE;
#if SPI_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == paramsPtr)
    {
        status = SPI_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* SPI_HAL_CFG_ERROR_CHECK == STD_ON */

    if (SPI_HAL_ERROR_NONE == status)
    {
        paramsPtr->HwRegsPtr        = NULL_PTR;
        paramsPtr->UserArgsPtr      = NULL_PTR;
        paramsPtr->Mode             = SPI_HAL_MODE_CONTROLLER;
        paramsPtr->RxOnly           = FALSE;
        paramsPtr->DataWidth        = SPI_HAL_DATA_WIDTH_16;
        paramsPtr->FrameFormat      = SPI_HAL_FRAMEFORMAT_TI;
        paramsPtr->BitOrder         = SPI_HAL_BITORDER_MSB_FIRST;
        paramsPtr->Parity           = SPI_HAL_PARITY_NONE;
        paramsPtr->BitRateHz        = 100000U;
        paramsPtr->InputClockFreqHz = SPI_HAL_DEFAULT_INPUT_CLOCK_HZ;
        paramsPtr->ClockDivideRatio = DL_SPI_CLOCK_DIVIDE_RATIO_1;
        paramsPtr->TxDmaInstance    = NULL_PTR;
        paramsPtr->TxDmaChannel     = 0U;
        paramsPtr->RxDmaInstance    = NULL_PTR;
        paramsPtr->RxDmaChannel     = 0U;
    }
    return status;
}

sint32 Spi_Hal_Init(Spi_Hal_InstanceType *instancePtr, const Spi_Hal_InitParamsType *paramsPtr)
{
    sint32             status = SPI_HAL_ERROR_NONE;
    DL_SPI_Config      config;
    DL_SPI_ClockConfig clockConfig;
    uint32             SCR;
    uint32             computedBitRate;

#if SPI_HAL_CFG_ERROR_CHECK == STD_ON
    /* Check parameters */
    if ((instancePtr == NULL_PTR) || (paramsPtr == NULL_PTR))
    {
        status = SPI_HAL_ERROR_INVALID_PARAMS;
    }
    else if ((paramsPtr->InputClockFreqHz == 0U) || (paramsPtr->BitRateHz == 0U))
    {
        status = SPI_HAL_ERROR_INVALID_PARAMS;
    }
    /* RxOnly mode is only applicable if SPI is configured in peripheral mode */
    else if ((paramsPtr->Mode == SPI_HAL_MODE_CONTROLLER) && paramsPtr->RxOnly)
    {
        status = SPI_HAL_ERROR_INVALID_PARAMS;
    }
#endif

    if (status == SPI_HAL_ERROR_NONE)
    {
        /* Compute the serial clock divider (SCR)
            SPI bit rate = (SPI functional clock) / ((1 + SCR) *2)
            SCR = ((SPI functional clock) / (2 * SPI bit rate)) - 1
        */
        SCR             = (paramsPtr->InputClockFreqHz / (2U * paramsPtr->BitRateHz)) - 1U;
        computedBitRate = paramsPtr->InputClockFreqHz / ((1U + SCR) * 2U);

#if SPI_HAL_CFG_ERROR_CHECK == 1U
        /* Check if the SCR value is valid */
        if ((SCR > UNICOMMSPI_CLKCTL_SCR_MAXIMUM) || (computedBitRate != paramsPtr->BitRateHz))
        {
            status = SPI_HAL_ERROR_INVALID_PARAMS;
        }
#endif
        if (status == SPI_HAL_ERROR_NONE)
        {
            instancePtr->HwRegsPtr   = paramsPtr->HwRegsPtr;
            instancePtr->UserArgsPtr = paramsPtr->UserArgsPtr;

            /* Enable power on selected SPI module. And configure Unicomm to SPI mode */
            DL_SPI_enablePower(instancePtr->HwRegsPtr);

            /* Configure the DL_SPI parameters */
            clockConfig.clockSel    = DL_SPI_CLOCK_BUSCLK;
            clockConfig.divideRatio = paramsPtr->ClockDivideRatio;

            /* Convert the enums to DL_ enums */
            config.mode =
                (paramsPtr->Mode == SPI_HAL_MODE_CONTROLLER) ? DL_SPI_MODE_CONTROLLER : DL_SPI_MODE_PERIPHERAL;
            config.dataSize = (DL_SPI_DATA_SIZE)(paramsPtr->DataWidth - 1U);
            config.bitOrder = (paramsPtr->BitOrder == SPI_HAL_BITORDER_MSB_FIRST) ? DL_SPI_BIT_ORDER_MSB_FIRST
                                                                                  : DL_SPI_BIT_ORDER_LSB_FIRST;
            config.parity   = (paramsPtr->Parity == SPI_HAL_PARITY_NONE)  ? DL_SPI_PARITY_NONE
                              : (paramsPtr->Parity == SPI_HAL_PARITY_ODD) ? DL_SPI_PARITY_ODD
                                                                          : DL_SPI_PARITY_EVEN;
            switch (paramsPtr->FrameFormat)
            {
                case SPI_HAL_FRAMEFORMAT_MOTO_3WIRE_POL0_PHA0:
                    config.frameFormat = DL_SPI_FRAME_FORMAT_MOTO3_POL0_PHA0;
                    break;
                case SPI_HAL_FRAMEFORMAT_MOTO_3WIRE_POL0_PHA1:
                    config.frameFormat = DL_SPI_FRAME_FORMAT_MOTO3_POL0_PHA1;
                    break;
                case SPI_HAL_FRAMEFORMAT_MOTO_3WIRE_POL1_PHA0:
                    config.frameFormat = DL_SPI_FRAME_FORMAT_MOTO3_POL1_PHA0;
                    break;
                case SPI_HAL_FRAMEFORMAT_MOTO_3WIRE_POL1_PHA1:
                    config.frameFormat = DL_SPI_FRAME_FORMAT_MOTO3_POL1_PHA1;
                    break;
                case SPI_HAL_FRAMEFORMAT_MOTO_4WIRE_POL0_PHA0:
                    config.frameFormat = DL_SPI_FRAME_FORMAT_MOTO4_POL0_PHA0;
                    break;
                case SPI_HAL_FRAMEFORMAT_MOTO_4WIRE_POL0_PHA1:
                    config.frameFormat = DL_SPI_FRAME_FORMAT_MOTO4_POL0_PHA1;
                    break;
                case SPI_HAL_FRAMEFORMAT_MOTO_4WIRE_POL1_PHA0:
                    config.frameFormat = DL_SPI_FRAME_FORMAT_MOTO4_POL1_PHA0;
                    break;
                case SPI_HAL_FRAMEFORMAT_MOTO_4WIRE_POL1_PHA1:
                    config.frameFormat = DL_SPI_FRAME_FORMAT_MOTO4_POL1_PHA1;
                    break;
                case SPI_HAL_FRAMEFORMAT_TI:
                    config.frameFormat = DL_SPI_FRAME_FORMAT_TI_SYNC;
                    break;
                default:
                    status = SPI_HAL_ERROR_INVALID_PARAMS;
                    break;
            }

            if (status == SPI_HAL_ERROR_NONE)
            {
                /* SPI Initialization */
                DL_SPI_setClockConfig(instancePtr->HwRegsPtr, &clockConfig);
                DL_SPI_init(instancePtr->HwRegsPtr, &config);

                /* Disable Tx if RxOnly */
                if (paramsPtr->RxOnly)
                {
                    DL_SPI_disablePeripheralDataOutput(instancePtr->HwRegsPtr);
                }

                /* Set the bit rate if in controller mode */
                if (paramsPtr->Mode == SPI_HAL_MODE_CONTROLLER)
                {
                    DL_SPI_setBitRateSerialClockDivider(instancePtr->HwRegsPtr, SCR);
                }

                /* Configure the FIFO threshold. Interrupt is only enabled when the transfer is initiated */
                DL_SPI_setFIFOThreshold(instancePtr->HwRegsPtr, DL_SPI_RX_FIFO_LEVEL_NOT_EMPTY,
                                        DL_SPI_TX_FIFO_LEVEL_1_2_EMPTY);

                /* Enable module */
                DL_SPI_enable(instancePtr->HwRegsPtr);

                /* Update the state */
                instancePtr->DataWidth     = paramsPtr->DataWidth;
                instancePtr->TxDmaInstance = paramsPtr->TxDmaInstance;
                instancePtr->TxDmaChannel  = paramsPtr->TxDmaChannel;
                instancePtr->RxDmaInstance = paramsPtr->RxDmaInstance;
                instancePtr->RxDmaChannel  = paramsPtr->RxDmaChannel;
                instancePtr->State         = SPI_HAL_STATE_READY;
            }
        }
    }
    return status;
}

sint32 Spi_Hal_DeInit(Spi_Hal_InstanceType *instancePtr)
{
    sint32 status              = SPI_HAL_ERROR_NONE;
    instancePtr->State         = SPI_HAL_STATE_UNCONFIGURED;
    instancePtr->TxDmaInstance = NULL_PTR;
    instancePtr->TxDmaChannel  = 0U;
    instancePtr->RxDmaInstance = NULL_PTR;
    instancePtr->RxDmaChannel  = 0U;
    DL_SPI_reset(instancePtr->HwRegsPtr);
    return status;
}

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

sint32 Spi_Hal_TransferPolling(Spi_Hal_InstanceType *instancePtr, void *txBufferPtr, void *rxBufferPtr, uint32 size)
{
    sint32 status = SPI_HAL_ERROR_NONE;

#if SPI_HAL_CFG_ERROR_CHECK == STD_ON
    /* Check parameters */
    if ((instancePtr == NULL_PTR) || (size == 0U))
    {
        status = SPI_HAL_ERROR_INVALID_PARAMS;
    }
    else if ((txBufferPtr == NULL_PTR) && (rxBufferPtr == NULL_PTR))
    {
        status = SPI_HAL_ERROR_INVALID_PARAMS;
    }
#endif

    if (status == SPI_HAL_ERROR_NONE)
    {
        status = Spi_Hal_StartTransfer(instancePtr, txBufferPtr, rxBufferPtr, size);
        if (status == SPI_HAL_ERROR_NONE)
        {
            Spi_Hal_ReadWriteFIFO(instancePtr);
        }
    }
    return status;
}

sint32 Spi_Hal_TransferContinuePolling(Spi_Hal_InstanceType *instancePtr, Spi_Hal_TransferStatusType *statusPtr)
{
    sint32 status = SPI_HAL_ERROR_NONE;

#if SPI_HAL_CFG_ERROR_CHECK == STD_ON
    /* Check parameters */
    if (instancePtr == NULL_PTR)
    {
        status = SPI_HAL_ERROR_INVALID_PARAMS;
    }
#endif

    if (status == SPI_HAL_ERROR_NONE)
    {
        if (instancePtr->State == SPI_HAL_STATE_TRANSFER)
        {
            Spi_Hal_ReadWriteFIFO(instancePtr);

            if (statusPtr != NULL_PTR)
            {
                statusPtr->IsTransferComplete = (instancePtr->RemainingRXSize == 0U);
                statusPtr->ErrorCodeMask      = instancePtr->ErrorCodeMask;
                statusPtr->RemainingTXSize    = instancePtr->RemainingTXSize;
                statusPtr->RemainingRXSize    = instancePtr->RemainingRXSize;

                /* If RX is complete, update the state */
                if (instancePtr->RemainingRXSize == 0U)
                {
                    instancePtr->State = SPI_HAL_STATE_READY;
                }
            }
        }
        else
        {
            status = SPI_HAL_ERROR_UNSUPPORTED_FEATURE;
        }
    }
    return status;
}

sint32 Spi_Hal_TransferInterrupt(Spi_Hal_InstanceType *instancePtr, void *txBufferPtr, void *rxBufferPtr, uint32 size)
{
    sint32 status = SPI_HAL_ERROR_NONE;

#if SPI_HAL_CFG_ERROR_CHECK == STD_ON
    /* Check parameters */
    if ((instancePtr == NULL_PTR) || (size == 0U))
    {
        status = SPI_HAL_ERROR_INVALID_PARAMS;
    }
    else if ((txBufferPtr == NULL_PTR) && (rxBufferPtr == NULL_PTR))
    {
        status = SPI_HAL_ERROR_INVALID_PARAMS;
    }
#endif

    if (status == SPI_HAL_ERROR_NONE)
    {
        status = Spi_Hal_StartTransfer(instancePtr, txBufferPtr, rxBufferPtr, size);

        /* Enable interrupt for Tx. Rx interrupt is not used here */
        DL_SPI_enableInterrupt(instancePtr->HwRegsPtr, (DL_SPI_INTERRUPT_TX | DL_SPI_INTERRUPT_TX_EMPTY));
    }

    return status;
}

sint32 Spi_Hal_TransferAbort(Spi_Hal_InstanceType *instancePtr)
{
    sint32 status = SPI_HAL_ERROR_NONE;

#if SPI_HAL_CFG_ERROR_CHECK == STD_ON
    /* Check parameters */
    if (instancePtr == NULL_PTR)
    {
        status = SPI_HAL_ERROR_INVALID_PARAMS;
    }
#endif

    if ((status == SPI_HAL_ERROR_NONE) && (SPI_HAL_STATE_TRANSFER == instancePtr->State))
    {
        /* Disable interrupt for Tx. Rx interrupt is not used here */
        DL_SPI_disableInterrupt(instancePtr->HwRegsPtr, (DL_SPI_INTERRUPT_TX | DL_SPI_INTERRUPT_TX_EMPTY));
        instancePtr->State = SPI_HAL_STATE_READY;
    }

    return status;
}

sint32 Spi_Hal_TransferDma(Spi_Hal_InstanceType *instancePtr, void *txBufferPtr, void *rxBufferPtr, uint32 size)
{
    sint32                status = SPI_HAL_ERROR_NONE;
    DMA_Regs             *txDmaInst;
    DMA_Regs             *rxDmaInst;
    uint8                 txCh;
    uint8                 rxCh;
    DL_UNICOMM_Inst_Regs *unicomm;

#if SPI_HAL_CFG_ERROR_CHECK == STD_ON
    /* Check parameters */
    if ((instancePtr == NULL_PTR) || ((txBufferPtr == NULL_PTR) && (rxBufferPtr == NULL_PTR)) || (size == 0U) ||
        (size > 0xFFFFU)) /* DMA transfer size is 16-bit */
    {
        status = SPI_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Check TX DMA parameters if TX buffer is provided */
        if (txBufferPtr != NULL_PTR)
        {
            if ((instancePtr->TxDmaInstance == NULL_PTR) || (instancePtr->TxDmaChannel >= DL_DMA_CHANNEL_COUNT))
            {
                status = SPI_HAL_ERROR_INVALID_PARAMS;
            }
        }
        /* Check RX DMA parameters if RX buffer is provided */
        if (rxBufferPtr != NULL_PTR)
        {
            if ((instancePtr->RxDmaInstance == NULL_PTR) || (instancePtr->RxDmaChannel >= DL_DMA_CHANNEL_COUNT))
            {
                status = SPI_HAL_ERROR_INVALID_PARAMS;
            }
        }
    }
#endif /* SPI_HAL_CFG_ERROR_CHECK == STD_ON */

    if (SPI_HAL_ERROR_NONE == status)
    {
        /* Check if SPI is ready for transfer */
        if (instancePtr->State != SPI_HAL_STATE_READY)
        {
            status = SPI_HAL_ERROR_HW_BUSY;
        }
    }

    if (SPI_HAL_ERROR_NONE == status)
    {
        /* Store buffer information */
        instancePtr->TxBufferPtr     = txBufferPtr;
        instancePtr->RxBufferPtr     = rxBufferPtr;
        instancePtr->RemainingTXSize = size;
        instancePtr->RemainingRXSize = size;
        instancePtr->State           = SPI_HAL_STATE_TRANSFER;

        unicomm = instancePtr->HwRegsPtr;

        /* Determine DMA width based on data width */
        DL_DMA_WIDTH dmaWidth = DL_DMA_WIDTH_BYTE;
        if (instancePtr->DataWidth > SPI_HAL_DATA_WIDTH_8)
        {
            dmaWidth = DL_DMA_WIDTH_HALF_WORD;
        }

        /* Disable SPI TX and RX interrupts explicitly */
        DL_SPI_disableInterrupt(unicomm, (DL_SPI_INTERRUPT_TX | DL_SPI_INTERRUPT_TX_EMPTY | DL_SPI_INTERRUPT_RX));

        /* Configure TX DMA if TX buffer is provided */
        if (txBufferPtr != NULL_PTR)
        {
            txDmaInst = instancePtr->TxDmaInstance;
            txCh      = instancePtr->TxDmaChannel;

            /* Disable TX DMA channel */
            DL_DMA_disableChannel(txDmaInst, txCh);
            /* Configure TX DMA channel: single transfer, normal mode, byte width, source increment, destination
             * unchanged */
            DL_DMA_configTransfer(txDmaInst, txCh, DL_DMA_SINGLE_TRANSFER_MODE, DL_DMA_NORMAL_MODE, dmaWidth, dmaWidth,
                                  DL_DMA_ADDR_INCREMENT, DL_DMA_ADDR_UNCHANGED);
            /* Set source address (txBufferPtr) */
            DL_DMA_setSrcAddr(txDmaInst, txCh, (uint32_t)(txBufferPtr));
            /* Set destination address (SPI TXDATA register) */
            DL_DMA_setDestAddr(txDmaInst, txCh, (uint32_t)&(unicomm->spi->TXDATA));
            /* Set transfer size for TX DMA */
            DL_DMA_setTransferSize(txDmaInst, txCh, size);
            /* Set trigger source and type for TX DMA */
            DL_DMA_setTrigger(txDmaInst, txCh, Spi_Hal_GetDmaTxTriggerSrc(instancePtr), DL_DMA_TRIGGER_TYPE_EXTERNAL);

            /* enable DMA transfer complete interrupt */
            DL_DMA_disableInterrupt(txDmaInst, DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(txCh));
            DL_DMA_clearInterruptStatus(txDmaInst, DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(txCh));
            DL_DMA_enableInterrupt(txDmaInst, DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(txCh));
        }

        /* Configure RX DMA if RX buffer is provided */
        if (rxBufferPtr != NULL_PTR)
        {
            rxDmaInst = instancePtr->RxDmaInstance;
            rxCh      = instancePtr->RxDmaChannel;

            /* Disable RX DMA channel */
            DL_DMA_disableChannel(rxDmaInst, rxCh);
            /* Configure RX DMA channel: single transfer, normal mode, byte width, source unchanged, destination
             * increment */
            DL_DMA_configTransfer(rxDmaInst, rxCh, DL_DMA_SINGLE_TRANSFER_MODE, DL_DMA_NORMAL_MODE, dmaWidth, dmaWidth,
                                  DL_DMA_ADDR_UNCHANGED, DL_DMA_ADDR_INCREMENT);
            /* Set source address (SPI RXDATA register) */
            DL_DMA_setSrcAddr(rxDmaInst, rxCh, (uint32_t)&(unicomm->spi->RXDATA));
            /* Set destination address (rxBufferPtr) */
            DL_DMA_setDestAddr(rxDmaInst, rxCh, (uint32_t)(rxBufferPtr));
            /* Set transfer size for RX DMA */
            DL_DMA_setTransferSize(rxDmaInst, rxCh, size);
            /* Set trigger source and type for RX DMA */
            DL_DMA_setTrigger(rxDmaInst, rxCh, Spi_Hal_GetDmaRxTriggerSrc(instancePtr), DL_DMA_TRIGGER_TYPE_EXTERNAL);

            /* enable DMA transfer complete interrupt */
            DL_DMA_disableInterrupt(rxDmaInst, DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(rxCh));
            DL_DMA_clearInterruptStatus(rxDmaInst, DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(rxCh));
            DL_DMA_enableInterrupt(rxDmaInst, DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(rxCh));
        }

        /*  Enable DMA channels: this should happen before enabling request so as to
            not miss any DMA trigger.
         */
        if (txBufferPtr != NULL_PTR)
        {
            DL_DMA_enableChannel(txDmaInst, txCh);
        }
        if (rxBufferPtr != NULL_PTR)
        {
            DL_DMA_enableChannel(rxDmaInst, rxCh);
        }

        /* Enable SPI DMA requests for TX and/or RX as needed */
        if (rxBufferPtr != NULL_PTR)
        {
            DL_SPI_enableDMAReceiveEvent(unicomm, DL_SPI_DMA_INTERRUPT_RX);
        }
        if (txBufferPtr != NULL_PTR)
        {
            DL_SPI_enableDMATransmitEvent(unicomm);
        }
    }
    else
    {
        /* For non-unicommspi devices, DMA is not supported */
        status = SPI_HAL_ERROR_UNSUPPORTED_FEATURE;
    }

    return status;
}

sint32 Spi_Hal_TransferAbortDma(Spi_Hal_InstanceType *instancePtr)
{
    sint32                status = SPI_HAL_ERROR_NONE;
    DL_UNICOMM_Inst_Regs *unicomm;

#if SPI_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr)
    {
        status = SPI_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Check TX DMA parameters if TX buffer was used */
        if (NULL_PTR != instancePtr->TxBufferPtr)
        {
            if ((NULL_PTR == instancePtr->TxDmaInstance) || (instancePtr->TxDmaChannel >= DL_DMA_CHANNEL_COUNT))
            {
                status = SPI_HAL_ERROR_INVALID_PARAMS;
            }
        }
        /* Check RX DMA parameters if RX buffer was used */
        if (NULL_PTR != instancePtr->RxBufferPtr)
        {
            if ((NULL_PTR == instancePtr->RxDmaInstance) || (instancePtr->RxDmaChannel >= DL_DMA_CHANNEL_COUNT))
            {
                status = SPI_HAL_ERROR_INVALID_PARAMS;
            }
        }
    }
#endif /* SPI_HAL_CFG_ERROR_CHECK == STD_ON */

    if (SPI_HAL_ERROR_NONE == status)
    {
        if (SPI_HAL_STATE_UNCONFIGURED == instancePtr->State)
        {
            status = SPI_HAL_ERROR_UNSUPPORTED_FEATURE;
        }
        else if (SPI_HAL_STATE_TRANSFER == instancePtr->State)
        {
            unicomm = instancePtr->HwRegsPtr;

            /* Abort TX DMA if TX buffer was provided */
            if (NULL_PTR != instancePtr->TxBufferPtr)
            {
                uint8_t  txCh = (uint8_t)instancePtr->TxDmaChannel;
                uint32_t txInterruptMask;
                uint32_t remainingTxBytes;

                remainingTxBytes = DL_DMA_getTransferSize(instancePtr->TxDmaInstance, txCh);
                txInterruptMask  = DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(txCh) | DL_DMA_INTERRUPT_ADDR_ERROR;

                DL_DMA_disableChannel(instancePtr->TxDmaInstance, txCh);
                DL_DMA_disableInterrupt(instancePtr->TxDmaInstance, txInterruptMask);
                DL_DMA_clearInterruptStatus(instancePtr->TxDmaInstance, txInterruptMask);
                DL_SPI_disableDMATransmitEvent(unicomm);

                instancePtr->RemainingTXSize = remainingTxBytes;
            }

            /* Abort RX DMA if RX buffer was provided */
            if (NULL_PTR != instancePtr->RxBufferPtr)
            {
                uint8_t  rxCh = (uint8_t)instancePtr->RxDmaChannel;
                uint32_t rxInterruptMask;
                uint32_t remainingRxBytes;

                remainingRxBytes = DL_DMA_getTransferSize(instancePtr->RxDmaInstance, rxCh);
                rxInterruptMask  = DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(rxCh) | DL_DMA_INTERRUPT_ADDR_ERROR;

                DL_DMA_disableChannel(instancePtr->RxDmaInstance, rxCh);
                DL_DMA_disableInterrupt(instancePtr->RxDmaInstance, rxInterruptMask);
                DL_DMA_clearInterruptStatus(instancePtr->RxDmaInstance, rxInterruptMask);
                DL_SPI_disableDMAReceiveEvent(unicomm, DL_SPI_DMA_INTERRUPT_RX);

                instancePtr->RemainingRXSize = remainingRxBytes;
            }

            /* Update the state */
            instancePtr->State = SPI_HAL_STATE_READY;
        }
        else
        {
            /* No action if not in transfer state */
        }
    }

    return status;
}

sint32 Spi_Hal_DiscardRxFifoContents(Spi_Hal_InstanceType *instancePtr, uint32_t timeoutCpuCycles)
{
    sint32 status = SPI_HAL_ERROR_NONE;

#if SPI_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr)
    {
        status = SPI_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* SPI_HAL_CFG_ERROR_CHECK == STD_ON */

    if (SPI_HAL_ERROR_NONE == status)
    {
        while (!DL_SPI_isRXFIFOEmpty(instancePtr->HwRegsPtr) && ((timeoutCpuCycles != 0U)))
        {
            timeoutCpuCycles -= 1;
            /* Read & discard data */
            (void)DL_SPI_receiveData8(instancePtr->HwRegsPtr);
        }

        if (timeoutCpuCycles == 0)
        {
            /* timeout */
            status = SPI_HAL_ERROR_TIMEOUT;
        }
    }

    return status;
}

sint32 Spi_Hal_DiscardTxFifoContents(Spi_Hal_InstanceType *instancePtr, uint32_t timeoutCpuCycles)
{
    sint32 status = SPI_HAL_ERROR_NONE;

#if SPI_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr)
    {
        status = SPI_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* SPI_HAL_CFG_ERROR_CHECK == STD_ON */

    if (SPI_HAL_ERROR_NONE == status)
    {
        DL_SPI_flushTXFIFO(instancePtr->HwRegsPtr);
        while ((DL_SPI_isTXFIFOCleared(instancePtr->HwRegsPtr) == false) && ((timeoutCpuCycles != 0U)))
        {
            timeoutCpuCycles -= 1;
        }
        DL_SPI_disableFlushTXFIFO(instancePtr->HwRegsPtr);

        if (timeoutCpuCycles == 0)
        {
            /* timeout */
            status = SPI_HAL_ERROR_TIMEOUT;
        }
    }

    return status;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static sint32 Spi_Hal_StartTransfer(Spi_Hal_InstanceType *instancePtr, void *txBufferPtr, void *rxBufferPtr,
                                    uint32 size)
{
    sint32 status = SPI_HAL_ERROR_NONE;

    if (instancePtr->State != SPI_HAL_STATE_READY)
    {
        status = SPI_HAL_ERROR_HW_BUSY;
    }
    else
    {
        /* Update the state */
        instancePtr->State           = SPI_HAL_STATE_TRANSFER;
        instancePtr->TxBufferPtr     = txBufferPtr;
        instancePtr->RxBufferPtr     = rxBufferPtr;
        instancePtr->RemainingTXSize = size;
        instancePtr->RemainingRXSize = size;
        instancePtr->ErrorCodeMask   = 0U;
    }
    return status;
}

/* Function to fill the TX FIFO and read from RX FIFO. This does not wait for the transfer completion */
static void Spi_Hal_ReadWriteFIFO(Spi_Hal_InstanceType *instancePtr)
{
    uint32 intStatus;

    if (instancePtr->DataWidth <= SPI_HAL_DATA_WIDTH_8)
    {
        /* Read from RX FIFO before transmitting. This is skipped in the first iteration */
        while ((instancePtr->RemainingRXSize > 0U) && !DL_SPI_isRXFIFOEmpty(instancePtr->HwRegsPtr))
        {
            if (instancePtr->RxBufferPtr != NULL_PTR)
            {
                *(uint8 *)(instancePtr->RxBufferPtr) = DL_SPI_receiveData8(instancePtr->HwRegsPtr);
                instancePtr->RxBufferPtr++;
            }
            else
            {
                /* Read & discard data */
                (void)DL_SPI_receiveData8(instancePtr->HwRegsPtr);
            }
            instancePtr->RemainingRXSize--;
        }

        /* Send data till TX FIFO is full or till the TX and RX size difference is beyond FIFO size */
        while ((instancePtr->RemainingTXSize > 0U) && !DL_SPI_isTXFIFOFull(instancePtr->HwRegsPtr))
        {
            if (instancePtr->TxBufferPtr != NULL_PTR)
            {
                DL_SPI_transmitData8(instancePtr->HwRegsPtr, *(uint8 *)(instancePtr->TxBufferPtr));
                instancePtr->TxBufferPtr++;
            }
            else
            {
                /* Transmit dummy data */
                DL_SPI_transmitData8(instancePtr->HwRegsPtr, SPI_HAL_TX_DUMMY_DATA);
            }
            instancePtr->RemainingTXSize--;

            /* If the RX and TX difference is more than fifo size, there is a possibility of
                RX overflow. Stop further TX. */
            if ((instancePtr->RemainingRXSize - instancePtr->RemainingTXSize) >= SPI_HAL_FIFO_SIZE)
            {
                break;
            }
        }
    }
    else
    {
        /* Read from RX FIFO before transmitting. This is skipped in the first iteration */
        while ((instancePtr->RemainingRXSize > 0U) && !DL_SPI_isRXFIFOEmpty(instancePtr->HwRegsPtr))
        {
            if (instancePtr->RxBufferPtr != NULL_PTR)
            {
                *(uint16 *)(instancePtr->RxBufferPtr)  = DL_SPI_receiveData16(instancePtr->HwRegsPtr);
                instancePtr->RxBufferPtr              += 2U;
            }
            else
            {
                /* Read & discard data */
                (void)DL_SPI_receiveData16(instancePtr->HwRegsPtr);
            }
            instancePtr->RemainingRXSize--;
        }

        /* Send data till TX FIFO is full or till the TX and RX size difference is beyond FIFO size */
        while ((instancePtr->RemainingTXSize > 0U) && !DL_SPI_isTXFIFOFull(instancePtr->HwRegsPtr))
        {
            if (instancePtr->TxBufferPtr != NULL_PTR)
            {
                DL_SPI_transmitData16(instancePtr->HwRegsPtr, *(uint16 *)(instancePtr->TxBufferPtr));
                instancePtr->TxBufferPtr += 2U;
            }
            else
            {
                /* Transmit dummy data */
                DL_SPI_transmitData16(instancePtr->HwRegsPtr, (uint16)SPI_HAL_TX_DUMMY_DATA);
            }
            instancePtr->RemainingTXSize--;

            if ((instancePtr->RemainingRXSize - instancePtr->RemainingTXSize) >= SPI_HAL_FIFO_SIZE)
            {
                break;
            }
        }
    }

    /* Read error status */
    intStatus = DL_SPI_getRawInterruptStatus(instancePtr->HwRegsPtr, DL_SPI_INTERRUPT_PARITY_ERROR |
                                                                         DL_SPI_INTERRUPT_RX_OVERFLOW |
                                                                         DL_SPI_INTERRUPT_TX_UNDERFLOW);

    /* Clear the error status flags */
    DL_SPI_clearInterruptStatus(instancePtr->HwRegsPtr, intStatus);

    /* Update the error mask */
    instancePtr->ErrorCodeMask |= intStatus;
}

static DL_DMA_TRIGGER_SOURCE Spi_Hal_GetDmaTxTriggerSrc(Spi_Hal_InstanceType *instancePtr)
{
    DL_DMA_TRIGGER_SOURCE trgSrc;
    DL_UNICOMM_Inst_Regs *unicomm = instancePtr->HwRegsPtr;

    if (UC0_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC0_TX;
    }
    else if (UC1_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC1_TX;
    }
    else if (UC2_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC2_TX;
    }
    else if (UC3_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC3_TX;
    }
    else if (UC4_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC4_TX;
    }
    else if (UC5_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC5_TX;
    }
    else
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_DMA_SOFTWARE_TRIGGER;
    }

    return trgSrc;
}

static DL_DMA_TRIGGER_SOURCE Spi_Hal_GetDmaRxTriggerSrc(Spi_Hal_InstanceType *instancePtr)
{
    DL_DMA_TRIGGER_SOURCE trgSrc;
    DL_UNICOMM_Inst_Regs *unicomm = instancePtr->HwRegsPtr;

    if (UC0_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC0_RX;
    }
    else if (UC1_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC1_RX;
    }
    else if (UC2_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC2_RX;
    }
    else if (UC3_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC3_RX;
    }
    else if (UC4_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC4_RX;
    }
    else if (UC5_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC5_RX;
    }
    else
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_DMA_SOFTWARE_TRIGGER;
    }

    return trgSrc;
}

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void Spi_Hal_InterruptHandler(Spi_Hal_InstanceType *instancePtr)
{
    /* Continue the transfer */
    Spi_Hal_ReadWriteFIFO(instancePtr);

    if (instancePtr->ErrorCodeMask != 0U)
    {
        // Invoke error callback function
        Spi_Hal_ErrorCallback(instancePtr, instancePtr->ErrorCodeMask, instancePtr->UserArgsPtr);
        // TODO: Should we disable interrupts and further transmit, or leave it to application?
        // If disabling, how to abort ongoing transmit?
        // Should we do instancePtr->ErrorCodeMask = 0 here to avoid callback being called in the next interrupt
    }

    if (instancePtr->RemainingTXSize == 0U)
    {
        /* Once there are no more data to be sent, TX interrupt is not re-triggered.
           Disable the TX interrupt and enable the RX interrupt */
        if (DL_SPI_getEnabledInterrupts(instancePtr->HwRegsPtr, (DL_SPI_INTERRUPT_TX | DL_SPI_INTERRUPT_TX_EMPTY)) !=
            0U)
        {
            DL_SPI_disableInterrupt(instancePtr->HwRegsPtr, (DL_SPI_INTERRUPT_TX | DL_SPI_INTERRUPT_TX_EMPTY));
            DL_SPI_enableInterrupt(instancePtr->HwRegsPtr, DL_SPI_INTERRUPT_RX);
        }
    }

    if (instancePtr->RemainingRXSize == 0U)
    {
        /* Disable the interrupt */
        DL_SPI_disableInterrupt(instancePtr->HwRegsPtr, DL_SPI_INTERRUPT_RX);

        /* Invoke the user callback function */
        Spi_Hal_TransferCompleteCallback(instancePtr, instancePtr->UserArgsPtr);

        /* Update the state */
        instancePtr->State = SPI_HAL_STATE_READY;
    }
}

void Spi_Hal_DmaInterruptHandler(Spi_Hal_InstanceType *instancePtr)
{
    sint32 status;
    uint32 errorMask = 0U;

    status = SPI_HAL_ERROR_NONE;

#if SPI_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr)
    {
        status = SPI_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* SPI_HAL_CFG_ERROR_CHECK == STD_ON */

    if (SPI_HAL_ERROR_NONE == status)
    {
        /* Check RX DMA channel */
        if (NULL_PTR != instancePtr->RxBufferPtr)
        {
            if ((NULL_PTR != instancePtr->RxDmaInstance) && (instancePtr->RxDmaChannel < DL_DMA_CHANNEL_COUNT))
            {
                uint8_t rxCh = (uint8_t)instancePtr->RxDmaChannel;
                uint32  rxInterruptMask =
                    DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(rxCh) | DL_DMA_INTERRUPT_ADDR_ERROR;
                uint32 rxInterruptStatus =
                    DL_DMA_getEnabledInterruptStatus(instancePtr->RxDmaInstance, rxInterruptMask);

                if (rxInterruptStatus != 0U)
                {
                    /* Check for DMA address error */
                    if ((rxInterruptStatus & DL_DMA_INTERRUPT_ADDR_ERROR) != 0U)
                    {
                        errorMask |= SPI_HAL_DMA_ADDR_ERROR_MASK;
                    }

                    /* Disable DMA channel and interrupts (both transfer complete and error) */
                    DL_DMA_disableChannel(instancePtr->RxDmaInstance, rxCh);
                    DL_DMA_disableInterrupt(instancePtr->RxDmaInstance, rxInterruptMask);

                    /* Clear DMA interrupt status */
                    DL_DMA_clearInterruptStatus(instancePtr->RxDmaInstance, rxInterruptMask);

                    /* Update the remaining size */
                    uint32 remainingRxBytes      = DL_DMA_getTransferSize(instancePtr->RxDmaInstance, rxCh);
                    instancePtr->RemainingRXSize = remainingRxBytes;
                }
            }
        }

        /* Check TX DMA channel */
        if (NULL_PTR != instancePtr->TxBufferPtr)
        {
            if ((NULL_PTR != instancePtr->TxDmaInstance) && (instancePtr->TxDmaChannel < DL_DMA_CHANNEL_COUNT))
            {
                uint8_t txCh = (uint8_t)instancePtr->TxDmaChannel;
                uint32  txInterruptMask =
                    DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(txCh) | DL_DMA_INTERRUPT_ADDR_ERROR;
                uint32 txInterruptStatus =
                    DL_DMA_getEnabledInterruptStatus(instancePtr->TxDmaInstance, txInterruptMask);

                if (txInterruptStatus != 0U)
                {
                    /* TX DMA has no SPI error bits to read; only report DMA address error if it occurred */
                    if ((txInterruptStatus & DL_DMA_INTERRUPT_ADDR_ERROR) != 0U)
                    {
                        errorMask |= SPI_HAL_DMA_ADDR_ERROR_MASK;
                    }

                    /* Disable DMA channel and interrupts (both transfer complete and error) */
                    DL_DMA_disableChannel(instancePtr->TxDmaInstance, txCh);
                    DL_DMA_disableInterrupt(instancePtr->TxDmaInstance, txInterruptMask);

                    /* Clear DMA interrupt status */
                    DL_DMA_clearInterruptStatus(instancePtr->TxDmaInstance, txInterruptMask);

                    /* Update the remaining size */
                    uint32 remainingTxBytes      = DL_DMA_getTransferSize(instancePtr->TxDmaInstance, txCh);
                    instancePtr->RemainingTXSize = remainingTxBytes;
                }
            }
        }

        if (0U != errorMask)
        {
            /* Call the error callback */
            Spi_Hal_ErrorCallback(instancePtr, errorMask, instancePtr->UserArgsPtr);
            /* Note: State is not changed here; application must handle recovery */
        }
        else
        {
            /* Check if both active channels have completed */
            bool rxDone = (NULL_PTR == instancePtr->RxBufferPtr) || (0U == instancePtr->RemainingRXSize);
            bool txDone = (NULL_PTR == instancePtr->TxBufferPtr) || (0U == instancePtr->RemainingTXSize);

            if (rxDone && txDone)
            {
                /* Transfer complete */
                Spi_Hal_TransferCompleteCallback(instancePtr, instancePtr->UserArgsPtr);
                /* Update the state */
                instancePtr->State = SPI_HAL_STATE_READY;
            }
            /* Else: one or both channels are still active; wait for next interrupt */
        }
    }
}

__WEAK void Spi_Hal_TransferCompleteCallback(Spi_Hal_InstanceType *instancePtr, void *userArgsPtr)
{
}

__WEAK void Spi_Hal_ErrorCallback(Spi_Hal_InstanceType *instancePtr, uint32 errorCodeMask, void *userArgsPtr)
{
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
