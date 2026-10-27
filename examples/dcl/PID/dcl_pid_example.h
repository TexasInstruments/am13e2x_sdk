/*
 * Copyright (C) 2024 Texas Instruments Incorporated - http://www.ti.com/
 *
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 *	* Redistributions of source code must retain the above copyright
 *	  notice, this list of conditions and the following disclaimer.
 *
 *	* Redistributions in binary form must reproduce the above copyright
 *	  notice, this list of conditions and the following disclaimer in the
 *	  documentation and/or other materials provided with the
 *	  distribution.
 *
 *	* Neither the name of Texas Instruments Incorporated nor the names of
 *	  its contributors may be used to endorse or promote products derived
 *	  from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef PID_TEST_H
#define PID_TEST_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include "dcl.h"

//
//  User configurable values
//
#define PID_TESTCASE 1     //!< Defines testcase, tests 1-3 is provided
#define DATA_LENGTH  1601  //!< Size of total data inputs
#define NUM_ELEMENTS 800   //!< The number of samples ran, cannot exceed DATA_LENGTH

#if NUM_ELEMENTS > DATA_LENGTH
#error "Sample size must be smaller than the size of the data"
#endif

typedef float32_t (*DCL_PID_FUNC)(DCL_PID *p, float32_t rk, float32_t yk, float32_t lk);
int  PID_runTest(DCL_PID *ctrl_handle, DCL_PID_FUNC dcl_pid_func);
bool PID_updateParams(DCL_PID *pid_ptr, uint32_t testCase);

//
//  Controller initialization
//
DCL_PID *pid_controller = &(DCL_PID)PID_DEFAULTS;

//
// Allocate data sections and initialize data
//
#if PID_TESTCASE == 1
const float32_t __attribute__((weak)) rk_buffer[DATA_LENGTH] = {
#include "data/PID_rk-1.dat"
};

const float32_t __attribute__((weak)) yk_buffer[DATA_LENGTH] = {
#include "data/PID_yk-1.dat"
};

const float32_t __attribute__((weak)) lk_buffer[DATA_LENGTH] = {
#include "data/PID_lk-1.dat"
};

const float32_t __attribute__((weak)) ctl_buffer[DATA_LENGTH] = {
#include "data/PID_ctl-1.dat"
};
#endif

#if PID_TESTCASE == 2
const float32_t __attribute__((weak)) rk_buffer[DATA_LENGTH] = {
#include "data/PID_rk-2.dat"
};

const float32_t __attribute__((weak)) yk_buffer[DATA_LENGTH] = {
#include "data/PID_yk-2.dat"
};

const float32_t __attribute__((weak)) lk_buffer[DATA_LENGTH] = {
#include "data/PID_lk-2.dat"
};

const float32_t __attribute__((weak)) ctl_buffer[DATA_LENGTH] = {
#include "data/PID_ctl-2.dat"
};
#endif

#if PID_TESTCASE == 3
const float32_t __attribute__((weak)) rk_buffer[DATA_LENGTH] = {
#include "data/PID_rk-3.dat"
};

const float32_t __attribute__((weak)) yk_buffer[DATA_LENGTH] = {
#include "data/PID_yk-3.dat"
};

const float32_t __attribute__((weak)) lk_buffer[DATA_LENGTH] = {
#include "data/PID_lk-3.dat"
};

const float32_t __attribute__((weak)) ctl_buffer[DATA_LENGTH] = {
#include "data/PID_ctl-3.dat"
};
#endif

static float32_t out_buffer[DATA_LENGTH];

#ifdef __cplusplus
}
#endif  // extern "C"

#endif
