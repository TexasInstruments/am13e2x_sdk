/*
 * Copyright (c) 2025, Texas Instruments Incorporated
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

#include "stm32g4xx_hal.h"
#include "stm32g4xx_hal_dma.h"
#include "dl_dma.h"

#define HAL_DMA_INTERRUPT_MASK_FULL_TRANSFER_COMPLETE                                                                \
    (DL_DMA_INTERRUPT_CHANNEL0 | DL_DMA_INTERRUPT_CHANNEL1 | DL_DMA_INTERRUPT_CHANNEL2 | DL_DMA_INTERRUPT_CHANNEL3 | \
     DL_DMA_INTERRUPT_CHANNEL4 | DL_DMA_INTERRUPT_CHANNEL5 | DL_DMA_INTERRUPT_CHANNEL6 | DL_DMA_INTERRUPT_CHANNEL7 | \
     DL_DMA_INTERRUPT_CHANNEL8 | DL_DMA_INTERRUPT_CHANNEL9 | DL_DMA_INTERRUPT_CHANNEL10 | DL_DMA_INTERRUPT_CHANNEL11)

#define HAL_DMA_INTERRUPT_MASK_HALF_TRANSFER_COMPLETE                                    \
    (DL_DMA_FULL_CH_INTERRUPT_EARLY_CHANNEL0 | DL_DMA_FULL_CH_INTERRUPT_EARLY_CHANNEL1 | \
     DL_DMA_FULL_CH_INTERRUPT_EARLY_CHANNEL2 | DL_DMA_FULL_CH_INTERRUPT_EARLY_CHANNEL3 | \
     DL_DMA_FULL_CH_INTERRUPT_EARLY_CHANNEL4 | DL_DMA_FULL_CH_INTERRUPT_EARLY_CHANNEL5)

static DMA_HandleTypeDef *gHAL_DMA_ChannelHandleTable[DMA_CHANNEL_COUNT];

HAL_StatusTypeDef HAL_DMA_Init(DMA_HandleTypeDef *hdma)
{
    HAL_StatusTypeDef    status;
    DMA_Regs            *tiDMAInstance;
    uint32_t             tiDMAChannel;
    uint32_t             stmDMAChannel;
    DL_DMA_TRANSFER_MODE tiTransferMode;
    DL_DMA_INCREMENT     tiSrcIncrement;
    DL_DMA_INCREMENT     tiDstIncrement;

    /* do default settings */
    status         = HAL_OK;
    tiSrcIncrement = DL_DMA_ADDR_INCREMENT;
    tiDstIncrement = DL_DMA_ADDR_INCREMENT;
    tiTransferMode = DL_DMA_SINGLE_TRANSFER_MODE;

    /* Check the DMA handle allocation */
    if (hdma != NULL)
    {
        /* Check the parameters */
        ASSERT(IS_DMA_ALL_INSTANCE(hdma->Instance));
        ASSERT(IS_DMA_DIRECTION(hdma->Init.Direction));
        ASSERT(IS_DMA_PERIPHERAL_INC_STATE(hdma->Init.PeriphInc));
        ASSERT(IS_DMA_MEMORY_INC_STATE(hdma->Init.MemInc));
        ASSERT(IS_DMA_PERIPHERAL_DATA_SIZE(hdma->Init.PeriphDataAlignment));
        ASSERT(IS_DMA_MEMORY_DATA_SIZE(hdma->Init.MemDataAlignment));
        ASSERT(IS_DMA_MODE(hdma->Init.Mode));
        ASSERT(IS_DMA_ALL_REQUEST(hdma->Init.Request));

        tiDMAInstance = DMA0;
        stmDMAChannel = (uint32_t)hdma->Instance;
        tiDMAChannel  = stmDMAChannel;

        /* Validate DMA channel is within bounds */
        if (tiDMAChannel < DMA_CHANNEL_COUNT)
        {
            /* Change DMA peripheral state */
            hdma->State = HAL_DMA_STATE_BUSY;

            DL_DMA_disableChannel(tiDMAInstance, tiDMAChannel);

            if (DMA_MEMORY_TO_MEMORY == hdma->Init.Direction)
            {
                tiTransferMode = DL_DMA_SINGLE_BLOCK_TRANSFER_MODE;
            }
            else
            {
                if (DMA_CIRCULAR == hdma->Init.Mode)
                {
                    if (tiDMAChannel <= (uint32_t)DMA1_Channel6)
                    {
                        tiTransferMode = DL_DMA_FULL_CH_REPEAT_SINGLE_TRANSFER_MODE;
                    }
                    else
                    {
                        /*
                          last 6 channels of DMA0 does not support repeated transfer which is
                          equivalent to the circular transfer mode.
                         */
                        status = HAL_ERROR;
                    }
                }
                else
                {
                    tiTransferMode = DL_DMA_SINGLE_TRANSFER_MODE;
                }
            }

            if (HAL_ERROR != status)
            {
                DL_DMA_setTransferMode(tiDMAInstance, tiDMAChannel, tiTransferMode);
                DL_DMA_setExtendedMode(tiDMAInstance, tiDMAChannel, DL_DMA_NORMAL_MODE);

                if (DMA_PINC_DISABLE == hdma->Init.PeriphInc)
                {
                    if (DMA_PERIPH_TO_MEMORY == hdma->Init.Direction)
                    {
                        tiSrcIncrement = DL_DMA_ADDR_UNCHANGED;
                    }
                    else
                    {
                        /*
                          this would be the case for
                          1. DMA_MEMORY_TO_PERIPH
                          2. DMA_MEMORY_TO_MEMORY
                        */
                        tiDstIncrement = DL_DMA_ADDR_UNCHANGED;
                    }
                }

                if (DMA_MINC_DISABLE == hdma->Init.MemInc)
                {
                    if (DMA_PERIPH_TO_MEMORY == hdma->Init.Direction)
                    {
                        tiDstIncrement = DL_DMA_ADDR_UNCHANGED;
                    }
                    else
                    {
                        tiSrcIncrement = DL_DMA_ADDR_UNCHANGED;
                    }
                }

                DL_DMA_setSrcIncrement(tiDMAInstance, tiDMAChannel, tiSrcIncrement);
                DL_DMA_setDestIncrement(tiDMAInstance, tiDMAChannel, tiDstIncrement);

                if (DMA_PERIPH_TO_MEMORY == hdma->Init.Direction)
                {
                    DL_DMA_setSrcWidth(tiDMAInstance, tiDMAChannel, (DL_DMA_WIDTH)(hdma->Init.PeriphDataAlignment));
                    DL_DMA_setDestWidth(tiDMAInstance, tiDMAChannel, (DL_DMA_WIDTH)(hdma->Init.MemDataAlignment));
                }
                else
                {
                    DL_DMA_setSrcWidth(tiDMAInstance, tiDMAChannel, (DL_DMA_WIDTH)(hdma->Init.MemDataAlignment));
                    DL_DMA_setDestWidth(tiDMAInstance, tiDMAChannel, (DL_DMA_WIDTH)(hdma->Init.PeriphDataAlignment));
                }
                DL_DMA_setTrigger(tiDMAInstance, tiDMAChannel, hdma->Init.Request, DL_DMA_TRIGGER_TYPE_EXTERNAL);
                /*
                  enable pre-IRQ event for half transfer by default
                 */
                if (tiDMAChannel <= (uint32_t)DMA1_Channel6)
                {
                    DL_DMA_Full_Ch_setEarlyInterruptThreshold(tiDMAInstance, tiDMAChannel,
                                                              DL_DMA_EARLY_INTERRUPT_THRESHOLD_HALF);
                }

                gHAL_DMA_ChannelHandleTable[tiDMAChannel] = hdma;
            }
        }
        else
        {
            status = HAL_ERROR;
        }

        /* Initialize the error code */
        if (HAL_ERROR == status)
        {
            hdma->ErrorCode = HAL_DMA_ERROR_NOT_SUPPORTED;
        }
        else
        {
            hdma->ErrorCode = HAL_DMA_ERROR_NONE;
        }
        /* Initialize the DMA state*/
        hdma->State = HAL_DMA_STATE_READY;

        /* Allocate lock resource and initialize it */
        hdma->Lock = HAL_UNLOCKED;

        status = HAL_OK;
    }
    else
    {
        status = HAL_ERROR;
    }

    return status;
}

HAL_StatusTypeDef HAL_DMA_DeInit(DMA_HandleTypeDef *hdma)
{
    HAL_StatusTypeDef retVal;
    DMA_Regs         *tiDMAInstance;
    uint32_t          tiDMAChannel;
    uint32_t          interruptMask;

    /* Check the DMA handle allocation */
    if (NULL == hdma)
    {
        retVal = HAL_ERROR;
    }
    else
    {
        /* Check the parameters */
        ASSERT(IS_DMA_ALL_INSTANCE(hdma->Instance));

        tiDMAInstance = DMA0;
        tiDMAChannel  = (uint32_t)hdma->Instance;

        /* Validate DMA channel is within bounds */
        if (tiDMAChannel < DMA_CHANNEL_COUNT)
        {
            interruptMask = DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(tiDMAChannel) |
                            DL_DMA_HALF_TRANSFER_COMPLETE_INTERRUPT_MASK(tiDMAChannel);

            /* Disable the selected DMA Channelx */
            DL_DMA_disableChannel(tiDMAInstance, tiDMAChannel);
            /* Reset DMA Channel control register */
            DL_DMA_resetChannel(tiDMAInstance, tiDMAChannel);
            /* Clear all flags */
            DL_DMA_clearInterruptStatus(tiDMAInstance, interruptMask);

            /* Clean callbacks */
            hdma->XferCpltCallback     = NULL;
            hdma->XferHalfCpltCallback = NULL;
            hdma->XferErrorCallback    = NULL;
            hdma->XferAbortCallback    = NULL;

            /* Initialize the error code */
            hdma->ErrorCode = HAL_DMA_ERROR_NONE;

            /* Initialize the DMA state */
            hdma->State = HAL_DMA_STATE_RESET;

            gHAL_DMA_ChannelHandleTable[tiDMAChannel] = NULL;

            retVal = HAL_OK;
        }
        else
        {
            retVal = HAL_ERROR;
        }

        /* Release Lock */
        __HAL_UNLOCK(hdma);
    }

    return retVal;
}

HAL_StatusTypeDef HAL_DMA_Start(DMA_HandleTypeDef *hdma, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength)
{
    DMA_Regs         *tiDMAInstance;
    uint32_t          tiDMAChannel;
    HAL_StatusTypeDef status;

    status        = HAL_OK;
    tiDMAInstance = DMA0;
    tiDMAChannel  = (uint32_t)hdma->Instance;
    /* Check the parameters */
    ASSERT(IS_DMA_BUFFER_SIZE(DataLength));

    /* Process locked */
    __HAL_LOCK(hdma);

    if (HAL_DMA_STATE_READY == hdma->State)
    {
        /* Change DMA peripheral state */
        hdma->State     = HAL_DMA_STATE_BUSY;
        hdma->ErrorCode = HAL_DMA_ERROR_NONE;

        /* Disable the peripheral */
        DL_DMA_disableChannel(tiDMAInstance, tiDMAChannel);

        /* Configure the source, destination address and the data length & clear
         * flags*/
        DL_DMA_clearInterruptStatus(tiDMAInstance, DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(tiDMAChannel) |
                                                       DL_DMA_HALF_TRANSFER_COMPLETE_INTERRUPT_MASK(tiDMAChannel));

        /* Configure DMA Channel data length */
        DL_DMA_setTransferSize(tiDMAInstance, tiDMAChannel, DataLength);
        DL_DMA_setSrcAddr(tiDMAInstance, tiDMAChannel, (uint32_t)SrcAddress);
        DL_DMA_setDestAddr(tiDMAInstance, tiDMAChannel, (uint32_t)DstAddress);

        /* Enable the Peripheral */
        DL_DMA_enableChannel(tiDMAInstance, tiDMAChannel);

        /* If this is a software trigger, send the trigger rightaway */
        if ((DMA_REQUEST_MEM2MEM == hdma->Init.Request) && (DMA_MEMORY_TO_MEMORY == hdma->Init.Direction))
        {
            DL_DMA_startTransfer(tiDMAInstance, tiDMAChannel);
        }
    }
    else
    {
        /* Process Unlocked */
        __HAL_UNLOCK(hdma);
        status = HAL_BUSY;
    }
    return status;
}

HAL_StatusTypeDef HAL_DMA_Start_IT(DMA_HandleTypeDef *hdma, uint32_t SrcAddress, uint32_t DstAddress,
                                   uint32_t DataLength)
{
    DMA_Regs         *tiDMAInstance;
    uint32_t          tiDMAChannel;
    HAL_StatusTypeDef status;

    status        = HAL_OK;
    tiDMAInstance = DMA0;
    tiDMAChannel  = (uint32_t)hdma->Instance;
    /* Check the parameters */
    ASSERT(IS_DMA_BUFFER_SIZE(DataLength));

    /* Process locked */
    __HAL_LOCK(hdma);

    if (HAL_DMA_STATE_READY == hdma->State)
    {
        /* Change DMA peripheral state */
        hdma->State     = HAL_DMA_STATE_BUSY;
        hdma->ErrorCode = HAL_DMA_ERROR_NONE;

        /* Disable the peripheral */
        DL_DMA_disableChannel(tiDMAInstance, tiDMAChannel);

        /* Configure the source, destination address and the data length & clear
         * flags*/
        DL_DMA_clearInterruptStatus(tiDMAInstance, DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(tiDMAChannel) |
                                                       DL_DMA_HALF_TRANSFER_COMPLETE_INTERRUPT_MASK(tiDMAChannel));

        /* Configure DMA Channel data length */
        DL_DMA_setTransferSize(tiDMAInstance, tiDMAChannel, DataLength);
        DL_DMA_setSrcAddr(tiDMAInstance, tiDMAChannel, (uint32_t)SrcAddress);
        DL_DMA_setDestAddr(tiDMAInstance, tiDMAChannel, (uint32_t)DstAddress);

        /* Enable the transfer complete interrupt */
        /* Enable the transfer Error interrupt */
        if (NULL != hdma->XferHalfCpltCallback)
        {
            /* Enable the Half transfer complete interrupt as well */
            DL_DMA_enableInterrupt(tiDMAInstance, DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(tiDMAChannel) |
                                                      DL_DMA_HALF_TRANSFER_COMPLETE_INTERRUPT_MASK(tiDMAChannel));
        }
        else
        {
            DL_DMA_disableInterrupt(tiDMAInstance, DL_DMA_HALF_TRANSFER_COMPLETE_INTERRUPT_MASK(tiDMAChannel));
            DL_DMA_enableInterrupt(tiDMAInstance, DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(tiDMAChannel));
        }

        /* Enable the Peripheral */
        DL_DMA_enableChannel(tiDMAInstance, tiDMAChannel);

        /* If this is a software trigger, send the trigger rightaway */
        if ((DMA_REQUEST_MEM2MEM == hdma->Init.Request) && (DMA_MEMORY_TO_MEMORY == hdma->Init.Direction))
        {
            DL_DMA_startTransfer(tiDMAInstance, tiDMAChannel);
        }
    }
    else
    {
        /* Process Unlocked */
        __HAL_UNLOCK(hdma);

        /* Remain BUSY */
        status = HAL_BUSY;
    }
    return status;
}

HAL_StatusTypeDef HAL_DMA_Abort(DMA_HandleTypeDef *hdma)
{
    DMA_Regs         *tiDMAInstance;
    uint32_t          tiDMAChannel;
    HAL_StatusTypeDef status;

    status        = HAL_OK;
    tiDMAInstance = DMA0;
    tiDMAChannel  = (uint32_t)hdma->Instance;

    if (hdma->State != HAL_DMA_STATE_BUSY)
    {
        /* no transfer ongoing */
        hdma->ErrorCode = HAL_DMA_ERROR_NO_XFER;

        status = HAL_ERROR;
    }
    else
    {
        uint32_t interruptMask = DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(tiDMAChannel) |
                                 DL_DMA_HALF_TRANSFER_COMPLETE_INTERRUPT_MASK(tiDMAChannel);

        /* Disable the channel */
        DL_DMA_disableChannel(tiDMAInstance, tiDMAChannel);

        /* Disable DMA IT */
        DL_DMA_disableInterrupt(tiDMAInstance, interruptMask);

        /* Clear all flags */
        DL_DMA_clearInterruptStatus(tiDMAInstance, interruptMask);
    }
    /* Change the DMA state */
    hdma->State = HAL_DMA_STATE_READY;

    /* Process Unlocked */
    __HAL_UNLOCK(hdma);

    return status;
}

HAL_StatusTypeDef HAL_DMA_Abort_IT(DMA_HandleTypeDef *hdma)
{
    DMA_Regs         *tiDMAInstance;
    uint32_t          tiDMAChannel;
    HAL_StatusTypeDef status;

    status        = HAL_OK;
    tiDMAInstance = DMA0;
    tiDMAChannel  = (uint32_t)hdma->Instance;

    if (HAL_DMA_STATE_BUSY != hdma->State)
    {
        /* no transfer ongoing */
        hdma->ErrorCode = HAL_DMA_ERROR_NO_XFER;

        /* Change the DMA state */
        hdma->State = HAL_DMA_STATE_READY;

        /* Process Unlocked */
        __HAL_UNLOCK(hdma);

        status = HAL_ERROR;
    }
    else
    {
        uint32_t interruptMask = DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(tiDMAChannel) |
                                 DL_DMA_HALF_TRANSFER_COMPLETE_INTERRUPT_MASK(tiDMAChannel);

        /* Disable the channel */
        DL_DMA_disableChannel(tiDMAInstance, tiDMAChannel);

        /* Disable DMA IT */
        DL_DMA_disableInterrupt(tiDMAInstance, interruptMask);

        /* Clear all flags */
        DL_DMA_clearInterruptStatus(tiDMAInstance, interruptMask);

        /* Change the DMA state */
        hdma->State = HAL_DMA_STATE_READY;

        /* Process Unlocked */
        __HAL_UNLOCK(hdma);

        /* Call User Abort callback */
        if (hdma->XferAbortCallback != NULL)
        {
            hdma->XferAbortCallback(hdma);
        }
    }
    return status;
}

HAL_StatusTypeDef HAL_DMA_PollForTransfer(DMA_HandleTypeDef *hdma, HAL_DMA_LevelCompleteTypeDef CompleteLevel,
                                          uint32_t Timeout)
{
    DMA_Regs *tiDMAInstance;
    uint32_t  tiDMAChannel;
    uint32_t  tempInterruptMask;
    uint32_t  tickstart;

    tiDMAInstance = DMA0;
    tiDMAChannel  = (uint32_t)hdma->Instance;
    if (HAL_DMA_STATE_BUSY != hdma->State || HAL_DMA_NONE == CompleteLevel)
    {
        /* no transfer ongoing */
        hdma->ErrorCode = HAL_DMA_ERROR_NO_XFER;
        __HAL_UNLOCK(hdma);
        return HAL_ERROR;
    }

    /* Polling mode not supported in circular mode */
    if (DMA_CIRCULAR == hdma->Init.Mode)
    {
        hdma->ErrorCode = HAL_DMA_ERROR_NOT_SUPPORTED;
        return HAL_ERROR;
    }

    /* Get the level transfer complete flag */
    if (HAL_DMA_FULL_TRANSFER == CompleteLevel)
    {
        /* Transfer Complete flag */
        tempInterruptMask = DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(tiDMAChannel);
    }
    else
    {
        /* Half Transfer Complete flag */
        tempInterruptMask = DL_DMA_HALF_TRANSFER_COMPLETE_INTERRUPT_MASK(tiDMAChannel);
    }

    /* Get tick */
    tickstart = HAL_GetTick();

    while (0U == (DL_DMA_getRawInterruptStatus(tiDMAInstance, tempInterruptMask)))
    {
        /* Check for the Timeout */
        if (Timeout != HAL_MAX_DELAY)
        {
            if (((HAL_GetTick() - tickstart) > Timeout) || (Timeout == 0U))
            {
                /* Update error code */
                hdma->ErrorCode = HAL_DMA_ERROR_TIMEOUT;

                /* Change the DMA state */
                hdma->State = HAL_DMA_STATE_READY;

                /* Process Unlocked */
                __HAL_UNLOCK(hdma);

                return HAL_ERROR;
            }
        }
    }

    if (HAL_DMA_FULL_TRANSFER == CompleteLevel)
    {
        /* Clear the transfer complete flag */
        DL_DMA_clearInterruptStatus(tiDMAInstance, tempInterruptMask);

        /* The selected Channelx EN bit is cleared (DMA is disabled and
        all transfers are complete) */
        hdma->State = HAL_DMA_STATE_READY;
    }
    else
    {
        /* Clear the half transfer complete flag */
        DL_DMA_clearInterruptStatus(tiDMAInstance, tempInterruptMask);
    }

    /* Process unlocked */
    __HAL_UNLOCK(hdma);

    return HAL_OK;
}

void HAL_DMA_IRQHandler(DMA_HandleTypeDef *hdma, HAL_DMA_LevelCompleteTypeDef completeLevel)
{
    DMA_Regs *tiDMAInstance;

    tiDMAInstance = DMA0;
    /* Half Transfer Complete Interrupt management ******************************/
    if (HAL_DMA_HALF_TRANSFER == completeLevel)
    {
        /* Disable the half transfer interrupt if the DMA mode is not CIRCULAR */
        if ((hdma->Init.Mode) == DMA_NORMAL)
        {
            /* Disable the half transfer interrupt */
            DL_DMA_disableInterrupt(tiDMAInstance,
                                    DL_DMA_HALF_TRANSFER_COMPLETE_INTERRUPT_MASK((uint32_t)(hdma->Instance)));
        }

        if (hdma->XferHalfCpltCallback != NULL)
        {
            /* Half transfer callback */
            hdma->XferHalfCpltCallback(hdma);
        }
    }
    /* Transfer Complete Interrupt management ***********************************/
    else if (HAL_DMA_FULL_TRANSFER == completeLevel)
    {
        if ((hdma->Init.Mode) == DMA_NORMAL)
        {
            /* Disable the transfer complete and error interrupt */
            DL_DMA_disableInterrupt(tiDMAInstance,
                                    DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK((uint32_t)(hdma->Instance)));

            /* Change the DMA state */
            hdma->State = HAL_DMA_STATE_READY;
        }

        /* Process Unlocked */
        __HAL_UNLOCK(hdma);

        if (hdma->XferCpltCallback != NULL)
        {
            /* Transfer complete callback */
            hdma->XferCpltCallback(hdma);
        }
    }
    else
    {
        /* Nothing To Do */
    }
    return;
}

HAL_StatusTypeDef HAL_DMA_RegisterCallback(DMA_HandleTypeDef *hdma, HAL_DMA_CallbackIDTypeDef CallbackID,
                                           void (*pCallback)(DMA_HandleTypeDef *_hdma))
{
    HAL_StatusTypeDef status = HAL_OK;

    /* Process locked */
    __HAL_LOCK(hdma);

    if (HAL_DMA_STATE_READY == hdma->State)
    {
        switch (CallbackID)
        {
            case HAL_DMA_XFER_CPLT_CB_ID:
                hdma->XferCpltCallback = pCallback;
                break;

            case HAL_DMA_XFER_HALFCPLT_CB_ID:
                hdma->XferHalfCpltCallback = pCallback;
                break;

            case HAL_DMA_XFER_ERROR_CB_ID:
                hdma->XferErrorCallback = pCallback;
                break;

            case HAL_DMA_XFER_ABORT_CB_ID:
                hdma->XferAbortCallback = pCallback;
                break;

            default:
                status = HAL_ERROR;
                break;
        }
    }
    else
    {
        status = HAL_ERROR;
    }

    /* Release Lock */
    __HAL_UNLOCK(hdma);

    return status;
}

HAL_StatusTypeDef HAL_DMA_UnRegisterCallback(DMA_HandleTypeDef *hdma, HAL_DMA_CallbackIDTypeDef CallbackID)
{
    HAL_StatusTypeDef status = HAL_OK;

    /* Process locked */
    __HAL_LOCK(hdma);

    if (HAL_DMA_STATE_READY == hdma->State)
    {
        switch (CallbackID)
        {
            case HAL_DMA_XFER_CPLT_CB_ID:
                hdma->XferCpltCallback = NULL;
                break;

            case HAL_DMA_XFER_HALFCPLT_CB_ID:
                hdma->XferHalfCpltCallback = NULL;
                break;

            case HAL_DMA_XFER_ERROR_CB_ID:
                hdma->XferErrorCallback = NULL;
                break;

            case HAL_DMA_XFER_ABORT_CB_ID:
                hdma->XferAbortCallback = NULL;
                break;

            case HAL_DMA_XFER_ALL_CB_ID:
                hdma->XferCpltCallback     = NULL;
                hdma->XferHalfCpltCallback = NULL;
                hdma->XferErrorCallback    = NULL;
                hdma->XferAbortCallback    = NULL;
                break;

            default:
                status = HAL_ERROR;
                break;
        }
    }
    else
    {
        status = HAL_ERROR;
    }

    /* Release Lock */
    __HAL_UNLOCK(hdma);

    return status;
}

HAL_DMA_StateTypeDef HAL_DMA_GetState(DMA_HandleTypeDef *hdma)
{
    /* Return DMA handle state */
    return hdma->State;
}

uint32_t HAL_DMA_GetError(DMA_HandleTypeDef *hdma)
{
    return hdma->ErrorCode;
}

/**
    @brief TI provided interrupt handler

 */
void TI_HAL_DMAx_IRQHandler()
{
    uint32_t enabledInterruptStatus;

    enabledInterruptStatus = DL_DMA_getEnabledInterruptStatus(
        DMA0, HAL_DMA_INTERRUPT_MASK_FULL_TRANSFER_COMPLETE | HAL_DMA_INTERRUPT_MASK_HALF_TRANSFER_COMPLETE);
    DL_DMA_clearInterruptStatus(DMA0, enabledInterruptStatus);

    for (int32_t halfClptIntrIndex = (DL_DMA_FULL_CHANNNEL_COUNT - 1); halfClptIntrIndex >= 0; halfClptIntrIndex--)
    {
        uint32_t mask = DL_DMA_HALF_TRANSFER_COMPLETE_INTERRUPT_MASK(halfClptIntrIndex);
        if (0 != (enabledInterruptStatus & mask))
        {
            /* Bounds check before using as array index */
            if ((uint32_t)halfClptIntrIndex < DMA_CHANNEL_COUNT)
            {
                HAL_DMA_IRQHandler(gHAL_DMA_ChannelHandleTable[halfClptIntrIndex], HAL_DMA_HALF_TRANSFER);
            }
        }
    }

    for (int32_t fullClptIntrIndex = (DL_DMA_CHANNEL_COUNT - 1); fullClptIntrIndex >= 0; fullClptIntrIndex--)
    {
        uint32_t mask = DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(fullClptIntrIndex);
        if (0 != (enabledInterruptStatus & mask))
        {
            /* Bounds check before using as array index */
            if ((uint32_t)fullClptIntrIndex < DMA_CHANNEL_COUNT)
            {
                HAL_DMA_IRQHandler(gHAL_DMA_ChannelHandleTable[fullClptIntrIndex], HAL_DMA_FULL_TRANSFER);
            }
        }
    }
}
