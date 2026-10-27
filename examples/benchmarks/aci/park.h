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

#ifndef _PARK_H
#define _PARK_H

#include "math.h"
#include "IQmathLib.h"
#include "fastrts_tmu.h"

//
// Park Transformation Parameters
//
typedef struct
{
    _iq ds;   //!< Input: stationary d-axis stator variable
    _iq qs;   //!< Input: stationary q-axis stator variable
    _iq ang;  //!< Input: rotating angle (pu)
    _iq de;   //!< Output: rotating d-axis stator variable
    _iq qe;   //!< Output: rotating q-axis stator variable
} PARK;

//
// Default initalizer for the PARK object.
//
#define PARK_DEFAULTS                 \
    {                                 \
        0.0F, 0.0F, 0.0F, 0.0F, 0.0F, \
    }

//
// Constants
//
#ifndef TWO_PI
#define TWO_PI _IQ(6.28318530717959F)
#endif

//
// Park transform with pre-computed sin/cos (skips redundant TMU CDE calls)
//
static inline void PARK_calc_sc(PARK* v, float sin_ang, float cos_ang)
{
    v->de = _IQmpy(v->ds, cos_ang) + _IQmpy(v->qs, sin_ang);
    v->qe = _IQmpy(v->qs, cos_ang) - _IQmpy(v->ds, sin_ang);
}

#endif  //_PARK_H
