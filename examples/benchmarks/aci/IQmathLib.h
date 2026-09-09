// #############################################################################
//
//  FILE:   IQmathLib.h
//
//  TITLE:  IQ Math Library - Float-mode wrapper for AM13E2X ACI benchmark.
//
//          In FLOAT_MATH mode all _iq operations map directly to single-
//          precision float arithmetic so that the same algorithm source can
//          run without a fixed-point library dependency.
//
// #############################################################################
//
//  Copyright (C) 2026 Texas Instruments Incorporated - http://www.ti.com
//
//  Redistribution and use in source and binary forms, with or without
//  modification, are permitted provided that the following conditions
//  are met:
//
//    Redistributions of source code must retain the above copyright
//    notice, this list of conditions and the following disclaimer.
//
//    Redistributions in binary form must reproduce the above copyright
//    notice, this list of conditions and the following disclaimer in the
//    documentation and/or other materials provided with the distribution.
//
//    Neither the name of Texas Instruments Incorporated nor the names of
//    its contributors may be used to endorse or promote products derived
//    from this software without specific prior written permission.
//
//  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
//  "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
//  LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
//  A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
//  OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
//  SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
//  LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
//  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
//  THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
//  (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
//  OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
//  $
// #############################################################################

#ifndef IQMATHLIB_H
#define IQMATHLIB_H

#include <math.h>
#include <stdint.h>

//
// Base type: single-precision float
//
typedef float _iq;

//
// Literal conversion (no-op in float mode)
//
#define _IQ(A) ((float)(A))

//
// Arithmetic operations
//
#define _IQmpy(A, B) ((A) * (B))
#define _IQmpy2(A)   ((A) * 2.0f)
#define _IQdiv(A, B) ((A) / (B))
#define _IQdiv2(A)   ((A) * 0.5f)
#define _IQabs(A)    fabsf(A)
#define _IQsqrt(A)   sqrtf(A)

//
// Trigonometric operations
//
#define _IQatan2(A, B) atan2f((A), (B))
#define _IQsin(A)      sinf(A)
#define _IQcos(A)      cosf(A)

//
// Mixed-type multiply returning integer (long):
//   result = (long)(A * B)
//
#define _IQmpyI32int(A, B) ((long)((float)(A) * (float)(B)))

#endif /* IQMATHLIB_H */
