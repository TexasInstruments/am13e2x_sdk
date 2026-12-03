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

/**
 * \file motorvision_config.h
 * \brief MotorVision data layer backed by MVHASH_hash_table.
 *
 * Application init sequence:
 *   MV_CommInterface_init(UART_INST);
 *   MOTORVISION_init();
 */

#ifndef motorvision_config_H_
#define motorvision_config_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "motorvision.h"
#include "motorvision_hash.h"

MV_VAR_TYPES MVHASH_get_variable_type(uint16_t hashIndex);
void*        MVHASH_get_variable_address(uint16_t hashIndex, MV_VAR_TYPES type);
void         MVHASH_write_variable(uint16_t hashIndex, MV_VAR_TYPES type, uint16_t* data);
bool         MVHASH_get_next_poll_item(uint16_t* out_hashIndex, MV_VAR_TYPES* out_type);

#ifdef __cplusplus
}
#endif

#endif /* motorvision_config_H_ */
