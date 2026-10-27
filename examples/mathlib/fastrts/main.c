/*
 *  Copyright (C) 2025 Texas Instruments Incorporated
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

#include <stdbool.h>
#include "device.h"
#include "arch_counter.h"
#include "log.h"
#include "fastrts_tmu.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */
#define EXPF_TEST_CASES          (18)
#define LOGF_TEST_CASES          (14)
#define OTHER_TEST_CASES         (8)
#define TOTAL_TEST_CASES         (EXPF_TEST_CASES + LOGF_TEST_CASES + OTHER_TEST_CASES)
/* 4 test cases in expf do not meet error threshold requirements due to TMU accuracy limitations */
#define EXPECTED_TEST_CASES_PASS (TOTAL_TEST_CASES - 4)
/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Functions Declaration                              */
/* ========================================================================== */
static uint32_t acosf_example(uint32_t overheadCycles);
static uint32_t asinf_example(uint32_t overheadCycles);
static uint32_t sinf_example(uint32_t overheadCycles);
static uint32_t cosf_example(uint32_t overheadCycles);
static uint32_t atanf_example(uint32_t overheadCycles);
static uint32_t atan2f_example(uint32_t overheadCycles);
static uint32_t expf_example(uint32_t overheadCycles);
static uint32_t logf_example(uint32_t overheadCycles);
static uint32_t sqrtf_example(uint32_t overheadCycles);
static uint32_t divf_example(uint32_t overheadCycles);
static bool show_results(char* testName, uint32_t differenceCycles, float32_t testOutput, float32_t testGoldenOutput,
                         uint32_t overheadCycles);

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main(void)
{
    uint32_t totalPassed       = 0;
    uint32_t totalTests        = TOTAL_TEST_CASES;
    uint32_t totalPassExpected = EXPECTED_TEST_CASES_PASS;
    uint32_t overheadCycles;

    Device_Init();

    /*Initialize SYSCTL and Flash*/

    SYSCFG_DL_init();

    // Calculate the overhead of profiling APIs once at startup
    overheadCycles = Arch_Counter_CalcDiff32(Arch_Counter_Read32(), Arch_Counter_Read32());

    totalPassed += acosf_example(overheadCycles);
    totalPassed += asinf_example(overheadCycles);
    totalPassed += sinf_example(overheadCycles);
    totalPassed += cosf_example(overheadCycles);
    totalPassed += atanf_example(overheadCycles);
    totalPassed += atan2f_example(overheadCycles);
    totalPassed += expf_example(overheadCycles);
    totalPassed += logf_example(overheadCycles);
    totalPassed += sqrtf_example(overheadCycles);
    totalPassed += divf_example(overheadCycles);

    LOG("\n");
    LOG("========================================\n");
    LOG("Test Summary:\n");
    LOG("  Total Tests: %d\n", totalTests);
    LOG("  Passed:      %d\n", totalPassed);
    LOG("========================================\n");

    if (totalPassed == totalPassExpected)
    {
        LOG("Overall Result: PASS\n");
        return 0;
    }
    else
    {
        LOG("Overall Result: FAIL\n");
        return 1;
    }
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static uint32_t acosf_example(uint32_t overheadCycles)
{
    // profiling variables
    uint32_t startCycles;
    uint32_t differenceCycles;

    // test input, output, golden (expected output)
    float32_t       testInput = 0.856f;
    float32_t       testOutput;
    const float32_t testGoldenOutput = 0.5433142f;

    startCycles = Arch_Counter_Read32();

    testOutput = acosf_tmu(testInput);

    differenceCycles = Arch_Counter_CalcDiff32(startCycles, Arch_Counter_Read32());

    return show_results("acosf", differenceCycles, testOutput, testGoldenOutput, overheadCycles) ? 1 : 0;
}

static uint32_t asinf_example(uint32_t overheadCycles)
{
    // profiling variables
    uint32_t startCycles;
    uint32_t differenceCycles;

    // test input, output, golden (expected output)
    float32_t       testInput = 0.856f;
    float32_t       testOutput;
    const float32_t testGoldenOutput = 1.0274820f;

    startCycles = Arch_Counter_Read32();

    testOutput = asinf_tmu(testInput);

    differenceCycles = Arch_Counter_CalcDiff32(startCycles, Arch_Counter_Read32());

    return show_results("asinf", differenceCycles, testOutput, testGoldenOutput, overheadCycles) ? 1 : 0;
}

static uint32_t sinf_example(uint32_t overheadCycles)
{
    // profiling variables
    uint32_t startCycles;
    uint32_t differenceCycles;

    // test input, output, golden (expected output)
    float32_t       testInput = 0.78539816339f;
    float32_t       testOutput;
    const float32_t testGoldenOutput = 0.70710678118f;

    startCycles = Arch_Counter_Read32();

    testOutput = sinf_tmu(testInput);

    differenceCycles = Arch_Counter_CalcDiff32(startCycles, Arch_Counter_Read32());

    return show_results("sinf", differenceCycles, testOutput, testGoldenOutput, overheadCycles) ? 1 : 0;
}

static uint32_t cosf_example(uint32_t overheadCycles)
{
    // profiling variables
    uint32_t startCycles;
    uint32_t differenceCycles;

    // test input, output, golden (expected output)
    float32_t       testInput = 0.78539816339f;
    float32_t       testOutput;
    const float32_t testGoldenOutput = 0.70710678118f;

    startCycles = Arch_Counter_Read32();

    testOutput = cosf_tmu(testInput);

    differenceCycles = Arch_Counter_CalcDiff32(startCycles, Arch_Counter_Read32());

    return show_results("cosf", differenceCycles, testOutput, testGoldenOutput, overheadCycles) ? 1 : 0;
}

static uint32_t atanf_example(uint32_t overheadCycles)
{
    // profiling variables
    uint32_t startCycles;
    uint32_t differenceCycles;

    // test input, output, golden (expected output)
    float32_t       testInput = 0.6f;
    float32_t       testOutput;
    const float32_t testGoldenOutput = 0.5404195f;

    startCycles = Arch_Counter_Read32();

    testOutput = atanf_tmu(testInput);

    differenceCycles = Arch_Counter_CalcDiff32(startCycles, Arch_Counter_Read32());

    return show_results("atanf", differenceCycles, testOutput, testGoldenOutput, overheadCycles) ? 1 : 0;
}

static uint32_t atan2f_example(uint32_t overheadCycles)
{
    // profiling variables
    uint32_t startCycles;
    uint32_t differenceCycles;

    // test input, output, golden (expected output)
    float32_t       testInputX = -3.0f;
    float32_t       testInputY = 1.0f;
    float32_t       testOutput;
    const float32_t testGoldenOutput = 2.8198421f;

    startCycles = Arch_Counter_Read32();

    testOutput = atan2f_tmu(testInputY, testInputX);

    differenceCycles = Arch_Counter_CalcDiff32(startCycles, Arch_Counter_Read32());

    return show_results("atan2f", differenceCycles, testOutput, testGoldenOutput, overheadCycles) ? 1 : 0;
}

static uint32_t expf_example(uint32_t overheadCycles)
{
    // profiling variables
    uint32_t startCycles;
    uint32_t differenceCycles;
    uint32_t passedTests = 0;

    // test input, output, golden (expected output)
    float32_t       testInput[EXPF_TEST_CASES] = {-18.94328298f, -15.293949f, -12.427284f, -8.7821093f, -4.562455f,
                                                  -3.23441f,     -2.345144f,  -1.632452f,  -0.5628358f, -0.0023554f,
                                                  0.0023554f,    0.5628358f,  1.632452f,   2.345144f,   3.23441f,
                                                  6.4230309f,    9.2389939f,  13.861f};
    float32_t       testOutput[EXPF_TEST_CASES];
    const float32_t testGoldenOutput[EXPF_TEST_CASES] = {
        0.0000000059f, 0.0000002280f, 0.0000040f,  0.0001535f,   0.010436406f,   0.03938343f,
        0.09583340f,   0.19544974f,   0.56959152f, 0.99764737f,  1.00235817f,    1.75564410f,
        5.11640477f,   10.4347752f,   25.3913879f, 615.8668823f, 10290.6777344f, 1046540.0f};

    for (uint32_t i = 0; i < EXPF_TEST_CASES; i++)
    {
        startCycles = Arch_Counter_Read32();

        testOutput[i] = expf_tmu(testInput[i]);

        differenceCycles = Arch_Counter_CalcDiff32(startCycles, Arch_Counter_Read32());

        if (show_results("expf", differenceCycles, testOutput[i], testGoldenOutput[i], overheadCycles))
        {
            passedTests++;
        }
    }

    return passedTests;
}

static uint32_t logf_example(uint32_t overheadCycles)
{
    // profiling variables
    uint32_t startCycles;
    uint32_t differenceCycles;
    uint32_t passedTests = 0;

    // test input, output, golden (expected output)
    float32_t testInput[LOGF_TEST_CASES] = {
        0.0023554f, 0.5628358f,  1.632452f,   2.345144f,     3.23441f,        6.4230309f,      9.2389939f,
        13.861f,    123.415844f, 3352.45443f, 45235.232435f, 563253.5342322f, 3442553.455455f, 661155732.45354f};
    float32_t       testOutput[LOGF_TEST_CASES];
    const float32_t testGoldenOutput[LOGF_TEST_CASES] = {
        -6.05104471455f, -0.57476734524f, 0.4900831789f, 0.8523468072f, 1.1738465311f,  1.859890109f,   2.223432994f,
        2.62907914f,     4.815559498f,    8.1174480222f, 10.71963154f,  13.2414851329f, 15.0517240375f, 20.3094999713f};

    for (uint32_t i = 0; i < LOGF_TEST_CASES; i++)
    {
        startCycles = Arch_Counter_Read32();

        testOutput[i] = logf_tmu(testInput[i]);

        differenceCycles = Arch_Counter_CalcDiff32(startCycles, Arch_Counter_Read32());

        if (show_results("logf", differenceCycles, testOutput[i], testGoldenOutput[i], overheadCycles))
        {
            passedTests++;
        }
    }

    return passedTests;
}

static uint32_t sqrtf_example(uint32_t overheadCycles)
{
    // profiling variables
    uint32_t startCycles;
    uint32_t differenceCycles;

    // test input, output, golden (expected output)
    float32_t       testInput = 2.718281828459f;
    float32_t       testOutput;
    const float32_t testGoldenOutput = 1.648721270700f;

    startCycles = Arch_Counter_Read32();

    testOutput = sqrtf_tmu(testInput);

    differenceCycles = Arch_Counter_CalcDiff32(startCycles, Arch_Counter_Read32());

    return show_results("sqrtf", differenceCycles, testOutput, testGoldenOutput, overheadCycles) ? 1 : 0;
}

static uint32_t divf_example(uint32_t overheadCycles)
{
    // profiling variables
    uint32_t startCycles;
    uint32_t differenceCycles;

    // test input, output, golden (expected output)
    float32_t       testInputNum = 2.345144f;
    float32_t       testInputDen = -3.289067f;
    float32_t       testOutput;
    const float32_t testGoldenOutput = -0.71301192f;

    startCycles = Arch_Counter_Read32();

    testOutput = divf_tmu(testInputNum, testInputDen);

    differenceCycles = Arch_Counter_CalcDiff32(startCycles, Arch_Counter_Read32());

    return show_results("divf", differenceCycles, testOutput, testGoldenOutput, overheadCycles) ? 1 : 0;
}

static bool show_results(char* testName, uint32_t differenceCycles, float32_t testOutput, float32_t testGoldenOutput,
                         uint32_t overheadCycles)
{
    // The absolute error between the TMU based result and expected result (from RTS library)
    const float32_t tolerance = 1.0e-5;

    float32_t error  = testOutput - testGoldenOutput;
    bool      passed = (fabsf(error) < tolerance);

    LOG("%s: computed with builtin/intrinsic TMU instructions\n", testName);
    LOG("%s: computed output = %.7f, expected output = %.7f, error = %.7f\n", testName, testOutput, testGoldenOutput,
        error);
    if (passed)
    {
        LOG("%s: test case PASS\n", testName);
    }
    else
    {
        LOG("%s: test case error exceeds threshold (TMU vs RTS library outputs)\n", testName);
    }
    LOG("%s: execution cycles = %d\n", testName, differenceCycles - overheadCycles);

    return passed;
}
