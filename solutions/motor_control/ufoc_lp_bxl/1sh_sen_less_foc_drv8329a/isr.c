/*
 * Copyright (c) 2021 Texas Instruments Incorporated - http://www.ti.com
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

#include "application.h"
#include "mtr_config.h"
#include "system_config.h"
#include "main.h"
#include "motorvision.h"
#include "motorvision_uart_hal.h"
#include "ti_sdk_dl_config.h"

/*
 * ADC Trigger Interrupt to execute the FOC state machine
 *
 * This ISR runs at PWM frequency and must execute quickly.
 * Placed in RAM (.motor_ctrl_ramfunc section) for faster execution.
 */
void motor1CtrlISR_Handler(void)
{
    // Acknowledge ADC interrupt
    HAL_ackMtrADCInt(&motorVars_M1.halInterface->halFOCConfigHandle->intCfg);

    HAL_setGPIOHigh((uint32_t)MTR1_FOC_CTRL_PORT_BASE, MTR1_FOC_CTRL_ISR_TIMING_PIN);

    /* Runs the FOC Control for the Motor 1 */
    application_run((MOTOR_Handle)&motorVars_M1);

    MOTORVISION_capturePlotData();  // Capture to ping-pong buffer

    HAL_setGPIOLow((uint32_t)MTR1_FOC_CTRL_PORT_BASE, MTR1_FOC_CTRL_ISR_TIMING_PIN);

    systemVars.timerCntFOCCtrlISR++;
}

/**
 * \brief UART RX ISR for MotorVision GUI communication.
 *
 * The ISR lives here because SERIAL_DATA_PLOT_INT_Handler is a
 * SysConfig-generated vector table symbol specific to this solution.
 * All communication stack logic is handled inside MV_Uart_HandleRxInterrupt().
 */
void SERIAL_DATA_PLOT_INT_Handler(void)
{
    MV_Uart_HandleRxInterrupt(SERIAL_DATA_PLOT_INST);
}
