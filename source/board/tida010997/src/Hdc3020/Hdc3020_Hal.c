/*
 * Copyright (c) 2026, Texas Instruments Incorporated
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

#include "Hdc3020_Hal.h"
#include "Hdc3020_Hal_Internal.h"
#include "Tida010997_Hal_Cfg.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/* Timeout value in milliseconds for I2C operations */
#define HDC3020_HAL_CFG_I2C_TIMEOUT_MS (100U)

/* Delay after soft reset in milliseconds */
#define HDC3020_HAL_CFG_RESET_DELAY_MS (5U)

/* Delay after exiting auto mode in milliseconds */
#define HDC3020_HAL_CFG_EXIT_AUTO_DELAY_MS (5U)

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static sint32 Hdc3020_SendCommand(uint16 command);
static sint32 Hdc3020_ReadData(uint8 *bufferPtr, uint32 sizeInBytes);

/* ========================================================================== */
/*                 Private Variable Declarations                              */
/* ========================================================================== */

/* Trigger-on-demand command lookup table [LPM] */
static const uint16 Hdc3020_TriggerCmdLut[HDC3020_HAL_LPM_MAX] = {
    0x2400U, /* LPM0 */
    0x240BU, /* LPM1 */
    0x2416U, /* LPM2 */
    0x24FFU  /* LPM3 */
};

/* Auto measurement command lookup table [Rate][LPM] */
static const uint16 Hdc3020_AutoCmdLut[HDC3020_HAL_RATE_MAX][HDC3020_HAL_LPM_MAX] = {
    {0x2032U, 0x2024U, 0x202FU, 0x20FFU}, /* 0.5Hz */
    {0x2130U, 0x2126U, 0x212DU, 0x21FFU}, /* 1Hz   */
    {0x2236U, 0x2220U, 0x222BU, 0x22FFU}, /* 2Hz   */
    {0x2334U, 0x2322U, 0x2329U, 0x23FFU}, /* 4Hz   */
    {0x2737U, 0x2721U, 0x272AU, 0x27FFU}  /* 10Hz  */
};

/* Conversion time lookup table in milliseconds [LPM] */
static const uint8 Hdc3020_ConversionTimeMs[HDC3020_HAL_LPM_MAX] = {
    13U, /* LPM0 */
    8U,  /* LPM1 */
    5U,  /* LPM2 */
    4U   /* LPM3 */
};

/* Global state for HDC3020 driver */
static struct
{
    Hdc3020_Hal_InitParamsType Config;
    volatile boolean           TransferComplete;
    volatile uint32            TransferErrorMask;
} Hdc3020_Hal_State;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

sint32 Hdc3020_Hal_Init(const Hdc3020_Hal_InitParamsType *paramsPtr)
{
    sint32 retVal = HDC3020_HAL_ERROR_NONE;

#if HDC3020_HAL_CFG_ERROR_CHECK == STD_ON
    if (paramsPtr == NULL_PTR)
    {
        retVal = HDC3020_HAL_ERROR_INVALID_PARAMS;
    }
    else if (paramsPtr->I2cInstancePtr == NULL_PTR)
    {
        retVal = HDC3020_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Parameters are valid */
    }
#endif /* HDC3020_HAL_CFG_ERROR_CHECK == STD_ON */

    if (retVal == HDC3020_HAL_ERROR_NONE)
    {
        Hdc3020_Hal_State.Config.Mode            = paramsPtr->Mode;
        Hdc3020_Hal_State.Config.LowPowerMode    = paramsPtr->LowPowerMode;
        Hdc3020_Hal_State.Config.MeasurementRate = paramsPtr->MeasurementRate;
        Hdc3020_Hal_State.Config.I2cInstancePtr  = paramsPtr->I2cInstancePtr;

        retVal = Hdc3020_Hal_Reset();

        if (retVal == HDC3020_HAL_ERROR_NONE)
        {
            /* Wait for reset to complete */
            Hdc3020_Hal_DelayMs(HDC3020_HAL_CFG_RESET_DELAY_MS);

            retVal = Hdc3020_Hal_SetMode(paramsPtr->Mode, paramsPtr->LowPowerMode, paramsPtr->MeasurementRate);
        }
    }

    return retVal;
}

sint32 Hdc3020_Hal_Reset(void)
{
    return Hdc3020_SendCommand(HDC3020_CMD_SOFT_RESET);
}

sint32 Hdc3020_Hal_SetMode(Hdc3020_Hal_MeasurementModeType mode, Hdc3020_Hal_LowPowerModeType lowPowerMode,
                           Hdc3020_Hal_MeasurementRateType rate)
{
    sint32 retVal = HDC3020_HAL_ERROR_NONE;

#if HDC3020_HAL_CFG_ERROR_CHECK == STD_ON
    if (lowPowerMode >= HDC3020_HAL_LPM_MAX)
    {
        retVal = HDC3020_HAL_ERROR_INVALID_PARAMS;
    }
    else if (rate >= HDC3020_HAL_RATE_MAX)
    {
        retVal = HDC3020_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Parameters are valid */
    }
#endif /* HDC3020_HAL_CFG_ERROR_CHECK == STD_ON */

    /* To avoid KW issue CXX.SUSPICIOUS_INDEX_CHECK */
    Hdc3020_Hal_MeasurementRateType rate_local         = rate;
    Hdc3020_Hal_LowPowerModeType    lowPowerMode_local = lowPowerMode;

    if (retVal == HDC3020_HAL_ERROR_NONE)
    {
        Hdc3020_Hal_State.Config.Mode         = mode;
        Hdc3020_Hal_State.Config.LowPowerMode = lowPowerMode_local;

        if (mode == HDC3020_HAL_MODE_AUTO_MEASUREMENT)
        {
            Hdc3020_Hal_State.Config.MeasurementRate = rate_local;
            retVal = Hdc3020_SendCommand(Hdc3020_AutoCmdLut[rate_local][lowPowerMode_local]);
        }
    }

    return retVal;
}

sint32 Hdc3020_Hal_TriggerMeasurement(Hdc3020_Hal_LowPowerModeType lowPowerMode)
{
    sint32 retVal = HDC3020_HAL_ERROR_NONE;

#if HDC3020_HAL_CFG_ERROR_CHECK == STD_ON
    if (lowPowerMode >= HDC3020_HAL_LPM_MAX)
    {
        retVal = HDC3020_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Parameters are valid */
    }
#endif /* HDC3020_HAL_CFG_ERROR_CHECK == STD_ON */

    /* If in auto mode, exit first */
    if ((retVal == HDC3020_HAL_ERROR_NONE) && (Hdc3020_Hal_State.Config.Mode == HDC3020_HAL_MODE_AUTO_MEASUREMENT))
    {
        retVal = Hdc3020_SendCommand(HDC3020_CMD_EXIT_AUTO_MODE);

        if (retVal == HDC3020_HAL_ERROR_NONE)
        {
            /* Wait for exit to complete */
            Hdc3020_Hal_DelayMs(HDC3020_HAL_CFG_EXIT_AUTO_DELAY_MS);

            Hdc3020_Hal_State.Config.Mode = HDC3020_HAL_MODE_TRIGGER_ON_DEMAND;
        }
    }

    if (retVal == HDC3020_HAL_ERROR_NONE)
    {
        retVal = Hdc3020_SendCommand(Hdc3020_TriggerCmdLut[lowPowerMode]);
    }

    return retVal;
}

sint32 Hdc3020_Hal_AwaitDataReady(void)
{
    Hdc3020_Hal_DelayMs(Hdc3020_ConversionTimeMs[Hdc3020_Hal_State.Config.LowPowerMode]);
    return HDC3020_HAL_ERROR_NONE;
}

sint32 Hdc3020_Hal_GetData(Hdc3020_Hal_DataType *dataPtr, Hdc3020_Hal_SensorType sensorType)
{
    uint8  rxBuffer[HDC3020_DATA_SIZE_BOTH_BYTES];
    sint32 retVal = HDC3020_HAL_ERROR_NONE;
    uint32 readSize;
    uint32 i;

#if HDC3020_HAL_CFG_ERROR_CHECK == STD_ON
    if (dataPtr == NULL_PTR)
    {
        retVal = HDC3020_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Parameters are valid */
    }
#endif /* HDC3020_HAL_CFG_ERROR_CHECK == STD_ON */

    if (retVal == HDC3020_HAL_ERROR_NONE)
    {
        dataPtr->HumidityRaw    = 0U;
        dataPtr->TemperatureRaw = 0U;
        dataPtr->IsValid        = FALSE;
    }

    /* If in on-demand mode, trigger measurement first */
    if ((retVal == HDC3020_HAL_ERROR_NONE) && (Hdc3020_Hal_State.Config.Mode == HDC3020_HAL_MODE_TRIGGER_ON_DEMAND))
    {
        retVal = Hdc3020_Hal_TriggerMeasurement(Hdc3020_Hal_State.Config.LowPowerMode);

        if (retVal == HDC3020_HAL_ERROR_NONE)
        {
            /* Wait for conversion to complete */
            Hdc3020_Hal_DelayMs(Hdc3020_ConversionTimeMs[Hdc3020_Hal_State.Config.LowPowerMode]);
        }
    }

    /* Send read command */
    if (retVal == HDC3020_HAL_ERROR_NONE)
    {
        if (sensorType == HDC3020_HAL_SENSOR_HUMIDITY)
        {
            retVal = Hdc3020_SendCommand(HDC3020_CMD_READ_RH_ONLY);
        }
        else
        {
            /* HW does not provide command to read only temperature */
            retVal = Hdc3020_SendCommand(HDC3020_CMD_READ_BOTH);
        }
    }

    /* Read the measurement data */
    if (retVal == HDC3020_HAL_ERROR_NONE)
    {
        /* Initial fill with dummy bytes */
        for (i = 0U; i < HDC3020_DATA_SIZE_BOTH_BYTES; i++)
        {
            rxBuffer[i] = 0x00U;
        }

        if (sensorType == HDC3020_HAL_SENSOR_HUMIDITY)
        {
            readSize = HDC3020_DATA_SIZE_SINGLE_BYTES;
        }
        else
        {
            readSize = HDC3020_DATA_SIZE_BOTH_BYTES;
        }

        retVal = Hdc3020_ReadData(rxBuffer, readSize);
    }

    /* Process data based on sensor type */
    if (retVal == HDC3020_HAL_ERROR_NONE)
    {
        if (sensorType == HDC3020_HAL_SENSOR_BOTH)
        {
            uint16 tempRaw;
            uint16 rhRaw;

#if HDC3020_HAL_CFG_CRC_CHECK == STD_ON
            uint8 tempData[2U];
            uint8 rhData[2U];

            /* Verify temperature CRC */
            tempData[0U] = rxBuffer[0U];
            tempData[1U] = rxBuffer[1U];
            if (Hdc3020_Hal_CalculateCrc(tempData, 2U) != rxBuffer[2U])
            {
                retVal = HDC3020_HAL_ERROR_CRC;
            }

            if (retVal == HDC3020_HAL_ERROR_NONE)
            {
                /* Verify humidity CRC */
                rhData[0U] = rxBuffer[3U];
                rhData[1U] = rxBuffer[4U];
                if (Hdc3020_Hal_CalculateCrc(rhData, 2U) != rxBuffer[5U])
                {
                    retVal = HDC3020_HAL_ERROR_CRC;
                }
            }
#endif /* HDC3020_HAL_CFG_CRC_CHECK == STD_ON */

            if (retVal == HDC3020_HAL_ERROR_NONE)
            {
                tempRaw = ((uint16)rxBuffer[0U] << 8U) | (uint16)rxBuffer[1U];
                rhRaw   = ((uint16)rxBuffer[3U] << 8U) | (uint16)rxBuffer[4U];

                if ((tempRaw == HDC3020_INVALID_TEMP_RAW) || (rhRaw == HDC3020_INVALID_RH_RAW))
                {
                    retVal = HDC3020_HAL_ERROR_INVALID_DATA;
                }
                else
                {
                    dataPtr->TemperatureRaw = tempRaw;
                    dataPtr->HumidityRaw    = rhRaw;
                    dataPtr->IsValid        = TRUE;
                }
            }
        }
        else if (sensorType == HDC3020_HAL_SENSOR_HUMIDITY)
        {
            uint16 rhRaw;

#if HDC3020_HAL_CFG_CRC_CHECK == STD_ON
            uint8 rhData[2U];

            /* Verify humidity CRC */
            rhData[0U] = rxBuffer[0U];
            rhData[1U] = rxBuffer[1U];
            if (Hdc3020_Hal_CalculateCrc(rhData, 2U) != rxBuffer[2U])
            {
                retVal = HDC3020_HAL_ERROR_CRC;
            }
#endif /* HDC3020_HAL_CFG_CRC_CHECK == STD_ON */

            if (retVal == HDC3020_HAL_ERROR_NONE)
            {
                rhRaw = ((uint16)rxBuffer[0U] << 8U) | (uint16)rxBuffer[1U];

                if (rhRaw == HDC3020_INVALID_RH_RAW)
                {
                    retVal = HDC3020_HAL_ERROR_INVALID_DATA;
                }
                else
                {
                    dataPtr->HumidityRaw = rhRaw;
                    dataPtr->IsValid     = TRUE;
                }
            }
        }
        else
        {
            /* TEMPERATURE only - read first 3 bytes from the both response */
            uint16 tempRaw;

#if HDC3020_HAL_CFG_CRC_CHECK == STD_ON
            uint8 tempData[2U];

            /* Verify temperature CRC */
            tempData[0U] = rxBuffer[0U];
            tempData[1U] = rxBuffer[1U];
            if (Hdc3020_Hal_CalculateCrc(tempData, 2U) != rxBuffer[2U])
            {
                retVal = HDC3020_HAL_ERROR_CRC;
            }
#endif /* HDC3020_HAL_CFG_CRC_CHECK == STD_ON */

            if (retVal == HDC3020_HAL_ERROR_NONE)
            {
                tempRaw = ((uint16)rxBuffer[0U] << 8U) | (uint16)rxBuffer[1U];

                if (tempRaw == HDC3020_INVALID_TEMP_RAW)
                {
                    retVal = HDC3020_HAL_ERROR_INVALID_DATA;
                }
                else
                {
                    dataPtr->TemperatureRaw = tempRaw;
                    dataPtr->IsValid        = TRUE;
                }
            }
        }
    }

    return retVal;
}

uint8 Hdc3020_Hal_CalculateCrc(const uint8 *dataPtr, uint8 length)
{
    uint8 crc = HDC3020_CRC_INIT;
    uint8 i;
    uint8 j;

#if HDC3020_HAL_CFG_ERROR_CHECK == STD_ON
    if (dataPtr == NULL_PTR)
    {
        /* Invalid parameter, return init value */
    }
    else
#endif /* HDC3020_HAL_CFG_ERROR_CHECK == STD_ON */
    {
        for (i = 0U; i < length; i++)
        {
            crc ^= dataPtr[i];
            for (j = 0U; j < 8U; j++)
            {
                if ((crc & 0x80U) != 0U)
                {
                    crc = (uint8)((crc << 1U) ^ HDC3020_CRC_POLYNOMIAL);
                }
                else
                {
                    crc = (uint8)(crc << 1U);
                }
            }
        }
    }

    return crc;
}

/* ========================================================================== */
/*                 Weak Default Implementations                               */
/* ========================================================================== */

__attribute__((weak)) sint32 Hdc3020_Hal_WaitForTransferComplete(uint32 timeoutMs)
{
    uint32 elapsed = 0U;
    sint32 retVal  = HDC3020_HAL_ERROR_NONE;

    while (Hdc3020_Hal_State.TransferComplete == FALSE)
    {
        Hdc3020_Hal_DelayMs(1U);
        elapsed++;
        if (elapsed >= timeoutMs)
        {
            retVal = HDC3020_HAL_ERROR_I2C;
            break;
        }
    }

    if (Hdc3020_Hal_State.TransferErrorMask != 0U)
    {
        retVal = HDC3020_HAL_ERROR_I2C;
    }

    return retVal;
}

__attribute__((weak)) void Hdc3020_Hal_SignalTransferComplete(uint32 errorMask)
{
    Hdc3020_Hal_State.TransferErrorMask = errorMask;
    Hdc3020_Hal_State.TransferComplete  = TRUE;
}

__attribute__((weak)) void Hdc3020_Hal_DelayMs(uint32 delayMs)
{
    TIDA010997_HAL_CFG_DELAY_MS(delayMs);
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static sint32 Hdc3020_SendCommand(uint16 command)
{
    I2c_Hal_ControllerTransactionType transaction;
    uint8                             cmdBuffer[HDC3020_CMD_SIZE_BYTES];
    sint32                            i2cStatus;
    sint32                            retVal;

    /* Prepare command buffer (MSB first) */
    cmdBuffer[0U] = (uint8)((command >> 8U) & 0xFFU);
    cmdBuffer[1U] = (uint8)(command & 0xFFU);

    transaction.TargetAddress   = HDC3020_HAL_CFG_DEFAULT_I2C_ADDRESS;
    transaction.AddressingMode  = I2C_HAL_ADDRESSING_MODE_7BIT;
    transaction.TransferOptions = I2C_HAL_TRANSFER_OPTION_CONTROLLER_TX_DEFAULT;
    transaction.BufferPtr       = cmdBuffer;
    transaction.SizeInBytes     = HDC3020_CMD_SIZE_BYTES;

    Hdc3020_Hal_State.TransferComplete  = FALSE;
    Hdc3020_Hal_State.TransferErrorMask = 0U;

    /* I2C write using interrupt mode */
    i2cStatus = I2c_Hal_ControllerTransferInterrupt(Hdc3020_Hal_State.Config.I2cInstancePtr, &transaction);

    if (i2cStatus != I2C_HAL_ERROR_NONE)
    {
        retVal = HDC3020_HAL_ERROR_I2C;
    }
    else
    {
        retVal = Hdc3020_Hal_WaitForTransferComplete(HDC3020_HAL_CFG_I2C_TIMEOUT_MS);
    }

    return retVal;
}

static sint32 Hdc3020_ReadData(uint8 *bufferPtr, uint32 sizeInBytes)
{
    I2c_Hal_ControllerTransactionType transaction;
    sint32                            i2cStatus;
    sint32                            retVal;

    transaction.TargetAddress   = HDC3020_HAL_CFG_DEFAULT_I2C_ADDRESS;
    transaction.AddressingMode  = I2C_HAL_ADDRESSING_MODE_7BIT;
    transaction.TransferOptions = I2C_HAL_TRANSFER_OPTION_CONTROLLER_RX_DEFAULT;
    transaction.BufferPtr       = bufferPtr;
    transaction.SizeInBytes     = sizeInBytes;

    Hdc3020_Hal_State.TransferComplete  = FALSE;
    Hdc3020_Hal_State.TransferErrorMask = 0U;

    /* I2C read using interrupt mode */
    i2cStatus = I2c_Hal_ControllerTransferInterrupt(Hdc3020_Hal_State.Config.I2cInstancePtr, &transaction);

    if (i2cStatus != I2C_HAL_ERROR_NONE)
    {
        retVal = HDC3020_HAL_ERROR_I2C;
    }
    else
    {
        retVal = Hdc3020_Hal_WaitForTransferComplete(HDC3020_HAL_CFG_I2C_TIMEOUT_MS);
    }

    return retVal;
}
