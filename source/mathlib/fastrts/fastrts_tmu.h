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

/**
 * \defgroup MATHLIB_FASTRTS FAST RTS TMU API
 * \ingroup MATHLIB
 *
 * TMU-accelerated redefinitions of standard math library (math.h) functions.
 * Include this top-level header to automatically select the correct
 * architecture-specific implementation:
 *
 * - **C29x** (`__c29__` defined): includes \ref MATHLIB_FASTRTS_C29X
 *   implemented in fastrts_tmu_c29x.h using `__builtin_c29_*` intrinsics.
 *
 * - **ARM** (default): includes \ref MATHLIB_FASTRTS_ARM
 *   implemented in fastrts_tmu_arm_cde.h using ARM CDE intrinsics.
 *   \note TMU is only supported on some TI devices having ARM M33 which have TMU enabled
 *    via CDE extention
 * @{
 */

#ifndef FASTRTS_TMU_H_
#define FASTRTS_TMU_H_

/* ========================================================================== */
/*                 Public Definitions and Macros                              */
/* ========================================================================== */

/** \brief 2*PI const define. Not be used directly by end application. */
#define FASTRTS_TMU_TWO_PI     (6.28318530717959F)
/** \brief PI const define. Not be used directly by end application. */
#define FASTRTS_TMU_PI         (3.14159265358979F)
/** \brief PI/2 const define. Not be used directly by end application. */
#define FASTRTS_TMU_HALF_PI    (1.57079632679490F)
/** \brief Inverse 2*PI const define. Not be used directly by end application. */
#define FASTRTS_TMU_INV_2PI    (0.15915494309190F)
/** \brief Scale value to apply for logf output. Not be used directly by end application. */
#define FASTRTS_TMU_LOGF_SCALE (0.6931471805F)
/** \brief log2(e) scale factor for expf input. Not be used directly by end application. */
#define FASTRTS_TMU_LOG2E      (1.44269504F)

#if defined(__c29__)
#include "fastrts_tmu_c29x.h"
#else
#include "fastrts_tmu_arm_cde.h"
#endif

/**@}*/

/**
 * \defgroup MATHLIB MATHLIB API
 */

#endif /* FASTRTS_TMU_H_ */
