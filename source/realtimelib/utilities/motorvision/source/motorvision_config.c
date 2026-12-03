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

/*
 * motorvision_config.c -- MotorVision data layer backed by MVHASH_hash_table
 *
 * Implements the four data access functions the MotorVision core calls
 * directly to read and write application variables.
 */

#include "motorvision_config.h"
#include "motorvision_hash.h"
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/* ========================================================================== */
/*                          get_variable_type                                 */
/* ========================================================================== */

/*
 * Find the type of the variable at hashIndex by scanning all six type-group
 * start indices and returning the type whose startIndex is the highest value
 * that is still <= hashIndex. A startIndex of -1 means that type is absent.
 */
MV_VAR_TYPES MVHASH_get_variable_type(uint16_t hashIndex)
{
    /* Parallel arrays mapping each MV_VAR_TYPES value to its hash-table start index */
    int16_t      starts[6];
    MV_VAR_TYPES types[6];
    MV_VAR_TYPES result    = MV_VAR_TYPE_UINT16;
    int16_t      bestStart = -1;
    uint8_t      i;

    starts[0] = MVHASH_uint16_t_startIndex;
    types[0]  = MV_VAR_TYPE_UINT16;
    starts[1] = MVHASH_uint32_t_startIndex;
    types[1]  = MV_VAR_TYPE_UINT32;
    starts[2] = MVHASH_int16_t_startIndex;
    types[2]  = MV_VAR_TYPE_INT16;
    starts[3] = MVHASH_int32_t_startIndex;
    types[3]  = MV_VAR_TYPE_INT32;
    starts[4] = MVHASH_bool_startIndex;
    types[4]  = MV_VAR_TYPE_BOOL;
    starts[5] = MVHASH_float_startIndex;
    types[5]  = MV_VAR_TYPE_FLOAT;

    for (i = 0U; i < 6U; i++)
    {
        if (starts[i] >= 0 && (int16_t)hashIndex >= starts[i] && starts[i] > bestStart)
        {
            bestStart = starts[i];
            result    = types[i];
        }
    }

    return result;
}

/* ========================================================================== */
/*                          get_variable_address                              */
/* ========================================================================== */

void* MVHASH_get_variable_address(uint16_t hashIndex, MV_VAR_TYPES type)
{
    (void)type;

    if (hashIndex >= (uint16_t)MVHASH_NUMBER_OF_VARIABLES)
    {
        return NULL;
    }

    return (void*)MVHASH_hash_table[hashIndex];
}

/* ========================================================================== */
/*                          write_variable                                    */
/* ========================================================================== */

/*
 * Byte layout matches the MotorVision protocol (big-endian, MSB first):
 *   BOOL   : data[1]          = value (0/1)
 *   UINT16 : data[0..1]       = {MSB, LSB}
 *   UINT32 : data[0..3]       = {B3, B2, B1, B0}
 *   INT16  : data[0..1]       = {MSB, LSB}
 *   INT32  : data[0..3]       = {B3, B2, B1, B0}
 *   FLOAT  : data[0..3]       = raw IEEE-754 bytes {B3, B2, B1, B0}
 */
void MVHASH_write_variable(uint16_t hashIndex, MV_VAR_TYPES type, uint16_t* data)
{
    void* ptr;

    if (hashIndex >= (uint16_t)MVHASH_NUMBER_OF_VARIABLES || data == NULL)
    {
        return;
    }

    ptr = (void*)MVHASH_hash_table[hashIndex];
    if (ptr == NULL)
    {
        return;
    }

    switch (type)
    {
        case MV_VAR_TYPE_BOOL:
        {
            *(bool*)ptr = (bool)(data[1] & 0x01U);
            break;
        }
        case MV_VAR_TYPE_UINT16:
        {
            *(uint16_t*)ptr = (((uint16_t)data[0] << 8U) & 0xFF00U) | ((uint16_t)data[1] & 0x00FFU);
            break;
        }
        case MV_VAR_TYPE_UINT32:
        {
            *(uint32_t*)ptr = (((uint32_t)data[0] << 24U) & 0xFF000000U) | (((uint32_t)data[1] << 16U) & 0x00FF0000U) |
                              (((uint32_t)data[2] << 8U) & 0x0000FF00U) | ((uint32_t)data[3] & 0x000000FFU);
            break;
        }
        case MV_VAR_TYPE_INT16:
        {
            *(int16_t*)ptr = (int16_t)((((uint16_t)data[0] << 8U) & 0xFF00U) | ((uint16_t)data[1] & 0x00FFU));
            break;
        }
        case MV_VAR_TYPE_INT32:
        {
            *(int32_t*)ptr =
                (int32_t)((((uint32_t)data[0] << 24U) & 0xFF000000U) | (((uint32_t)data[1] << 16U) & 0x00FF0000U) |
                          (((uint32_t)data[2] << 8U) & 0x0000FF00U) | ((uint32_t)data[3] & 0x000000FFU));
            break;
        }
        case MV_VAR_TYPE_FLOAT:
        {
            uint32_t raw = (((uint32_t)data[0] << 24U) & 0xFF000000U) | (((uint32_t)data[1] << 16U) & 0x00FF0000U) |
                           (((uint32_t)data[2] << 8U) & 0x0000FF00U) | ((uint32_t)data[3] & 0x000000FFU);
            memcpy(ptr, &raw, sizeof(float));
            break;
        }
        default:
            break;
    }
}

/* ========================================================================== */
/*                          get_next_poll_item                                */
/* ========================================================================== */

/*
 * Round-robin across all MVHASH_NUMBER_OF_VARIABLES entries.
 * The internal index advances on every call and wraps at the end of the table.
 */
static uint16_t pollIndex = 0U;

bool MVHASH_get_next_poll_item(uint16_t* out_hashIndex, MV_VAR_TYPES* out_type)
{
    if (MVHASH_NUMBER_OF_VARIABLES == 0U || out_hashIndex == NULL || out_type == NULL)
    {
        return false;
    }

    *out_hashIndex = pollIndex;
    *out_type      = MVHASH_get_variable_type(pollIndex);

    pollIndex++;
    if (pollIndex >= (uint16_t)MVHASH_NUMBER_OF_VARIABLES)
    {
        pollIndex = 0U;
    }

    return true;
}
