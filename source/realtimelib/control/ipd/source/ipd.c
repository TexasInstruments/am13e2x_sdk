// #############################################################################
//
//  FILE:   ipd.c
//
//  TITLE:  ARM M33 Initial Position Detection (IPD) library (floating point)
//
// #############################################################################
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
// #############################################################################
#include "ipd.h"
#include "ipd_lib.h"
#include "hal_foc_interface.h"
#include <string.h>
#include "Platform_Types.h"

static void ipdClearTimes(IPD_Obj *);

/* Timer overflows allowed before triggering timeout fault */
#define IPD_TIMER_OVERFLOW_LMT (5)

//*****************************************************************************
//
// IPD_mem_init
//
//*****************************************************************************

IPD_Handle IPD_memInit(void *pMemory, const size_t numBytes)
{
    IPD_Handle handle;

    if ((int16_t)numBytes < (int16_t)sizeof(IPD_Obj))
    {
        return ((IPD_Handle)NULL);
    }

    //
    // assign the handle
    //
    handle = (IPD_Handle)pMemory;

    return (handle);
}

// end of file

void ipdInit(IPD_Obj *pIpd)
{
    pIpd->cycleCount = 0;

    pIpd->pulseToPulseCount = 0;

    pIpd->vector = VOLTAGE_VECTOR_AC;

    ipdClearTimes(pIpd);
}

void ipdRun(IPD_Obj *pIpd)
{
    switch (pIpd->state)
    {
        case IPD_INIT:
            ipdInit(pIpd);

            HAL_ipdInit(pIpd->halInterface);
            pIpd->state = IPD_VECTOR_CONFIG;

            break;

        case IPD_VECTOR_CONFIG:
            pIpd->waitState   = WAIT_GET_T1;
            pIpd->overflowCnt = 0;

            HAL_ipdPulseConfig(pIpd->vector, pIpd->halInterface);

            pIpd->state = IPD_RUN;
            break;

        case IPD_RUN:
            pIpd->pulseToPulseCount++;
            // Look for the TZ Event
            if (HAL_ipdPulseDone(pIpd->halInterface))
            {
                pIpd->pulseToPulseCountMax = pIpd->pulseToPulseCount << 1;
                pIpd->pulseToPulseCount    = 0;
                pIpd->state                = IPD_WAIT_CURRENT_DECAY;

                pIpd->timeRise[pIpd->vector] += pIpd->halInterface->halFOCDataHandle->ecapIPDPulseTime;

                if (pIpd->halInterface->halFOCDataHandle->ecapIPDPulseTime == 0)
                {
                    pIpd->state = IPD_FAULT;
                }
            }
            if (pIpd->pulseToPulseCount > pIpd->noMotorFaultCount)
            {
                pIpd->state = IPD_FAULT;
            }
            break;

        case IPD_WAIT_COMPLETE:
            pIpd->pulseToPulseCount++;
            pIpd->state = IPD_SET_NEXT_VECTOR;
            break;

        case IPD_SET_NEXT_VECTOR:
            pIpd->pulseToPulseCount++;
            pIpd->vector++;
            if (pIpd->vector >= VOLTAGE_VECTOR_MAX)
            {
                pIpd->vector = VOLTAGE_VECTOR_AC;
                pIpd->cycleCount++;
            }

            if (pIpd->cycleCount >= pIpd->cycleCountMax)
            {
                pIpd->state = IPD_CALC_ROTOR_POSITION;
            }
            else
            {
                pIpd->pulseToPulseCount = 0;
                pIpd->state             = IPD_VECTOR_CONFIG;
            }
            break;

        case IPD_WAIT_CURRENT_DECAY:
            if (pIpd->pulseToPulseCount >= pIpd->pulseToPulseCountMax)
            {
                pIpd->pulseToPulseCount = 0;
                pIpd->state             = IPD_WAIT_COMPLETE;
            }
            else
            {
                pIpd->pulseToPulseCount++;
            }
            break;

        case IPD_CALC_ROTOR_POSITION:
            /* Call library function to calculate rotor position */
            /* Input: rise time array, Output: rotor position angle */
            pIpd->rotorPosition = IPD_calcRotorPosition(pIpd->timeRise);

            pIpd->state = IPD_CALC_ANGLE;
            break;

        case IPD_CALC_ANGLE:

            HAL_ipdExit(pIpd->halInterface);

            pIpd->angle =
                pIpd->rotorPosition;  // Add or subtract 90 degrees for the Final Applied Torque vector in Open Loop
            pIpd->state = IPD_COMPLETE;
            break;

        case IPD_COMPLETE:

            break;

        case IPD_FAULT:
            HAL_ipdExit(pIpd->halInterface);

            break;

        default:
            pIpd->state = IPD_INIT;
            break;
    }
}

static void ipdClearTimes(IPD_Obj *pIpd)
{
    memset((void *)pIpd->timeRise, 0, VOLTAGE_VECTOR_MAX * sizeof(int32_t));
}
