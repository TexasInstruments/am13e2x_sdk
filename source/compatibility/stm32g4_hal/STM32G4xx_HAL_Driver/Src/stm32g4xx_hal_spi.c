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
#include "stm32g4xx_hal_spi.h"
#include "Spi_Hal.h"
#include <stdint.h>
#include "arch_cpu_cfg.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

HAL_StatusTypeDef HAL_SPI_Init(SPI_HandleTypeDef *hspi)
{
    HAL_StatusTypeDef      status;
    sint32                 tiApiStatus;
    Spi_Hal_InitParamsType tiInitParams;

    status = HAL_OK;
    if (hspi == NULL)
    {
        status = HAL_ERROR;
    }
    else
    {
        uint32_t clockDivRatio;
        uint32_t mclkHz;

        ASSERT(IS_SPI_ALL_INSTANCE(hspi->Instance));
        ASSERT(IS_SPI_MODE(hspi->Init.Mode));
        ASSERT(IS_SPI_DIRECTION(hspi->Init.Direction));
        ASSERT(IS_SPI_DATASIZE(hspi->Init.DataSize));
        ASSERT(IS_SPI_BAUDRATE_PRESCALER(hspi->Init.BaudRatePrescaler));
        ASSERT(IS_SPI_FIRST_BIT(hspi->Init.FirstBit));

        if (hspi->State == HAL_SPI_STATE_RESET)
        {
            /* Allocate lock resource and initialize it */
            hspi->Lock = HAL_UNLOCKED;

#if (USE_HAL_SPI_REGISTER_CALLBACKS == 1U)
            /* Init the SPI Callback settings */
            hspi->TxCpltCallback    = HAL_SPI_TxCpltCallback;    /* Legacy weak TxCpltCallback       */
            hspi->RxCpltCallback    = HAL_SPI_RxCpltCallback;    /* Legacy weak RxCpltCallback       */
            hspi->TxRxCpltCallback  = HAL_SPI_TxRxCpltCallback;  /* Legacy weak TxRxCpltCallback     */
            hspi->ErrorCallback     = HAL_SPI_ErrorCallback;     /* Legacy weak ErrorCallback        */
            hspi->AbortCpltCallback = HAL_SPI_AbortCpltCallback; /* Legacy weak AbortCpltCallback    */

            if (hspi->MspInitCallback == NULL)
            {
                hspi->MspInitCallback = HAL_SPI_MspInit; /* Legacy weak MspInit  */
            }

            /* Init the low level hardware : GPIO, CLOCK, NVIC... */
            hspi->MspInitCallback(hspi);
#else
            /* Init the low level hardware : GPIO, CLOCK, NVIC... */
            HAL_SPI_MspInit(hspi);
#endif /* USE_HAL_SPI_REGISTER_CALLBACKS */
        }

        hspi->State = HAL_SPI_STATE_BUSY;

        Spi_Hal_InitParamsSetDefault(&tiInitParams);

        tiInitParams.UserArgsPtr = (void *)hspi;

        switch (hspi->Instance)
        {
            case SPI1:
                tiInitParams.HwRegsPtr = UC0_INST_PTR;
                break;
            case SPI2:
                tiInitParams.HwRegsPtr = UC1_INST_PTR;
                break;
            case SPI3:
                tiInitParams.HwRegsPtr = UC2_INST_PTR;
                break;
            default:
            case SPI4:
                tiInitParams.HwRegsPtr = UC3_INST_PTR;
                break;
        }

        if (SPI_MODE_SLAVE == hspi->Init.Mode)
        {
            tiInitParams.Mode = SPI_HAL_MODE_PERIPHERAL;
        }
        else
        {
            tiInitParams.Mode = SPI_HAL_MODE_CONTROLLER;
        }

        if (SPI_DIRECTION_2LINES_RXONLY == hspi->Init.Direction)
        {
            tiInitParams.RxOnly = true;
        }
        else
        {
            tiInitParams.RxOnly = false;
        }

        tiInitParams.DataWidth = (Spi_Hal_DataWidthType)hspi->Init.DataSize;

        if (SPI_TIMODE_DISABLE == hspi->Init.TIMode)
        {
            /* Build FrameFormat index into Spi_Hal_FrameFormatType enum (4-wire Motorola):
             *   bit[2] = 1 → 4-wire (always, since SPI_DIRECTION_2LINES is used)
             *   bit[1] = POL: 1 = POL1 (idle HIGH), 0 = POL0 (idle LOW)
             *   bit[0] = PHA: 1 = PHA1 (2nd edge), 0 = PHA0 (1st edge)
             * SPI_POLARITY_HIGH == 1 → bit[1]=1 → POL1 (correct)
             * SPI_POLARITY_LOW  == 0 → bit[1]=0 → POL0 (correct)
             * SPI_PHASE_2EDGE   == 1 → bit[0]=1 → PHA1 (correct)
             * SPI_PHASE_1EDGE   == 0 → bit[0]=0 → PHA0 (correct)
             */
            tiInitParams.FrameFormat =
                (Spi_Hal_FrameFormatType)(0x4 | ((SPI_POLARITY_HIGH == hspi->Init.CLKPolarity) << 1) |
                                          (SPI_PHASE_2EDGE == hspi->Init.CLKPhase));
        }
        else
        {
            tiInitParams.FrameFormat = SPI_HAL_FRAMEFORMAT_TI;
        }

        if (SPI_FIRSTBIT_LSB == hspi->Init.FirstBit)
        {
            tiInitParams.BitOrder = SPI_HAL_BITORDER_LSB_FIRST;
        }
        else
        {
            tiInitParams.BitOrder = SPI_HAL_BITORDER_MSB_FIRST;
        }

        /* Update default with user config (UNICOMM_CLK = MCLK / 2) */
        mclkHz = Arch_CpuCfg_GetFreqHz();

        tiInitParams.InputClockFreqHz = STM_SPI_PERIPHERAL_CLOCK_FREQUENCY_HZ;

        clockDivRatio = (mclkHz / 2U) / STM_SPI_PERIPHERAL_CLOCK_FREQUENCY_HZ;

        if (((mclkHz % 2U) != 0U) || ((clockDivRatio * STM_SPI_PERIPHERAL_CLOCK_FREQUENCY_HZ) != (mclkHz / 2U)))
        {
            status = HAL_ERROR;
        }
        else
        {
            switch (clockDivRatio)
            {
                case 1:
                    tiInitParams.ClockDivideRatio = DL_SPI_CLOCK_DIVIDE_RATIO_1;
                    break;
                case 2:
                    tiInitParams.ClockDivideRatio = DL_SPI_CLOCK_DIVIDE_RATIO_2;
                    break;
                case 3:
                    tiInitParams.ClockDivideRatio = DL_SPI_CLOCK_DIVIDE_RATIO_3;
                    break;
                case 4:
                    tiInitParams.ClockDivideRatio = DL_SPI_CLOCK_DIVIDE_RATIO_4;
                    break;
                case 5:
                    tiInitParams.ClockDivideRatio = DL_SPI_CLOCK_DIVIDE_RATIO_5;
                    break;
                case 6:
                    tiInitParams.ClockDivideRatio = DL_SPI_CLOCK_DIVIDE_RATIO_6;
                    break;
                case 7:
                    tiInitParams.ClockDivideRatio = DL_SPI_CLOCK_DIVIDE_RATIO_7;
                    break;
                default:
                case 8:
                    tiInitParams.ClockDivideRatio = DL_SPI_CLOCK_DIVIDE_RATIO_8;
                    break;
            }

            tiInitParams.BitRateHz = STM_SPI_PERIPHERAL_CLOCK_FREQUENCY_HZ / (hspi->Init.BaudRatePrescaler);

            tiApiStatus = Spi_Hal_Init(&(hspi->TiInstance), &tiInitParams);

            if (SPI_HAL_ERROR_NONE != tiApiStatus)
            {
                status = HAL_ERROR;
            }
            else
            {
                hspi->ErrorCode = HAL_SPI_ERROR_NONE;
                hspi->State     = HAL_SPI_STATE_READY;
            }
        }
    }

    return status;
}

HAL_StatusTypeDef HAL_SPI_DeInit(SPI_HandleTypeDef *hspi)
{
    HAL_StatusTypeDef status;
    sint32            tiApiStatus;

    status = HAL_OK;
    if (NULL_PTR == hspi)
    {
        status = HAL_ERROR;
    }
    else
    {
        ASSERT(IS_SPI_ALL_INSTANCE(hspi->Instance));
        hspi->State = HAL_SPI_STATE_BUSY;

        tiApiStatus = Spi_Hal_DeInit(&(hspi->TiInstance));

        if (SPI_HAL_ERROR_NONE != tiApiStatus)
        {
            status = HAL_ERROR;
        }
        else
        {
#if (USE_HAL_SPI_REGISTER_CALLBACKS == 1U)
            if (hspi->MspDeInitCallback == NULL)
            {
                hspi->MspDeInitCallback = HAL_SPI_MspDeInit; /* Legacy weak MspDeInit  */
            }

            /* DeInit the low level hardware: GPIO, CLOCK, NVIC... */
            hspi->MspDeInitCallback(hspi);
#else
            /* DeInit the low level hardware: GPIO, CLOCK, NVIC... */
            HAL_SPI_MspDeInit(hspi);
#endif /* USE_HAL_SPI_REGISTER_CALLBACKS */
            hspi->ErrorCode = HAL_SPI_ERROR_NONE;
            hspi->State     = HAL_SPI_STATE_RESET;
            hspi->Lock      = HAL_UNLOCKED;
        }
    }

    return status;
}

HAL_StatusTypeDef HAL_SPI_Transmit(SPI_HandleTypeDef *hspi, const uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
    Spi_Hal_TransferStatusType spiTxStatus;
    HAL_StatusTypeDef          status;
    sint32                     tiApiStatus;
    uint32_t                   ticks;

    status = HAL_OK;
    if (NULL_PTR == hspi || NULL_PTR == pData || 0 == Size)
    {
        status = HAL_ERROR;
    }
    else
    {
        if (HAL_SPI_STATE_READY != hspi->State)
        {
            status = HAL_BUSY;
        }
        else
        {
            __HAL_LOCK(hspi);

            hspi->State     = HAL_SPI_STATE_BUSY_TX;
            hspi->ErrorCode = HAL_SPI_ERROR_NONE;
            ticks           = HAL_GetTick();
            tiApiStatus     = Spi_Hal_TransferPolling(&(hspi->TiInstance), (void *)pData, NULL_PTR, Size);

            if (SPI_HAL_ERROR_NONE != tiApiStatus)
            {
                status          = HAL_ERROR;
                hspi->ErrorCode = HAL_SPI_ERROR_FLAG;
            }
            else
            {
                do
                {
                    tiApiStatus = Spi_Hal_TransferContinuePolling(&(hspi->TiInstance), &spiTxStatus);
                } while (!spiTxStatus.IsTransferComplete && (SPI_HAL_ERROR_NONE == tiApiStatus) &&
                         ((HAL_GetTick() - ticks) < Timeout));

                if ((HAL_GetTick() - ticks) >= Timeout)
                {
                    status          = HAL_TIMEOUT;
                    hspi->ErrorCode = HAL_SPI_ERROR_FLAG;
                }
                else if (SPI_HAL_ERROR_NONE != tiApiStatus)
                {
                    status          = HAL_ERROR;
                    hspi->ErrorCode = HAL_SPI_ERROR_FLAG;
                }
            }

            hspi->State = HAL_SPI_STATE_READY;
            __HAL_UNLOCK(hspi);
        }
    }

    return status;
}

HAL_StatusTypeDef HAL_SPI_Receive(SPI_HandleTypeDef *hspi, uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
    Spi_Hal_TransferStatusType spiRxStatus;
    HAL_StatusTypeDef          status;
    sint32                     tiApiStatus;
    uint32_t                   ticks;

    status = HAL_OK;
    if (NULL_PTR == hspi || NULL_PTR == pData || 0 == Size)
    {
        status = HAL_ERROR;
    }
    else
    {
        if (HAL_SPI_STATE_READY != hspi->State)
        {
            status = HAL_BUSY;
        }
        else
        {
            __HAL_LOCK(hspi);

            hspi->State     = HAL_SPI_STATE_BUSY_RX;
            hspi->ErrorCode = HAL_SPI_ERROR_NONE;
            ticks           = HAL_GetTick();
            tiApiStatus     = Spi_Hal_TransferPolling(&(hspi->TiInstance), NULL_PTR, (void *)pData, Size);

            if (SPI_HAL_ERROR_NONE != tiApiStatus)
            {
                status          = HAL_ERROR;
                hspi->ErrorCode = HAL_SPI_ERROR_FLAG;
            }
            else
            {
                do
                {
                    tiApiStatus = Spi_Hal_TransferContinuePolling(&(hspi->TiInstance), &spiRxStatus);
                } while (!spiRxStatus.IsTransferComplete && (SPI_HAL_ERROR_NONE == tiApiStatus) &&
                         ((HAL_GetTick() - ticks) < Timeout));

                if ((HAL_GetTick() - ticks) >= Timeout)
                {
                    status          = HAL_TIMEOUT;
                    hspi->ErrorCode = HAL_SPI_ERROR_FLAG;
                }
                else if (SPI_HAL_ERROR_NONE != tiApiStatus)
                {
                    status          = HAL_ERROR;
                    hspi->ErrorCode = HAL_SPI_ERROR_FLAG;
                }
            }

            hspi->State = HAL_SPI_STATE_READY;
            __HAL_UNLOCK(hspi);
        }
    }

    return status;
}

HAL_StatusTypeDef HAL_SPI_TransmitReceive(SPI_HandleTypeDef *hspi, const uint8_t *pTxData, uint8_t *pRxData,
                                          uint16_t Size, uint32_t Timeout)
{
    Spi_Hal_TransferStatusType spiTxRxStatus;
    HAL_StatusTypeDef          status;
    sint32                     tiApiStatus;
    uint32_t                   ticks;

    status = HAL_OK;
    if (NULL_PTR == hspi || NULL_PTR == pTxData || NULL_PTR == pRxData || 0 == Size)
    {
        status = HAL_ERROR;
    }
    else
    {
        if (HAL_SPI_STATE_READY != hspi->State)
        {
            status = HAL_BUSY;
        }
        else
        {
            __HAL_LOCK(hspi);

            hspi->State     = HAL_SPI_STATE_BUSY_TX_RX;
            hspi->ErrorCode = HAL_SPI_ERROR_NONE;
            ticks           = HAL_GetTick();
            tiApiStatus     = Spi_Hal_TransferPolling(&(hspi->TiInstance), (void *)pTxData, (void *)pRxData, Size);

            if (SPI_HAL_ERROR_NONE != tiApiStatus)
            {
                status          = HAL_ERROR;
                hspi->ErrorCode = HAL_SPI_ERROR_FLAG;
            }
            else
            {
                do
                {
                    tiApiStatus = Spi_Hal_TransferContinuePolling(&(hspi->TiInstance), &spiTxRxStatus);
                } while (!spiTxRxStatus.IsTransferComplete && (SPI_HAL_ERROR_NONE == tiApiStatus) &&
                         ((HAL_GetTick() - ticks) < Timeout));

                if ((HAL_GetTick() - ticks) >= Timeout)
                {
                    status          = HAL_TIMEOUT;
                    hspi->ErrorCode = HAL_SPI_ERROR_FLAG;
                }
                else if (SPI_HAL_ERROR_NONE != tiApiStatus)
                {
                    status          = HAL_ERROR;
                    hspi->ErrorCode = HAL_SPI_ERROR_FLAG;
                }
            }

            hspi->State = HAL_SPI_STATE_READY;
            __HAL_UNLOCK(hspi);
        }
    }

    return status;
}

HAL_StatusTypeDef HAL_SPI_Transmit_IT(SPI_HandleTypeDef *hspi, const uint8_t *pData, uint16_t Size)
{
    HAL_StatusTypeDef status;
    sint32            tiApiStatus;
    status = HAL_OK;
    if (NULL_PTR == hspi || NULL_PTR == pData || 0 == Size)
    {
        status = HAL_ERROR;
    }
    else
    {
        __HAL_LOCK(hspi);
        hspi->State     = HAL_SPI_STATE_BUSY_TX;
        hspi->ErrorCode = HAL_SPI_ERROR_NONE;
        tiApiStatus     = Spi_Hal_TransferInterrupt(&(hspi->TiInstance), (void *)pData, (void *)NULL_PTR, Size);
        if (SPI_HAL_ERROR_NONE != tiApiStatus)
        {
            status = HAL_ERROR;
        }
        __HAL_UNLOCK(hspi);
    }
    return status;
}

HAL_StatusTypeDef HAL_SPI_Receive_IT(SPI_HandleTypeDef *hspi, uint8_t *pData, uint16_t Size)
{
    HAL_StatusTypeDef status;
    sint32            tiApiStatus;
    status = HAL_OK;
    if (NULL_PTR == hspi || NULL_PTR == pData || 0 == Size)
    {
        status = HAL_ERROR;
    }
    else
    {
        __HAL_LOCK(hspi);
        hspi->State     = HAL_SPI_STATE_BUSY_RX;
        hspi->ErrorCode = HAL_SPI_ERROR_NONE;
        tiApiStatus     = Spi_Hal_TransferInterrupt(&(hspi->TiInstance), (void *)NULL_PTR, (void *)pData, Size);
        if (SPI_HAL_ERROR_NONE != tiApiStatus)
        {
            status = HAL_ERROR;
        }
        __HAL_UNLOCK(hspi);
    }
    return status;
}

HAL_StatusTypeDef HAL_SPI_TransmitReceive_IT(SPI_HandleTypeDef *hspi, const uint8_t *pTxData, uint8_t *pRxData,
                                             uint16_t Size)
{
    HAL_StatusTypeDef status;
    sint32            tiApiStatus;
    status = HAL_OK;
    if (NULL_PTR == hspi || NULL_PTR == pTxData || NULL_PTR == pRxData || 0 == Size)
    {
        status = HAL_ERROR;
    }
    else
    {
        __HAL_LOCK(hspi);
        hspi->State     = HAL_SPI_STATE_BUSY_TX_RX;
        hspi->ErrorCode = HAL_SPI_ERROR_NONE;
        tiApiStatus     = Spi_Hal_TransferInterrupt(&(hspi->TiInstance), (void *)pTxData, (void *)pRxData, Size);
        if (SPI_HAL_ERROR_NONE != tiApiStatus)
        {
            status = HAL_ERROR;
        }
        __HAL_UNLOCK(hspi);
    }
    return status;
}

#if (USE_HAL_SPI_REGISTER_CALLBACKS == 1U)
/**
 * @brief  Register a User SPI Callback
 *         To be used instead of the weak predefined callback
 * @param  hspi Pointer to a SPI_HandleTypeDef structure that contains
 *                the configuration information for the specified SPI.
 * @param  CallbackID ID of the callback to be registered
 * @param  pCallback pointer to the Callback function
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_SPI_RegisterCallback(SPI_HandleTypeDef *hspi, HAL_SPI_CallbackIDTypeDef CallbackID,
                                           pSPI_CallbackTypeDef pCallback)
{
    HAL_StatusTypeDef status;

    status = HAL_OK;
    if (pCallback == NULL)
    {
        /* Update the error code */
        hspi->ErrorCode |= HAL_SPI_ERROR_INVALID_CALLBACK;

        return HAL_ERROR;
    }
    /* Process locked */
    __HAL_LOCK(hspi);

    if (HAL_SPI_STATE_READY == hspi->State)
    {
        switch (CallbackID)
        {
            case HAL_SPI_TX_COMPLETE_CB_ID:
                hspi->TxCpltCallback = pCallback;
                break;

            case HAL_SPI_RX_COMPLETE_CB_ID:
                hspi->RxCpltCallback = pCallback;
                break;

            case HAL_SPI_TX_RX_COMPLETE_CB_ID:
                hspi->TxRxCpltCallback = pCallback;
                break;

            case HAL_SPI_ERROR_CB_ID:
                hspi->ErrorCallback = pCallback;
                break;

            case HAL_SPI_ABORT_CB_ID:
                hspi->AbortCpltCallback = pCallback;
                break;

            case HAL_SPI_MSPINIT_CB_ID:
                hspi->MspInitCallback = pCallback;
                break;

            case HAL_SPI_MSPDEINIT_CB_ID:
                hspi->MspDeInitCallback = pCallback;
                break;

            default:
                /* Update the error code */
                SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_INVALID_CALLBACK);

                /* Return error status */
                status = HAL_ERROR;
                break;
        }
    }
    else if (HAL_SPI_STATE_RESET == hspi->State)
    {
        switch (CallbackID)
        {
            case HAL_SPI_MSPINIT_CB_ID:
                hspi->MspInitCallback = pCallback;
                break;

            case HAL_SPI_MSPDEINIT_CB_ID:
                hspi->MspDeInitCallback = pCallback;
                break;

            default:
                /* Update the error code */
                SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_INVALID_CALLBACK);

                /* Return error status */
                status = HAL_ERROR;
                break;
        }
    }
    else
    {
        /* Update the error code */
        SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_INVALID_CALLBACK);

        /* Return error status */
        status = HAL_ERROR;
    }

    /* Release Lock */
    __HAL_UNLOCK(hspi);
    return status;
}

/**
 * @brief  Unregister an SPI Callback
 *         SPI callback is redirected to the weak predefined callback
 * @param  hspi Pointer to a SPI_HandleTypeDef structure that contains
 *                the configuration information for the specified SPI.
 * @param  CallbackID ID of the callback to be unregistered
 * @retval HAL status
 */
HAL_StatusTypeDef HAL_SPI_UnRegisterCallback(SPI_HandleTypeDef *hspi, HAL_SPI_CallbackIDTypeDef CallbackID)
{
    HAL_StatusTypeDef status = HAL_OK;

    /* Process locked */
    __HAL_LOCK(hspi);

    if (HAL_SPI_STATE_READY == hspi->State)
    {
        switch (CallbackID)
        {
            case HAL_SPI_TX_COMPLETE_CB_ID:
                hspi->TxCpltCallback = HAL_SPI_TxCpltCallback; /* Legacy weak TxCpltCallback       */
                break;

            case HAL_SPI_RX_COMPLETE_CB_ID:
                hspi->RxCpltCallback = HAL_SPI_RxCpltCallback; /* Legacy weak RxCpltCallback       */
                break;

            case HAL_SPI_TX_RX_COMPLETE_CB_ID:
                hspi->TxRxCpltCallback = HAL_SPI_TxRxCpltCallback; /* Legacy weak TxRxCpltCallback     */
                break;

            case HAL_SPI_ERROR_CB_ID:
                hspi->ErrorCallback = HAL_SPI_ErrorCallback; /* Legacy weak ErrorCallback        */
                break;

            case HAL_SPI_ABORT_CB_ID:
                hspi->AbortCpltCallback = HAL_SPI_AbortCpltCallback; /* Legacy weak AbortCpltCallback    */
                break;

            case HAL_SPI_MSPINIT_CB_ID:
                hspi->MspInitCallback = HAL_SPI_MspInit; /* Legacy weak MspInit              */
                break;

            case HAL_SPI_MSPDEINIT_CB_ID:
                hspi->MspDeInitCallback = HAL_SPI_MspDeInit; /* Legacy weak MspDeInit            */
                break;

            default:
                /* Update the error code */
                SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_INVALID_CALLBACK);

                /* Return error status */
                status = HAL_ERROR;
                break;
        }
    }
    else if (HAL_SPI_STATE_RESET == hspi->State)
    {
        switch (CallbackID)
        {
            case HAL_SPI_MSPINIT_CB_ID:
                hspi->MspInitCallback = HAL_SPI_MspInit; /* Legacy weak MspInit              */
                break;

            case HAL_SPI_MSPDEINIT_CB_ID:
                hspi->MspDeInitCallback = HAL_SPI_MspDeInit; /* Legacy weak MspDeInit            */
                break;

            default:
                /* Update the error code */
                SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_INVALID_CALLBACK);

                /* Return error status */
                status = HAL_ERROR;
                break;
        }
    }
    else
    {
        /* Update the error code */
        SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_INVALID_CALLBACK);

        /* Return error status */
        status = HAL_ERROR;
    }

    /* Release Lock */
    __HAL_UNLOCK(hspi);
    return status;
}
#endif /* USE_HAL_SPI_REGISTER_CALLBACKS */

HAL_SPI_StateTypeDef HAL_SPI_GetState(const SPI_HandleTypeDef *hspi)
{
    /* Return SPI handle state */
    return hspi->State;
}

uint32_t HAL_SPI_GetError(const SPI_HandleTypeDef *hspi)
{
    /* Return SPI ErrorCode */
    return hspi->ErrorCode;
}

void HAL_SPI_IRQHandler(SPI_HandleTypeDef *hspi)
{
    Spi_Hal_InterruptHandler(&(hspi->TiInstance));
}

HAL_StatusTypeDef HAL_SPI_Abort(SPI_HandleTypeDef *hspi)
{
    return HAL_SPI_Abort_IT(hspi);
}

HAL_StatusTypeDef HAL_SPI_Abort_IT(SPI_HandleTypeDef *hspi)
{
    HAL_StatusTypeDef status;
    sint32            tiApiHandle;

    status = HAL_OK;
    if (NULL_PTR == hspi)
    {
        status = HAL_ERROR;
    }
    else
    {
        tiApiHandle = Spi_Hal_TransferAbort(&(hspi->TiInstance));

        if (SPI_HAL_ERROR_NONE != tiApiHandle)
        {
            status          = HAL_ERROR;
            hspi->ErrorCode = HAL_SPI_ERROR_ABORT;
        }
        else
        {
            hspi->ErrorCode = HAL_SPI_ERROR_NONE;
            /* As no DMA to be aborted, call directly user Abort complete callback */
#if (USE_HAL_SPI_REGISTER_CALLBACKS == 1U)
            hspi->AbortCpltCallback(hspi);
#else
            HAL_SPI_AbortCpltCallback(hspi);
#endif /* USE_HAL_SPI_REGISTER_CALLBACKS */
        }
        hspi->State = HAL_SPI_STATE_READY;
    }

    return status;
}

/**
 * @brief  Initialize the SPI MSP.
 * @param  hspi pointer to a SPI_HandleTypeDef structure that contains
 *               the configuration information for SPI module.
 * @retval None
 */
__weak void HAL_SPI_MspInit(SPI_HandleTypeDef *hspi)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(hspi);

    /* NOTE : This function should not be modified, when the callback is needed,
              the HAL_SPI_MspInit should be implemented in the user file
     */
}

/**
 * @brief  De-Initialize the SPI MSP.
 * @param  hspi pointer to a SPI_HandleTypeDef structure that contains
 *               the configuration information for SPI module.
 * @retval None
 */
__weak void HAL_SPI_MspDeInit(SPI_HandleTypeDef *hspi)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(hspi);

    /* NOTE : This function should not be modified, when the callback is needed,
              the HAL_SPI_MspDeInit should be implemented in the user file
     */
}

/**
 * @brief  Tx Transfer completed callback.
 * @param  hspi pointer to a SPI_HandleTypeDef structure that contains
 *               the configuration information for SPI module.
 * @retval None
 */
__weak void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(hspi);

    /* NOTE : This function should not be modified, when the callback is needed,
              the HAL_SPI_TxCpltCallback should be implemented in the user file
     */
}

/**
 * @brief  Rx Transfer completed callback.
 * @param  hspi pointer to a SPI_HandleTypeDef structure that contains
 *               the configuration information for SPI module.
 * @retval None
 */
__weak void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(hspi);

    /* NOTE : This function should not be modified, when the callback is needed,
              the HAL_SPI_RxCpltCallback should be implemented in the user file
     */
}

/**
 * @brief  Tx and Rx Transfer completed callback.
 * @param  hspi pointer to a SPI_HandleTypeDef structure that contains
 *               the configuration information for SPI module.
 * @retval None
 */
__weak void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(hspi);

    /* NOTE : This function should not be modified, when the callback is needed,
              the HAL_SPI_TxRxCpltCallback should be implemented in the user file
     */
}

/**
 * @brief  SPI error callback.
 * @param  hspi pointer to a SPI_HandleTypeDef structure that contains
 *               the configuration information for SPI module.
 * @retval None
 */
__weak void HAL_SPI_ErrorCallback(SPI_HandleTypeDef *hspi)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(hspi);

    /* NOTE : This function should not be modified, when the callback is needed,
              the HAL_SPI_ErrorCallback should be implemented in the user file
     */
    /* NOTE : The ErrorCode parameter in the hspi handle is updated by the SPI processes
              and user can use HAL_SPI_GetError() API to check the latest error occurred
     */
}

/**
 * @brief  SPI Abort Complete callback.
 * @param  hspi SPI handle.
 * @retval None
 */
__weak void HAL_SPI_AbortCpltCallback(SPI_HandleTypeDef *hspi)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(hspi);

    /* NOTE : This function should not be modified, when the callback is needed,
              the HAL_SPI_AbortCpltCallback can be implemented in the user file.
     */
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void Spi_Hal_TransferCompleteCallback(Spi_Hal_InstanceType *tiInstancePtr, void *userArgsPtr)
{
    SPI_HandleTypeDef   *hspi          = (SPI_HandleTypeDef *)userArgsPtr;
    HAL_SPI_StateTypeDef previousState = hspi->State;
    hspi->ErrorCode                    = tiInstancePtr->ErrorCodeMask;
    hspi->State                        = HAL_SPI_STATE_READY;

    if (HAL_SPI_STATE_BUSY_TX == previousState)
    {
        /* Call user Rx complete callback */
#if (USE_HAL_SPI_REGISTER_CALLBACKS == 1U)
        hspi->TxCpltCallback(hspi);
#else
        HAL_SPI_TxCpltCallback(hspi);
#endif /* USE_HAL_SPI_REGISTER_CALLBACKS */
    }
    else if (HAL_SPI_STATE_BUSY_RX == previousState)
    {
        /* Call user Rx complete callback */
#if (USE_HAL_SPI_REGISTER_CALLBACKS == 1U)
        hspi->RxCpltCallback(hspi);
#else
        HAL_SPI_RxCpltCallback(hspi);
#endif /* USE_HAL_SPI_REGISTER_CALLBACKS */
    }
    else if (HAL_SPI_STATE_BUSY_TX_RX == previousState)
    {
        /* Call user TxRx complete callback */
#if (USE_HAL_SPI_REGISTER_CALLBACKS == 1U)
        hspi->TxRxCpltCallback(hspi);
#else
        HAL_SPI_TxRxCpltCallback(hspi);
#endif /* USE_HAL_SPI_REGISTER_CALLBACKS */
    }
}

void Spi_Hal_ErrorCallback(Spi_Hal_InstanceType *tiInstancePtr, uint32 errorCodeMask, void *userArgsPtr)
{
    SPI_HandleTypeDef *hspi = (SPI_HandleTypeDef *)userArgsPtr;

    hspi->State = HAL_SPI_STATE_READY;
    /* Call user error callback */
#if (USE_HAL_SPI_REGISTER_CALLBACKS == 1U)
    hspi->ErrorCallback(hspi);
#else
    HAL_SPI_ErrorCallback(hspi);
#endif /* USE_HAL_SPI_REGISTER_CALLBACKS */
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
