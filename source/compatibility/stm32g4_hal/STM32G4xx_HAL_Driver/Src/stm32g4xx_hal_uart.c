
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

#include "stm32g4xx_hal_uart.h"
#include "Uart_Hal.h"
#include "stm32g4xx_hal.h"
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

static inline DL_UNICOMM_Inst_Regs *TI_HAL_StmInstanceToTIInstanceMap(USART_TypeDef Instance);
static inline Uart_Hal_DataSizeType TI_HAL_MapWordLength(uint32_t stmWordLength);
static inline Uart_Hal_ParityType   TI_HAL_MapParity(uint32_t stmParityType);
static inline Uart_Hal_StopBitsType TI_HAL_MapStopBits(uint32_t stmStopBits);
#if (USE_HAL_UART_REGISTER_CALLBACKS == 1)
static void UART_InitCallbacksToDefault(UART_HandleTypeDef *huart);
#endif /* USE_HAL_UART_REGISTER_CALLBACKS */

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

HAL_StatusTypeDef HAL_UART_Init(UART_HandleTypeDef *huart)
{
    HAL_StatusTypeDef       status;
    DL_UNICOMM_Inst_Regs   *tiInstance;
    Uart_Hal_InitParamsType initParam;
    sint32                  tiApiStatus;

    status = HAL_OK;
    /* Check the UART handle allocation */
    if (huart == NULL)
    {
        status = HAL_ERROR;
    }
    else
    {
        if (huart->gState == HAL_UART_STATE_RESET)
        {
            /* Allocate lock resource and initialize it */
            huart->Lock = HAL_UNLOCKED;

#if (USE_HAL_UART_REGISTER_CALLBACKS == 1)
            UART_InitCallbacksToDefault(huart);

            if (huart->MspInitCallback == NULL)
            {
                huart->MspInitCallback = HAL_UART_MspInit;
            }

            /* Init the low level hardware */
            huart->MspInitCallback(huart);
#else
            /* Init the low level hardware : GPIO, CLOCK */
            HAL_UART_MspInit(huart);
#endif /* (USE_HAL_UART_REGISTER_CALLBACKS) */
        }

        ASSERT(IS_UART_INSTANCE(huart->Instance));
        ASSERT(IS_UART_BAUDRATE(huart->Init.BaudRate));
        ASSERT(IS_UART_WORD_LENGTH(huart->Init.WordLength));
        ASSERT(IS_UART_STOPBITS(huart->Init.StopBits));
        ASSERT(IS_UART_PARITY(huart->Init.Parity));
        ASSERT(IS_UART_MODE(huart->Init.Mode));
        ASSERT(IS_UART_OVERSAMPLING(huart->Init.OverSampling));
        ASSERT(IS_UART_ONE_BIT_SAMPLE(huart->Init.OneBitSampling));

        huart->gState  = HAL_UART_STATE_BUSY;
        huart->RxState = HAL_UART_STATE_BUSY;

        tiInstance = TI_HAL_StmInstanceToTIInstanceMap(huart->Instance);

        /* configure UART */
        Uart_Hal_InitParamsSetDefault(&initParam);
        initParam.HwRegsPtr    = (void *)tiInstance;
        initParam.UserArgsPtr  = (void *)huart;
        initParam.BaudRateBps  = huart->Init.BaudRate;
        initParam.WordLength   = TI_HAL_MapWordLength(huart->Init.WordLength);
        initParam.StopBits     = TI_HAL_MapStopBits(huart->Init.StopBits);
        initParam.Parity       = TI_HAL_MapParity(huart->Init.Parity);
        // Update default with user config (UNICOMM_CLK = MCLK / 2)
        initParam.InputClockHz = Arch_CpuCfg_GetFreqHz() / 2U;

        /*TODO: configure oversampling and ONE_BIT_SAMPLE*/

        tiApiStatus = Uart_Hal_Init(&(huart->TiUartInstanceHandle), &initParam);
        if (UART_HAL_ERROR_NONE != tiApiStatus)
        {
            status         = HAL_ERROR;
            huart->RxState = HAL_UART_STATE_RESET;
            huart->gState  = HAL_UART_STATE_RESET;
        }
        else
        {
            huart->RxState = HAL_UART_STATE_READY;
            huart->gState  = HAL_UART_STATE_READY;
        }
        __HAL_UNLOCK(huart);
    }

    return status;
}

HAL_StatusTypeDef HAL_UART_DeInit(UART_HandleTypeDef *huart)
{
    /* Check the UART handle allocation */
    if (huart == NULL)
    {
        return HAL_ERROR;
    }

    /* Check the parameters */
    ASSERT((IS_UART_INSTANCE(huart->Instance)));

    huart->gState = HAL_UART_STATE_BUSY;

#if (USE_HAL_UART_REGISTER_CALLBACKS == 1)
    if (huart->MspDeInitCallback == NULL)
    {
        huart->MspDeInitCallback = HAL_UART_MspDeInit;
    }
    /* DeInit the low level hardware */
    huart->MspDeInitCallback(huart);
#else
    /* DeInit the low level hardware */
    HAL_UART_MspDeInit(huart);
#endif /* (USE_HAL_UART_REGISTER_CALLBACKS) */

    Uart_Hal_DeInit(&(huart->TiUartInstanceHandle));
    huart->gState  = HAL_UART_STATE_RESET;
    huart->RxState = HAL_UART_STATE_RESET;

    __HAL_UNLOCK(huart);

    return HAL_OK;
}

HAL_StatusTypeDef HAL_UART_Transmit(UART_HandleTypeDef *huart, const uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
    HAL_StatusTypeDef     status;
    uint32_t              tickstart;
    bool                  isDone;
    sint32                tiApiStatus;
    Uart_Hal_TxStatusType txCpltStatus;

    status = HAL_OK;

    if (huart->gState == HAL_UART_STATE_READY)
    {
        if ((pData == NULL) || (Size == 0U))
        {
            status = HAL_ERROR;
        }
        else
        {
            huart->ErrorCode = HAL_UART_ERROR_NONE;
            huart->gState    = HAL_UART_STATE_BUSY_TX;

            tiApiStatus = Uart_Hal_TxPolling(&(huart->TiUartInstanceHandle), (uint8 *)pData, Size);

            if (UART_HAL_ERROR_NONE == tiApiStatus)
            {
                tickstart = HAL_GetTick();
                isDone    = false;
                do
                {
                    if ((HAL_GetTick() - tickstart) > Timeout)
                    {
                        status = HAL_TIMEOUT;
                        isDone = true;
                    }
                    else
                    {
                        tiApiStatus = Uart_Hal_TxContinuePolling(&(huart->TiUartInstanceHandle), &txCpltStatus);
                        if (UART_HAL_ERROR_NONE == tiApiStatus)
                        {
                            isDone = txCpltStatus.IsTxComplete;
                        }
                        else
                        {
                            status = HAL_ERROR;
                            isDone = true;
                        }
                    }
                } while (isDone == false);
            }
            else
            {
                status = HAL_ERROR;
            }

            huart->gState = HAL_UART_STATE_READY;
        }
    }
    else
    {
        status = HAL_BUSY;
    }

    return status;
}

HAL_StatusTypeDef HAL_UART_Receive(UART_HandleTypeDef *huart, uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
    HAL_StatusTypeDef     status;
    uint32_t              tickstart;
    bool                  isDone;
    sint32                tiApiStatus;
    Uart_Hal_RxStatusType rxCpltStatus;

    status = HAL_OK;

    if (huart->RxState == HAL_UART_STATE_READY)
    {
        if ((pData == NULL) || (Size == 0U))
        {
            status = HAL_ERROR;
        }
        else
        {
            huart->ErrorCode = HAL_UART_ERROR_NONE;
            huart->RxState   = HAL_UART_STATE_BUSY_RX;

            tickstart   = HAL_GetTick();
            tiApiStatus = Uart_Hal_RxPolling(&(huart->TiUartInstanceHandle), pData, Size);
            if (UART_HAL_ERROR_NONE != tiApiStatus)
            {
                status = HAL_ERROR;
            }
            else
            {
                isDone = false;
                do
                {
                    if ((HAL_GetTick() - tickstart) > Timeout)
                    {
                        status = HAL_TIMEOUT;
                        isDone = true;
                    }
                    else
                    {
                        tiApiStatus = Uart_Hal_RxContinuePolling(&(huart->TiUartInstanceHandle), &rxCpltStatus);
                        if (UART_HAL_ERROR_NONE == tiApiStatus)
                        {
                            huart->ErrorCode = rxCpltStatus.ErrorCodeMask;
                            isDone           = rxCpltStatus.IsRxComplete;
                        }
                        else
                        {
                            status = HAL_ERROR;
                            isDone = true;
                        }
                    }
                } while (isDone == false);
            }

            huart->RxState = HAL_UART_STATE_READY;
        }
    }
    else
    {
        status = HAL_BUSY;
    }

    return status;
}

HAL_StatusTypeDef HAL_UART_Transmit_IT(UART_HandleTypeDef *huart, const uint8_t *pData, uint16_t Size)
{
    HAL_StatusTypeDef status;
    sint32            tiApiStatus;

    status = HAL_OK;

    if (huart->gState == HAL_UART_STATE_READY)
    {
        if ((pData == NULL) || (Size == 0U))
        {
            status = HAL_ERROR;
        }
        else
        {
            huart->ErrorCode = HAL_UART_ERROR_NONE;
            huart->gState    = HAL_UART_STATE_BUSY_TX;

            tiApiStatus = Uart_Hal_TxInterrupt(&(huart->TiUartInstanceHandle), (uint8 *)pData, Size);
            if (UART_HAL_ERROR_NONE != tiApiStatus)
            {
                status = HAL_ERROR;
            }
        }
    }
    else
    {
        status = HAL_BUSY;
    }

    return status;
}

HAL_StatusTypeDef HAL_UART_Receive_IT(UART_HandleTypeDef *huart, uint8_t *pData, uint16_t Size)
{
    HAL_StatusTypeDef status;
    sint32            tiApiStatus;

    status = HAL_OK;

    if (huart->RxState == HAL_UART_STATE_READY)
    {
        if ((pData == NULL) || (Size == 0U))
        {
            status = HAL_ERROR;
        }
        else
        {
            huart->ErrorCode = HAL_UART_ERROR_NONE;
            huart->RxState   = HAL_UART_STATE_BUSY_RX;

            tiApiStatus = Uart_Hal_RxInterrupt(&(huart->TiUartInstanceHandle), pData, Size);
            if (UART_HAL_ERROR_NONE != tiApiStatus)
            {
                status = HAL_ERROR;
            }
        }
    }
    else
    {
        status = HAL_BUSY;
    }

    return status;
}

#if (USE_HAL_UART_REGISTER_CALLBACKS == 1)

HAL_StatusTypeDef HAL_UART_RegisterCallback(UART_HandleTypeDef *huart, HAL_UART_CallbackIDTypeDef CallbackID,
                                            pUART_CallbackTypeDef pCallback)
{
    HAL_StatusTypeDef status = HAL_OK;

    if (pCallback == NULL)
    {
        huart->ErrorCode |= HAL_UART_ERROR_INVALID_CALLBACK;

        return HAL_ERROR;
    }

    if (huart->gState == HAL_UART_STATE_READY)
    {
        switch (CallbackID)
        {
            case HAL_UART_TX_COMPLETE_CB_ID:
                huart->TxCpltCallback = pCallback;
                break;

            case HAL_UART_RX_COMPLETE_CB_ID:
                huart->RxCpltCallback = pCallback;
                break;

            case HAL_UART_ERROR_CB_ID:
                huart->ErrorCallback = pCallback;
                break;

            case HAL_UART_ABORT_COMPLETE_CB_ID:
                huart->AbortCpltCallback = pCallback;
                break;

            case HAL_UART_ABORT_TRANSMIT_COMPLETE_CB_ID:
                huart->AbortTransmitCpltCallback = pCallback;
                break;

            case HAL_UART_ABORT_RECEIVE_COMPLETE_CB_ID:
                huart->AbortReceiveCpltCallback = pCallback;
                break;

            case HAL_UART_MSPINIT_CB_ID:
                huart->MspInitCallback = pCallback;
                break;

            case HAL_UART_MSPDEINIT_CB_ID:
                huart->MspDeInitCallback = pCallback;
                break;

            default:
                huart->ErrorCode |= HAL_UART_ERROR_INVALID_CALLBACK;

                status = HAL_ERROR;
                break;
        }
    }
    else if (huart->gState == HAL_UART_STATE_RESET)
    {
        switch (CallbackID)
        {
            case HAL_UART_MSPINIT_CB_ID:
                huart->MspInitCallback = pCallback;
                break;

            case HAL_UART_MSPDEINIT_CB_ID:
                huart->MspDeInitCallback = pCallback;
                break;

            default:
                huart->ErrorCode |= HAL_UART_ERROR_INVALID_CALLBACK;

                status = HAL_ERROR;
                break;
        }
    }
    else
    {
        huart->ErrorCode |= HAL_UART_ERROR_INVALID_CALLBACK;

        status = HAL_ERROR;
    }

    return status;
}

HAL_StatusTypeDef HAL_UART_UnRegisterCallback(UART_HandleTypeDef *huart, HAL_UART_CallbackIDTypeDef CallbackID)
{
    HAL_StatusTypeDef status = HAL_OK;

    if (HAL_UART_STATE_READY == huart->gState)
    {
        switch (CallbackID)
        {
            case HAL_UART_TX_COMPLETE_CB_ID:
                huart->TxCpltCallback = HAL_UART_TxCpltCallback; /* Legacy weak TxCpltCallback         */
                break;

            case HAL_UART_RX_COMPLETE_CB_ID:
                huart->RxCpltCallback = HAL_UART_RxCpltCallback; /* Legacy weak RxCpltCallback         */
                break;

            case HAL_UART_ERROR_CB_ID:
                huart->ErrorCallback = HAL_UART_ErrorCallback; /* Legacy weak ErrorCallback          */
                break;

            case HAL_UART_ABORT_COMPLETE_CB_ID:
                huart->AbortCpltCallback = HAL_UART_AbortCpltCallback; /* Legacy weak AbortCpltCallback      */
                break;

            case HAL_UART_ABORT_TRANSMIT_COMPLETE_CB_ID:
                huart->AbortTransmitCpltCallback = HAL_UART_AbortTransmitCpltCallback; /* Legacy weak
                                                                                          AbortTransmitCpltCallback */
                break;

            case HAL_UART_ABORT_RECEIVE_COMPLETE_CB_ID:
                huart->AbortReceiveCpltCallback = HAL_UART_AbortReceiveCpltCallback; /* Legacy weak
                                                                                        AbortReceiveCpltCallback */
                break;

            case HAL_UART_MSPINIT_CB_ID:
                huart->MspInitCallback = HAL_UART_MspInit; /* Legacy weak MspInitCallback        */
                break;

            case HAL_UART_MSPDEINIT_CB_ID:
                huart->MspDeInitCallback = HAL_UART_MspDeInit; /* Legacy weak MspDeInitCallback      */
                break;

            default:
                huart->ErrorCode |= HAL_UART_ERROR_INVALID_CALLBACK;

                status = HAL_ERROR;
                break;
        }
    }
    else if (HAL_UART_STATE_RESET == huart->gState)
    {
        switch (CallbackID)
        {
            case HAL_UART_MSPINIT_CB_ID:
                huart->MspInitCallback = HAL_UART_MspInit;
                break;

            case HAL_UART_MSPDEINIT_CB_ID:
                huart->MspDeInitCallback = HAL_UART_MspDeInit;
                break;

            default:
                huart->ErrorCode |= HAL_UART_ERROR_INVALID_CALLBACK;

                status = HAL_ERROR;
                break;
        }
    }
    else
    {
        huart->ErrorCode |= HAL_UART_ERROR_INVALID_CALLBACK;

        status = HAL_ERROR;
    }

    return status;
}

#endif /* USE_HAL_UART_REGISTER_CALLBACKS */

HAL_StatusTypeDef HAL_UART_Abort(UART_HandleTypeDef *huart)
{
    HAL_StatusTypeDef status;

    status  = HAL_UART_AbortTransmit(huart);
    status |= HAL_UART_AbortReceive(huart);

    return status;
}

HAL_StatusTypeDef HAL_UART_AbortTransmit(UART_HandleTypeDef *huart)
{
    HAL_StatusTypeDef status;
    sint32            tiApiStatus;

    tiApiStatus = Uart_Hal_TxAbort(&(huart->TiUartInstanceHandle));

    if (UART_HAL_ERROR_NONE == tiApiStatus)
    {
        huart->gState = HAL_UART_STATE_READY;
        status        = HAL_OK;
    }
    else
    {
        status = HAL_ERROR;
    }

    return status;
}

HAL_StatusTypeDef HAL_UART_AbortReceive(UART_HandleTypeDef *huart)
{
    HAL_StatusTypeDef status;
    sint32            tiApiStatus;

    tiApiStatus = Uart_Hal_RxAbort(&(huart->TiUartInstanceHandle));

    if (UART_HAL_ERROR_NONE == tiApiStatus)
    {
        huart->RxState = HAL_UART_STATE_READY;
        status         = HAL_OK;
    }
    else
    {
        status = HAL_ERROR;
    }

    return status;
}

HAL_StatusTypeDef HAL_UART_Abort_IT(UART_HandleTypeDef *huart)
{
    HAL_StatusTypeDef status;
    status  = HAL_UART_AbortTransmit_IT(huart);
    status |= HAL_UART_AbortReceive_IT(huart);

    return status;
}

HAL_StatusTypeDef HAL_UART_AbortTransmit_IT(UART_HandleTypeDef *huart)
{
    HAL_StatusTypeDef status;

    status = HAL_UART_AbortTransmit(huart);

    /* Call user Abort complete callback */
#if (USE_HAL_UART_REGISTER_CALLBACKS == 1)
    /* Call registered Abort Transmit Complete Callback */
    huart->AbortTransmitCpltCallback(huart);
#else
    /* Call legacy weak Abort Transmit Complete Callback */
    HAL_UART_AbortTransmitCpltCallback(huart);
#endif /* USE_HAL_UART_REGISTER_CALLBACKS */

    return status;
}

HAL_StatusTypeDef HAL_UART_AbortReceive_IT(UART_HandleTypeDef *huart)
{
    HAL_StatusTypeDef status;

    status = HAL_UART_AbortReceive(huart);

#if (USE_HAL_UART_REGISTER_CALLBACKS == 1)
    /* Call registered Abort Receive Complete Callback */
    huart->AbortReceiveCpltCallback(huart);
#else
    /* Call legacy weak Abort Receive Complete Callback */
    HAL_UART_AbortReceiveCpltCallback(huart);
#endif /* USE_HAL_UART_REGISTER_CALLBACKS */

    return status;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static inline DL_UNICOMM_Inst_Regs *TI_HAL_StmInstanceToTIInstanceMap(USART_TypeDef Instance)
{
    switch (Instance)
    {
        case USART1:
            return UC0_INST_PTR;

        case USART2:
            return UC1_INST_PTR;

        case USART3:
            return UC2_INST_PTR;

        case UART4:
            return UC3_INST_PTR;

        case UART5:
            return UC4_INST_PTR;

        default:
            return UC0_INST_PTR;
    }
}

static inline Uart_Hal_ParityType TI_HAL_MapParity(uint32_t stmParityType)
{
    switch (stmParityType)
    {
        case UART_PARITY_EVEN:
            return UART_HAL_PARITY_EVEN;

        case UART_PARITY_ODD:
            return UART_HAL_PARITY_ODD;

        case UART_PARITY_NONE:
        default:
            return UART_HAL_PARITY_NONE;
    }
}

static inline Uart_Hal_DataSizeType TI_HAL_MapWordLength(uint32_t stmWordLength)
{
    if (UART_WORDLENGTH_7B == stmWordLength)
    {
        return UART_HAL_DATASIZE_7_BITS;
    }
    else
    {
        return UART_HAL_DATASIZE_8_BITS;
    }
}

static inline Uart_Hal_StopBitsType TI_HAL_MapStopBits(uint32_t stmStopBits)
{
    if (UART_STOPBITS_2 == stmStopBits)
    {
        return UART_HAL_STOPBITS_TWO;
    }
    else
    {
        return UART_HAL_STOPBITS_ONE;
    }
}

#if (USE_HAL_UART_REGISTER_CALLBACKS == 1)
void UART_InitCallbacksToDefault(UART_HandleTypeDef *huart)
{
    /* Init the UART Callback settings */
    huart->TxCpltCallback            = HAL_UART_TxCpltCallback;            /* Legacy weak TxCpltCallback            */
    huart->RxCpltCallback            = HAL_UART_RxCpltCallback;            /* Legacy weak RxCpltCallback            */
    huart->ErrorCallback             = HAL_UART_ErrorCallback;             /* Legacy weak ErrorCallback             */
    huart->AbortCpltCallback         = HAL_UART_AbortCpltCallback;         /* Legacy weak AbortCpltCallback         */
    huart->AbortTransmitCpltCallback = HAL_UART_AbortTransmitCpltCallback; /* Legacy weak AbortTransmitCpltCallback */
    huart->AbortReceiveCpltCallback  = HAL_UART_AbortReceiveCpltCallback;  /* Legacy weak AbortReceiveCpltCallback  */
}
#endif /* USE_HAL_UART_REGISTER_CALLBACKS */

HAL_UART_StateTypeDef HAL_UART_GetState(const UART_HandleTypeDef *huart)
{
    uint32_t temp1;
    uint32_t temp2;
    temp1 = huart->gState;
    temp2 = huart->RxState;

    return (HAL_UART_StateTypeDef)(temp1 | temp2);
}

uint32_t HAL_UART_GetError(const UART_HandleTypeDef *huart)
{
    return huart->ErrorCode;
}

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void HAL_UART_IRQHandler(UART_HandleTypeDef *huart)
{
    Uart_Hal_InterruptHandler(&(huart->TiUartInstanceHandle));
}

void Uart_Hal_TxCompleteCallback(Uart_Hal_InstanceType *instancePtr, Uart_Hal_TxStatusType *statusPtr,
                                 void *userArgsPtr)
{
    UART_HandleTypeDef *stmUarthandler = (UART_HandleTypeDef *)userArgsPtr;
    stmUarthandler->gState             = HAL_UART_STATE_READY;
#if (USE_HAL_UART_REGISTER_CALLBACKS == 1)
    /*Call registered Tx complete callback*/
    stmUarthandler->TxCpltCallback(stmUarthandler);
#else
    /*Call legacy weak Tx complete callback*/
    HAL_UART_TxCpltCallback(stmUarthandler);
#endif /* USE_HAL_UART_REGISTER_CALLBACKS */
}

void Uart_Hal_RxCompleteCallback(Uart_Hal_InstanceType *instancePtr, Uart_Hal_RxStatusType *statusPtr,
                                 void *userArgsPtr)
{
    UART_HandleTypeDef *stmUarthandler = (UART_HandleTypeDef *)userArgsPtr;
    stmUarthandler->RxState            = HAL_UART_STATE_READY;
    stmUarthandler->ErrorCode          = statusPtr->ErrorCodeMask;
#if (USE_HAL_UART_REGISTER_CALLBACKS == 1)
    /*Call registered Rx complete callback*/
    stmUarthandler->RxCpltCallback(stmUarthandler);
#else
    /*Call legacy weak Rx complete callback*/
    HAL_UART_RxCpltCallback(stmUarthandler);
#endif /* USE_HAL_UART_REGISTER_CALLBACKS */
}

/**
 * @brief Initialize the UART MSP.
 * @param huart UART handle.
 * @retval None
 */
__weak void HAL_UART_MspInit(UART_HandleTypeDef *huart)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(huart);

    /* NOTE : This function should not be modified, when the callback is needed,
              the HAL_UART_MspInit can be implemented in the user file
     */
}

/**
 * @brief DeInitialize the UART MSP.
 * @param huart UART handle.
 * @retval None
 */
__weak void HAL_UART_MspDeInit(UART_HandleTypeDef *huart)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(huart);

    /* NOTE : This function should not be modified, when the callback is needed,
              the HAL_UART_MspDeInit can be implemented in the user file
     */
}

/**
 * @brief Tx Transfer completed callback.
 * @param huart UART handle.
 * @retval None
 */
__weak void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(huart);

    /* NOTE : This function should not be modified, when the callback is needed,
              the HAL_UART_TxCpltCallback can be implemented in the user file.
     */
}

/**
 * @brief  Rx Transfer completed callback.
 * @param  huart UART handle.
 * @retval None
 */
__weak void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(huart);

    /* NOTE : This function should not be modified, when the callback is needed,
              the HAL_UART_RxCpltCallback can be implemented in the user file.
     */
}

/**
 * @brief  UART error callback.
 * @param  huart UART handle.
 * @retval None
 */
__weak void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(huart);

    /* NOTE : This function should not be modified, when the callback is needed,
              the HAL_UART_ErrorCallback can be implemented in the user file.
     */
}

/**
 * @brief  UART Abort Complete callback.
 * @param  huart UART handle.
 * @retval None
 */
__weak void HAL_UART_AbortCpltCallback(UART_HandleTypeDef *huart)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(huart);

    /* NOTE : This function should not be modified, when the callback is needed,
              the HAL_UART_AbortCpltCallback can be implemented in the user file.
     */
}

/**
 * @brief  UART Abort Complete callback.
 * @param  huart UART handle.
 * @retval None
 */
__weak void HAL_UART_AbortTransmitCpltCallback(UART_HandleTypeDef *huart)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(huart);

    /* NOTE : This function should not be modified, when the callback is needed,
              the HAL_UART_AbortTransmitCpltCallback can be implemented in the user file.
     */
}

/**
 * @brief  UART Abort Receive Complete callback.
 * @param  huart UART handle.
 * @retval None
 */
__weak void HAL_UART_AbortReceiveCpltCallback(UART_HandleTypeDef *huart)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(huart);

    /* NOTE : This function should not be modified, when the callback is needed,
              the HAL_UART_AbortReceiveCpltCallback can be implemented in the user file.
     */
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
