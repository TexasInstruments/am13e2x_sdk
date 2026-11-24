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
 * \defgroup MATHLIB_FASTRTS_C29X FAST RTS C29x TMU API
 * \ingroup MATHLIB_FASTRTS
 *
 * C29x TMU built-in redefinitions of standard math library (math.h) functions.
 * Include fastrts_tmu.h (top-level) rather than including this file directly.
 *
 * ### Architecture notes
 *
 * The C29x TMU provides hardware acceleration via dedicated instructions.
 * The compiler exposes the following built-in functions:
 *   - `__builtin_c29_i32_sqrtf32_m(x)`   — square root (SQRTF32)
 *   - `__builtin_c29_i32_fracf32_m(x)`   — fractional part (FRACF32)
 *   - `__builtin_c29_i32_puatanf32_m(x)` — per-unit arctangent (PUATANF32)
 *   - `__builtin_c29_i32_log2f32_m(x)`   — base-2 logarithm (LOG2F32)
 *   - `__builtin_c29_i32_iexp2f32_m(x)`  — base-2 inverse exponential (IEXP2F32)
 *   - `__builtin_c29_quadf32(flags,y,x)` — quadrant correction (QUADF32)
 *
 * ### sinf / cosf / divf
 *
 * The C29x compiler does not expose explicit built-in functions for SINPUF32,
 * COSPUF32, or DIVF32. These instructions are emitted automatically when the
 * compiler option `-ffast-math` (or `--fp_mode=relaxed`) is active.
 * Therefore `sinf`, `cosf`, and the `/` operator are **not** remapped by this
 * header; they rely on the build-system enabling `-ffast-math`.
 *
 * @{
 */

#ifndef FASTRTS_TMU_C29X_H_
#define FASTRTS_TMU_C29X_H_

#include <stdint.h>
#include "Std_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/**
 * \brief sqrtf — hardware square root using C29x SQRTF32 instruction
 *
 * \param[in] x Input value (must be >= 0)
 *
 * \return sqrt(x)
 */
static inline float32 sqrtf_tmu(float32 x)
{
    return __builtin_c29_i32_sqrtf32_m(x);
}

/**
 * \brief atan2f — four-quadrant arctangent using C29x QUADF32 + PUATANF32
 *
 * Computes atan2(y, x) in radians via per-unit arctangent and quadrant
 * correction. The PUATANF32 instruction returns a per-unit angle (0..1
 * maps to 0..2*PI). The QUADF32 instruction adds the quadrant offset.
 * Both results are scaled by 2*PI to produce radians.
 *
 * \param[in] y Numerator (opposite side)
 * \param[in] x Denominator (adjacent side)
 *
 * \return atan2(y, x) in radians, range (-PI, PI]
 */
static inline float32 atan2f_tmu(float32 y, float32 x)
{
    uint32_t flags;
    float32  y_copy = y;
    float32  x_copy = x;
    float32  quad;
    float32  puatan;
    float32  retval;

    /* Handle both-zero case: QUADF32 would produce 0/0 = NaN otherwise */
    if ((y == 0.0f) && (x == 0.0f))
    {
        retval = 0.0f;
    }
    else
    {
        /* QUADF32 normalizes y_copy and x_copy so that |y_copy|<=|x_copy|,
         * ensuring y_copy/x_copy is always in [-1,1] and x_copy is non-zero */
        quad   = __builtin_c29_quadf32(&flags, &y_copy, &x_copy);
        puatan = __builtin_c29_i32_puatanf32_m(y_copy / x_copy);
        retval = (quad + puatan) * FASTRTS_TMU_TWO_PI;
    }

    return retval;
}

/**
 * \brief atanf — single-argument arctangent, derived from atan2f_tmu
 *
 * \param[in] x Input value
 *
 * \return atan(x) in radians, range (-PI/2, PI/2)
 */
static inline float32 atanf_tmu(float32 x)
{
    return atan2f_tmu(x, (float32)1.0f);
}

/**
 * \brief acosf — inverse cosine using SQRTF32 + QUADF32 + PUATANF32
 *
 * Uses the identity: acos(x) = atan2(sqrt(1 - x^2), x)
 *
 * \param[in] x Input value, range [-1, 1]
 *
 * \return acos(x) in radians, range [0, PI]
 */
static inline float32 acosf_tmu(float32 x)
{
    float32 y = __builtin_c29_i32_sqrtf32_m(1.0f - (x * x));
    return atan2f_tmu(y, x);
}

/**
 * \brief asinf — inverse sine using SQRTF32 + QUADF32 + PUATANF32
 *
 * Uses the identity: asin(x) = atan2(x, sqrt(1 - x^2))
 *
 * \param[in] x Input value, range [-1, 1]
 *
 * \return asin(x) in radians, range [-PI/2, PI/2]
 */
static inline float32 asinf_tmu(float32 x)
{
    float32 xsqrt = __builtin_c29_i32_sqrtf32_m(1.0f - (x * x));
    return atan2f_tmu(x, xsqrt);
}

/**
 * \brief expf — natural exponential using C29x IEXP2F32
 *
 * Uses the identity: exp(x) = 2^(x * log2(e)) = 1 / 2^(-x * log2(e))
 * The IEXP2F32 instruction computes 2^(-|n|) for positive inputs.
 *
 * \param[in] x Input value
 *
 * \return e^x
 */
static inline float32 expf_tmu(float32 x)
{
    float32 in_scale = x * -FASTRTS_TMU_LOG2E;
    float32 result   = __builtin_c29_i32_iexp2f32_m(in_scale);
    if (x > 0.0f)
    {
        result = 1.0f / result;
    }
    return result;
}

/**
 * \brief logf — natural logarithm using C29x LOG2F32
 *
 * Uses the identity: ln(x) = log2(x) * ln(2)
 *
 * \param[in] x Input value (must be > 0)
 *
 * \return ln(x)
 */
static inline float32 logf_tmu(float32 x)
{
    return __builtin_c29_i32_log2f32_m(x) * (float32)FASTRTS_TMU_LOGF_SCALE;
}

/**
 * \brief powf — power function using C29x LOG2F32 + IEXP2F32
 *
 * Uses the identity: x^y = 2^(y * log2(x))
 *
 * \param[in] x Base value (must be > 0)
 * \param[in] y Exponent value
 *
 * \return x^y
 */
static inline float32 powf_tmu(float32 x, float32 y)
{
    float32 log2x         = __builtin_c29_i32_log2f32_m(x);
    float32 log2x_times_y = log2x * y;
    float32 result        = __builtin_c29_i32_iexp2f32_m(log2x_times_y);
    if (log2x_times_y > 0.0f)
    {
        result = 1.0f / result;
    }
    return result;
}

/**
 * \brief truncf — truncate toward zero using C29x FRACF32
 *
 * Uses FRACF32 which returns the fractional part of the input.
 * truncf(x) = x - frac(x), which removes the fractional part.
 *
 * \param[in] x Input value
 *
 * \return Truncated value (rounded toward zero)
 */
static inline float32 truncf_tmu(float32 x)
{
    return x - __builtin_c29_i32_fracf32_m(x);
}

/**
 * \brief floorf — floor (round toward -infinity) using C29x FRACF32
 *
 * \param[in] x Input value
 *
 * \return Largest integer not greater than x
 */
static inline float32 floorf_tmu(float32 x)
{
    float32 frac = __builtin_c29_i32_fracf32_m(x);
    float32 out  = x - frac;
    if (frac < 0.0f)
    {
        out = out - 1.0f;
    }
    return out;
}

/**
 * \brief ceilf — ceiling (round toward +infinity) using C29x FRACF32
 *
 * \param[in] x Input value
 *
 * \return Smallest integer not less than x
 */
static inline float32 ceilf_tmu(float32 x)
{
    float32 frac = __builtin_c29_i32_fracf32_m(x);
    float32 out  = x - frac;
    if (frac > 0.0f)
    {
        out = out + 1.0f;
    }
    return out;
}

/**
 * \brief roundf — round to nearest integer using C29x FRACF32
 *
 * Rounds half-way cases away from zero (matches C99 roundf behavior).
 *
 * \param[in] x Input value
 *
 * \return x rounded to nearest integer
 */
static inline float32 roundf_tmu(float32 x)
{
    /* Round half-way cases away from zero (C99 roundf behavior).
     * Add +0.5 for positive x, -0.5 for negative x, then truncate.
     * This correctly handles x = -0.5 (temp = -1.0, trunc = -1). */
    float32 offset = (x >= 0.0f) ? 0.5f : -0.5f;
    return truncf_tmu(x + offset);
}

/**
 * \brief fmodf — floating-point remainder using C29x FRACF32
 *
 * Computes fmod(num, den) = num - trunc(num/den) * den
 *
 * \param[in] num Numerator
 * \param[in] den Denominator (must be non-zero)
 *
 * \return Remainder of num / den with the sign of num
 */
static inline float32 fmodf_tmu(float32 num, float32 den)
{
    float32 temp_div = num / den;
    float32 temp_int = temp_div - __builtin_c29_i32_fracf32_m(temp_div);
    return num - (temp_int * den);
}

/**
 * \brief divf_tmu — hardware-assisted floating-point divide (non-standard)
 *
 * Performs y/x using the DIVF32 instruction (emitted via `-ffast-math` for
 * the `/` operator). This explicit wrapper is provided for use cases where
 * `-ffast-math` is not enabled globally.
 *
 * \note On C29x, DIVF32 is emitted automatically by the compiler for the `/`
 *       operator when `-ffast-math` is active. This wrapper forces a software
 *       divide and relies on the compiler to optimize; it does NOT guarantee
 *       TMU hardware use without `-ffast-math`.
 *
 * \param[in] y Numerator
 * \param[in] x Denominator (must be non-zero)
 *
 * \return y / x
 */
static inline float32 divf_tmu(float32 y, float32 x)
{
    return y / x;
}

#ifdef __cplusplus
}
#endif

/**@}*/

#endif /* FASTRTS_TMU_C29X_H_ */
