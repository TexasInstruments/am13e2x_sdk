/*
 * Copyright (c) 2025 Texas Instruments Incorporated - http://www.ti.com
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

#ifndef MOTORVISION_HASH_H_
#define MOTORVISION_HASH_H_

#include <stdint.h>
#include <stdbool.h>

// ============================================================================
// HASH TABLE CONFIGURATION
// ============================================================================

// ============================================================================
// GLOBAL VARIABLES
// ============================================================================

// Number of variables in hash table
#define MVHASH_NUMBER_OF_VARIABLES 45

// Hash table array - stores pointers to variables
extern volatile void* MVHASH_hash_table[];

// Type indices - indicate where each type starts in hash table
// -1 means type not present in table
extern int16_t MVHASH_uint16_t_startIndex;
extern int16_t MVHASH_uint32_t_startIndex;
extern int16_t MVHASH_int16_t_startIndex;
extern int16_t MVHASH_int32_t_startIndex;
extern int16_t MVHASH_bool_startIndex;
extern int16_t MVHASH_float_startIndex;

#endif /* MOTORVISION_HASH_H_ */
