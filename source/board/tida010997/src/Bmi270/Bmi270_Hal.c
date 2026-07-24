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

#include "Bmi270_Hal.h"
#include "Bmi270_Hal_Internal.h"
#include "Tida010997_Hal_Cfg.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/* Delay after soft reset in milliseconds */
#define BMI270_HAL_CFG_RESET_DELAY_MS (10U)

/* Delay after power configuration in milliseconds */
#define BMI270_HAL_CFG_POWER_CONF_DELAY_MS (1U)

/* Delay after SPI mode switch in milliseconds */
#define BMI270_HAL_CFG_SPI_SWITCH_DELAY_MS (10U)

/* Timeout for firmware update to reflect successfully in milliseconds */
#define BMI270_HAL_CFG_FW_UPDATE_STATUS_TIMEOUT_MS (20U)

/* Timeout value in milliseconds for SPI operations */
#define BMI270_HAL_CFG_SPI_TIMEOUT_MS (1000U)

/* Maximum buffer size in bytes for SPI transfers */
#define BMI270_HAL_CFG_MAX_BUFFER_SIZE_BYTES (30U)

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static sint32 Bmi270_ReadRegister(uint8 regAddr, uint8 *bufferPtr, uint32 length);
static sint32 Bmi270_WriteRegister(uint8 regAddr, const uint8 *dataPtr, uint32 length);
static sint32 Bmi270_SwitchToSpiMode(void);
static sint32 Bmi270_UploadFirmware(void);
static sint32 Bmi270_WriteFirmwareDirect(const uint8 *dataPtr, uint32 length);

/* ========================================================================== */
/*                 Private Variable Declarations                              */
/* ========================================================================== */

/* External reference to firmware data array */
extern const uint8 Bmi270_Hal_FirmwareData[BMI270_FIRMWARE_SIZE];

/* PWR_CONF register value lookup [PowerMode] */
static const uint8 Bmi270_PwrConfLut[BMI270_HAL_POWER_MODE_MAX] = {
    0x03U, /* SUSPEND */
    0x03U, /* LOW_POWER */
    0x02U, /* NORMAL */
    0x02U  /* PERFORMANCE */
};

/* Interrupt register address lookup [intType][intPin] */
static const uint8 Bmi270_IntRegLut[BMI270_HAL_INT_TYPE_MAX][BMI270_HAL_INT_PIN_MAX] = {
    {BMI270_REG_INT_MAP_DATA, BMI270_REG_INT_MAP_DATA},   /* DATA_RDY */
    {BMI270_REG_INT_MAP_DATA, BMI270_REG_INT_MAP_DATA},   /* FIFO_FULL */
    {BMI270_REG_INT_MAP_DATA, BMI270_REG_INT_MAP_DATA},   /* FIFO_WM */
    {BMI270_REG_INT1_MAP_FEAT, BMI270_REG_INT2_MAP_FEAT}, /* ANY_MOTION */
    {BMI270_REG_INT1_MAP_FEAT, BMI270_REG_INT2_MAP_FEAT}  /* NO_MOTION */
};

/* Interrupt bit mask lookup [intType][intPin] */
static const uint8 Bmi270_IntBitLut[BMI270_HAL_INT_TYPE_MAX][BMI270_HAL_INT_PIN_MAX] = {
    {BMI270_INT_MAP_DATA_DRDY_INT1, BMI270_INT_MAP_DATA_DRDY_INT2},             /* DATA_RDY */
    {BMI270_INT_MAP_DATA_FIFO_FULL_INT1, BMI270_INT_MAP_DATA_FIFO_FULL_INT2},   /* FIFO_FULL */
    {BMI270_INT_MAP_DATA_FIFO_WM_INT1, BMI270_INT_MAP_DATA_FIFO_WM_INT2},       /* FIFO_WM */
    {BMI270_INT_MAP_FEAT_ANY_MOTION_INT1, BMI270_INT_MAP_FEAT_ANY_MOTION_INT2}, /* ANY_MOTION */
    {BMI270_INT_MAP_FEAT_NO_MOTION_INT1, BMI270_INT_MAP_FEAT_NO_MOTION_INT2}    /* NO_MOTION */
};

/* Global state for BMI270 driver */
static struct
{
    Bmi270_Hal_InitParamsType Config;
    volatile boolean          Int1Pending;
    volatile boolean          Int2Pending;
    volatile boolean          TransferComplete;
    volatile uint32           TransferErrorMask;
    boolean                   IsInitialized;
} Bmi270_Hal_State = {.IsInitialized = FALSE};

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

sint32 Bmi270_Hal_Init(const Bmi270_Hal_InitParamsType *paramsPtr)
{
    sint32 retVal   = BMI270_HAL_ERROR_NONE;
    uint8  chipId   = 0U;
    uint8  regValue = 0U;

#if BMI270_HAL_CFG_ERROR_CHECK == STD_ON
    if (paramsPtr == NULL_PTR)
    {
        retVal = BMI270_HAL_ERROR_INVALID_PARAMS;
    }
    else if (paramsPtr->SpiInstancePtr == NULL_PTR)
    {
        retVal = BMI270_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Parameters are valid */
    }
#endif /* BMI270_HAL_CFG_ERROR_CHECK == STD_ON */

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        Bmi270_Hal_State.Config.PowerMode       = paramsPtr->PowerMode;
        Bmi270_Hal_State.Config.SensorEnable    = paramsPtr->SensorEnable;
        Bmi270_Hal_State.Config.AccelRange      = paramsPtr->AccelRange;
        Bmi270_Hal_State.Config.GyroRange       = paramsPtr->GyroRange;
        Bmi270_Hal_State.Config.AccelOdr        = paramsPtr->AccelOdr;
        Bmi270_Hal_State.Config.GyroOdr         = paramsPtr->GyroOdr;
        Bmi270_Hal_State.Config.AccelBwp        = paramsPtr->AccelBwp;
        Bmi270_Hal_State.Config.GyroBwp         = paramsPtr->GyroBwp;
        Bmi270_Hal_State.Config.AccelFilterPerf = paramsPtr->AccelFilterPerf;
        Bmi270_Hal_State.Config.GyroFilterPerf  = paramsPtr->GyroFilterPerf;
        Bmi270_Hal_State.Config.GyroNoisePerf   = paramsPtr->GyroNoisePerf;
        Bmi270_Hal_State.Config.SpiInstancePtr  = paramsPtr->SpiInstancePtr;
        Bmi270_Hal_State.Config.EnabledInts     = paramsPtr->EnabledInts;

        Bmi270_Hal_State.IsInitialized = FALSE;

        /* Initialize interrupt pending flags */
        Bmi270_Hal_State.Int1Pending = FALSE;
        Bmi270_Hal_State.Int2Pending = FALSE;
    }

    /* Sequence to prime sensor in SPI mode
        - Switch to SPI mode
        - Perform soft reset
        - Switch to SPI mode again after reset
    */

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        retVal = Bmi270_SwitchToSpiMode();
    }

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        Bmi270_Hal_DelayMs(BMI270_HAL_CFG_SPI_SWITCH_DELAY_MS);

        retVal = Bmi270_Hal_Reset();
    }

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        Bmi270_Hal_DelayMs(BMI270_HAL_CFG_RESET_DELAY_MS);

        retVal = Bmi270_SwitchToSpiMode();
    }

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        Bmi270_Hal_DelayMs(BMI270_HAL_CFG_SPI_SWITCH_DELAY_MS);

        /* Verify chip ID */
        retVal = Bmi270_Hal_GetChipId(&chipId);
    }

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        if (chipId != BMI270_HAL_CFG_CHIP_ID)
        {
            retVal = BMI270_HAL_ERROR_INVALID_CHIP_ID;
        }
    }

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        /* Upload firmware block */
        retVal = Bmi270_UploadFirmware();
        if (retVal != BMI270_HAL_ERROR_NONE)
        {
            retVal = BMI270_HAL_ERROR_INIT_FAILED;
        }
    }

    /* Configure accelerometer if enabled */
    if ((retVal == BMI270_HAL_ERROR_NONE) && ((paramsPtr->SensorEnable == BMI270_HAL_SENSOR_ACCEL_ONLY) ||
                                              (paramsPtr->SensorEnable == BMI270_HAL_SENSOR_BOTH)))
    {
        /* Configure ACC_CONF register */
        regValue = ((uint8)paramsPtr->AccelOdr) | ((uint8)paramsPtr->AccelBwp << 4U) |
                   (paramsPtr->AccelFilterPerf ? (1U << 7U) : 0U);
        retVal = Bmi270_WriteRegister(BMI270_REG_ACC_CONF, &regValue, 1U);

        if (retVal == BMI270_HAL_ERROR_NONE)
        {
            /* Configure ACC_RANGE register */
            regValue = (uint8)paramsPtr->AccelRange;
            retVal   = Bmi270_WriteRegister(BMI270_REG_ACC_RANGE, &regValue, 1U);
        }
    }

    /* Configure gyroscope if enabled */
    if ((retVal == BMI270_HAL_ERROR_NONE) && ((paramsPtr->SensorEnable == BMI270_HAL_SENSOR_GYRO_ONLY) ||
                                              (paramsPtr->SensorEnable == BMI270_HAL_SENSOR_BOTH)))
    {
        /* Configure GYR_CONF register */
        regValue = ((uint8)paramsPtr->GyroOdr) | ((uint8)paramsPtr->GyroBwp << 4U) |
                   (paramsPtr->GyroNoisePerf ? (1U << 6U) : 0U) | (paramsPtr->GyroFilterPerf ? (1U << 7U) : 0U);
        retVal = Bmi270_WriteRegister(BMI270_REG_GYR_CONF, &regValue, 1U);

        if (retVal == BMI270_HAL_ERROR_NONE)
        {
            /* Configure GYR_RANGE register */
            regValue = (uint8)paramsPtr->GyroRange;
            retVal   = Bmi270_WriteRegister(BMI270_REG_GYR_RANGE, &regValue, 1U);
        }
    }

    /* Set interrupt pin */
    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        if (paramsPtr->EnabledInts == BMI270_HAL_ENABLED_INTS_INT1)
        {
            Bmi270_Hal_SetEnabledInts(BMI270_HAL_ENABLED_INTS_INT1);
        }
        else if (paramsPtr->EnabledInts == BMI270_HAL_ENABLED_INTS_INT2)
        {
            Bmi270_Hal_SetEnabledInts(BMI270_HAL_ENABLED_INTS_INT2);
        }
        else
        {
            /* Polling mode, no interrupt configuration needed */
        }
    }

    /* Enable sensors and set power mode */
    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        retVal = Bmi270_Hal_SetSensorEnable(paramsPtr->SensorEnable);
    }

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        retVal = Bmi270_Hal_SetPowerMode(paramsPtr->PowerMode);
    }

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        Bmi270_Hal_State.IsInitialized = TRUE;
    }

    return retVal;
}

sint32 Bmi270_Hal_AwaitDataReady(uint32 timeoutMs)
{
    sint32                retVal    = BMI270_HAL_ERROR_NONE;
    uint8                 statusReg = 0U;
    uint32                pollCount;
    uint8                 drdyMask = BMI270_STATUS_DRDY_ACC | BMI270_STATUS_DRDY_GYR;
    Bmi270_Hal_SensorType originalEnable;

    if (Bmi270_Hal_State.IsInitialized == FALSE)
    {
        retVal = BMI270_HAL_ERROR_INIT_FAILED;
    }
    else
    {
        switch (Bmi270_Hal_State.Config.EnabledInts)
        {
            case BMI270_HAL_ENABLED_INTS_INT1:
                /* Wait on interrupt pending flag from INT1 */
                for (pollCount = 0U; pollCount < timeoutMs; pollCount++)
                {
                    if (Bmi270_Hal_State.Int1Pending == TRUE)
                    {
                        Bmi270_Hal_State.Int1Pending = FALSE;
                        break;
                    }
                    Bmi270_Hal_DelayMs(1U);
                }
                if (pollCount >= timeoutMs)
                {
                    retVal = BMI270_HAL_ERROR_TIMEOUT;
                }
                break;

            case BMI270_HAL_ENABLED_INTS_INT2:
                /* Wait on interrupt pending flag from INT2 */
                for (pollCount = 0U; pollCount < timeoutMs; pollCount++)
                {
                    if (Bmi270_Hal_State.Int2Pending == TRUE)
                    {
                        Bmi270_Hal_State.Int2Pending = FALSE;
                        break;
                    }
                    Bmi270_Hal_DelayMs(1U);
                }
                if (pollCount >= timeoutMs)
                {
                    retVal = BMI270_HAL_ERROR_TIMEOUT;
                }
                break;

            case BMI270_HAL_ENABLED_INTS_NONE:
            default:
                /* Polling mode - use STATUS register */
                originalEnable = Bmi270_Hal_State.Config.SensorEnable;

                /* Temporarily enable both sensors — drdy bits require both active */
                if (originalEnable != BMI270_HAL_SENSOR_BOTH)
                {
                    retVal = Bmi270_Hal_SetSensorEnable(BMI270_HAL_SENSOR_BOTH);
                }

                if (retVal == BMI270_HAL_ERROR_NONE)
                {
                    for (pollCount = 0U; pollCount < timeoutMs; pollCount++)
                    {
                        retVal = Bmi270_ReadRegister(BMI270_REG_STATUS, &statusReg, 1U);
                        if (retVal != BMI270_HAL_ERROR_NONE)
                        {
                            break;
                        }
                        if ((statusReg & drdyMask) == drdyMask)
                        {
                            break;
                        }
                        Bmi270_Hal_DelayMs(1U);
                    }

                    if ((retVal == BMI270_HAL_ERROR_NONE) && ((statusReg & drdyMask) != drdyMask))
                    {
                        retVal = BMI270_HAL_ERROR_TIMEOUT;
                    }
                }

                /* Restore original sensor enable configuration */
                if (originalEnable != BMI270_HAL_SENSOR_BOTH)
                {
                    sint32 restoreStatus = Bmi270_Hal_SetSensorEnable(originalEnable);
                    if (retVal == BMI270_HAL_ERROR_NONE)
                    {
                        retVal = restoreStatus;
                    }
                }
                break;
        }
    }

    return retVal;
}

sint32 Bmi270_Hal_Reset(void)
{
    uint8  command = BMI270_CMD_SOFT_RESET;
    sint32 retVal;

    retVal = Bmi270_WriteRegister(BMI270_REG_CMD, &command, 1U);

    return retVal;
}

sint32 Bmi270_Hal_GetAccelData(Bmi270_Hal_AccelDataType *dataPtr)
{
    sint32 retVal = BMI270_HAL_ERROR_NONE;
    uint8  rawData[6U];

#if BMI270_HAL_CFG_ERROR_CHECK == STD_ON
    if (dataPtr == NULL_PTR)
    {
        retVal = BMI270_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Parameters are valid */
    }
#endif /* BMI270_HAL_CFG_ERROR_CHECK == STD_ON */

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        dataPtr->IsValid = FALSE;
    }

    if (retVal != BMI270_HAL_ERROR_NONE)
    {
        /* Parameter validation failed, skip processing */
    }
    else if (Bmi270_Hal_State.IsInitialized == FALSE)
    {
        retVal = BMI270_HAL_ERROR_INIT_FAILED;
    }
    else if ((Bmi270_Hal_State.Config.SensorEnable != BMI270_HAL_SENSOR_ACCEL_ONLY) &&
             (Bmi270_Hal_State.Config.SensorEnable != BMI270_HAL_SENSOR_BOTH))
    {
        retVal = BMI270_HAL_ERROR_SENSOR_DISABLED;
    }
    else
    {
        /* Read 6 bytes of accelerometer data */
        retVal = Bmi270_ReadRegister(BMI270_REG_DATA_8, rawData, 6U);

        if (retVal == BMI270_HAL_ERROR_NONE)
        {
            /* Parse little-endian signed 16-bit data */
            dataPtr->X       = (sint16)(((uint16)rawData[1U] << 8U) | (uint16)rawData[0U]);
            dataPtr->Y       = (sint16)(((uint16)rawData[3U] << 8U) | (uint16)rawData[2U]);
            dataPtr->Z       = (sint16)(((uint16)rawData[5U] << 8U) | (uint16)rawData[4U]);
            dataPtr->IsValid = TRUE;
        }
    }

    return retVal;
}

sint32 Bmi270_Hal_GetGyroData(Bmi270_Hal_GyroDataType *dataPtr)
{
    sint32 retVal = BMI270_HAL_ERROR_NONE;
    uint8  rawData[6U];

#if BMI270_HAL_CFG_ERROR_CHECK == STD_ON
    if (dataPtr == NULL_PTR)
    {
        retVal = BMI270_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Parameters are valid */
    }
#endif /* BMI270_HAL_CFG_ERROR_CHECK == STD_ON */

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        dataPtr->IsValid = FALSE;
    }

    if (retVal != BMI270_HAL_ERROR_NONE)
    {
        /* Parameter validation failed, skip processing */
    }
    else if (Bmi270_Hal_State.IsInitialized == FALSE)
    {
        retVal = BMI270_HAL_ERROR_INIT_FAILED;
    }
    else if ((Bmi270_Hal_State.Config.SensorEnable != BMI270_HAL_SENSOR_GYRO_ONLY) &&
             (Bmi270_Hal_State.Config.SensorEnable != BMI270_HAL_SENSOR_BOTH))
    {
        retVal = BMI270_HAL_ERROR_SENSOR_DISABLED;
    }
    else
    {
        /* Read 6 bytes of gyroscope data */
        retVal = Bmi270_ReadRegister(BMI270_REG_DATA_14, rawData, 6U);

        if (retVal == BMI270_HAL_ERROR_NONE)
        {
            /* Parse little-endian signed 16-bit data */
            dataPtr->X       = (sint16)(((uint16)rawData[1U] << 8U) | (uint16)rawData[0U]);
            dataPtr->Y       = (sint16)(((uint16)rawData[3U] << 8U) | (uint16)rawData[2U]);
            dataPtr->Z       = (sint16)(((uint16)rawData[5U] << 8U) | (uint16)rawData[4U]);
            dataPtr->IsValid = TRUE;
        }
    }

    return retVal;
}

sint32 Bmi270_Hal_GetImuData(Bmi270_Hal_ImuDataType *dataPtr)
{
    sint32 retVal = BMI270_HAL_ERROR_NONE;
    uint8  rawData[12U];

#if BMI270_HAL_CFG_ERROR_CHECK == STD_ON
    if (dataPtr == NULL_PTR)
    {
        retVal = BMI270_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Parameters are valid */
    }
#endif /* BMI270_HAL_CFG_ERROR_CHECK == STD_ON */

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        dataPtr->Accel.IsValid = FALSE;
        dataPtr->Gyro.IsValid  = FALSE;
    }

    if (retVal != BMI270_HAL_ERROR_NONE)
    {
        /* Parameter validation failed, skip processing */
    }
    else if (Bmi270_Hal_State.IsInitialized == FALSE)
    {
        retVal = BMI270_HAL_ERROR_INIT_FAILED;
    }
    else
    {
        /* Read 12 bytes (accel + gyro data) */
        retVal = Bmi270_ReadRegister(BMI270_REG_DATA_8, rawData, 12U);

        if (retVal == BMI270_HAL_ERROR_NONE)
        {
            /* Parse accelerometer data (bytes 0-5) */
            if ((Bmi270_Hal_State.Config.SensorEnable == BMI270_HAL_SENSOR_ACCEL_ONLY) ||
                (Bmi270_Hal_State.Config.SensorEnable == BMI270_HAL_SENSOR_BOTH))
            {
                dataPtr->Accel.X       = (sint16)(((uint16)rawData[1U] << 8U) | (uint16)rawData[0U]);
                dataPtr->Accel.Y       = (sint16)(((uint16)rawData[3U] << 8U) | (uint16)rawData[2U]);
                dataPtr->Accel.Z       = (sint16)(((uint16)rawData[5U] << 8U) | (uint16)rawData[4U]);
                dataPtr->Accel.IsValid = TRUE;
            }

            /* Parse gyroscope data (bytes 6-11) */
            if ((Bmi270_Hal_State.Config.SensorEnable == BMI270_HAL_SENSOR_GYRO_ONLY) ||
                (Bmi270_Hal_State.Config.SensorEnable == BMI270_HAL_SENSOR_BOTH))
            {
                dataPtr->Gyro.X       = (sint16)(((uint16)rawData[7U] << 8U) | (uint16)rawData[6U]);
                dataPtr->Gyro.Y       = (sint16)(((uint16)rawData[9U] << 8U) | (uint16)rawData[8U]);
                dataPtr->Gyro.Z       = (sint16)(((uint16)rawData[11U] << 8U) | (uint16)rawData[10U]);
                dataPtr->Gyro.IsValid = TRUE;
            }
        }
    }

    return retVal;
}

sint32 Bmi270_Hal_SetPowerMode(Bmi270_Hal_PowerModeType mode)
{
    sint32 retVal = BMI270_HAL_ERROR_NONE;
    uint8  regValue;

#if BMI270_HAL_CFG_ERROR_CHECK == STD_ON
    if (mode >= BMI270_HAL_POWER_MODE_MAX)
    {
        retVal = BMI270_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Parameters are valid */
    }
#endif /* BMI270_HAL_CFG_ERROR_CHECK == STD_ON */

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        regValue = Bmi270_PwrConfLut[mode];
        retVal   = Bmi270_WriteRegister(BMI270_REG_PWR_CONF, &regValue, 1U);
    }

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        Bmi270_Hal_DelayMs(1U);
        Bmi270_Hal_State.Config.PowerMode = mode;
    }

    return retVal;
}

sint32 Bmi270_Hal_SetSensorEnable(Bmi270_Hal_SensorType sensorEnable)
{
    uint8  regValue = 0x00U;
    sint32 retVal;

    switch (sensorEnable)
    {
        case BMI270_HAL_SENSOR_ACCEL_ONLY:
            regValue = BMI270_PWR_CTRL_ACC_EN;
            break;

        case BMI270_HAL_SENSOR_GYRO_ONLY:
            regValue = BMI270_PWR_CTRL_GYR_EN;
            break;

        case BMI270_HAL_SENSOR_BOTH:
            regValue = BMI270_PWR_CTRL_ACC_EN | BMI270_PWR_CTRL_GYR_EN;
            break;

        case BMI270_HAL_SENSOR_NONE:
        default:
            regValue = 0x00U;
            break;
    }

    retVal = Bmi270_WriteRegister(BMI270_REG_PWR_CTRL, &regValue, 1U);

    return retVal;
}

sint32 Bmi270_Hal_GetChipId(uint8 *chipIdPtr)
{
    sint32 retVal = BMI270_HAL_ERROR_NONE;
    uint8  chipId;

#if BMI270_HAL_CFG_ERROR_CHECK == STD_ON
    if (chipIdPtr == NULL_PTR)
    {
        retVal = BMI270_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Parameters are valid */
    }
#endif /* BMI270_HAL_CFG_ERROR_CHECK == STD_ON */

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        retVal = Bmi270_ReadRegister(BMI270_REG_CHIP_ID, &chipId, 1U);
    }

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        *chipIdPtr = chipId;
    }

    return retVal;
}

sint32 Bmi270_Hal_ConfigureInterrupt(Bmi270_Hal_IntTypeType intType, Bmi270_Hal_IntPinType intPin, boolean enable)
{
    sint32 retVal   = BMI270_HAL_ERROR_NONE;
    uint8  regValue = 0U;
    uint8  regAddr;
    uint8  intBit;

#if BMI270_HAL_CFG_ERROR_CHECK == STD_ON
    if (intType >= BMI270_HAL_INT_TYPE_MAX)
    {
        retVal = BMI270_HAL_ERROR_INVALID_PARAMS;
    }
    else if (intPin >= BMI270_HAL_INT_PIN_MAX)
    {
        retVal = BMI270_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Parameters are valid */
    }
#endif /* BMI270_HAL_CFG_ERROR_CHECK == STD_ON */

    /* To avoid KW issue CXX.SUSPICIOUS_INDEX_CHECK */
    Bmi270_Hal_IntTypeType intType_local = intType;
    Bmi270_Hal_IntPinType  intPin_local  = intPin;

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        /* Configure INT pin output (active high, push-pull, output enabled) */
        regAddr  = (intPin_local == BMI270_HAL_INT_PIN_1) ? BMI270_REG_INT1_IO_CTRL : BMI270_REG_INT2_IO_CTRL;
        regValue = BMI270_INT_IO_CTRL_OUTPUT_EN | BMI270_INT_IO_CTRL_ACTIVE_HIGH;
        retVal   = Bmi270_WriteRegister(regAddr, &regValue, 1U);
    }

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        regAddr = Bmi270_IntRegLut[intType_local][intPin_local];
        intBit  = Bmi270_IntBitLut[intType_local][intPin_local];

        retVal = Bmi270_ReadRegister(regAddr, &regValue, 1U);
        if (retVal == BMI270_HAL_ERROR_NONE)
        {
            if (enable == TRUE)
            {
                regValue |= intBit;
            }
            else
            {
                regValue &= ~intBit;
            }
            retVal = Bmi270_WriteRegister(regAddr, &regValue, 1U);
        }
    }

    return retVal;
}

void Bmi270_Hal_SetEnabledInts(Bmi270_Hal_EnabledIntsType mode)
{
    Bmi270_Hal_State.Config.EnabledInts = mode;
}

sint32 Bmi270_Hal_FifoEnable(boolean enable, boolean accelEnable, boolean gyroEnable)
{
    sint32 retVal;
    uint8  regValue = 0U;

    if (enable == TRUE)
    {
        if (accelEnable == TRUE)
        {
            regValue |= BMI270_FIFO_CONFIG_ACCEL_EN;
        }
        if (gyroEnable == TRUE)
        {
            regValue |= BMI270_FIFO_CONFIG_GYRO_EN;
        }
    }

    retVal = Bmi270_WriteRegister(BMI270_REG_FIFO_CONFIG_1, &regValue, 1U);

    return retVal;
}

sint32 Bmi270_Hal_FifoRead(uint8 *bufferPtr, uint16 length, uint16 *bytesReadPtr)
{
    sint32 retVal = BMI270_HAL_ERROR_NONE;
    uint8  fifoLenBytes[2U];
    uint16 fifoLength;
    uint16 readLength;

#if BMI270_HAL_CFG_ERROR_CHECK == STD_ON
    if (bufferPtr == NULL_PTR)
    {
        retVal = BMI270_HAL_ERROR_INVALID_PARAMS;
    }
    else if (bytesReadPtr == NULL_PTR)
    {
        retVal = BMI270_HAL_ERROR_INVALID_PARAMS;
    }
    else if (length == 0 || length > BMI270_HAL_CFG_MAX_BUFFER_SIZE_BYTES)
    {
        retVal = BMI270_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Parameters are valid */
    }
#endif /* BMI270_HAL_CFG_ERROR_CHECK == STD_ON */

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        *bytesReadPtr = 0U;
    }

    /* Read FIFO length */
    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        retVal = Bmi270_ReadRegister(BMI270_REG_FIFO_LENGTH_0, fifoLenBytes, 2U);
    }

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        /* Parse FIFO length (little-endian, 11-bit value) */
        fifoLength  = ((uint16)fifoLenBytes[1U] << 8U) | (uint16)fifoLenBytes[0U];
        fifoLength &= 0x7FFU;

        readLength = (fifoLength < length) ? fifoLength : length;

        if (readLength > 0U)
        {
            retVal = Bmi270_ReadRegister(BMI270_REG_FIFO_DATA, bufferPtr, (uint32)readLength);
            if (retVal == BMI270_HAL_ERROR_NONE)
            {
                *bytesReadPtr = readLength;
            }
        }
    }

    return retVal;
}

sint32 Bmi270_Hal_FifoFlush(void)
{
    uint8  command = BMI270_CMD_FIFO_FLUSH;
    sint32 retVal;

    retVal = Bmi270_WriteRegister(BMI270_REG_CMD, &command, 1U);

    return retVal;
}

/* ========================================================================== */
/*                 Weak Default Implementations                               */
/* ========================================================================== */

__attribute__((weak)) sint32 Bmi270_Hal_WaitForTransferComplete(uint32 timeoutMs)
{
    uint32 elapsed = 0U;
    sint32 retVal  = BMI270_HAL_ERROR_NONE;

    while (Bmi270_Hal_State.TransferComplete == FALSE)
    {
        Bmi270_Hal_DelayMs(1U);
        elapsed++;
        if (elapsed >= timeoutMs)
        {
            retVal = BMI270_HAL_ERROR_SPI;
            break;
        }
    }

    if (Bmi270_Hal_State.TransferErrorMask != 0U)
    {
        retVal = BMI270_HAL_ERROR_SPI;
    }

    return retVal;
}

__attribute__((weak)) void Bmi270_Hal_SignalTransferComplete(uint32 errorMask)
{
    Bmi270_Hal_State.TransferErrorMask = errorMask;
    Bmi270_Hal_State.TransferComplete  = TRUE;
}

__attribute__((weak)) void Bmi270_Hal_DelayMs(uint32 delayMs)
{
    TIDA010997_HAL_CFG_DELAY_MS(delayMs);
}

__attribute__((weak)) void Bmi270_Hal_CsAssert(void)
{
    /* Default no-op implementation. Override in application */
}

__attribute__((weak)) void Bmi270_Hal_CsDeassert(void)
{
    /* Default no-op implementation. Override in application */
}

__attribute__((weak)) void Bmi270_Hal_Int1Handler(void)
{
    Bmi270_Hal_State.Int1Pending = TRUE;
}

__attribute__((weak)) void Bmi270_Hal_Int2Handler(void)
{
    Bmi270_Hal_State.Int2Pending = TRUE;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static sint32 Bmi270_ReadRegister(uint8 regAddr, uint8 *bufferPtr, uint32 length)
{
    sint32 retVal = BMI270_HAL_ERROR_NONE;
    uint8  txBuffer[BMI270_HAL_CFG_MAX_BUFFER_SIZE_BYTES + BMI270_SPI_DUMMY_BYTES];
    uint8  rxBuffer[BMI270_HAL_CFG_MAX_BUFFER_SIZE_BYTES + BMI270_SPI_DUMMY_BYTES];
    uint32 totalLength = length + BMI270_SPI_DUMMY_BYTES;
    uint32 i;

    if (totalLength > sizeof(txBuffer))
    {
        retVal = BMI270_HAL_ERROR_INVALID_DATA;
    }
    else
    {
        /* Initial fill with dummy bytes */
        for (i = 0U; i < totalLength; i++)
        {
            txBuffer[i] = 0x00U;
            rxBuffer[i] = 0x00U;
        }

        /* First byte initiates register read */
        txBuffer[0U] = regAddr | BMI270_SPI_READ_MASK;

        Bmi270_Hal_State.TransferComplete  = FALSE;
        Bmi270_Hal_State.TransferErrorMask = 0U;

        Bmi270_Hal_CsAssert();

        /* SPI transfer using interrupt mode */
        retVal = Spi_Hal_TransferInterrupt(Bmi270_Hal_State.Config.SpiInstancePtr, txBuffer, rxBuffer, totalLength);
        if (retVal != SPI_HAL_ERROR_NONE)
        {
            retVal = BMI270_HAL_ERROR_SPI;
        }
        else
        {
            retVal = Bmi270_Hal_WaitForTransferComplete(BMI270_HAL_CFG_SPI_TIMEOUT_MS);

            if (retVal == BMI270_HAL_ERROR_NONE)
            {
                /* Copy data from RX buffer, skip dummy bytes */
                for (i = 0U; i < length; i++)
                {
                    bufferPtr[i] = rxBuffer[BMI270_SPI_DUMMY_BYTES + i];
                }
            }
        }

        Bmi270_Hal_CsDeassert();
    }

    return retVal;
}

static sint32 Bmi270_WriteRegister(uint8 regAddr, const uint8 *dataPtr, uint32 length)
{
    sint32 retVal = BMI270_HAL_ERROR_NONE;
    uint8  txBuffer[BMI270_HAL_CFG_MAX_BUFFER_SIZE_BYTES + 1];
    uint32 totalLength = length + 1U;
    uint32 i;

    if (totalLength > sizeof(txBuffer))
    {
        retVal = BMI270_HAL_ERROR_INVALID_DATA;
    }
    else
    {
        /* Clear write bit */
        txBuffer[0U] = regAddr & BMI270_SPI_WRITE_MASK;

        for (i = 0U; i < length; i++)
        {
            txBuffer[i + 1U] = dataPtr[i];
        }

        Bmi270_Hal_State.TransferComplete  = FALSE;
        Bmi270_Hal_State.TransferErrorMask = 0U;

        Bmi270_Hal_CsAssert();

        /* SPI transfer using interrupt mode (TX only) */
        retVal = Spi_Hal_TransferInterrupt(Bmi270_Hal_State.Config.SpiInstancePtr, txBuffer, NULL_PTR, totalLength);
        if (retVal != SPI_HAL_ERROR_NONE)
        {
            retVal = BMI270_HAL_ERROR_SPI;
        }
        else
        {
            retVal = Bmi270_Hal_WaitForTransferComplete(BMI270_HAL_CFG_SPI_TIMEOUT_MS);
        }

        Bmi270_Hal_CsDeassert();
    }

    return retVal;
}

static sint32 Bmi270_SwitchToSpiMode(void)
{
    uint8  dummy = 0U;
    sint32 retVal;

    /* Dummy read to switch from I2C to SPI mode */
    retVal = Bmi270_ReadRegister(BMI270_REG_CHIP_ID, &dummy, 1U);

    return retVal;
}

static sint32 Bmi270_WriteFirmwareDirect(const uint8 *dataPtr, uint32 length)
{
    sint32 retVal = BMI270_HAL_ERROR_NONE;
    uint8  txBuffer[1U];

    /* Prepare header byte: register address with write bit cleared */
    txBuffer[0U] = BMI270_REG_INIT_DATA & BMI270_SPI_WRITE_MASK;

    Bmi270_Hal_State.TransferComplete  = FALSE;
    Bmi270_Hal_State.TransferErrorMask = 0U;

    Bmi270_Hal_CsAssert();

    /* Send address byte */
    retVal = Spi_Hal_TransferInterrupt(Bmi270_Hal_State.Config.SpiInstancePtr, txBuffer, NULL_PTR, sizeof(txBuffer));
    if (retVal != SPI_HAL_ERROR_NONE)
    {
        retVal = BMI270_HAL_ERROR_SPI;
    }
    else
    {
        retVal = Bmi270_Hal_WaitForTransferComplete(BMI270_HAL_CFG_SPI_TIMEOUT_MS);
    }

    /* Send firmware data chunk */
    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        Bmi270_Hal_State.TransferComplete  = FALSE;
        Bmi270_Hal_State.TransferErrorMask = 0U;

        retVal = Spi_Hal_TransferInterrupt(Bmi270_Hal_State.Config.SpiInstancePtr, (uint8 *)dataPtr, NULL_PTR, length);
        if (retVal != SPI_HAL_ERROR_NONE)
        {
            retVal = BMI270_HAL_ERROR_SPI;
        }
        else
        {
            retVal = Bmi270_Hal_WaitForTransferComplete(BMI270_HAL_CFG_SPI_TIMEOUT_MS);
        }
    }

    Bmi270_Hal_CsDeassert();

    return retVal;
}

static sint32 Bmi270_UploadFirmware(void)
{
    sint32  retVal   = BMI270_HAL_ERROR_NONE;
    uint8   regValue = 0U;
    uint32  pollCount;
    boolean initOk = FALSE;

    /* Disable advanced power save */
    regValue = 0x00U;
    retVal   = Bmi270_WriteRegister(BMI270_REG_PWR_CONF, &regValue, 1U);

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        /* Wait for power configuration to settle */
        Bmi270_Hal_DelayMs(BMI270_HAL_CFG_POWER_CONF_DELAY_MS);

        /* Clear INIT_CTRL register */
        regValue = 0x00U;
        retVal   = Bmi270_WriteRegister(BMI270_REG_INIT_CTRL, &regValue, 1U);
    }

    /* Upload firmware */
    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        retVal = Bmi270_WriteFirmwareDirect(Bmi270_Hal_FirmwareData, BMI270_FIRMWARE_SIZE);
    }

    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        /* Set INIT_CTRL to 0x01 to complete initialization */
        regValue = 0x01U;
        retVal   = Bmi270_WriteRegister(BMI270_REG_INIT_CTRL, &regValue, 1U);
    }

    regValue = 0U;

    /* Wait on init_ok bit in INTERNAL_STATUS register */
    if (retVal == BMI270_HAL_ERROR_NONE)
    {
        for (pollCount = 0U; (pollCount < BMI270_HAL_CFG_FW_UPDATE_STATUS_TIMEOUT_MS) &&
                             (retVal == BMI270_HAL_ERROR_NONE) && (initOk == FALSE);
             pollCount++)
        {
            retVal = Bmi270_ReadRegister(BMI270_REG_INTERNAL_STATUS, &regValue, 1U);

            if (retVal == BMI270_HAL_ERROR_NONE)
            {
                if ((regValue & BMI270_INTERNAL_STATUS_INIT_OK) != 0U)
                {
                    initOk = TRUE;
                }
                else
                {
                    Bmi270_Hal_DelayMs(1U);
                }
            }
        }

        if ((retVal == BMI270_HAL_ERROR_NONE) && (initOk == FALSE))
        {
            retVal = BMI270_HAL_ERROR_TIMEOUT;
        }
    }

    return retVal;
}
