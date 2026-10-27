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

/**
 * \defgroup HDC3020_HAL HDC3020 HAL API
 * \ingroup TIDA010997
 *
 * \brief HDC3020 Temperature/Humidity sensor driver
 *
 * This module provides drivers for the HDC3020 sensor, connected via I2C.
 *
 * @{
 */

#ifndef HDC3020_HAL_H
#define HDC3020_HAL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "Hdc3020_Hal_Cfg.h"
#include "I2c_Hal.h"
#include "Std_Types.h"
#include "Tida010997_Hal_Cfg.h"

/* ========================================================================== */
/*                 Public Definitions and Macros                              */
/* ========================================================================== */

/**
 * @anchor Hdc3020_Hal_ErrorType
 * @name HDC3020 HAL error codes
 *
 * Error codes for HDC3020 operations.
 *
 * @{
 */
/** \brief No error - operation successful */
#define HDC3020_HAL_ERROR_NONE           (0)
/** \brief I2C communication error */
#define HDC3020_HAL_ERROR_I2C            (1)
/** \brief CRC verification failed */
#define HDC3020_HAL_ERROR_CRC            (2)
/** \brief Invalid measurement data */
#define HDC3020_HAL_ERROR_INVALID_DATA   (3)
/** \brief Invalid parameters passed to function */
#define HDC3020_HAL_ERROR_INVALID_PARAMS (4)
/** @} */

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */

/**
 * \brief HDC3020 low power modes
 *
 * Lower power modes reduce accuracy but decrease conversion time.
 */
typedef enum
{
    HDC3020_HAL_LPM_0 = 0U, /**< Lowest noise, ~12.5ms conversion */
    HDC3020_HAL_LPM_1,      /**< ~7.5ms conversion */
    HDC3020_HAL_LPM_2,      /**< ~5.0ms conversion */
    HDC3020_HAL_LPM_3,      /**< Lowest power, ~3.7ms conversion */
    HDC3020_HAL_LPM_MAX
} Hdc3020_Hal_LowPowerModeType;

/**
 * \brief HDC3020 measurement rates for auto measurement mode
 */
typedef enum
{
    HDC3020_HAL_RATE_0_5HZ = 0U, /**< 0.5 measurements per second */
    HDC3020_HAL_RATE_1HZ,        /**< 1 measurement per second */
    HDC3020_HAL_RATE_2HZ,        /**< 2 measurements per second */
    HDC3020_HAL_RATE_4HZ,        /**< 4 measurements per second */
    HDC3020_HAL_RATE_10HZ,       /**< 10 measurements per second */
    HDC3020_HAL_RATE_MAX
} Hdc3020_Hal_MeasurementRateType;

/**
 * \brief HDC3020 measurement modes
 */
typedef enum
{
    HDC3020_HAL_MODE_TRIGGER_ON_DEMAND = 0U, /**< Single measurement on command */
    HDC3020_HAL_MODE_AUTO_MEASUREMENT        /**< Continuous measurements at specified rate */
} Hdc3020_Hal_MeasurementModeType;

/**
 * \brief HDC3020 sensor type selection
 *
 * Specifies which sensor(s) to read data from.
 */
typedef enum
{
    HDC3020_HAL_SENSOR_BOTH = 0U,   /**< Both temperature and humidity sensors */
    HDC3020_HAL_SENSOR_TEMPERATURE, /**< Temperature sensor only */
    HDC3020_HAL_SENSOR_HUMIDITY     /**< Humidity sensor only */
} Hdc3020_Hal_SensorType;

/**
 * \brief HDC3020 initialization parameters
 */
typedef struct
{
    Hdc3020_Hal_MeasurementModeType Mode;            /**< Measurement mode */
    Hdc3020_Hal_LowPowerModeType    LowPowerMode;    /**< Low power mode */
    Hdc3020_Hal_MeasurementRateType MeasurementRate; /**< Rate for auto mode */
    I2c_Hal_ControllerInstanceType *I2cInstancePtr;  /**< Pointer to I2C instance */
} Hdc3020_Hal_InitParamsType;

/**
 * \brief HDC3020 measurement data structure
 */
typedef struct
{
    uint16  TemperatureRaw; /**< Raw temperature value (16-bit) */
    uint16  HumidityRaw;    /**< Raw humidity value (16-bit) */
    boolean IsValid;        /**< Validity flag */
} Hdc3020_Hal_DataType;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/**
 * \brief Initialize the HDC3020 sensor
 *
 * Stores the configuration, performs a soft reset, and sets the measurement
 * mode.
 *
 * \param[in] paramsPtr Pointer to initialization parameters
 *
 * \return HDC3020_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Hdc3020_Hal_Init(const Hdc3020_Hal_InitParamsType *paramsPtr);

/**
 * \brief Perform a soft reset of the HDC3020 sensor
 *
 * \return HDC3020_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Hdc3020_Hal_Reset(void);

/**
 * \brief Get data from the selected sensor(s)
 *
 * In trigger-on-demand mode, this function will trigger a measurement and
 * wait for conversion before reading data. In auto measurement mode, it
 * reads the latest available measurement.
 *
 * \param[out] dataPtr Pointer to data structure to store the readings
 * \param[in] sensorType Which sensor to read (temperature, humidity, or both)
 *
 * \return HDC3020_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Hdc3020_Hal_GetData(Hdc3020_Hal_DataType *dataPtr, Hdc3020_Hal_SensorType sensorType);

/**
 * \brief Trigger a single measurement
 *
 * If in auto measurement mode, this function will exit auto mode first.
 * After triggering, the caller should wait for conversion to complete
 * before reading data.
 *
 * \param[in] lowPowerMode Low power mode to use for the measurement
 *
 * \return HDC3020_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Hdc3020_Hal_TriggerMeasurement(Hdc3020_Hal_LowPowerModeType lowPowerMode);

/**
 * \brief Wait for measurement conversion to complete
 *
 * Delays for the conversion time corresponding to the currently configured
 * low power mode.
 *
 * \return HDC3020_HAL_ERROR_NONE on success
 */
sint32 Hdc3020_Hal_AwaitDataReady(void);

/**
 * \brief Set measurement mode for HDC3020
 *
 * \param[in] mode Measurement mode (trigger-on-demand or auto)
 * \param[in] lowPowerMode Low power mode setting
 * \param[in] rate Measurement rate (only used in auto mode)
 *
 * \return HDC3020_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Hdc3020_Hal_SetMode(Hdc3020_Hal_MeasurementModeType mode, Hdc3020_Hal_LowPowerModeType lowPowerMode,
                           Hdc3020_Hal_MeasurementRateType rate);

/**
 * \brief Calculate CRC-8 checksum for HDC3020 communication
 *
 * \param[in] dataPtr Pointer to data bytes
 * \param[in] length Number of bytes
 *
 * \return Calculated CRC value
 */
uint8 Hdc3020_Hal_CalculateCrc(const uint8 *dataPtr, uint8 length);

/**
 * \brief Wait for I2C transfer to complete
 *
 * Weak function that can be overridden for RTOS integration.
 * Default implementation busy-waits with 1ms polling interval.
 *
 * \param[in] timeoutMs Timeout in milliseconds
 *
 * \return HDC3020_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Hdc3020_Hal_WaitForTransferComplete(uint32 timeoutMs);

/**
 * \brief Signal that an I2C transfer has completed
 *
 * Weak function that can be overridden for RTOS integration.
 * Called from the I2C transfer complete or error callback.
 *
 * \param[in] errorMask Error bit mask (0 = no error)
 */
void Hdc3020_Hal_SignalTransferComplete(uint32 errorMask);

/**
 * \brief Millisecond delay
 *
 * Weak function that can be overridden for RTOS integration.
 * Default implementation uses TIDA010997_HAL_CFG_DELAY_MS().
 *
 * \param[in] delayMs Delay duration in milliseconds
 */
void Hdc3020_Hal_DelayMs(uint32 delayMs);

#ifdef __cplusplus
}
#endif

#endif /* HDC3020_HAL_H */

/** @} */
