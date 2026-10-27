/*
 *  Copyright (C) 2025 Texas Instruments Incorporated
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

/* SDK includes */
#include "device.h"
#include "log.h"
#include "arch_interrupt.h"
/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_SPI_TIMEOUT_COUNT (10000U)

#define APP_SPI_CONTROLLER_TRANSFER_DATA (0xAAU)
#define APP_SPI_PERIPHERAL_TRANSFER_DATA (0xBBU)
#define APP_SPI_ITERATIONS               (100U)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

static void App_Spi_Init(void);
static void App_Spi_DeInit(void);

static void App_Spi_PollTransfer();

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

static uint32_t App_Spi_TotalErrorCount = 0U;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main(void)
{
    /*Initialize sysconfig / setup SPGSS-Loopback and other NVIC related dependencies*/

    App_Spi_Init();

    App_Spi_PollTransfer();

    App_Spi_DeInit();

    return 0U;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static void App_Spi_Init(void)
{
    /* Driverlib Example Initialization Code */

    Device_Init();
    SYSCFG_DL_init();

    /* Setup the Buffers and Globals */

    App_Spi_TotalErrorCount = 0U;
}

static void App_Spi_PollTransfer()
{
    /* SPI Single Byte Transfer and Receive */

    for (uint8_t iteration = 1U; iteration <= APP_SPI_ITERATIONS; iteration++)
    {
        /* Fill the Tx FIFOs for Controller and Target*/

        uint8_t controllerRxData = 0U;
        uint8_t peripheralRxData = 0U;

        bool isControllerTransmitComplete = false;
        bool isPeripheralTransmitComplete = false;

        bool isControllerReceiveComplete = false;
        bool isPeripheralReceiveComplete = false;

        uint32_t timeoutCount = APP_SPI_TIMEOUT_COUNT;
        DL_SPI_transmitData8(APP_SPI_PERIPHERAL_INST, APP_SPI_PERIPHERAL_TRANSFER_DATA);
        DL_SPI_transmitData8(APP_SPI_CONTROLLER_INST, APP_SPI_CONTROLLER_TRANSFER_DATA);

        do
        {
            if (timeoutCount == 0)
            {
                break;
            }

            isControllerTransmitComplete = DL_SPI_isTXFIFOEmpty(APP_SPI_CONTROLLER_INST);
            isPeripheralTransmitComplete = DL_SPI_isTXFIFOEmpty(APP_SPI_PERIPHERAL_INST);

            isControllerReceiveComplete = !(DL_SPI_isRXFIFOEmpty(APP_SPI_CONTROLLER_INST));
            isPeripheralReceiveComplete = !(DL_SPI_isRXFIFOEmpty(APP_SPI_PERIPHERAL_INST));

            timeoutCount--;

        } while (isControllerTransmitComplete == false || isPeripheralTransmitComplete == false ||
                 isControllerReceiveComplete == false || isPeripheralReceiveComplete == false);

        DL_SPI_receiveDataCheck8(APP_SPI_CONTROLLER_INST, &controllerRxData);
        DL_SPI_receiveDataCheck8(APP_SPI_PERIPHERAL_INST, &peripheralRxData);

        if ((controllerRxData != APP_SPI_PERIPHERAL_TRANSFER_DATA) ||
            (peripheralRxData != APP_SPI_CONTROLLER_TRANSFER_DATA))
        {
            App_Spi_TotalErrorCount++;
        }
    }
    if (App_Spi_TotalErrorCount == 0U)
    {
        LOG("Example PASS \n");
    }
    else
    {
        LOG("Example FAIL \n");
    }
}

static void App_Spi_DeInit(void)
{
    /* Driverlib Example De Initialization Code */

    /* Reset and Disable the SPI */

    DL_SPI_reset(APP_SPI_CONTROLLER_INST);
    DL_SPI_reset(APP_SPI_PERIPHERAL_INST);
}

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
