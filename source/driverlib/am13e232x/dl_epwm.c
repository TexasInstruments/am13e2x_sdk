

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

#include "dl_epwm.h" /* EPWM DriverLib header file */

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

void DL_EPWM_calibrateHRPWMScaleFactor(HRPWMCAL_Regs *hrpwmcalHwRegsPtr, DL_EPWM_HRCalContext *hrCalContextPtr,
                                       int32_t *calibrationStatusPtr)
{
    ASSERT(hrCalContextPtr != NULL);
    ASSERT(calibrationStatusPtr != NULL);

    if (hrCalContextPtr != NULL && calibrationStatusPtr != NULL)
    {
        float    denominator;
        uint16_t numerator;

        *calibrationStatusPtr =
            DL_EPWM_HRPWMCALIBRATION_INCOMPLETE; /* Calibration status remains DL_EPWM_HRPWMCALIBRATION_INCOMPLETE until
                                                    calibration completes. */

        /* SFO MEP Calibration State Machine. */
        switch (hrCalContextPtr->TaskPtr)
        {
            case 0: /* General Initialization. */
                /* Clear all bits. */
                DL_Common_regWr16(&(hrpwmcalHwRegsPtr->HRPWR), 0x0U);
                /* Set the counter period. */
                DL_Common_regWr16(&(hrpwmcalHwRegsPtr->HRPRD), (uint16_t)DL_EPWM_HRPWM_SFO_CAL_PERIOD);
                /* Eliminate delay in counter start (CNTSEL=1), enable lump delay (TESTSEL=1)
                 * & turn on the calibration logic (CALPWRON=1). */
                DL_Common_reg16SetBits(&(hrpwmcalHwRegsPtr->HRPWR),
                                       (HRPWMCAL_HRPWR_CNTSEL_MASK | HRPWMCAL_HRPWR_TESTSEL_MASK));
                DL_Common_reg16SetBits(&(hrpwmcalHwRegsPtr->HRPWR), HRPWMCAL_HRPWR_CALPWRON_MASK);
                /* Initialize variables. */
                hrCalContextPtr->Hrc1    = 0U;
                hrCalContextPtr->Hrc2    = 0U;
                hrCalContextPtr->TaskPtr = 1U;
                break;

            case 1: /* Initialization for 1st run. */
                /* The logic should be reinitialized before every calibration run.
                 * Clear all bits in HRPWR. */
                DL_Common_regWr16(&(hrpwmcalHwRegsPtr->HRPWR), 0x0U);
                /* Fix for missing initialization of HRPRD. */
                DL_Common_regWr16(&(hrpwmcalHwRegsPtr->HRPRD), (uint16_t)DL_EPWM_HRPWM_SFO_CAL_PERIOD);
                /* Configure # MEP steps A (1st point) in DCAL mode. This should be
                 * done before powering the CAL logic on. */
                DL_Common_regWr16(&(hrpwmcalHwRegsPtr->HRCAL), (uint16_t)DL_EPWM_HRPWM_SFO_MEP_STEP_A);
                /* Eliminate delay in counter start (CNTSEL=1), enable lump delay (TESTSEL=1)
                 * & turn on the calibration logic (CALPWRON=1). */
                DL_Common_reg16SetBits(&(hrpwmcalHwRegsPtr->HRPWR),
                                       (HRPWMCAL_HRPWR_CNTSEL_MASK | HRPWMCAL_HRPWR_TESTSEL_MASK));
                DL_Common_reg16SetBits(&(hrpwmcalHwRegsPtr->HRPWR), HRPWMCAL_HRPWR_CALPWRON_MASK);
                /* Manually clear HRCNT0 & HRCNT1 to be safe. */
                DL_Common_regWr16(&(hrpwmcalHwRegsPtr->HRCNT0), 0x0U);
                DL_Common_regWr16(&(hrpwmcalHwRegsPtr->HRCNT1), 0x0U);
                /* Start calibration. */
                DL_Common_reg16SetBits(&(hrpwmcalHwRegsPtr->HRPWR), HRPWMCAL_HRPWR_CALSTART_MASK);
                /* Update task pointer to next case for next call. */
                hrCalContextPtr->TaskPtr = 2U;
                break;

            case 2: /* Wait for 1st run to complete. */
                /* If calibration is not complete, exit and check again in next function call.
                 * CALSTS becomes zero when HRCNT1 value equals HRPRD value or 0xFFFFU. */
                if ((DL_Common_regRd16(&(hrpwmcalHwRegsPtr->HRPWR)) & HRPWMCAL_HRPWR_CALSTS_MASK) == 0x0U)
                {
                    /* Stop calibration. This bit is NOT automatically cleared. */
                    DL_Common_reg16ClearBits(&(hrpwmcalHwRegsPtr->HRPWR), HRPWMCAL_HRPWR_CALSTART_MASK);
                    /* Get 1st count in HRCNT0 (# of ring osc oscillations). */
                    hrCalContextPtr->Hrc1    = DL_Common_regRd16(&(hrpwmcalHwRegsPtr->HRCNT0));
                    /* Update task pointer to next case for next call. */
                    hrCalContextPtr->TaskPtr = 3U;
                    /* Power down the calibration logic. */
                    DL_Common_reg16ClearBits(&(hrpwmcalHwRegsPtr->HRPWR), HRPWMCAL_HRPWR_CALPWRON_MASK);
                }
                break;

            case 3: /* Initialization for 2nd run. */
                /* Clear all bits in HRPWR. */
                DL_Common_regWr16(&(hrpwmcalHwRegsPtr->HRPWR), 0x0U);
                /* Configure # MEP steps B (2nd point) in DCAL mode. This should be
                 * done before powering the CAL logic on. */
                DL_Common_regWr16(&(hrpwmcalHwRegsPtr->HRCAL), (uint16_t)DL_EPWM_HRPWM_SFO_MEP_STEP_B);
                /* Eliminate delay in counter start (CNTSEL=1), enable lump delay (TESTSEL=1)
                 * & turn on the calibration logic (CALPWRON=1). */
                DL_Common_reg16SetBits(&(hrpwmcalHwRegsPtr->HRPWR),
                                       (HRPWMCAL_HRPWR_CNTSEL_MASK | HRPWMCAL_HRPWR_TESTSEL_MASK));
                DL_Common_reg16SetBits(&(hrpwmcalHwRegsPtr->HRPWR), HRPWMCAL_HRPWR_CALPWRON_MASK);
                /* Manually clear HRCNT0 & HRCNT1 to be safe. */
                DL_Common_regWr16(&(hrpwmcalHwRegsPtr->HRCNT0), 0x0U);
                DL_Common_regWr16(&(hrpwmcalHwRegsPtr->HRCNT1), 0x0U);
                /* Start calibration. */
                DL_Common_reg16SetBits(&(hrpwmcalHwRegsPtr->HRPWR), HRPWMCAL_HRPWR_CALSTART_MASK);
                /* Move to next case when the function is called the next time. */
                hrCalContextPtr->TaskPtr = 4U;
                break;

            case 4: /* Wait for 2nd run to complete. */
                /* If calibration is not complete, exit and check again next function call. */
                if ((DL_Common_regRd16(&(hrpwmcalHwRegsPtr->HRPWR)) & HRPWMCAL_HRPWR_CALSTS_MASK) == 0x0U)
                {
                    /* Stop calibration. This bit is NOT automatically cleared. */
                    DL_Common_reg16ClearBits(&(hrpwmcalHwRegsPtr->HRPWR), HRPWMCAL_HRPWR_CALSTART_MASK);
                    /* Get the count from HRCNT0 (# of ring osc oscillations). */
                    hrCalContextPtr->Hrc2    = DL_Common_regRd16(&(hrpwmcalHwRegsPtr->HRCNT0));
                    /* Move to next case when the function is called the next time. */
                    hrCalContextPtr->TaskPtr = 5U;
                    /* Power down the calibration logic. */
                    DL_Common_reg16ClearBits(&(hrpwmcalHwRegsPtr->HRPWR), HRPWMCAL_HRPWR_CALPWRON_MASK);
                }
                break;

            case 5: /* Process diagnostics data. */
            {
                /* Guard against division by zero if either counter value was not captured. */
                if ((hrCalContextPtr->Hrc1 == 0U) || (hrCalContextPtr->Hrc2 == 0U))
                {
                    hrCalContextPtr->TaskPtr = 1U;
                    *calibrationStatusPtr    = DL_EPWM_HRPWMCALIBRATION_ERROR;
                    break;
                }
                /* Calculate MEP delay time in 1 SYSCLK cycle. */
                denominator = ((1.0F / (float)hrCalContextPtr->Hrc2) - (1.0F / (float)hrCalContextPtr->Hrc1)) *
                              (float)DL_EPWM_HRPWM_SFO_CAL_PERIOD;
                /* Guard against division by zero if both counters captured the same value. */
                if (denominator == 0.0F)
                {
                    hrCalContextPtr->TaskPtr = 1U;
                    *calibrationStatusPtr    = DL_EPWM_HRPWMCALIBRATION_ERROR;
                    break;
                }
                /* Calculate # of MEP steps. */
                numerator             = (uint16_t)((DL_EPWM_HRPWM_SFO_MEP_STEP_B - DL_EPWM_HRPWM_SFO_MEP_STEP_A) * 2U);
                /* Calculate MEP scale factor. */
                float mepScaleFactorF = ((float)numerator / denominator) + 0.5F;
                hrCalContextPtr->MEPScaleFactor = (uint16_t)mepScaleFactorF;
                /* Update the task pointer to MEP1 calibration initialization task for next call. */
                hrCalContextPtr->TaskPtr        = 1U;
                /* Update calibrationStatusPtr & assign scale factor value to HRMSTEP register. */
                if (hrCalContextPtr->MEPScaleFactor > 255U)
                {
                    *calibrationStatusPtr = DL_EPWM_HRPWMCALIBRATION_ERROR;
                }
                else
                {
                    /* Update HRMSTEP register only with DCAL result. */
                    DL_Common_regWr16(&(hrpwmcalHwRegsPtr->HRMSTEP), (uint16_t)hrCalContextPtr->MEPScaleFactor);
                    *calibrationStatusPtr = DL_EPWM_HRPWMCALIBRATION_COMPLETE;
                }
                break;
            }

            default:
                break;
        }
    }
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
