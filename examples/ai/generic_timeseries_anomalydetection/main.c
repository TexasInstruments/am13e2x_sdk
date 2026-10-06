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

/*
   This example shows an usage of generic timeseries anomaly detection using the
   generic timeseries anomaly detection dataset. The example runs the feature extraction and
   the inference of the model. The example also compares the output of
   the feature extraction and the inference with the golden vectors/
*/

/* STD includes */
#include <stdio.h>
#include <stdlib.h>

/* SDK includes */
#include "device.h"
#include "log.h"
#include "arch_interrupt.h"
#include "arch_counter.h"
#include "dl_tinielite.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* Example Includes */
#include "feature_extract.h"
#include "artifacts/tvmgen_default.h"

/* ========================================================================== */
/*                    Test Cases from Test Vector                             */
/* ========================================================================== */

extern float          raw_input_test[];
extern float          model_test_input[];
extern model_output_t golden_output[];

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_AI_NUM_ITERATIONS 1

/* ========================================================================== */
/*                 Private Variable Declarations                              */
/* ========================================================================== */

feature_extraction App_Ai_FeHandle;
float              App_Ai_ScratchBuffer[FE_FRAME_SIZE * 4];
model_input_t      App_Ai_ModelInput[1 * FE_STACKING_CHANNELS * FE_STACKING_FRAME_WIDTH * 1];
model_output_t     App_Ai_ModelOutput[FE_NN_OUT_SIZE];

/* ========================================================================== */
/*                 Main Function                                              */
/* ========================================================================== */

int main()
{
    int   error               = 0;
    int   loopCounter         = 0;
    int   outputIndex         = 0;
    float reconstructionError = 0;
    bool  isAnomaly           = false;

    // Cycle counter to measure inference time
    uint32_t startCount      = Arch_Counter_Read32();
    uint32_t endCount        = Arch_Counter_Read32();
    uint32_t overheadCount   = Arch_Counter_CalcDiff32(startCount, endCount);
    uint32_t inferenceCycles = 0;
    uint32_t feCycles        = 0;
    uint32_t totalCycles     = 0;

    feature_extraction_handle feHandlePtr = &App_Ai_FeHandle;

    // Initialize structs to pass to ai model (tvmgen_default_run)
    struct tvmgen_default_inputs  inputs  = {(void *)&App_Ai_ModelInput};
    struct tvmgen_default_outputs outputs = {(void *)&App_Ai_ModelOutput};

    Device_Init();
    SYSCFG_DL_init();

    // Initialize NPU hardware accelerator if exists in current device
#ifdef TVMGEN_DEFAULT_TI_NPU
    DL_TINIELITE_init(TINIE);
    Arch_Interrupt_Enable(TINIE_LITE_INT_IRQn);
#endif

    feHandlePtr->scratch_buffer = &App_Ai_ScratchBuffer[0];
    FE_allocFeatureExtract(feHandlePtr);
    LOG_ASSERT((int32_t)sizeof(App_Ai_ScratchBuffer) >= feHandlePtr->size_required_by_library,
               "Not enough scratch buffer allocated");

    feHandlePtr->input_buffer            = &raw_input_test[0];
    feHandlePtr->output_buffer           = &App_Ai_ModelInput[0];
    feHandlePtr->history_buffer          = &model_test_input[0];
    feHandlePtr->test_feature_extraction = false;
    FE_initFeatureExtract(feHandlePtr);

    // In real world use case, this loop will run for more than one time and the input will be updated in each
    // iteration. Here we run the loop for 1 time as we are using static test vectors and it is just to show the usage
    // of the feature extraction and the model inference.
    for (loopCounter = 0; loopCounter < APP_AI_NUM_ITERATIONS; loopCounter++)
    {
        reconstructionError = 0;
        startCount          = Arch_Counter_Read32();

        feHandlePtr->input_buffer = &raw_input_test[0];
        FE_runFeatureExtract(feHandlePtr);

        endCount  = Arch_Counter_Read32();
        feCycles += Arch_Counter_CalcDiff32(startCount, endCount) - overheadCount;

        startCount = Arch_Counter_Read32();

        // Run the ai model 10 times for stress test on the inputs and store the result in outputs
        tvmgen_default_run(&inputs, &outputs);
#ifdef TVMGEN_DEFAULT_TI_NPU
        extern volatile int32_t tvmgen_default_finished;
        while (!tvmgen_default_finished)
            ;
#endif
        endCount         = Arch_Counter_Read32();
        inferenceCycles += Arch_Counter_CalcDiff32(startCount, endCount) - overheadCount;

        // Compare the output of the model with the golden output
        for (outputIndex = 0; outputIndex < FE_NN_OUT_SIZE; outputIndex++)
        {
            float difference = fabsf(golden_output[outputIndex] - App_Ai_ModelOutput[outputIndex]);
            if (difference > 3)
            {
                error++;
            }

            // calculate the reconstruction error
            float diff           = App_Ai_ModelInput[outputIndex] - App_Ai_ModelOutput[outputIndex];
            reconstructionError += diff * diff;
        }
        isAnomaly = (reconstructionError / FE_NN_OUT_SIZE) > RECONSTRUCTION_ERROR_THRESHOLD ? true : false;
        LOG("Golden vectors matched: %d not matched: %d\n", FE_NN_OUT_SIZE - error, error);
        LOG("The result is %s\n", isAnomaly ? "an anomaly" : "normal");
    }

    totalCycles = inferenceCycles + feCycles;

    LOG("FE cycles per iteration: %u\n", feCycles / APP_AI_NUM_ITERATIONS);
    LOG("Inference cycles per iteration: %u\n", inferenceCycles / APP_AI_NUM_ITERATIONS);
    LOG("Total cycles per iteration: %u\n", totalCycles / APP_AI_NUM_ITERATIONS);

    // De-initialize NPU hardware accelerator if exists in current device
#ifdef TVMGEN_DEFAULT_TI_NPU
    DL_TINIELITE_deinit(TINIE);
    Arch_Interrupt_Disable(TINIE_LITE_INT_IRQn);
    Arch_Interrupt_Clear(TINIE_LITE_INT_IRQn);
#endif

    return 0;
}
