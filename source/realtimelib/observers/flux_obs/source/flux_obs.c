// #############################################################################
//
//  FILE:   flux_obs.c
//
//  TITLE:  ARM M33 Flux Observer library (floating point)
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
 * sell ("Utilize") this software subject to the terms herein.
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

#include "flux_obs.h"

/* -------------------------------------------------------------------------
 * FLUX_OBS_init
 * Cast memory block to handle; verify size.
 * ------------------------------------------------------------------------- */
FLUX_OBS_Handle FLUX_OBS_init(void *pMemory, const size_t numBytes)
{
    FLUX_OBS_Handle handle;

    if (numBytes < sizeof(FLUX_OBS_Obj))
    {
        return ((FLUX_OBS_Handle)NULL);
    }

    handle = (FLUX_OBS_Handle)pMemory;

    return handle;
}

/* -------------------------------------------------------------------------
 * FLUX_OBS_resetParams
 * Zero all dynamic state; keep structural parameters set by FLUX_OBS_setParams
 * and the individual setter calls so they survive a soft reset.
 * ------------------------------------------------------------------------- */
void FLUX_OBS_resetParams(FLUX_OBS_Handle handle)
{
    FLUX_OBS_Obj *obj = (FLUX_OBS_Obj *)handle;

    obj->prevValpha       = 0.0f;
    obj->prevVbeta        = 0.0f;
    obj->prevFluxAlpha    = 0.0f;
    obj->prevFluxBeta     = 0.0f;
    obj->eAlpha           = 0.0f;
    obj->eBeta            = 0.0f;
    obj->prevEAlpha       = 0.0f;
    obj->prevEBeta        = 0.0f;
    obj->Ed               = 0.0f;
    obj->Eq               = 0.0f;
    obj->EdFilt           = 0.0f;
    obj->EqFilt           = 0.0f;
    obj->sinTheta         = 0.0f;
    obj->cosTheta         = 0.0f;
    obj->eAlphaLp1        = 0.0f;
    obj->eBetaLp1         = 0.0f;
    obj->eAlphaLp2        = 0.0f;
    obj->eBetaLp2         = 0.0f;
    obj->fluxDQFilt_d     = 0.0f;
    obj->fluxDQFilt_q     = 0.0f;
    obj->fluxAngle        = 0.0f;
    obj->velocity         = 0.0f;
    obj->velocityFilt     = 0.0f;
    obj->speedFlt         = 0.0f;
    obj->speedEst         = 0.0f;
    obj->bemfFiltConst    = 0.0f;
    obj->speedFiltConst   = 0.0f;
    obj->filteredRefSpeed = 0.0f;

    /* Reset InvKe to nominal (midpoint of [InvKeMin, InvKeMax]) */
    obj->InvKe = (obj->InvKeMax + obj->InvKeMin) * 0.5f;

    return;
}

/* -------------------------------------------------------------------------
 * FLUX_OBS_setParams
 * Compute Rs, Ls, InvKe, Ts from USER_Params.  All speed/velocity signals
 * are in physical units (rad/s); no normalisation constants are stored.
 * The user must call the individual setters for InvKe limits, bemfFiltFactor,
 * speedFiltFactor, lpfFc_Hz, trapIntDisable, and inductorFiltEnable BEFORE
 * this function, or immediately after (FLUX_OBS_updateFilterParams is called here).
 * ------------------------------------------------------------------------- */
void FLUX_OBS_setParams(FLUX_OBS_Handle handle, const USER_Params *pUserParams)
{
    FLUX_OBS_Obj *obj = (FLUX_OBS_Obj *)handle;

    obj->Ts      = pUserParams->ctrlPeriod_sec;
    obj->Rs_Ohm  = pUserParams->motor_Rs_Ohm;
    obj->Ls_H    = pUserParams->motor_Ls_d_H;
    obj->LsInvTs = pUserParams->motor_Ls_d_H / pUserParams->ctrlPeriod_sec;

    /* InvKe = 1 / (λ_PM) = 1 / (ratedFlux_Wb)  [(rad/s)/V]
     * velocity_rads = (Eq±Ed) * InvKe  gives electrical angular velocity in rad/s.
     * Only set if the caller has not already overridden it via FLUX_OBS_setInvKe. */
    if (obj->InvKe == 0.0f)
    {
        float32_t invKeNominal = 1.0f / pUserParams->motor_ratedFlux_Wb;
        obj->InvKe             = invKeNominal;
        obj->InvKeMax          = invKeNominal * 4.0f;
        obj->InvKeMin          = invKeNominal * 0.25f;
    }

    FLUX_OBS_updateFilterParams(handle);

    return;
}

/* -------------------------------------------------------------------------
 * FLUX_OBS_updateFilterParams
 * Recompute LPF b0/a1 from lpfFc_Hz and Ts.
 * Same formula as ESMO_updateFilterParams.
 * ------------------------------------------------------------------------- */
void FLUX_OBS_updateFilterParams(FLUX_OBS_Handle handle)
{
    FLUX_OBS_Obj *obj = (FLUX_OBS_Obj *)handle;

    /* TempVarLpf = Fc * 2π * Ts */
    float32_t tempVarLpf = obj->lpfFc_Hz * MATH_TWO_PI * obj->Ts;

    /* a1 = 1 / (1 + TempVarLpf) */
    obj->lpf_a1 = 1.0f / (1.0f + tempVarLpf);

    /* b0 = 1 - a1 */
    obj->lpf_b0 = 1.0f - obj->lpf_a1;

    return;
}

/* -------------------------------------------------------------------------
 * FLUX_OBS_full_run
 * Non-inline version — identical algorithm to the inline FLUX_OBS_run in
 * flux_obs.h.  Provided for non-time-critical contexts (e.g. tuning).
 * ------------------------------------------------------------------------- */
void FLUX_OBS_full_run(FLUX_OBS_Handle handle, MATH_vec2 *pVab_V, MATH_vec2 *pIab_A)
{
    FLUX_OBS_run(handle, pVab_V, pIab_A);

    return;
}
