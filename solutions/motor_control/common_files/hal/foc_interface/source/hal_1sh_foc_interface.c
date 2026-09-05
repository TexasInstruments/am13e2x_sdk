/*
 * Copyright (c) 2021 Texas Instruments Incorporated - http://www.ti.com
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
 *
 */

/*
 * hal_1sh_foc_interface.c
 *
 * Single-shunt FOC HAL — non-ISR function bodies, thin vtable wrappers,
 * and vtable instance hal1SFOCFnTable.
 */

/* Define MOTOR_SINGLE_SHUNT so hal_foc_interface.h includes hal_1sh_foc_interface.h
 * and brings the _inline bodies into scope. */
#ifndef MOTOR_SINGLE_SHUNT
#define MOTOR_SINGLE_SHUNT
#endif

#include "hal_foc_interface.h"

#include "ti_sdk_dl_config.h"

DCLINK_SS_Obj dcLinkObj;
// TODO: Replace with M33-compatible section placement
// #pragma DATA_SECTION(dcLinkObj,"foc_data");

static inline void HAL_1S_ClearCompStatus(const HAL_3S_CMP_Config_t *cmpCfg)
{
    uint8_t index = 0;

    if (cmpCfg->compType[index] == COMP_HIGH)
    {
        HAL_clear_CMPHigh_FaultStatus(cmpCfg->cmpssHandle[index]);
    }
    else
    {
        HAL_clear_CMPLow_FaultStatus(cmpCfg->cmpssHandle[index]);
    }
}

/* Comparator DAC offset calibration context — type defined in hal_obj.h */
HAL_1S_CompCalCtx_t HAL_1S_CompCalCtx;

static inline void HAL_1S_setCompIlimConfig(float32_t currentLimit, const HAL_FOC_Config_t *configHandle,
                                            const HAL_FOC_Data_Obj *dataHandle)
{
    int16_t cmpValue =
        (int16_t)dataHandle->compOffsetData[0] + (int16_t)(currentLimit / dataHandle->adcData.current_sf);

    if (cmpValue > 4095)
    {
        cmpValue = 4095;
    }
    else if (cmpValue <= 10)
    {
        cmpValue = 10;
    }
    else
    {
        /* value is within valid range — no adjustment needed */
    }

    if (configHandle->cmpCfg.compType[0] == COMP_HIGH)
    {
        HAL_Set_PhHighCompVal(configHandle->cmpCfg.cmpssHandle[0], (uint16_t)cmpValue);
    }
    else
    {
        HAL_Set_PhLowCompVal(configHandle->cmpCfg.cmpssHandle[0], (uint16_t)cmpValue);
    }
}

/* Thin vtable wrappers — delegate to _inline bodies in hal_1sh_foc_interface.h */

void HAL_1S_FOC_SetPhaseVoltages(const HAL_FOC_Config_t *configHandle, HAL_FOC_Data_Obj *dataHandle)
{
    HAL_1S_FOC_SetPhaseVoltages_inline(configHandle, dataHandle);
}

void HAL_1S_FOC_ReadPhaseCurrents(const HAL_FOC_Config_t *configHandle, HAL_FOC_Data_Obj *dataHandle)
{
    HAL_1S_FOC_ReadPhaseCurrents_inline(configHandle, dataHandle);
}

void HAL_1S_FOC_ReadInverterVoltages(const HAL_FOC_Config_t *configHandle, HAL_FOC_Data_Obj *dataHandle)
{
    HAL_1S_FOC_ReadInverterVoltages_inline(configHandle, dataHandle);
}

void HAL_1S_FOC_DClinkInit(const HAL_FOC_Config_t *configHandle, HAL_FOC_Data_Obj *dataHandle)
{
    DCLINK_SS_setInitialConditions(configHandle->dclinkHandle, configHandle->pwmCfg.pwmPeriod, 0.5f);

    // disable full sampling
    //    DCLINK_SS_setFlag_enableFullSampling(halFOCHandle->halFOCHandle->dclinkHandle, false);     // default
    DCLINK_SS_setFlag_enableFullSampling(configHandle->dclinkHandle, true);  // test, not recommend in most cases

    // enable sequence control
    //    DCLINK_SS_setFlag_enableSequenceControl(halMtrHandle->halFOCHandle->dclinkHandle, false);  // default
    DCLINK_SS_setFlag_enableSequenceControl(configHandle->dclinkHandle, true);  // test, not recommend in most cases

    DCLINK_SS_setMinAVDuration(configHandle->dclinkHandle,
                               (int16_t)(dataHandle->gdDataHandle->gdCurrSensDelay * (CPUCLK_FREQ_HZ / 1000000)));
    DCLINK_SS_setSampleDelay(configHandle->dclinkHandle,
                             (int16_t)(dataHandle->gdDataHandle->gdCurrSampDelay * (CPUCLK_FREQ_HZ / 1000000)));
}

void HAL_1S_FOC_SetCompOCLimits(const HAL_FOC_Config_t *configHandle, HAL_FOC_Data_Obj *dataHandle)
{
    HAL_1S_setCompIlimConfig(*dataHandle->pOverCurLimA, configHandle, dataHandle);

    return;
}

void HAL_1S_FOC_Init(const HAL_FOC_Config_t *configHandle, HAL_FOC_Data_Obj *dataHandle)
{
}

/*
 * One-time offset calibration setup.
 *
 * \param[in]    configHandle  FOC configuration handle
 * \param[inout] dataHandle    FOC data handle
 */
void HAL_1S_FOC_RunOffsetCalInit(const HAL_FOC_Config_t *configHandle, HAL_FOC_Data_Obj *dataHandle)
{
    /* Zero DC-link current offset so ReadPhaseCurrents gives I = raw * current_sf */
    dataHandle->adcData.offset_Idc_ad = 0.0f;

    /* Seed phase voltage scale-factor offsets from gate driver */
    dataHandle->adcData.offset_V_sf.value[0] = dataHandle->gdDataHandle->gdPhVoltOffsetSF;
    dataHandle->adcData.offset_V_sf.value[1] = dataHandle->gdDataHandle->gdPhVoltOffsetSF;
    dataHandle->adcData.offset_V_sf.value[2] = dataHandle->gdDataHandle->gdPhVoltOffsetSF;

    /* Configure the single-shunt offset ADC trigger */
    HAL_setOffsetTrigger(&configHandle->pwmCfg);

    /* Set PWM outputs to 0% duty cycle */
    dataHandle->pwmData.Vabc_pu.value[0] = 0.0f;
    dataHandle->pwmData.Vabc_pu.value[1] = 0.0f;
    dataHandle->pwmData.Vabc_pu.value[2] = 0.0f;

    HAL_writePWMData(&configHandle->pwmCfg, &dataHandle->pwmData);

    HAL_enablePWM(&configHandle->pwmCfg, &dataHandle->pwmData);
}

/*
 * Per-ISR-tick offset calibration step.
 *
 * \param[in]    configHandle   FOC configuration handle
 * \param[inout] dataHandle     FOC data handle
 * \param[in]    calibTickCnt   Current tick counter (0-based)
 * \param[in]    calibTotalCnt  Total calibration ticks
 * \return 1 when calibration is complete, 0 while running
 */
uint8_t HAL_1S_FOC_RunOffsetCalStep(const HAL_FOC_Config_t *configHandle, HAL_FOC_Data_Obj *dataHandle,
                                    uint32_t calibTickCnt, uint32_t calibTotalCnt)
{
    static const float32_t offsetK1 = 0.998001f;
    static const float32_t offsetK2 = 0.001999f;

    static float32_t iirAccIdc = 0.0f;

    uint32_t warmupTicks = calibTotalCnt / 10U;
    uint8_t  retVal      = 0U;

    if (calibTickCnt == 0U)
    {
        iirAccIdc = 0.0f;
    }

    if (calibTickCnt >= warmupTicks)
    {
        float32_t invVdcbus;

        iirAccIdc =
            offsetK1 * iirAccIdc + 0.25f * offsetK2 *
                                       (dataHandle->adcData.Idc1_A.value[0] + dataHandle->adcData.Idc1_A.value[1] +
                                        dataHandle->adcData.Idc2_A.value[0] + dataHandle->adcData.Idc2_A.value[1]);

        invVdcbus = 1.0f / dataHandle->adcData.VdcBus_V;

        dataHandle->adcData.offset_V_sf.value[0] = offsetK1 * dataHandle->adcData.offset_V_sf.value[0] +
                                                   offsetK2 * (invVdcbus * dataHandle->adcData.V_V.value[0]);

        dataHandle->adcData.offset_V_sf.value[1] = offsetK1 * dataHandle->adcData.offset_V_sf.value[1] +
                                                   offsetK2 * (invVdcbus * dataHandle->adcData.V_V.value[1]);

        dataHandle->adcData.offset_V_sf.value[2] = offsetK1 * dataHandle->adcData.offset_V_sf.value[2] +
                                                   offsetK2 * (invVdcbus * dataHandle->adcData.V_V.value[2]);
    }
    else
    {
        (void)configHandle;
    }

    if (calibTickCnt >= (calibTotalCnt - 1U))
    {
        float32_t invCurrentSf = 1.0f / dataHandle->adcData.current_sf;

        dataHandle->adcData.offset_Idc_ad = iirAccIdc * invCurrentSf;

        HAL_disablePWM(&configHandle->pwmCfg, &dataHandle->pwmData);

        retVal = 1U;
    }
    else
    {
        /* Calibration still in progress */
    }

    return retVal;
}

/*
 * \brief      Configure PWM period and compare units
 * \param[in]  configHandle  FOC configuration handle
 * \param[in]  dataHandle    FOC data handle
 */
void HAL_1S_FOC_ConfigPWM(const HAL_FOC_Config_t *configHandle, HAL_FOC_Data_Obj *dataHandle)
{
    HAL_setupPWMs(&configHandle->pwmCfg);

    HAL_SetupSingleShuntPWMConfig(&configHandle->pwmCfg);

    HAL_1S_FOC_DClinkInit(configHandle, dataHandle);

    HAL_StartIPDPulseCount(&configHandle->ecapIPDConfig);
}

void HAL_1S_FOC_clearMtrFaultStatus(const HAL_FOC_Config_t *configHandle)
{
    HAL_clearPWMFaultStatus(&configHandle->pwmCfg);
    HAL_1S_ClearCompStatus(&configHandle->cmpCfg);
}

void HAL_1S_IPDExit(const HAL_FOC_Config_t *configHandle, HAL_FOC_Data_Obj *dataHandle)
{
    HAL_StopIPDPulseCount(&configHandle->ecapIPDConfig);
    HAL_ResetPWM(&configHandle->pwmCfg, &dataHandle->pwmData);
    HAL_clearPWMFaultStatus(&configHandle->pwmCfg);
    HAL_enablePWM(&configHandle->pwmCfg, &dataHandle->pwmData);
    HAL_1S_setCompIlimConfig(*dataHandle->pOverCurLimA, configHandle, dataHandle);
}

void HAL_1S_IPDPulseConfig(VOLTAGE_VECTOR voltageVector, const HAL_FOC_Config_t *configHandle,
                           HAL_FOC_Data_Obj *dataHandle)
{
    HAL_ResetIPDPulseCount(&configHandle->ecapIPDConfig);

    HAL_clearPWMFaultStatus(&configHandle->pwmCfg);

    HAL_forceVoltageSector(voltageVector, &configHandle->pwmCfg);

    HAL_StartIPDPulseCount(&configHandle->ecapIPDConfig);
}

void HAL_1S_IPDInit(const HAL_FOC_Config_t *configHandle, HAL_FOC_Data_Obj *dataHandle)
{
    HAL_IPDForcePWMLow(&configHandle->pwmCfg);

    HAL_1S_ClearCompStatus(&configHandle->cmpCfg);

    HAL_clearPWMFaultStatus(&configHandle->pwmCfg);

    HAL_1S_setCompIlimConfig(dataHandle->ipdCurrentLimit, configHandle, dataHandle);

    HAL_StopIPDPulseCount(&configHandle->ecapIPDConfig);
}

uint8_t HAL_1S_IPDPulseDone(const HAL_FOC_Config_t *configHandle, HAL_FOC_Data_Obj *dataHandle)
{
    if (HAL_getMtrTripFaults(&configHandle->pwmCfg))
    {
        HAL_IPDForcePWMLow(&configHandle->pwmCfg);
        dataHandle->ecapIPDPulseTime = HAL_getIPDPulseTime(&configHandle->ecapIPDConfig);
        HAL_1S_ClearCompStatus(&configHandle->cmpCfg);
        HAL_StopIPDPulseCount(&configHandle->ecapIPDConfig);
        return 1;
    }
    else
    {
        return 0;
    }
}

void HAL_1S_CompOffsetCalInit(const HAL_FOC_Config_t *configHandle, HAL_FOC_Data_Obj *dataHandle)
{
    /* Clear filter latch to flush any stale comparator state */
    if (configHandle->cmpCfg.compType[0] == COMP_HIGH)
    {
        DL_CMPSSLITE_clearFilterLatchHigh((CMPSS_LITE_Regs *)configHandle->cmpCfg.cmpssHandle[0]);
    }
    else
    {
        DL_CMPSSLITE_clearFilterLatchLow((CMPSS_LITE_Regs *)configHandle->cmpCfg.cmpssHandle[0]);
    }

    HAL_1S_CompCalCtx.Lo   = HAL_COMP_DAC_SWEEP_LOW_COUNTS;
    HAL_1S_CompCalCtx.Hi   = HAL_COMP_DAC_SWEEP_HIGH_COUNTS;
    HAL_1S_CompCalCtx.Done = 0U;

    /* Seed output with midpoint fallback; overwritten when binary search converges */
    dataHandle->compOffsetData[0] = HAL_COMP_DAC_SWEEP_MID_COUNTS;
}

uint8_t HAL_1S_CompOffsetCalStep(const HAL_FOC_Config_t *configHandle, HAL_FOC_Data_Obj *dataHandle)
{
    uint16_t curStatus    = 0U;
    uint16_t maskedStatus = 0U;
    uint8_t  retVal       = 0U;

    if (HAL_1S_CompCalCtx.Done != 0U)
    {
        retVal = 1U;
    }
    else if (HAL_1S_CompCalCtx.Lo >= HAL_1S_CompCalCtx.Hi)
    {
        /* Binary search converged — record result */
        dataHandle->compOffsetData[0] = HAL_1S_CompCalCtx.Lo;
        HAL_1S_CompCalCtx.Done        = 1U;

        /* Calibration complete — reprogram OC limit using calibrated offset,
         * then clear any comparator faults that tripped during the sweep. */
        HAL_1S_setCompIlimConfig(*dataHandle->pOverCurLimA, configHandle, dataHandle);
        HAL_1S_ClearCompStatus(&configHandle->cmpCfg);
        HAL_1S_FOC_clearMtrFaultStatus(configHandle);

        retVal = 1U;
    }
    else
    {
        /* Compute midpoint and write to DAC */
        HAL_1S_CompCalCtx.DacVal = (uint16_t)((HAL_1S_CompCalCtx.Lo + HAL_1S_CompCalCtx.Hi) / 2U);

        if (configHandle->cmpCfg.compType[0] == COMP_HIGH)
        {
            DL_CMPSSLITE_setDACValueHigh((CMPSS_LITE_Regs *)configHandle->cmpCfg.cmpssHandle[0],
                                         HAL_1S_CompCalCtx.DacVal);
        }
        else
        {
            DL_CMPSSLITE_setDACValueLow((CMPSS_LITE_Regs *)configHandle->cmpCfg.cmpssHandle[0],
                                        HAL_1S_CompCalCtx.DacVal);
        }

        /* Wait 2 ms for comparator to settle at the new DAC value */
        DL_Common_delayCycles(HAL_COMP_DAC_SETTLE_CYCLES);

        curStatus = DL_CMPSSLITE_getStatus((CMPSS_LITE_Regs *)configHandle->cmpCfg.cmpssHandle[0]);

        if (configHandle->cmpCfg.compType[0] == COMP_HIGH)
        {
            maskedStatus = (uint16_t)(curStatus & (uint16_t)DL_CMPSSLITE_STS_HI_FILOUT);
        }
        else
        {
            maskedStatus = (uint16_t)(curStatus & (uint16_t)DL_CMPSSLITE_STS_LO_FILOUT);
        }

        if (maskedStatus != 0U)
        {
            /* Vin > DAC — offset is above mid, search upper half */
            HAL_1S_CompCalCtx.Lo = HAL_1S_CompCalCtx.DacVal + 1U;
        }
        else
        {
            /* Vin < DAC — offset is at or below mid, search lower half */
            HAL_1S_CompCalCtx.Hi = HAL_1S_CompCalCtx.DacVal;
        }

        retVal = 0U;
    }

    return retVal;
}

const HAL_FOC_vTable_t hal1SFOCFnTable = {
    .Init                 = HAL_1S_FOC_Init,
    .SetPhaseVoltages     = HAL_1S_FOC_SetPhaseVoltages,
    .ReadPhaseCurrents    = HAL_1S_FOC_ReadPhaseCurrents,
    .ReadInverterVoltages = HAL_1S_FOC_ReadInverterVoltages,
    .SetCompOCLimits      = HAL_1S_FOC_SetCompOCLimits,
    .RunOffsetCalInit     = HAL_1S_FOC_RunOffsetCalInit,
    .RunOffsetCalStep     = HAL_1S_FOC_RunOffsetCalStep,
    .ConfigPWM            = HAL_1S_FOC_ConfigPWM,
    .clearMtrFaultStatus  = HAL_1S_FOC_clearMtrFaultStatus,
    .ipdInit              = HAL_1S_IPDInit,
    .ipdExit              = HAL_1S_IPDExit,
    .ipdPulseConfig       = HAL_1S_IPDPulseConfig,
    .ipdPulseDone         = HAL_1S_IPDPulseDone,
    .compOffsetCalInit    = HAL_1S_CompOffsetCalInit,
    .compOffsetCalStep    = HAL_1S_CompOffsetCalStep,
};
