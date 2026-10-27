/*
 * Copyright (c) 2018-2019, Texas Instruments Incorporated - http://www.ti.com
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
 *
 */

/*
 *  ======== adc.syscfg.js ========
 */
"use strict";
let Common  = system.getScript("/common");

function getGainResistors(){
    return[
        {
            name        : "Ria",
            displayName : "Ria (kΩ)",
            default     : 0,
            getValue    : (inst) => {
                if(inst.gain == "DL_PGA_GAIN_1")  return 256
                if(inst.gain == "DL_PGA_GAIN_2")  return 16
                if(inst.gain == "DL_PGA_GAIN_4")  return 8
                if(inst.gain == "DL_PGA_GAIN_8")  return 8
                if(inst.gain == "DL_PGA_GAIN_16") return 8
                if(inst.gain == "DL_PGA_GAIN_32") return 8
                if(inst.gain == "DL_PGA_GAIN_64") return 4
                return 0
            }
        },
        {
            name        : "Rib",
            displayName : "Rib (kΩ)",
            default     : 0,
            getValue    : (inst) => {
                if(inst.gain == "DL_PGA_GAIN_1")  return 0
                if(inst.gain == "DL_PGA_GAIN_2")  return 16
                if(inst.gain == "DL_PGA_GAIN_4")  return 24
                if(inst.gain == "DL_PGA_GAIN_8")  return 56
                if(inst.gain == "DL_PGA_GAIN_16") return 120
                if(inst.gain == "DL_PGA_GAIN_32") return 248
                if(inst.gain == "DL_PGA_GAIN_64") return 252
                return 0
            }
        }
    ]
}


exports = {
    getGainResistors,
};
