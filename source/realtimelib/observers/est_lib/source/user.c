// #############################################################################
//
//  FILE:   user.c
//
//  TITLE:  C28x InstaSPIN function for setting initialization data for the
//          CTRL, HAL, and EST modules (floating point)
//
/*
 * Copyright (C) 2026 Texas Instruments Incorporated
 *
 * All rights reserved not granted herein.
 * Limited License.
 *
 * Texas Instruments Incorporated grants a world-wide, royalty-free,
 * non-exclusive license under copyrights and patents it now or hereafter
 * owns or controls to make, have made, use, import, offer to sell and
 * sell ("Utilize") this software subject to the terms herein. With
 * respect to the foregoing patent license, such license is granted
 * solely to the extent that any such patent is necessary to Utilize the
 * software alone. The patent license shall not apply to any combinations
 * which include this software, other than combinations with devices
 * manufactured by or for TI ("TI Devices"). No hardware patent is
 * licensed hereunder.
 *
 * Redistributions must preserve existing copyright notices and reproduce
 * this license (including the above copyright notice and the disclaimer
 * and (if applicable) source code license limitations below) in the
 * documentation and/or other materials provided with the distribution.
 *
 * Redistribution and use in binary form, without modification, are
 * permitted provided that the following conditions are met:
 *   - No reverse engineering, decompilation, or disassembly of this
 *     software is permitted with respect to any software provided in
 *     binary form.
 *   - Any redistribution and use are licensed by TI for use only with
 *     TI Devices.
 *   - Nothing shall obligate TI to provide you with source code for the
 *     software licensed and provided to you in object code.
 *
 * If software source code is provided to you, modification and
 * redistribution of the source code are permitted provided that the
 * following conditions are met:
 *   - any redistribution and use of the source code, including any
 *     resulting derivative works, are licensed by TI for use only with
 *     TI Devices.
 *   - any redistribution and use of any object code compiled from the
 *     source code and any resulting derivative works, are licensed by TI
 *     for use only with TI Devices.
 *
 * Neither the name of Texas Instruments Incorporated nor the names of
 * its suppliers may be used to endorse or promote products derived from
 * this software without specific prior written permission.
 *
 * DISCLAIMER.
 *
 * THIS SOFTWARE IS PROVIDED BY TI AND TI'S LICENSORS "AS IS" AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL TI AND TI'S LICENSORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
 * BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
 * OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "user.h"

#ifdef __TMS320C28XX_CLA__
#pragma CODE_SECTION(USER_setParams, "Cla1Prog2");
#endif

#ifdef _F28002x
#pragma CODE_SECTION(USER_setParams, "user_code");
#endif

//*****************************************************************************
//
// USER_setParams
//
//*****************************************************************************
void USER_setParams(USER_Params *pUserParams)
{
    pUserParams->dcBus_nominal_V = USER_NOMINAL_DC_BUS_VOLTAGE_V;

    pUserParams->numIsrTicksPerCtrlTick = 1;
    pUserParams->numIsrTicksPerEstTick  = 1;
    pUserParams->numIsrTicksPerTrajTick = 1;

    pUserParams->numCtrlTicksPerCurrentTick = USER_NUM_ISR_TICKS_PER_CURRENT_TICK;
    pUserParams->numCtrlTicksPerSpeedTick   = USER_NUM_ISR_TICKS_PER_SPEED_TICK;

    pUserParams->numCurrentSensors = USER_NUM_CURRENT_SENSORS;
    pUserParams->numVoltageSensors = USER_NUM_VOLTAGE_SENSORS;

    pUserParams->systemFreq_MHz = USER_SYSTEM_FREQ_MHz;

    pUserParams->voltage_sf = USER_VOLTAGE_SF;

    pUserParams->current_sf = USER_CURRENT_SF;

    pUserParams->dcBusPole_rps = USER_DCBUS_POLE_rps;

    pUserParams->offsetPole_rps = USER_OFFSET_POLE_rps;

    pUserParams->speedPole_rps = USER_SPEED_POLE_rps;

    pUserParams->voltageFilterPole_rps = USER_VOLTAGE_FILTER_POLE_rps;

    pUserParams->RoverL_excFreq_Hz = USER_R_OVER_L_EXC_FREQ_Hz;

    pUserParams->maxVsMag_pu = USER_MAX_VS_MAG_PU;

    pUserParams->motor_type = USER_MOTOR_TYPE;

    pUserParams->motor_numPolePairs = USER_MOTOR_NUM_POLE_PAIRS;
    pUserParams->motor_numEncSlots  = USER_MOTOR_NUM_ENC_SLOTS;

    pUserParams->motor_ratedFlux_Wb = USER_MOTOR_RATED_FLUX_VpHz / MATH_TWO_PI;

    pUserParams->motor_Rr_d_Ohm = USER_MOTOR_Rr_Ohm;
    pUserParams->motor_Rr_q_Ohm = USER_MOTOR_Rr_Ohm;

    pUserParams->motor_Rs_a_Ohm = USER_MOTOR_Rs_Ohm;
    pUserParams->motor_Rs_b_Ohm = USER_MOTOR_Rs_Ohm;

    pUserParams->motor_Rs_d_Ohm = USER_MOTOR_Rs_Ohm;
    pUserParams->motor_Rs_q_Ohm = USER_MOTOR_Rs_Ohm;

    pUserParams->motor_Ls_d_H = USER_MOTOR_Ls_d_H;
    pUserParams->motor_Ls_q_H = USER_MOTOR_Ls_q_H;

    pUserParams->maxCurrent_A = USER_MOTOR_MAX_CURRENT_A;

    pUserParams->IdRated_A = USER_MOTOR_MAGNETIZING_CURRENT_A;

    pUserParams->Vd_sf      = USER_VD_SF;
    pUserParams->maxVsMag_V = USER_NOMINAL_DC_BUS_VOLTAGE_V;

    if ((USER_BYPASS_MOTOR_ID == 1) && (pUserParams->flag_bypassMotorId == true))
    {
#if (USER_MOTOR == Estun_EMJ_04APB22_A)
        // Estun
        pUserParams->BWc_rps = MATH_TWO_PI * 100.0;
        pUserParams->BWdelta = (float32_t)8.0;

        // 3.0 * numPolesPairs * rotorFlux_Wb / (2.0 * J_kg_m2);
        pUserParams->Kctrl_Wb_p_kgm2 = (float32_t)3.0 * pUserParams->motor_numPolePairs *
                                       pUserParams->motor_ratedFlux_Wb / (float32_t)(2.0 * USER_MOTOR_INERTIA_Kgm2);
#elif (USER_MOTOR == Estun_EMJ_04APB22_B)
        // Estun
        pUserParams->BWc_rps = MATH_TWO_PI * 100.0;
        pUserParams->BWdelta = (float32_t)8.0;

        // 3.0 * numPolesPairs * rotorFlux_Wb / (2.0 * J_kg_m2);
        pUserParams->Kctrl_Wb_p_kgm2 = (float32_t)3.0 * pUserParams->motor_numPolePairs *
                                       pUserParams->motor_ratedFlux_Wb / (float32_t)(2.0 * USER_MOTOR_INERTIA_Kgm2);

#elif (USER_MOTOR == Marathon_N56PNRA10102)
        // Marathon
        pUserParams->BWc_rps = MATH_TWO_PI * 100.0f;
        pUserParams->BWdelta = (float32_t)8.0;

        // 3.0 * numPolesPairs * rotorFlux_Wb / (2.0 * J_kg_m2);
        pUserParams->Kctrl_Wb_p_kgm2 = (float32_t)3.0 * pUserParams->motor_numPolePairs *
                                       pUserParams->motor_ratedFlux_Wb / (float32_t)(2.0 * USER_MOTOR_INERTIA_Kgm2);

#elif (USER_MOTOR == Anaheim_BLWS235D_160V)
        // Marathon
        pUserParams->BWc_rps = MATH_TWO_PI * 100.0;
        pUserParams->BWdelta = (float32_t)8.0;

        // 3.0 * numPolesPairs * rotorFlux_Wb / (2.0 * J_kg_m2);
        pUserParams->Kctrl_Wb_p_kgm2 = (float32_t)3.0 * pUserParams->motor_numPolePairs *
                                       pUserParams->motor_ratedFlux_Wb / (float32_t)(2.0 * USER_MOTOR_INERTIA_Kgm2);

#elif (USER_MOTOR == Anaheim_BLWS235D)
        // Anaheim_BLWS235D
        pUserParams->BWc_rps = MATH_TWO_PI * (float32_t)100.0;
        pUserParams->BWdelta = (float32_t)8.0;

        // 3.0 * numPolesPairs * rotorFlux_Wb / (2.0 * J_kg_m2);
        pUserParams->Kctrl_Wb_p_kgm2 = (float32_t)3.0 * pUserParams->motor_numPolePairs *
                                       pUserParams->motor_ratedFlux_Wb / (float32_t)(2.0 * USER_MOTOR_INERTIA_Kgm2);

#elif (USER_MOTOR == Anaheim_BLY172S_24V)
        // Anaheim_BLY172S_24V
        pUserParams->BWc_rps = MATH_TWO_PI * (float32_t)100.0;
        pUserParams->BWdelta = (float32_t)8.0;

        // 3.0 * numPolesPairs * rotorFlux_Wb / (2.0 * J_kg_m2);
        pUserParams->Kctrl_Wb_p_kgm2 = (float32_t)3.0 * pUserParams->motor_numPolePairs *
                                       pUserParams->motor_ratedFlux_Wb / (float32_t)(2.0 * USER_MOTOR_INERTIA_Kgm2);
#elif (USER_MOTOR == Teknic_M2310PLN04K)
        // M2310PLN04K
        pUserParams->BWc_rps = MATH_TWO_PI * (float32_t)100.0;
        pUserParams->BWdelta = (float32_t)8.0;

        // 3.0 * numPolesPairs * rotorFlux_Wb / (2.0 * J_kg_m2);
        pUserParams->Kctrl_Wb_p_kgm2 = (float32_t)3.0 * pUserParams->motor_numPolePairs *
                                       pUserParams->motor_ratedFlux_Wb / (float32_t)(2.0 * USER_MOTOR_INERTIA_Kgm2);

#elif (USER_MOTOR == Marathon_5K33GN2A)
        Marathon 56H17T2001 pUserParams->BWc_rps = MATH_TWO_PI * 100.0;
        pUserParams->BWdelta                     = (float32_t)8.0;

        // 3.0 * numPolesPairs * rotorFlux_Wb / (2.0 * J_kg_m2);
        pUserParams->Kctrl_Wb_p_kgm2 = (float32_t)3.0 * pUserParams->motor_numPolePairs *
                                       pUserParams->motor_ratedFlux_Wb / (float32_t)(2.0 * USER_MOTOR_INERTIA_Kgm2);

#elif (USER_MOTOR == Teknic_MxxxxPLNxxK)
        // MxxxxPLNxxK
        pUserParams->BWc_rps = MATH_TWO_PI * (float32_t)100.0;
        pUserParams->BWdelta = (float32_t)8.0;

        // 3.0 * numPolesPairs * rotorFlux_Wb / (2.0 * J_kg_m2);
        pUserParams->Kctrl_Wb_p_kgm2 = (float32_t)3.0 * pUserParams->motor_numPolePairs *
                                       pUserParams->motor_ratedFlux_Wb / (float32_t)(2.0 * USER_MOTOR_INERTIA_Kgm2);

#else
        pUserParams->BWc_rps = MATH_TWO_PI * (float32_t)1000.0;
        pUserParams->BWdelta = (float32_t)40.0;

        // 3.0 * pUserParams->motor_numPolePairs * 0.1 / (2.0 * 0.00001);
        pUserParams->Kctrl_Wb_p_kgm2 =
            (float32_t)3.0 * pUserParams->motor_numPolePairs * (float32_t)(0.001f) / (float32_t)(2.0f * 1000.0f);
#endif
    }
    else
    {
        pUserParams->flag_bypassMotorId = false;

        pUserParams->BWc_rps = MATH_TWO_PI * (float32_t)100.0;
        pUserParams->BWdelta = (float32_t)8.0;

        // 3.0 * pUserParams->motor_numPolePairs * 0.1 / (2.0 * 0.00001);
        pUserParams->Kctrl_Wb_p_kgm2 =
            (float32_t)3.0 * pUserParams->motor_numPolePairs * (float32_t)(0.001) / (float32_t)(2.0 * 0.000001);
    }

    pUserParams->angleDelayed_sf_sec = (float32_t)0.5 * USER_CTRL_PERIOD_sec;

    pUserParams->fluxExcFreq_Hz = USER_MOTOR_FLUX_EXC_FREQ_Hz;

    pUserParams->ctrlWaitTime[CTRL_STATE_ERROR]  = 0;
    pUserParams->ctrlWaitTime[CTRL_STATE_IDLE]   = 0;
    pUserParams->ctrlWaitTime[CTRL_STATE_ONLINE] = 0;

    pUserParams->estWaitTime[EST_STATE_ERROR]  = 0;
    pUserParams->estWaitTime[EST_STATE_IDLE]   = 0;
    pUserParams->estWaitTime[EST_STATE_ROVERL] = (int32_t)(5.0 * USER_EST_FREQ_Hz);
    pUserParams->estWaitTime[EST_STATE_RS]     = 0;
    pUserParams->estWaitTime[EST_STATE_RAMPUP] =
        (int32_t)((USER_MOTOR_FLUX_EXC_FREQ_Hz / USER_MAX_ACCEL_Hzps + (float32_t)1.0) * USER_EST_FREQ_Hz);
    pUserParams->estWaitTime[EST_STATE_CONSTSPEED]      = (int32_t)(1.0 * USER_EST_FREQ_Hz);
    pUserParams->estWaitTime[EST_STATE_IDRATED]         = (int32_t)(20.0 * USER_EST_FREQ_Hz);
    pUserParams->estWaitTime[EST_STATE_RATEDFLUX_OL]    = (int32_t)(1.0 * USER_EST_FREQ_Hz);
    pUserParams->estWaitTime[EST_STATE_RATEDFLUX]       = 0;
    pUserParams->estWaitTime[EST_STATE_RAMPDOWN]        = (int32_t)(0.0 * USER_EST_FREQ_Hz);
    pUserParams->estWaitTime[EST_STATE_LOCKROTOR]       = 0;
    pUserParams->estWaitTime[EST_STATE_LS]              = 0;
    pUserParams->estWaitTime[EST_STATE_RR]              = (int32_t)(5.0 * USER_EST_FREQ_Hz);
    pUserParams->estWaitTime[EST_STATE_MOTORIDENTIFIED] = 0;
    pUserParams->estWaitTime[EST_STATE_ONLINE]          = 0;

    pUserParams->FluxWaitTime[EST_FLUX_STATE_ERROR] = 0;
    pUserParams->FluxWaitTime[EST_FLUX_STATE_IDLE]  = 0;
    pUserParams->FluxWaitTime[EST_FLUX_STATE_CL1]   = (int32_t)(10.0 * USER_EST_FREQ_Hz);
    pUserParams->FluxWaitTime[EST_FLUX_STATE_CL2]   = (int32_t)(0.2 * USER_EST_FREQ_Hz);
    pUserParams->FluxWaitTime[EST_FLUX_STATE_FINE]  = (int32_t)(20.0 * USER_EST_FREQ_Hz);
    pUserParams->FluxWaitTime[EST_FLUX_STATE_DONE]  = 0;

    pUserParams->LsWaitTime[EST_LS_STATE_ERROR]  = 0;
    pUserParams->LsWaitTime[EST_LS_STATE_IDLE]   = 0;
    pUserParams->LsWaitTime[EST_LS_STATE_RAMPUP] = (int32_t)(10.0 * USER_EST_FREQ_Hz);
    pUserParams->LsWaitTime[EST_LS_STATE_COARSE] = (int32_t)(30.0 * USER_EST_FREQ_Hz);
    pUserParams->LsWaitTime[EST_LS_STATE_FINE]   = (int32_t)(30.0 * USER_EST_FREQ_Hz);
    pUserParams->LsWaitTime[EST_LS_STATE_DONE]   = 0;

    pUserParams->RrWaitTime[EST_RR_STATE_ERROR]  = 0;
    pUserParams->RrWaitTime[EST_RR_STATE_IDLE]   = 0;
    pUserParams->RrWaitTime[EST_RR_STATE_RAMPUP] = (int32_t)(1.0 * USER_EST_FREQ_Hz);
    pUserParams->RrWaitTime[EST_RR_STATE_COARSE] = (int32_t)(10.0 * USER_EST_FREQ_Hz);
    pUserParams->RrWaitTime[EST_RR_STATE_FINE]   = (int32_t)(30.0 * USER_EST_FREQ_Hz);
    pUserParams->RrWaitTime[EST_RR_STATE_DONE]   = 0;

    pUserParams->RsWaitTime[EST_RS_STATE_ERROR]  = 0;
    pUserParams->RsWaitTime[EST_RS_STATE_IDLE]   = 0;
    pUserParams->RsWaitTime[EST_RS_STATE_RAMPUP] = (int32_t)(1.0 * USER_EST_FREQ_Hz);
    pUserParams->RsWaitTime[EST_RS_STATE_COARSE] = (int32_t)(2.0 * USER_EST_FREQ_Hz);
    pUserParams->RsWaitTime[EST_RS_STATE_FINE]   = (int32_t)(10.0 * USER_EST_FREQ_Hz);
    pUserParams->RsWaitTime[EST_RS_STATE_DONE]   = 0;

    pUserParams->trajWaitTime[EST_TRAJ_STATE_ERROR]  = 0;
    pUserParams->trajWaitTime[EST_TRAJ_STATE_IDLE]   = 0;
    pUserParams->trajWaitTime[EST_TRAJ_STATE_EST]    = 0;
    pUserParams->trajWaitTime[EST_TRAJ_STATE_ONLINE] = 0;

    pUserParams->estFreq_Hz  = USER_EST_FREQ_Hz;
    pUserParams->ctrlFreq_Hz = USER_CTRL_FREQ_Hz;
    pUserParams->trajFreq_Hz = USER_TRAJ_FREQ_Hz;

    pUserParams->pwmPeriod_usec = USER_PWM_PERIOD_usec;
    pUserParams->ctrlPeriod_sec = USER_CTRL_PERIOD_sec;

    pUserParams->maxAccel_Hzps = USER_MAX_ACCEL_Hzps;

    pUserParams->maxCurrent_resEst_A = USER_MOTOR_RES_EST_CURRENT_A;
    pUserParams->maxCurrent_indEst_A = USER_MOTOR_IND_EST_CURRENT_A;

    pUserParams->maxCurrentDelta_A    = USER_MAX_CURRENT_DELTA_A;
    pUserParams->maxCurrentDelta_pw_A = USER_MAX_CURRENT_DELTA_PW_A;

    pUserParams->IdRated_delta_A = USER_IDRATED_DELTA_A;

    pUserParams->forceAngleFreq_Hz = USER_FORCE_ANGLE_FREQ_Hz;

    pUserParams->indEst_speedMaxFraction = USER_SPEEDMAX_FRACTION_FOR_L_IDENT;

    pUserParams->IdRatedFraction_indEst = USER_IDRATED_FRACTION_FOR_L_IDENT;

    pUserParams->pwGain = USER_PW_GAIN;

    pUserParams->Kp_min_VpA = (float32_t)0.001;
    pUserParams->Kp_max_VpA = (float32_t)1000.0;

    pUserParams->RoverL_Kp_sf   = USER_R_OVER_L_KP_SF;
    pUserParams->RoverL_min_rps = MATH_TWO_PI * (float32_t)5.0;
    pUserParams->RoverL_max_rps = MATH_TWO_PI * (float32_t)5000.0;

    pUserParams->oneOverDcBus_min_invV = (float32_t)1.0 / (float32_t)400.0;
    pUserParams->oneOverDcBus_max_invV = (float32_t)1.0 / (float32_t)10.0;

    pUserParams->Ls_d_H           = (float32_t)1.0e-6;
    pUserParams->Ls_q_H           = (float32_t)1.0e-6;
    pUserParams->Ls_coarseDelta_H = (float32_t)0.0000001;
    pUserParams->Ls_fineDelta_H   = (float32_t)0.00000001;
    pUserParams->Ls_min_H         = (float32_t)0.000001;
    pUserParams->Ls_max_H         = (float32_t)100.0;

    pUserParams->Rr_Ohm             = (float32_t)0.0;
    pUserParams->Rr_coarseDelta_Ohm = (float32_t)0.0001;
    pUserParams->Rr_fineDelta_Ohm   = (float32_t)0.00001;
    pUserParams->Rr_min_Ohm         = (float32_t)0.0;
    pUserParams->Rr_max_Ohm         = (float32_t)1000.0;

    pUserParams->Rs_Ohm             = (float32_t)0.0;
    pUserParams->Rs_coarseDelta_Ohm = (float32_t)0.01;
    pUserParams->Rs_fineDelta_Ohm   = (float32_t)0.00001;
    pUserParams->Rs_min_Ohm         = (float32_t)0.001;
    pUserParams->Rs_max_Ohm         = (float32_t)1000.0;

    pUserParams->RsOnLine_DeltaInc_Ohm = (float32_t)0.00001;
    pUserParams->RsOnLine_DeltaDec_Ohm = (float32_t)0.00001;
    pUserParams->RsOnLine_min_Ohm      = (float32_t)0.001;
    pUserParams->RsOnLine_max_Ohm      = (float32_t)1000.0;

    pUserParams->RsOnLine_angleDelta_rad = (float32_t)0.00001;
    pUserParams->RsOnLine_pole_rps       = MATH_TWO_PI * (float32_t)0.2;

    pUserParams->flag_bypassMotorId = USER_BYPASS_MOTOR_ID;

    pUserParams->maxFrequency_Hz = USER_MAXIMUM_SCALE_FREQ_Hz;

    return;
}  // end of USER_setParams() function

// end of file
