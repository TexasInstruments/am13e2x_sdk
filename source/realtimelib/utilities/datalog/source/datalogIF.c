// ##############################################################################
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

//------------------------------------------------------------------------------
//!
//! MotorControl SDK
//!
//! \file   libraries/utilities/datalog/source/datalog.c
//! \brief  Portable C fixed point code.  These functions define the
//!         data logging (DATALOG) module routines
//!
//------------------------------------------------------------------------------

// the includes
#include "datalogIF.h"

// **************************************************************************
// the defines

// **************************************************************************
// the globals
#if defined(DATALOGI4_EN) || defined(DATALOGF4_EN) || defined(DATALOGF2_EN)

#if defined(DATALOGF2_EN)
DATALOG_Obj    datalog;
DATALOG_Handle datalogHandle;  //!< the handle for the Datalog object

float32_t datalogBuff1[DATA_LOG_BUFF_SIZE + DATA_SIZE_EXT];
float32_t datalogBuff2[DATA_LOG_BUFF_SIZE + DATA_SIZE_EXT];

#elif defined(DATALOGF4_EN)
DATALOG_Obj    datalog;
DATALOG_Handle datalogHandle;  //!< the handle for the Datalog object

#pragma DATA_SECTION(datalog, "datalog_data");
#pragma DATA_SECTION(datalogHandle, "datalog_data");

float32_t datalogBuff1[DATA_LOG_BUFF_SIZE + DATA_SIZE_EXT];
float32_t datalogBuff2[DATA_LOG_BUFF_SIZE + DATA_SIZE_EXT];
float32_t datalogBuff3[DATA_LOG_BUFF_SIZE + DATA_SIZE_EXT];
float32_t datalogBuff4[DATA_LOG_BUFF_SIZE + DATA_SIZE_EXT];

#pragma DATA_SECTION(datalogBuff1, "datalog_data");
#pragma DATA_SECTION(datalogBuff2, "datalog_data");
#pragma DATA_SECTION(datalogBuff3, "datalog_data");
#pragma DATA_SECTION(datalogBuff4, "datalog_data");
#elif defined(DATALOGI4_EN)
DATALOG_Obj    datalog;
DATALOG_Handle datalogHandle;  //!< the handle for the Datalog object

int16_t datalogBuff1[DATA_LOG_BUFF_SIZE + DATA_SIZE_EXT];
int16_t datalogBuff2[DATA_LOG_BUFF_SIZE + DATA_SIZE_EXT];
int16_t datalogBuff3[DATA_LOG_BUFF_SIZE + DATA_SIZE_EXT];
int16_t datalogBuff4[DATA_LOG_BUFF_SIZE + DATA_SIZE_EXT];

#pragma DATA_SECTION(datalogBuff1, "datalog_data");
#pragma DATA_SECTION(datalogBuff2, "datalog_data");
#pragma DATA_SECTION(datalogBuff3, "datalog_data");
#pragma DATA_SECTION(datalogBuff4, "datalog_data");
#endif  // DATALOGI4_EN || DATALOGF2_EN

// **************************************************************************
// the functions

DATALOG_Handle DATALOGIF_init(void *pMemory, const size_t numBytes)
{
    DATALOG_Handle handle;

    if (numBytes < sizeof(DATALOG_Obj))
    {
        return ((DATALOG_Handle)NULL);
    }

    // assign the handle
    handle = (DATALOG_Handle)pMemory;

    DATALOG_Obj *obj = (DATALOG_Obj *)handle;

#if defined(DATALOGI4_EN)
    uint16_t cnt;

    for (cnt = 0; cnt < DATA_LOG_BUFF_NUM; cnt++)
    {
        obj->faultCount[cnt] = 0;

        obj->maxValue[cnt] = 2048 + 50;
        obj->minValue[cnt] = 2048 - 50;

        obj->flagEnable[cnt] = false;
    }

    obj->maxValue[0] = 50;
    obj->minValue[0] = 0;
#endif  // DATALOGI4_EN

    obj->cntr = 0;
    obj->size = DATA_LOG_BUFF_SIZE;

    obj->scaleCnt    = 0;
    obj->scaleFactor = DATA_LOG_SCALE_FACTOR;

    return (handle);
}  // end of DATALOG_init() function

#endif  // DATALOGI4_EN || DATALOGF4_EN || DATALOGF2_EN

// end of file
