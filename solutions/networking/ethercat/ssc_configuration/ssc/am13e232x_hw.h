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

/*
 * AM13E232X EtherCAT Hardware API Mapping
 *
 * This file maps the AM13E232X HAL APIs to the EtherCAT stack API naming.
 */

#ifndef AM13E232X_HW_H
#define AM13E232X_HW_H

//
// Included Files
//
#include <stdint.h>
#include <string.h>
#include "esc.h"
#include "dl_escss.h"

//
// Defines - Mapping HAL APIs to Stack APIS
//

//
// Interrupt APIs
//
#define DISABLE_ESC_INT() DL_ESCSS_disableEcatInterrupts()
#define ENABLE_ESC_INT()  DL_ESCSS_enableEcatInterrupts()

//
// Timer APIs
//
#define ECAT_TIMER_INC_P_MS ESC_TimerIncPerMilliSec()
#define HW_GetTimer()       ESC_GetTimer()
#define HW_ClearTimer()     ESC_ClearTimer()

//
// System APIs
//
#define HW_Init()                 ESC_InitHW()
#define HW_Release()              ESC_ReleaseHW()
#define HW_SetLed(RunLed, ErrLed) ESC_SetLed(RunLed, ErrLed)

//
// Read and Write APIs
//
#define HW_EscRead(pData, Address, Len)         ESC_ReadBlock(pData, Address, Len)
#define HW_EscReadIsr(pData, Address, Len)      ESC_ReadBlockISR(pData, Address, Len)
#define HW_EscReadDWord(DWordValue, Address)    ((DWordValue) = DL_ESCSS_readDWord(Address))
#define HW_EscReadDWordIsr(DWordValue, Address) ((DWordValue) = DL_ESCSS_readDWord(Address))
#define HW_EscReadWord(WordValue, Address)      ((WordValue) = DL_ESCSS_readWord(Address))
#define HW_EscReadWordIsr(WordValue, Address)   ((WordValue) = DL_ESCSS_readWord(Address))
#define HW_EscReadByte(ByteValue, Address)      ((ByteValue) = DL_ESCSS_readByte(Address))
#define HW_EscReadByteIsr(ByteValue, Address)   ((ByteValue) = DL_ESCSS_readByte(Address))
#define HW_EscReadMbxMem(pData, Address, Len)   ESC_ReadBlock(pData, Address, Len)

#define HW_EscWrite(pData, Address, Len)         ESC_WriteBlock(pData, Address, Len)
#define HW_EscWriteIsr(pData, Address, Len)      ESC_WriteBlockISR(pData, Address, Len)
#define HW_EscWriteDWord(DWordValue, Address)    DL_ESCSS_writeDWord(DWordValue, Address)
#define HW_EscWriteDWordIsr(DWordValue, Address) DL_ESCSS_writeDWord(DWordValue, Address)
#define HW_EscWriteWord(WordValue, Address)      DL_ESCSS_writeWord(WordValue, Address)
#define HW_EscWriteWordIsr(WordValue, Address)   DL_ESCSS_writeWord(WordValue, Address)
#define HW_EscWriteByte(ByteValue, Address)      DL_ESCSS_writeByte(ByteValue, Address)
#define HW_EscWriteByteIsr(ByteValue, Address)   DL_ESCSS_writeByte(ByteValue, Address)
#define HW_EscWriteMbxMem(pData, Address, Len)   ESC_WriteBlock(pData, Address, Len)

//
// Application Layer Event APIs
//
#define HW_GetALEventRegister()     DL_ESCSS_readWord(ESC_AL_EVENT_OFFSET)
#define HW_GetALEventRegister_Isr() DL_ESCSS_readWord(ESC_AL_EVENT_OFFSET)

//
// Function Prototypes
//
extern uint16_t ESC_InitHW(void);
extern void     ESC_ReleaseHW(void);
extern void     ESC_SetLed(uint8_t RunLed, uint8_t ErrLed);

extern void DL_ESCSS_disableEcatInterrupts(void);
extern void DL_ESCSS_enableEcatInterrupts(void);

extern uint32_t ESC_GetTimer(void);
extern void     ESC_ClearTimer(void);
extern uint32_t ESC_TimerIncPerMilliSec(void);

extern void ESC_ReadBlock(uint8_t *pData, uint16_t Address, uint16_t Len);
extern void ESC_ReadBlockISR(uint8_t *pData, uint16_t Address, uint16_t Len);

extern void ESC_WriteBlock(uint8_t *pData, uint16_t Address, uint16_t Len);
extern void ESC_WriteBlockISR(uint8_t *pData, uint16_t Address, uint16_t Len);

#endif  // AM13E232X_HW_H

//
// End of File
//
