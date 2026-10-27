/*
 *  Copyright (C) 2026 Texas Instruments Incorporated
 *
 *  Redistribution and use in source and binary forms, with or without
 *  modification, are permitted provided that the following conditions
 *  are met:
 *
 *    Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 *    Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the
 *    distribution.
 *
 *    Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 *  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 *  "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 *  LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 *  A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 *  OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 *  SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 *  LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 *  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 *  THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 *  (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 *  OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* SDK includes */
#include "device.h"
#include "log.h"
#include "arch_interrupt.h"
#include "dl_tinielite.h"
#include "Dap.h"
#include "Bmi270_Hal.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* App includes */
#include "app_cfg.h"
#include "feature_extract.h"
#include "user_input_config.h"
#include "artifacts/tvmgen_default.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/* BMI270 accelerometer sample size: 3 x sint16 = 6 bytes */
#define APP_BMI270_ACCEL_SAMPLE_SIZE_BYTES (6U)

/* Size of inference streaming packet: 1 [RESULT] + 2*[NUM_CLASSES] = 3 bytes */
#define APP_INFERENCE_SAMPLE_SIZE_BYTES (3U)

/* Inference mode class indices */
#define APP_INFERENCE_IDX_JERK   (0U)
#define APP_INFERENCE_IDX_SMOOTH (1U)

/* Timeout for waiting on BMI270 data ready status */
#define APP_BMI270_DATA_READY_TIMEOUT_MS (150U)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static void App_FeatureExtract_Init(void);
static void App_Tida010997_Init(void);
static void App_LiveCapture_Run(void);
static void App_LiveInference_Run(void);

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

/*
 * DAP Interface Configuration Data
 */

static const char App_Dap_Sensor0Json[] =
    "{\"name\":\"3-axis "
    "Accelerometer\",\"type\":4,\"dataFormat\":2,\"columns\":3,\"sequenceNumbers\":true,\"labels\":[\"x\", \"y\", "
    "\"z\"]}";

/* Model JSON string */
static const char App_Dap_Model0Json[] =
    "{\"name\": \"TimeSeries_Generic_13k_t\",\"task\":\"TimeSeries_Generic\",\"projectId\" "
    ":\"dap_tida010997_bmi270\",\"classIdToName\":{\"0\": \"Jerk\", \"1\": \"Smooth\"}}";
/* Property structures */
static Dap_Interface_PropertyInfoType App_Dap_Property0 = {
    .NamePtr = "samples", .Type = DAP_DATA_FORMAT_UINT16, .Value = {.U16 = 256U}};

/* Inference value structures */
static const Dap_Interface_InfValueInfoType App_Dap_InfValue0       = {.NamePtr = "inference_result",
                                                                       .Format  = DAP_DATA_FORMAT_INT8};
static const Dap_Interface_InfValueInfoType App_Dap_InfValue1       = {.NamePtr = "class0_probability",
                                                                       .Format  = DAP_DATA_FORMAT_INT8};
static const Dap_Interface_InfValueInfoType App_Dap_InfValue2       = {.NamePtr = "class1_probability",
                                                                       .Format  = DAP_DATA_FORMAT_INT8};
/* DAP Interface Configuration */
static const Dap_InterfaceConfigType        App_Dap_InterfaceConfig = {
    /* Sensors - single BMI270 accelerometer */
           .SensorList  = {App_Dap_Sensor0Json, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
           .SensorCount = 1U,
    /* Models */
           .ModelList   = {App_Dap_Model0Json, NULL_PTR, NULL_PTR, NULL_PTR},
           .ModelCount  = 1U,
    /* Properties */
           .PropertyList = {&App_Dap_Property0, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
                            NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
           .PropertyCount = 1U,
    /* Inference values */
           .InfValueList = {&App_Dap_InfValue0, &App_Dap_InfValue1, &App_Dap_InfValue2, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
                            NULL_PTR},
           .InfValueCount = 3U};

/*
 * Feature extraction and inference data structures
 */

static float32 App_SensorDataSample[FE_FRAME_SIZE * 3U];

feature_extraction App_Ai_FeHandle;
char               App_Ai_ClassDetected[FE_NN_OUT_SIZE][20] = {"Jerk", "Smooth"};
float              App_Ai_ScratchBuffer[FE_FRAME_SIZE * 4];
model_input_t      App_Ai_ModelInput[1 * FE_STACKING_CHANNELS * FE_STACKING_FRAME_WIDTH * 1];
model_output_t     App_Ai_ModelOutput[FE_NN_OUT_SIZE];
sint8              App_Ai_DetectedClass = -1;

/*
 * Track stream state
 */
static boolean App_StreamStarted = FALSE;

/* ========================================================================== */
/*                 Public Variables                                           */
/* ========================================================================== */

Dap_InstanceType      App_Dap_Instance;
Uart_Hal_InstanceType App_Dap_UartInstance;
Spi_Hal_InstanceType  App_Bmi270Spi_Instance;

/* ========================================================================== */
/*                 Main Function                                              */
/* ========================================================================== */

int main(void)
{
    sint32 status;

    Device_Init();
    SYSCFG_DL_init();

    App_Pin_Init();
    App_FeatureExtract_Init();
    App_Tida010997_Init();

    /* Initialize UART for DAP communication */
    status = App_Dap_UartInit(&App_Dap_UartInstance);
    LOG_ASSERT(status == UART_HAL_ERROR_NONE, "UART init failed!\n");

    /*
     * DAP initialization
     */
    Dap_InitParamsType dapParams;
    Dap_InitParamsSetDefault(&dapParams);

    dapParams.LinkParams.UartInstancePtr = &App_Dap_UartInstance;
    dapParams.InterfaceConfigPtr         = &App_Dap_InterfaceConfig;

    status = Dap_Init(&App_Dap_Instance, &dapParams);
    LOG_ASSERT(status == DAP_ERROR_NONE, "DAP init failed!\n");

    status = Dap_Open(&App_Dap_Instance);
    LOG_ASSERT(status == DAP_ERROR_NONE, "DAP open failed!\n");

    while (1)
    {
        status = Dap_Process(&App_Dap_Instance);
        LOG_ASSERT(status == DAP_ERROR_NONE, "DAP process failed!\n");

        boolean isStreaming = FALSE;
        Dap_IsStreaming(&App_Dap_Instance, &isStreaming);

        Dap_PipelineConfigType pipelineConfig;
        Dap_GetPipelineConfig(&App_Dap_Instance, &pipelineConfig);

        if (isStreaming == TRUE)
        {
            if (pipelineConfig.Mode == DAP_PIPELINE_MODE_DATA_ACQUISITION)
            {
                App_LiveCapture_Run();
            }
            else if (pipelineConfig.Mode == DAP_PIPELINE_MODE_SENSOR_INFERENCE)
            {
                App_LiveInference_Run();
            }
        }
        else
        {
            if (App_StreamStarted == TRUE)
            {
                App_StreamStarted = FALSE;
            }
        }
    }
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static void App_FeatureExtract_Init(void)
{
    feature_extraction_handle feHandlePtr = &App_Ai_FeHandle;

    // Initialize NPU hardware accelerator if exists in current device
#ifdef TVMGEN_DEFAULT_TI_NPU
    DL_TINIELITE_init(TINIE);
    Arch_Interrupt_Enable(TINIE_LITE_INT_IRQn);
#endif

    feHandlePtr->scratch_buffer = &App_Ai_ScratchBuffer[0];
    FE_allocFeatureExtract(feHandlePtr);
    LOG_ASSERT((int32_t)sizeof(App_Ai_ScratchBuffer) >= feHandlePtr->size_required_by_library,
               "Not enough scratch buffer allocated");

    feHandlePtr->output_buffer           = &App_Ai_ModelInput[0];
    feHandlePtr->test_feature_extraction = false;
    FE_initFeatureExtract(feHandlePtr);
}

static void App_Tida010997_Init(void)
{
    sint32 status;

    /* Initialize SPI for BMI270 */
    status = App_Bmi270_SpiInit(&App_Bmi270Spi_Instance);
    LOG_ASSERT(status == SPI_HAL_ERROR_NONE, "SPI init failed!\n");

    /* Configure and initialize BMI270 sensor */
    Bmi270_Hal_InitParamsType bmi270Params;
    bmi270Params.PowerMode       = BMI270_HAL_POWER_MODE_NORMAL;
    bmi270Params.SensorEnable    = BMI270_HAL_SENSOR_ACCEL_ONLY;
    bmi270Params.AccelRange      = BMI270_HAL_ACCEL_RANGE_8G;
    bmi270Params.AccelOdr        = BMI270_HAL_ODR_100HZ;
    bmi270Params.AccelBwp        = BMI270_HAL_BWP_NORMAL;
    bmi270Params.EnabledInts     = BMI270_HAL_ENABLED_INTS_NONE;
    bmi270Params.AccelFilterPerf = TRUE;
    bmi270Params.SpiInstancePtr  = &App_Bmi270Spi_Instance;

    status = Bmi270_Hal_Init(&bmi270Params);
    LOG_ASSERT(status == BMI270_HAL_ERROR_NONE, "BMI270 init failed!\n");
}

static void App_LiveCapture_Run(void)
{
    static const uint16      sensorSampleSizes[1] = {APP_BMI270_ACCEL_SAMPLE_SIZE_BYTES};
    Bmi270_Hal_AccelDataType accelData;
    sint32                   status;

    /* Data Acquisition Mode - stream raw sensor data */
    if (App_StreamStarted == FALSE)
    {
        uint32 totalSamples = App_Dap_InterfaceConfig.PropertyList[0]->Value.U16;

        status = Dap_StartSensorStream(&App_Dap_Instance, sensorSampleSizes, sizeof(sensorSampleSizes), totalSamples,
                                       DAP_DATA_CHANNEL_SENSOR_SIGNAL);

        if (status == DAP_ERROR_NONE)
        {
            App_StreamStarted = TRUE;
        }
    }

    if (App_StreamStarted == TRUE)
    {
        status = Bmi270_Hal_AwaitDataReady(APP_BMI270_DATA_READY_TIMEOUT_MS);
        if (status == BMI270_HAL_ERROR_NONE)
        {
            status = Bmi270_Hal_GetAccelData(&accelData);
            if ((status == BMI270_HAL_ERROR_NONE) && (accelData.IsValid == TRUE))
            {
                uint8 sensorData[APP_BMI270_ACCEL_SAMPLE_SIZE_BYTES];

                // Format as uint8 for DAP streaming (big-endian)
                sensorData[0] = (uint8)((accelData.X >> 8) & 0xFFU);
                sensorData[1] = (uint8)(accelData.X & 0xFFU);
                sensorData[2] = (uint8)((accelData.Y >> 8) & 0xFFU);
                sensorData[3] = (uint8)(accelData.Y & 0xFFU);
                sensorData[4] = (uint8)((accelData.Z >> 8) & 0xFFU);
                sensorData[5] = (uint8)(accelData.Z & 0xFFU);

                (void)Dap_StreamSensorSample(&App_Dap_Instance, 0U, (const uint8 *)sensorData,
                                             APP_BMI270_ACCEL_SAMPLE_SIZE_BYTES);
            }
        }
    }
    else
    {
        App_StreamStarted = FALSE;
    }
}

static void App_LiveInference_Run(void)
{
    static const uint16           infSampleSizes[1U] = {APP_INFERENCE_SAMPLE_SIZE_BYTES};
    feature_extraction_handle     feHandlePtr        = &App_Ai_FeHandle;
    struct tvmgen_default_inputs  inputs             = {(void *)&App_Ai_ModelInput};
    struct tvmgen_default_outputs outputs            = {(void *)&App_Ai_ModelOutput};
    Bmi270_Hal_AccelDataType      accelData;
    sint32                        status;

    /* Inference Mode - collect samples, run feature extraction and inference */
    uint16 i;

    for (i = 0U; i < FE_FRAME_SIZE; i++)
    {
        /* Fetch sensor samples, break if unable to obtain a continuous batch */
        status = Bmi270_Hal_AwaitDataReady(APP_BMI270_DATA_READY_TIMEOUT_MS);
        if (status != BMI270_HAL_ERROR_NONE)
        {
            break;
        }

        status = Bmi270_Hal_GetAccelData(&accelData);
        if ((status != BMI270_HAL_ERROR_NONE) || (accelData.IsValid != TRUE))
        {
            break;
        }

        App_SensorDataSample[i]                        = (float32)accelData.X;
        App_SensorDataSample[i + FE_FRAME_SIZE]        = (float32)accelData.Y;
        App_SensorDataSample[i + (FE_FRAME_SIZE * 2U)] = (float32)accelData.Z;
    }

    if (i == FE_FRAME_SIZE)
    {
        /* Run feature extraction */
        feHandlePtr->input_buffer = App_SensorDataSample;
        FE_runFeatureExtract(feHandlePtr);

        /* Run inference */
        tvmgen_default_run(&inputs, &outputs);
#ifdef TVMGEN_DEFAULT_TI_NPU
        extern volatile int32_t tvmgen_default_finished;
        while (!tvmgen_default_finished)
        {
            ;
        }
#endif

        /* Determine detected class */
        if (App_Ai_ModelOutput[APP_INFERENCE_IDX_SMOOTH] > App_Ai_ModelOutput[APP_INFERENCE_IDX_JERK])
        {
            App_Ai_DetectedClass = (sint8)APP_INFERENCE_IDX_SMOOTH;
        }
        else
        {
            App_Ai_DetectedClass = (sint8)APP_INFERENCE_IDX_JERK;
        }

        /* Prepare and stream inference result */
        sint8 finalOutput[APP_INFERENCE_SAMPLE_SIZE_BYTES];
        finalOutput[0] = App_Ai_DetectedClass;
        finalOutput[1] = (sint8)App_Ai_ModelOutput[0];
        finalOutput[2] = (sint8)App_Ai_ModelOutput[1];

        status = Dap_StartSensorStream(&App_Dap_Instance, infSampleSizes, sizeof(infSampleSizes), 1U,
                                       DAP_DATA_CHANNEL_INF_VALUE);

        if (status == DAP_ERROR_NONE)
        {
            (void)Dap_StreamSensorSample(&App_Dap_Instance, 0U, (const uint8 *)finalOutput,
                                         APP_INFERENCE_SAMPLE_SIZE_BYTES);
        }
    }
}

/* ========================================================================== */
/*                 Interrupt Handlers and Callbacks                           */
/* ========================================================================== */

void App_Dap_Uart_IRQHandler(void)
{
    Uart_Hal_InterruptHandler(&App_Dap_UartInstance);
}

void Uart_Hal_TxCompleteCallback(Uart_Hal_InstanceType *instancePtr, Uart_Hal_TxStatusType *statusPtr,
                                 void *userArgsPtr)
{
    if (instancePtr == &App_Dap_UartInstance)
    {
        Dap_TransmitCallback(instancePtr, statusPtr, userArgsPtr);
    }
}

void Uart_Hal_RxCompleteCallback(Uart_Hal_InstanceType *instancePtr, Uart_Hal_RxStatusType *statusPtr,
                                 void *userArgsPtr)
{
    if (instancePtr == &App_Dap_UartInstance)
    {
        Dap_ReceiveCallback(instancePtr, statusPtr, userArgsPtr);
    }
}

void App_Bmi270_Spi_IRQHandler(void)
{
    Spi_Hal_InterruptHandler(&App_Bmi270Spi_Instance);
}

void Spi_Hal_TransferCompleteCallback(Spi_Hal_InstanceType *instancePtr, void *userArgsPtr)
{
    (void)instancePtr;
    (void)userArgsPtr;

    Bmi270_Hal_SignalTransferComplete(0U);
}

void Spi_Hal_ErrorCallback(Spi_Hal_InstanceType *instancePtr, uint32 errorCodeMask, void *userArgsPtr)
{
    (void)instancePtr;
    (void)userArgsPtr;

    Bmi270_Hal_SignalTransferComplete(errorCodeMask);
}
