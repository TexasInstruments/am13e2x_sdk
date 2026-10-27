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
 * \defgroup BMI270_HAL BMI270 HAL API
 * \ingroup TIDA010997
 *
 * \brief BMI270 6-Axis IMU Sensor driver
 *
 * This module provides drivers for the BMI270 sensor, connected via SPI.
 *
 * @{
 */

#ifndef BMI270_HAL_H
#define BMI270_HAL_H

#include "Bmi270_Hal_Cfg.h"
#include "Spi_Hal.h"
#include "Std_Types.h"
#include "Tida010997_Hal_Cfg.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/*                             Error Codes                                    */
/* ========================================================================== */

/** @name BMI270 HAL Error Codes
 *  @{
 */
#define BMI270_HAL_ERROR_NONE            (0) /**< Operation successful */
#define BMI270_HAL_ERROR_SPI             (1) /**< SPI communication error */
#define BMI270_HAL_ERROR_INVALID_CHIP_ID (2) /**< Chip ID mismatch */
#define BMI270_HAL_ERROR_INIT_FAILED     (3) /**< Initialization failed */
#define BMI270_HAL_ERROR_TIMEOUT         (4) /**< Operation timeout */
#define BMI270_HAL_ERROR_INVALID_DATA    (5) /**< Invalid data received */
#define BMI270_HAL_ERROR_SENSOR_DISABLED (6) /**< Sensor not enabled */
#define BMI270_HAL_ERROR_INVALID_PARAMS  (7) /**< Invalid parameters passed to function */
/** @} */

/* ========================================================================== */
/*                           Enumerations                                     */
/* ========================================================================== */

/**
 *  @brief Power modes for BMI270
 */
typedef enum
{
    BMI270_HAL_POWER_MODE_SUSPEND = 0U, /**< All sensors suspended, lowest power */
    BMI270_HAL_POWER_MODE_LOW_POWER,    /**< Low power mode */
    BMI270_HAL_POWER_MODE_NORMAL,       /**< Normal operation mode */
    BMI270_HAL_POWER_MODE_PERFORMANCE,  /**< High performance mode */
    BMI270_HAL_POWER_MODE_MAX
} Bmi270_Hal_PowerModeType;

/**
 *  @brief Sensor enable configuration
 */
typedef enum
{
    BMI270_HAL_SENSOR_NONE = 0U,  /**< No sensors enabled */
    BMI270_HAL_SENSOR_ACCEL_ONLY, /**< Accelerometer only */
    BMI270_HAL_SENSOR_GYRO_ONLY,  /**< Gyroscope only */
    BMI270_HAL_SENSOR_BOTH        /**< Both sensors enabled */
} Bmi270_Hal_SensorType;

/**
 *  @brief Accelerometer measurement range
 */
typedef enum
{
    BMI270_HAL_ACCEL_RANGE_2G = 0U, /**< ±2g range */
    BMI270_HAL_ACCEL_RANGE_4G,      /**< ±4g range */
    BMI270_HAL_ACCEL_RANGE_8G,      /**< ±8g range */
    BMI270_HAL_ACCEL_RANGE_16G      /**< ±16g range */
} Bmi270_Hal_AccelRangeType;

/**
 *  @brief Gyroscope measurement range
 */
typedef enum
{
    BMI270_HAL_GYRO_RANGE_2000DPS = 0U, /**< ±2000°/s range */
    BMI270_HAL_GYRO_RANGE_1000DPS,      /**< ±1000°/s range */
    BMI270_HAL_GYRO_RANGE_500DPS,       /**< ±500°/s range */
    BMI270_HAL_GYRO_RANGE_250DPS,       /**< ±250°/s range */
    BMI270_HAL_GYRO_RANGE_125DPS        /**< ±125°/s range */
} Bmi270_Hal_GyroRangeType;

/**
 *  @brief Output data rate (ODR) configuration
 */
typedef enum
{
    BMI270_HAL_ODR_25HZ   = 0x06U, /**< 25 Hz output rate */
    BMI270_HAL_ODR_50HZ   = 0x07U, /**< 50 Hz output rate */
    BMI270_HAL_ODR_100HZ  = 0x08U, /**< 100 Hz output rate */
    BMI270_HAL_ODR_200HZ  = 0x09U, /**< 200 Hz output rate */
    BMI270_HAL_ODR_400HZ  = 0x0AU, /**< 400 Hz output rate */
    BMI270_HAL_ODR_800HZ  = 0x0BU, /**< 800 Hz output rate */
    BMI270_HAL_ODR_1600HZ = 0x0CU  /**< 1600 Hz output rate */
} Bmi270_Hal_OdrType;

/**
 *  @brief Bandwidth parameter (filter configuration)
 */
typedef enum
{
    BMI270_HAL_BWP_OSR4   = 0x00U, /**< OSR4 averaging mode */
    BMI270_HAL_BWP_OSR2   = 0x01U, /**< OSR2 averaging mode */
    BMI270_HAL_BWP_NORMAL = 0x02U  /**< Normal filter mode */
} Bmi270_Hal_BwpType;

/**
 *  @brief Interrupt types for BMI270
 */
typedef enum
{
    BMI270_HAL_INT_DATA_RDY = 0U, /**< Data ready interrupt */
    BMI270_HAL_INT_FIFO_FULL,     /**< FIFO full */
    BMI270_HAL_INT_FIFO_WM,       /**< FIFO watermark */
    BMI270_HAL_INT_ANY_MOTION,    /**< Any motion detected */
    BMI270_HAL_INT_NO_MOTION,     /**< No motion detected */
    BMI270_HAL_INT_TYPE_MAX
} Bmi270_Hal_IntTypeType;

/**
 *  @brief Interrupt pin selection
 */
typedef enum
{
    BMI270_HAL_INT_PIN_1 = 0U, /**< Interrupt pin 1 */
    BMI270_HAL_INT_PIN_2 = 1U, /**< Interrupt pin 2 */
    BMI270_HAL_INT_PIN_MAX
} Bmi270_Hal_IntPinType;

/**
 *  @brief Enabled interrupt pins
 */
typedef enum
{
    BMI270_HAL_ENABLED_INTS_NONE = 0U, /**< No interrupt pins enabled (use polling) */
    BMI270_HAL_ENABLED_INTS_INT1,      /**< INT1 pin enabled */
    BMI270_HAL_ENABLED_INTS_INT2       /**< INT2 pin enabled */
} Bmi270_Hal_EnabledIntsType;

/* ========================================================================== */
/*                           Structures                                       */
/* ========================================================================== */

/**
 *  @brief BMI270 configuration structure
 */
typedef struct
{
    Bmi270_Hal_PowerModeType   PowerMode;       /**< Power mode selection */
    Bmi270_Hal_SensorType      SensorEnable;    /**< Sensor enable configuration */
    Bmi270_Hal_AccelRangeType  AccelRange;      /**< Accelerometer range */
    Bmi270_Hal_GyroRangeType   GyroRange;       /**< Gyroscope range */
    Bmi270_Hal_OdrType         AccelOdr;        /**< Accelerometer ODR */
    Bmi270_Hal_OdrType         GyroOdr;         /**< Gyroscope ODR */
    Bmi270_Hal_BwpType         AccelBwp;        /**< Accelerometer bandwidth */
    Bmi270_Hal_BwpType         GyroBwp;         /**< Gyroscope bandwidth */
    Bmi270_Hal_EnabledIntsType EnabledInts;     /**< Enabled interrupt pins */
    boolean                    AccelFilterPerf; /**< Accel filter performance mode */
    boolean                    GyroFilterPerf;  /**< Gyro filter performance mode */
    boolean                    GyroNoisePerf;   /**< Gyro noise performance mode */
    Spi_Hal_InstanceType      *SpiInstancePtr;  /**< SPI instance pointer */
} Bmi270_Hal_InitParamsType;

/**
 *  @brief Accelerometer data structure
 */
typedef struct
{
    sint16  X;       /**< X-axis acceleration (raw) */
    sint16  Y;       /**< Y-axis acceleration (raw) */
    sint16  Z;       /**< Z-axis acceleration (raw) */
    boolean IsValid; /**< Data validity flag */
} Bmi270_Hal_AccelDataType;

/**
 *  @brief Gyroscope data structure
 */
typedef struct
{
    sint16  X;       /**< X-axis angular velocity (raw) */
    sint16  Y;       /**< Y-axis angular velocity (raw) */
    sint16  Z;       /**< Z-axis angular velocity (raw) */
    boolean IsValid; /**< Data validity flag */
} Bmi270_Hal_GyroDataType;

/**
 *  @brief Combined IMU data structure
 */
typedef struct
{
    Bmi270_Hal_AccelDataType Accel; /**< Accelerometer data */
    Bmi270_Hal_GyroDataType  Gyro;  /**< Gyroscope data */
} Bmi270_Hal_ImuDataType;

/* ========================================================================== */
/*                           Function Prototypes                              */
/* ========================================================================== */

/**
 *  @brief Initialize the BMI270 sensor
 *
 *  Performs complete initialization sequence including:
 *  - SPI mode switching
 *  - Soft reset
 *  - Chip ID verification
 *  - Firmware upload (8KB)
 *  - Sensor configuration
 *
 *  @param[in] configPtr Pointer to configuration structure
 *
 *  @return BMI270_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Bmi270_Hal_Init(const Bmi270_Hal_InitParamsType *configPtr);

/**
 *  @brief Reset the BMI270 sensor
 *
 *  Performs soft reset of the device. After reset, the device must be
 *  reinitialized using Bmi270_Hal_Init().
 *
 *  @return BMI270_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Bmi270_Hal_Reset(void);

/**
 *  @brief Wait for sensor data-ready
 *
 *  In polling mode, polls the STATUS register until the data-ready bits
 *  are set, or a timeout occurs. In interrupt mode, waits for interrupt
 *  signal from the configured pin. Call after init and before the
 *  first data read to ensure valid sensor data is available.
 *
 *  @param[in] timeoutMs Maximum time to wait in milliseconds
 *
 *  @return BMI270_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Bmi270_Hal_AwaitDataReady(uint32 timeoutMs);

/**
 *  @brief Read accelerometer data
 *
 *  Reads 3-axis accelerometer data from the device.
 *  Sensor must be enabled (ACCEL_ONLY or BOTH) before reading.
 *
 *  @param[out] dataPtr Pointer to accelerometer data structure
 *
 *  @return BMI270_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Bmi270_Hal_GetAccelData(Bmi270_Hal_AccelDataType *dataPtr);

/**
 *  @brief Read gyroscope data
 *
 *  Reads 3-axis gyroscope data from the device.
 *  Sensor must be enabled (GYRO_ONLY or BOTH) before reading.
 *
 *  @param[out] dataPtr Pointer to gyroscope data structure
 *
 *  @return BMI270_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Bmi270_Hal_GetGyroData(Bmi270_Hal_GyroDataType *dataPtr);

/**
 *  @brief Read combined IMU data
 *
 *  Reads both accelerometer and gyroscope data in a single operation.
 *
 *  @param[out] dataPtr Pointer to IMU data structure
 *
 *  @return BMI270_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Bmi270_Hal_GetImuData(Bmi270_Hal_ImuDataType *dataPtr);

/**
 *  @brief Set power mode
 *
 *  Changes the device power mode. Must be called after initialization.
 *
 *  @param[in] mode Power mode to set
 *
 *  @return BMI270_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Bmi270_Hal_SetPowerMode(Bmi270_Hal_PowerModeType mode);

/**
 *  @brief Set sensor enable configuration
 *
 *  Enables or disables accelerometer and/or gyroscope.
 *
 *  @param[in] sensorEnable Sensor enable configuration
 *
 *  @return BMI270_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Bmi270_Hal_SetSensorEnable(Bmi270_Hal_SensorType sensorEnable);

/**
 *  @brief Read chip ID
 *
 *  Reads the device chip ID for verification.
 *
 *  @param[out] chipIdPtr Pointer to store chip ID
 *
 *  @return BMI270_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Bmi270_Hal_GetChipId(uint8 *chipIdPtr);

/**
 *  @brief Configure BMI270 interrupt pin routing
 *
 *  Configures INT1 or INT2 pin to route specific interrupt types
 *  By default, all interrupts are disabled and polling mode is used.
 *
 *  @param[in] intType Type of interrupt to configure
 *  @param[in] intPin  Which pin to route to (INT1 or INT2)
 *  @param[in] enable  TRUE to enable interrupt, FALSE to disable
 *
 *  @return BMI270_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Bmi270_Hal_ConfigureInterrupt(Bmi270_Hal_IntTypeType intType, Bmi270_Hal_IntPinType intPin, boolean enable);

/**
 *  @brief Set enabled interrupt pins
 *
 *  Configure which interrupt pin is active. When INT1 is selected, data ready
 *  is routed to INT1. When INT2 is selected, data ready is routed to INT2.
 *  When NONE is selected, polling mode is used.
 *
 * \note Currently, only one interrupt pin can be active at a time. Use
 *  \ref Bmi270_Hal_ConfigureInterrupt() to route specific interrupt types
 *  to the selected pin.
 *
 *  @param[in] mode Enabled interrupt pins selection
 *
 */
void Bmi270_Hal_SetEnabledInts(Bmi270_Hal_EnabledIntsType mode);

/**
 *  @brief Enable or disable FIFO buffering
 *
 *  Configures FIFO buffer to collect sensor data for batch reading.
 *  When enabled, sensor data is automatically buffered for later retrieval.
 *
 *  @param[in] enable        TRUE to enable FIFO, FALSE to disable
 *  @param[in] accelEnable   TRUE to buffer accelerometer data
 *  @param[in] gyroEnable    TRUE to buffer gyroscope data
 *
 *  @return BMI270_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Bmi270_Hal_FifoEnable(boolean enable, boolean accelEnable, boolean gyroEnable);

/**
 *  @brief Read data from FIFO buffer
 *
 *  Reads buffered sensor data from the FIFO. The amount of data available
 *  depends on FIFO configuration and how many samples have been collected.
 *
 *  @param[out] bufferPtr    Buffer to store FIFO data
 *  @param[in]  length       Maximum bytes to read, upto maximum of 30
 *  @param[out] bytesReadPtr Actual number of bytes read
 *
 *  @return BMI270_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Bmi270_Hal_FifoRead(uint8 *bufferPtr, uint16 length, uint16 *bytesReadPtr);

/**
 *  @brief Flush FIFO buffer
 *
 *  Clears all data from the FIFO buffer.
 *
 *  @return BMI270_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Bmi270_Hal_FifoFlush(void);

/**
 *  @brief Wait for SPI transfer to complete (weak override point)
 *
 * Weak function that can be overridden for RTOS integration.
 * Default implementation busy-waits with 1ms polling interval.
 *
 *  @param[in] timeoutMs Timeout in milliseconds
 *
 *  @return BMI270_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 Bmi270_Hal_WaitForTransferComplete(uint32 timeoutMs);

/**
 *  @brief Signal SPI transfer completion (weak override point)
 *
 * Weak function that can be overridden for RTOS integration.
 * Called from the SPI transfer complete or error callback.
 *
 *  @param[in] errorMask Error bit mask (0 = no error)
 */
void Bmi270_Hal_SignalTransferComplete(uint32 errorMask);

/**
 *  @brief Millisecond delay (weak override point)
 *
 * Weak function that can be overridden for RTOS integration.
 * Default implementation uses TIDA010997_HAL_CFG_DELAY_MS().
 *
 *  @param[in] delayMs Delay duration in milliseconds
 */
void Bmi270_Hal_DelayMs(uint32 delayMs);

/**
 *  @brief Assert SPI chip select (weak override point)
 *
 *  Called before each SPI transfer. Must be overridden in test code or board
 *  support to implement GPIO-based CS control. Default implementation is no-op.
 */
void Bmi270_Hal_CsAssert(void);

/**
 *  @brief Deassert SPI chip select (weak override point)
 *
 *  Called after each SPI transfer. Must be overridden in test code or board
 *  support to implement GPIO-based CS control. Default implementation is no-op.
 */
void Bmi270_Hal_CsDeassert(void);

/**
 *  @brief INT1 interrupt handler (weak override point)
 *
 *  Called from GPIO interrupt when INT1 pin triggers. Sets the internal
 *  interrupt pending flag for INT1. Override to add application-specific handling.
 */
void Bmi270_Hal_Int1Handler(void);

/**
 *  @brief INT2 interrupt handler (weak override point)
 *
 *  Called from GPIO interrupt when INT2 pin triggers. Sets the internal
 *  interrupt pending flag for INT2. Override to add application-specific handling.
 */
void Bmi270_Hal_Int2Handler(void);

#ifdef __cplusplus
}
#endif

#endif /* BMI270_HAL_H */

/** @}*/
