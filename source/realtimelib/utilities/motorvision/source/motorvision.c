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

#include "motorvision.h"
#include "export.h"
#include "motorvision_config.h"
#include <string.h>

/* Prevent compiler from reordering buffer element stores past the bufferIsFull flag.
 * On C28x the in-order pipeline makes this a no-op; on Cortex-M GCC it inserts a
 * compiler-level memory barrier with zero runtime cost. */
#define MV_COMPILER_BARRIER() __asm volatile("" ::: "memory")

#define MV_PROTOCOL_VERSION 1U

//
// Defines
//
#define MV_NUMBER_OF_SIMULTANEOUS_STREAM_VARIABLES 4
#define MV_DEFAULT_STREAM_VAR_A                    0
#define MV_BUFFER_SIZE                             50
#define MV_POLLING_VARIABLE_MAX                    64
#define MV_PING_PONG_BUFFERING                     true

// Handle different number of variables in hash table
#if MVHASH_NUMBER_OF_VARIABLES == 1
#define MV_DEFAULT_STREAM_VAR_B 0
#define MV_DEFAULT_STREAM_VAR_C 0
#define MV_DEFAULT_STREAM_VAR_D 0
#elif MVHASH_NUMBER_OF_VARIABLES == 2
#define MV_DEFAULT_STREAM_VAR_B 1
#define MV_DEFAULT_STREAM_VAR_C 1
#define MV_DEFAULT_STREAM_VAR_D 1
#elif MVHASH_NUMBER_OF_VARIABLES == 3
#define MV_DEFAULT_STREAM_VAR_B 1
#define MV_DEFAULT_STREAM_VAR_C 2
#define MV_DEFAULT_STREAM_VAR_D 2
#elif MVHASH_NUMBER_OF_VARIABLES >= 4
#define MV_DEFAULT_STREAM_VAR_B 1
#define MV_DEFAULT_STREAM_VAR_C 2
#define MV_DEFAULT_STREAM_VAR_D 3
#endif

//
// Enumerations
//
enum MV_STREAMING_STATES
{
    STREAM_IDLE = 0,
    STREAM1     = 1,
    STREAM2     = 2,
    STREAM3     = 3,
    STREAM4     = 4,
};

enum MV_CMDS
{
    NO_UPDATE                  = 0,  // default
    PACKET_ERROR               = 39,
    INITCMD                    = 40,
    WRITE_VAR                  = 43,
    INIT_STREAMING_VARS        = 44,
    START_STREAMING_A          = 45,
    START_STREAMING_B          = 46,
    START_STREAMING_C          = 47,
    START_STREAMING_D          = 48,
    STOP_STREAMING_A           = 49,
    STOP_STREAMING_B           = 50,
    STOP_STREAMING_C           = 51,
    STOP_STREAMING_D           = 52,
    STREAM_DATA_1_VAR          = 53,
    STREAM_DATA_2_VAR          = 54,
    STREAM_DATA_3_VAR          = 55,
    STREAM_DATA_4_VAR          = 56,
    STREAM_DATA_WRITEACK_1_VAR = 57,
    STREAM_DATA_WRITEACK_2_VAR = 58,
    STREAM_DATA_WRITEACK_3_VAR = 59,
    STREAM_DATA_WRITEACK_4_VAR = 60,
    START_POLLING_1            = 63,
    START_POLLING_2            = 64,
    START_POLLING_3            = 65,
    START_POLLING_4            = 66,
    START_POLLING_5            = 67,
    START_POLLING_6            = 68,
    START_POLLING_7            = 69,
    START_POLLING_8            = 70,
    START_POLLING_9            = 71,
    START_POLLING_10           = 72,
    START_POLLING_11           = 73,
    START_POLLING_12           = 74,
    START_POLLING_13           = 75,
    STOP_POLLING               = 76,
    POLLING_DATA               = 77,
    CLEAR_STREAMING_PLOT       = 78,
    PING                       = 79,
    PONG                       = 80,
};

//
// Stream State Global Variables
//
volatile enum MV_STREAMING_STATES MV_currentStreamState                                                 = STREAM_IDLE;
volatile int16_t                  MV_currentPlotHashIndices[MV_NUMBER_OF_SIMULTANEOUS_STREAM_VARIABLES] = {
    MV_DEFAULT_STREAM_VAR_A, MV_DEFAULT_STREAM_VAR_B, MV_DEFAULT_STREAM_VAR_C, MV_DEFAULT_STREAM_VAR_D};
volatile bool MV_streamToggleStates[MV_NUMBER_OF_SIMULTANEOUS_STREAM_VARIABLES] = {false, false, false, false};

volatile enum MV_CMDS MV_nextTxCMD = NO_UPDATE;

//
// Stream Buffering Global Variables - Buffer 1 (Ping)
//
float             MV_streamA_buffer[MV_BUFFER_SIZE] = {0};
float             MV_streamB_buffer[MV_BUFFER_SIZE] = {0};
float             MV_streamC_buffer[MV_BUFFER_SIZE] = {0};
float             MV_streamD_buffer[MV_BUFFER_SIZE] = {0};
volatile uint16_t MV_bufferElementIndex             = 0;
volatile bool     MV_bufferIsFull                   = false;
uint32_t          MV_streamDataSkips                = 0;
volatile bool     MV_initiallyClearBuffer           = true;

//
// Stream Buffering Global Variables - Buffer 2 (Pong)
//
float             MV_streamA_buffer2[MV_BUFFER_SIZE] = {0};
float             MV_streamB_buffer2[MV_BUFFER_SIZE] = {0};
float             MV_streamC_buffer2[MV_BUFFER_SIZE] = {0};
float             MV_streamD_buffer2[MV_BUFFER_SIZE] = {0};
volatile uint16_t MV_bufferElementIndex2             = 0;
volatile bool     MV_bufferIsFull2                   = false;
volatile bool     MV_writeBuffer1readBuffer2         = true;
uint32_t          MV_streamDataSkips2                = 0;

//
// Polling State Global Variables
//
volatile uint16_t MV_pollingEnabledHashIndicesArray[MV_POLLING_VARIABLE_MAX] = {0};
int16_t           MV_pollingArraySize    = 0;  // total number of polling variables enabled
uint16_t          MV_currentPollingIndex = 0;  // index indicating which variable is next to be sent
bool              MV_writeWhileStreaming = false;
volatile bool     MV_pingReceived        = false;

//
// Private Function Prototypes
//
static void         MOTORVISION_resetStates(void);
static void         MOTORVISION_sendAcknowledge(enum MV_CMDS command);
static MV_VAR_TYPES MOTORVISION_getVariableType(int16_t hashIndex);
static void*        MOTORVISION_getVariableAddressAtHashIndex(int16_t hashIndex, MV_VAR_TYPES variableType);
static void         MOTORVISION_queueUpStreamData(bool buffer1);
static void         MOTORVISION_enableNewPollingVariable(uint16_t* indiceArray, uint16_t numberOfVariables);
static void         MOTORVISION_clearPollingVariables(void);
static void         MOTORVISION_writePollingVariable(uint16_t hashIndex, uint16_t* dataArray);

static inline bool MVHASH_isValidIndex(int16_t idx)
{
    return (idx >= 0) && ((uint16_t)idx < (uint16_t)MVHASH_NUMBER_OF_VARIABLES);
}

//
// Reset all MotorVision states
//
static void MOTORVISION_resetStates(void)
{
    MV_bufferElementIndex      = 0;
    MV_bufferIsFull            = false;
    MV_bufferElementIndex2     = 0;
    MV_bufferIsFull2           = false;
    MV_writeBuffer1readBuffer2 = true;
    MV_currentStreamState      = STREAM_IDLE;
    MV_initiallyClearBuffer    = true;
    int toggleIdx;
    for (toggleIdx = 0; toggleIdx < MV_NUMBER_OF_SIMULTANEOUS_STREAM_VARIABLES; toggleIdx++)
    {
        MV_streamToggleStates[toggleIdx] = false;
    }

    int pollingIndex;
    for (pollingIndex = 0; pollingIndex < MV_POLLING_VARIABLE_MAX; pollingIndex++)
    {
        MV_pollingEnabledHashIndicesArray[pollingIndex] = 0xFF;
    }
}

//*****************************************************************************
//
// Motor Vision Initialization function
//
//*****************************************************************************
void MOTORVISION_init(void)
{
    EXPORT_init();
    MOTORVISION_resetStates();
}

//
// Send acknowledgement command
//
static void MOTORVISION_sendAcknowledge(enum MV_CMDS command)
{
    enum MV_CMDS* cmdPtr = &command;
    EXPORTPACKAGE_sendFloatArrayAsByteArray((char*)cmdPtr, 1, NULL, 0);
    MV_nextTxCMD = NO_UPDATE;
}

//
// Get variable type from hash index
//

static MV_VAR_TYPES MOTORVISION_getVariableType(int16_t hashIndex)
{
    return MVHASH_get_variable_type((uint16_t)hashIndex);
}

//
// Get variable address from hash table
//
static void* MOTORVISION_getVariableAddressAtHashIndex(int16_t hashIndex, MV_VAR_TYPES variableType)
{
    return MVHASH_get_variable_address(hashIndex, variableType);
}

//
// Queue up stream data to buffer
//
static void MOTORVISION_queueUpStreamData(bool buffer1)
{
    // Read current stream toggle states into temp array
    bool MV_streamToggleStatesTemp[4] = {false, false, false, false};
    MV_streamToggleStatesTemp[0]      = MV_streamToggleStates[0];
    MV_streamToggleStatesTemp[1]      = MV_streamToggleStates[1];
    MV_streamToggleStatesTemp[2]      = MV_streamToggleStates[2];
    MV_streamToggleStatesTemp[3]      = MV_streamToggleStates[3];

    // uint16_t channelsToStream = 0;  // Unused variable

    if (buffer1)
    {
        // Capture data and write to buffer 1
        if (MV_streamToggleStatesTemp[0])
        {
            float* dataPtr =
                (float*)MOTORVISION_getVariableAddressAtHashIndex(MV_currentPlotHashIndices[0], MV_VAR_TYPE_FLOAT);
            MV_streamA_buffer[MV_bufferElementIndex] = *dataPtr;
        }
        if (MV_streamToggleStatesTemp[1])
        {
            float* dataPtr =
                (float*)MOTORVISION_getVariableAddressAtHashIndex(MV_currentPlotHashIndices[1], MV_VAR_TYPE_FLOAT);
            MV_streamB_buffer[MV_bufferElementIndex] = *dataPtr;
        }
        if (MV_streamToggleStatesTemp[2])
        {
            float* dataPtr =
                (float*)MOTORVISION_getVariableAddressAtHashIndex(MV_currentPlotHashIndices[2], MV_VAR_TYPE_FLOAT);
            MV_streamC_buffer[MV_bufferElementIndex] = *dataPtr;
        }
        if (MV_streamToggleStatesTemp[3])
        {
            float* dataPtr =
                (float*)MOTORVISION_getVariableAddressAtHashIndex(MV_currentPlotHashIndices[3], MV_VAR_TYPE_FLOAT);
            MV_streamD_buffer[MV_bufferElementIndex] = *dataPtr;
        }
        MV_bufferElementIndex++;
        if (MV_bufferElementIndex == MV_BUFFER_SIZE)
        {
            MV_COMPILER_BARRIER(); /* all element stores must be visible before flag is set */
            MV_bufferIsFull       = true;
            MV_bufferElementIndex = 0;
        }
    }
    else
    {
        // Capture data and write to buffer 2
        if (MV_streamToggleStatesTemp[0])
        {
            float* dataPtr =
                (float*)MOTORVISION_getVariableAddressAtHashIndex(MV_currentPlotHashIndices[0], MV_VAR_TYPE_FLOAT);
            MV_streamA_buffer2[MV_bufferElementIndex2] = *dataPtr;
        }
        if (MV_streamToggleStatesTemp[1])
        {
            float* dataPtr =
                (float*)MOTORVISION_getVariableAddressAtHashIndex(MV_currentPlotHashIndices[1], MV_VAR_TYPE_FLOAT);
            MV_streamB_buffer2[MV_bufferElementIndex2] = *dataPtr;
        }
        if (MV_streamToggleStatesTemp[2])
        {
            float* dataPtr =
                (float*)MOTORVISION_getVariableAddressAtHashIndex(MV_currentPlotHashIndices[2], MV_VAR_TYPE_FLOAT);
            MV_streamC_buffer2[MV_bufferElementIndex2] = *dataPtr;
        }
        if (MV_streamToggleStatesTemp[3])
        {
            float* dataPtr =
                (float*)MOTORVISION_getVariableAddressAtHashIndex(MV_currentPlotHashIndices[3], MV_VAR_TYPE_FLOAT);
            MV_streamD_buffer2[MV_bufferElementIndex2] = *dataPtr;
        }
        MV_bufferElementIndex2++;
        if (MV_bufferElementIndex2 == MV_BUFFER_SIZE)
        {
            MV_COMPILER_BARRIER(); /* all element stores must be visible before flag is set */
            MV_bufferIsFull2       = true;
            MV_bufferElementIndex2 = 0;
        }
    }
}

//*****************************************************************************
//
// Motor Vision Capture Plot Data function
//
//*****************************************************************************
// int ctr=0;
void MOTORVISION_capturePlotData(void)
{
    // Sample streaming data
    if (MV_writeBuffer1readBuffer2)
    {
        // Write sampled data to buffer 1 (if not full)
        if (MV_bufferIsFull)
        {
            MV_streamDataSkips++;
            return;
        }
        else
        {
            if (MV_currentStreamState != STREAM_IDLE)
            {
                if (MV_currentStreamState == STREAM1)
                {
                    MOTORVISION_queueUpStreamData(true);
                }
                else if (MV_currentStreamState == STREAM2)
                {
                    MOTORVISION_queueUpStreamData(true);
                }
                else if (MV_currentStreamState == STREAM3)
                {
                    MOTORVISION_queueUpStreamData(true);
                }
                else if (MV_currentStreamState == STREAM4)
                {
                    MOTORVISION_queueUpStreamData(true);
                }
            }
            else
            {
                __asm("NOP");
            }
        }
    }
    else
    {
        // Write sampled data to buffer 2 (if not full)
        if (MV_bufferIsFull2)
        {
            MV_streamDataSkips2++;
            return;
        }
        else
        {
            if (MV_currentStreamState != STREAM_IDLE)
            {
                if (MV_currentStreamState == STREAM1)
                {
                    MOTORVISION_queueUpStreamData(false);
                }
                else if (MV_currentStreamState == STREAM2)
                {
                    MOTORVISION_queueUpStreamData(false);
                }
                else if (MV_currentStreamState == STREAM3)
                {
                    MOTORVISION_queueUpStreamData(false);
                }
                else if (MV_currentStreamState == STREAM4)
                {
                    MOTORVISION_queueUpStreamData(false);
                }
            }
        }
    }
}

//*****************************************************************************
//
// Motor Vision Send Data function
//
//*****************************************************************************
void MOTORVISION_sendPlotData(void)
{
    // Check MV_nextTxCMD - Sending ack takes priority over sending data
    if (MV_nextTxCMD != NO_UPDATE)
    {
        MOTORVISION_sendAcknowledge(MV_nextTxCMD);
    }
    else if (MV_pingReceived)
    {
        /* Respond to GUI heartbeat with combined skip count so GUI can surface drops. */
        MV_pingReceived = false;
        char pongCmd[1] = {(char)PONG};
        EXPORTPACKAGE_sendUInt32AsByteArray(pongCmd, 1, (uint32_t)MV_streamDataSkips + (uint32_t)MV_streamDataSkips2);
    }
    else if (MV_currentStreamState != STREAM_IDLE)
    {
        if (MV_writeBuffer1readBuffer2)
        {
            // Read from buffer 2
            if (MV_bufferIsFull2)
            {
                // Read current stream toggle states into temp array
                bool MV_streamToggleStatesTemp[4] = {false, false, false, false};
                MV_streamToggleStatesTemp[0]      = MV_streamToggleStates[0];
                MV_streamToggleStatesTemp[1]      = MV_streamToggleStates[1];
                MV_streamToggleStatesTemp[2]      = MV_streamToggleStates[2];
                MV_streamToggleStatesTemp[3]      = MV_streamToggleStates[3];

                // Send clear plot command before sending first packet
                if (MV_initiallyClearBuffer)
                {
                    MOTORVISION_sendAcknowledge(CLEAR_STREAMING_PLOT);
                    MV_initiallyClearBuffer = false;
                }

                // Loop through all buffer elements
                uint16_t bufferElementIndex;
                for (bufferElementIndex = 0; bufferElementIndex < MV_BUFFER_SIZE; bufferElementIndex++)
                {
                    // Read in data from buffers at bufferElementIndex
                    uint16_t insertIndex  = 0;
                    float    dataArray[4] = {0};

                    if (MV_streamToggleStatesTemp[0])
                    {
                        dataArray[insertIndex] = MV_streamA_buffer2[bufferElementIndex];
                        insertIndex++;
                    }
                    if (MV_streamToggleStatesTemp[1])
                    {
                        dataArray[insertIndex] = MV_streamB_buffer2[bufferElementIndex];
                        insertIndex++;
                    }
                    if (MV_streamToggleStatesTemp[2])
                    {
                        dataArray[insertIndex] = MV_streamC_buffer2[bufferElementIndex];
                        insertIndex++;
                    }
                    if (MV_streamToggleStatesTemp[3])
                    {
                        dataArray[insertIndex] = MV_streamD_buffer2[bufferElementIndex];
                        insertIndex++;
                    }

                    // Package and transmit data from buffers
                    if (insertIndex == 1)
                    {
                        char cmd = (char)STREAM_DATA_1_VAR;
                        if (MV_writeWhileStreaming)
                        {
                            cmd                    = (char)STREAM_DATA_WRITEACK_1_VAR;
                            MV_writeWhileStreaming = false;
                        }
                        EXPORTPACKAGE_sendFloatArrayAsByteArray(&cmd, 1, dataArray, 1);
                    }
                    else if (insertIndex == 2)
                    {
                        char cmd = (char)STREAM_DATA_2_VAR;
                        if (MV_writeWhileStreaming)
                        {
                            cmd                    = (char)STREAM_DATA_WRITEACK_2_VAR;
                            MV_writeWhileStreaming = false;
                        }
                        EXPORTPACKAGE_sendFloatArrayAsByteArray(&cmd, 1, dataArray, 2);
                    }
                    else if (insertIndex == 3)
                    {
                        char cmd = (char)STREAM_DATA_3_VAR;
                        if (MV_writeWhileStreaming)
                        {
                            cmd                    = (char)STREAM_DATA_WRITEACK_3_VAR;
                            MV_writeWhileStreaming = false;
                        }
                        EXPORTPACKAGE_sendFloatArrayAsByteArray(&cmd, 1, dataArray, 3);
                    }
                    else if (insertIndex == 4)
                    {
                        char cmd = (char)STREAM_DATA_4_VAR;
                        if (MV_writeWhileStreaming)
                        {
                            cmd                    = (char)STREAM_DATA_WRITEACK_4_VAR;
                            MV_writeWhileStreaming = false;
                        }
                        EXPORTPACKAGE_sendFloatArrayAsByteArray(&cmd, 1, dataArray, 4);
                    }
                }
                MV_bufferIsFull2 = false;
            }
            else
            {
                if (!MV_bufferIsFull2 && MV_bufferIsFull)
                {
                    MV_writeBuffer1readBuffer2 = false;
                }
                return;
            }
        }
        else
        {
            // Read from buffer 1
            if (MV_bufferIsFull)
            {
                // Read current stream toggle states into temp array
                bool MV_streamToggleStatesTemp[4] = {false, false, false, false};
                MV_streamToggleStatesTemp[0]      = MV_streamToggleStates[0];
                MV_streamToggleStatesTemp[1]      = MV_streamToggleStates[1];
                MV_streamToggleStatesTemp[2]      = MV_streamToggleStates[2];
                MV_streamToggleStatesTemp[3]      = MV_streamToggleStates[3];

                // Send clear plot command before sending first packet
                if (MV_initiallyClearBuffer)
                {
                    MOTORVISION_sendAcknowledge(CLEAR_STREAMING_PLOT);
                    MV_initiallyClearBuffer = false;
                }

                // Loop through all buffer elements
                uint16_t bufferElementIndex;
                for (bufferElementIndex = 0; bufferElementIndex < MV_BUFFER_SIZE; bufferElementIndex++)
                {
                    // Read in data from buffers at bufferElementIndex
                    uint16_t insertIndex  = 0;
                    float    dataArray[4] = {0};

                    if (MV_streamToggleStatesTemp[0])
                    {
                        dataArray[insertIndex] = MV_streamA_buffer[bufferElementIndex];
                        insertIndex++;
                    }
                    if (MV_streamToggleStatesTemp[1])
                    {
                        dataArray[insertIndex] = MV_streamB_buffer[bufferElementIndex];
                        insertIndex++;
                    }
                    if (MV_streamToggleStatesTemp[2])
                    {
                        dataArray[insertIndex] = MV_streamC_buffer[bufferElementIndex];
                        insertIndex++;
                    }
                    if (MV_streamToggleStatesTemp[3])
                    {
                        dataArray[insertIndex] = MV_streamD_buffer[bufferElementIndex];
                        insertIndex++;
                    }

                    // Package and transmit data from buffers
                    if (insertIndex == 1)
                    {
                        char cmd = (char)STREAM_DATA_1_VAR;
                        if (MV_writeWhileStreaming)
                        {
                            cmd                    = (char)STREAM_DATA_WRITEACK_1_VAR;
                            MV_writeWhileStreaming = false;
                        }
                        EXPORTPACKAGE_sendFloatArrayAsByteArray(&cmd, 1, dataArray, 1);
                    }
                    else if (insertIndex == 2)
                    {
                        char cmd = (char)STREAM_DATA_2_VAR;
                        if (MV_writeWhileStreaming)
                        {
                            cmd                    = (char)STREAM_DATA_WRITEACK_2_VAR;
                            MV_writeWhileStreaming = false;
                        }
                        EXPORTPACKAGE_sendFloatArrayAsByteArray(&cmd, 1, dataArray, 2);
                    }
                    else if (insertIndex == 3)
                    {
                        char cmd = (char)STREAM_DATA_3_VAR;
                        if (MV_writeWhileStreaming)
                        {
                            cmd                    = (char)STREAM_DATA_WRITEACK_3_VAR;
                            MV_writeWhileStreaming = false;
                        }
                        EXPORTPACKAGE_sendFloatArrayAsByteArray(&cmd, 1, dataArray, 3);
                    }
                    else if (insertIndex == 4)
                    {
                        char cmd = (char)STREAM_DATA_4_VAR;
                        if (MV_writeWhileStreaming)
                        {
                            cmd                    = (char)STREAM_DATA_WRITEACK_4_VAR;
                            MV_writeWhileStreaming = false;
                        }
                        EXPORTPACKAGE_sendFloatArrayAsByteArray(&cmd, 1, dataArray, 4);
                    }
                }
                MV_bufferIsFull = false;
            }
            else
            {
                if (!MV_bufferIsFull && MV_bufferIsFull2)
                {
                    MV_writeBuffer1readBuffer2 = true;
                }
                return;
            }
        }
    }
}

//
// Enable new polling variable
//
static void MOTORVISION_enableNewPollingVariable(uint16_t* indiceArray, uint16_t numberOfVariables)
{
    int variableIndex;
    for (variableIndex = 0; variableIndex < numberOfVariables; variableIndex++)
    {
        if (MV_pollingArraySize < MV_POLLING_VARIABLE_MAX)
        {
            MV_pollingEnabledHashIndicesArray[MV_pollingArraySize] = indiceArray[variableIndex];
            MV_pollingArraySize++;
        }
        else
        {
            // out of bound
            break;
        }
    }
}

//
// Clear all polling variables
//
static void MOTORVISION_clearPollingVariables(void)
{
    MV_pollingArraySize    = 0;
    MV_currentPollingIndex = 0;
    int pollingIndex;
    for (pollingIndex = 0; pollingIndex < MV_POLLING_VARIABLE_MAX; pollingIndex++)
    {
        MV_pollingEnabledHashIndicesArray[pollingIndex] = 0xFF;
    }
}

//*****************************************************************************
//
// Motor Vision Capture and Send Polling Data function
//
//*****************************************************************************
void MOTORVISION_captureAndSendPollingData(void)
{
    if (MV_nextTxCMD != NO_UPDATE)
    {
        MOTORVISION_sendAcknowledge(MV_nextTxCMD);
    }
    else if (MV_pollingArraySize == 0)
    {
        return;
    }
    else
    {
        uint16_t     hashIndex;
        MV_VAR_TYPES variableType;

        // Find next polling index from the GUI-selected array
        if (MV_currentPollingIndex >= MV_POLLING_VARIABLE_MAX ||
            MV_pollingEnabledHashIndicesArray[MV_currentPollingIndex] == 0xFF)
        {
            MV_currentPollingIndex = 0;
        }
        hashIndex = MV_pollingEnabledHashIndicesArray[MV_currentPollingIndex];
        MV_currentPollingIndex++;
        if (MV_currentPollingIndex >= MV_POLLING_VARIABLE_MAX)
        {
            MV_currentPollingIndex = 0;
        }

        // Validate the found index and ensure it's not the "disabled" marker
        if (!MVHASH_isValidIndex((int16_t)hashIndex) || hashIndex == 0xFF)
        {
            return;
        }

        // Now that we have a valid hashIndex, get its type for the switch/if logic
        variableType = MOTORVISION_getVariableType(hashIndex);

        // Get polling variable data and send to packaging layer
        char cmdArray[2] = {(char)POLLING_DATA, (char)(hashIndex & 0xFF)};

        if (variableType == MV_VAR_TYPE_BOOL)
        {
            bool* dataPtr = (bool*)MOTORVISION_getVariableAddressAtHashIndex(hashIndex, variableType);
            EXPORTPACKAGE_sendBoolAsByteArray(&(cmdArray[0]), 2, *dataPtr);
        }
        else if (variableType == MV_VAR_TYPE_UINT16)
        {
            uint16_t* dataPtr = (uint16_t*)MOTORVISION_getVariableAddressAtHashIndex(hashIndex, variableType);
            EXPORTPACKAGE_sendUInt16AsByteArray(&(cmdArray[0]), 2, *dataPtr);
        }
        else if (variableType == MV_VAR_TYPE_UINT32)
        {
            uint32_t* dataPtr = (uint32_t*)MOTORVISION_getVariableAddressAtHashIndex(hashIndex, variableType);
            EXPORTPACKAGE_sendUInt32AsByteArray(&(cmdArray[0]), 2, *dataPtr);
        }
        else if (variableType == MV_VAR_TYPE_INT16)
        {
            int16_t* dataPtr = (int16_t*)MOTORVISION_getVariableAddressAtHashIndex(hashIndex, variableType);
            EXPORTPACKAGE_sendInt16AsByteArray(&(cmdArray[0]), 2, *dataPtr);
        }
        else if (variableType == MV_VAR_TYPE_INT32)
        {
            int32_t* dataPtr = (int32_t*)MOTORVISION_getVariableAddressAtHashIndex(hashIndex, variableType);
            EXPORTPACKAGE_sendInt32AsByteArray(&(cmdArray[0]), 2, *dataPtr);
        }
        else if (variableType == MV_VAR_TYPE_FLOAT)
        {
            float* dataPtr = (float*)MOTORVISION_getVariableAddressAtHashIndex(hashIndex, variableType);
            EXPORTPACKAGE_sendFloatAsByteArray(&(cmdArray[0]), 2, *dataPtr);
        }
    }
}

//
// Write polling variable from GUI
//
static void MOTORVISION_writePollingVariable(uint16_t hashIndex, uint16_t* dataArray)
{
    MV_VAR_TYPES variableType = MOTORVISION_getVariableType(hashIndex);

    /* The dataArray contains the bytes sent from the GUI.
     * We delegate the responsibility of decoding these bytes and writing
     * them to the actual memory location to the DataInterface. */
    MVHASH_write_variable(hashIndex, variableType, dataArray);

    if (MV_currentStreamState != STREAM_IDLE)
    {
        MV_writeWhileStreaming = true;
    }
}

//
// Command handler - called by export layer when packet received
//
void EXPORTPACKAGE_takeActionOnMessage(uint16_t cmdByte, uint16_t* msgData, bool error)
{
    if (error)
    {
        MV_nextTxCMD = PACKET_ERROR;
    }
    else
    {
        bool streamVarAdd      = false;
        bool streamVarSubtract = false;

        // Set up ack of CMD
        MV_nextTxCMD = (enum MV_CMDS)cmdByte;

        // Get CMD byte and perform action
        if (cmdByte == INITCMD)
        {
            // Reinitialize all states
            MV_currentPlotHashIndices[0] = MV_DEFAULT_STREAM_VAR_A;
            MV_currentPlotHashIndices[1] = MV_DEFAULT_STREAM_VAR_B;
            MV_currentPlotHashIndices[2] = MV_DEFAULT_STREAM_VAR_C;
            MV_currentPlotHashIndices[3] = MV_DEFAULT_STREAM_VAR_D;
            MV_currentStreamState        = STREAM_IDLE;
            int i;
            for (i = 0; i < MV_NUMBER_OF_SIMULTANEOUS_STREAM_VARIABLES; i++)
            {
                MV_streamToggleStates[i] = false;
            }
            MOTORVISION_resetStates();
        }
        else if (cmdByte == WRITE_VAR)
        {
            if (MVHASH_isValidIndex((int16_t)msgData[0]))
            {
                MOTORVISION_writePollingVariable(msgData[0], &msgData[1]);
            }
            else
            {
                MV_nextTxCMD = PACKET_ERROR;
            }
        }
        else if (cmdByte == INIT_STREAMING_VARS)
        {
            int16_t idx[MV_NUMBER_OF_SIMULTANEOUS_STREAM_VARIABLES] = {(int16_t)msgData[0], (int16_t)msgData[1],
                                                                       (int16_t)msgData[2], (int16_t)msgData[3]};
            bool    validIndices                                    = true;
            int     initIdx;
            for (initIdx = 0; initIdx < MV_NUMBER_OF_SIMULTANEOUS_STREAM_VARIABLES; initIdx++)
            {
                if (!MVHASH_isValidIndex(idx[initIdx]))
                {
                    validIndices = false;
                    break;
                }
            }
            if (validIndices)
            {
                /* Reset buffer indices when changing variables mid-stream to avoid stale data. */
                if (MV_currentStreamState != STREAM_IDLE)
                {
                    MV_bufferElementIndex  = 0;
                    MV_bufferIsFull        = false;
                    MV_bufferElementIndex2 = 0;
                    MV_bufferIsFull2       = false;
                }
                MV_currentPlotHashIndices[0] = idx[0];
                MV_currentPlotHashIndices[1] = idx[1];
                MV_currentPlotHashIndices[2] = idx[2];
                MV_currentPlotHashIndices[3] = idx[3];
            }
            else
            {
                MV_nextTxCMD = PACKET_ERROR;
            }
        }
        else if (cmdByte == START_STREAMING_A)
        {
            MV_streamToggleStates[0] = true;
            streamVarAdd             = true;
        }
        else if (cmdByte == START_STREAMING_B)
        {
            MV_streamToggleStates[1] = true;
            streamVarAdd             = true;
        }
        else if (cmdByte == START_STREAMING_C)
        {
            MV_streamToggleStates[2] = true;
            streamVarAdd             = true;
        }
        else if (cmdByte == START_STREAMING_D)
        {
            MV_streamToggleStates[3] = true;
            streamVarAdd             = true;
        }
        else if (cmdByte == STOP_STREAMING_A)
        {
            MV_streamToggleStates[0] = false;
            streamVarSubtract        = true;
        }
        else if (cmdByte == STOP_STREAMING_B)
        {
            MV_streamToggleStates[1] = false;
            streamVarSubtract        = true;
        }
        else if (cmdByte == STOP_STREAMING_C)
        {
            MV_streamToggleStates[2] = false;
            streamVarSubtract        = true;
        }
        else if (cmdByte == STOP_STREAMING_D)
        {
            MV_streamToggleStates[3] = false;
            streamVarSubtract        = true;
        }
        else if (cmdByte == START_POLLING_1)
        {
            MOTORVISION_enableNewPollingVariable(msgData, 1);
        }
        else if (cmdByte == START_POLLING_2)
        {
            MOTORVISION_enableNewPollingVariable(msgData, 2);
        }
        else if (cmdByte == START_POLLING_3)
        {
            MOTORVISION_enableNewPollingVariable(msgData, 3);
        }
        else if (cmdByte == START_POLLING_4)
        {
            MOTORVISION_enableNewPollingVariable(msgData, 4);
        }
        else if (cmdByte == START_POLLING_5)
        {
            MOTORVISION_enableNewPollingVariable(msgData, 5);
        }
        else if (cmdByte == START_POLLING_6)
        {
            MOTORVISION_enableNewPollingVariable(msgData, 6);
        }
        else if (cmdByte == START_POLLING_7)
        {
            MOTORVISION_enableNewPollingVariable(msgData, 7);
        }
        else if (cmdByte == START_POLLING_8)
        {
            MOTORVISION_enableNewPollingVariable(msgData, 8);
        }
        else if (cmdByte == START_POLLING_9)
        {
            MOTORVISION_enableNewPollingVariable(msgData, 9);
        }
        else if (cmdByte == START_POLLING_10)
        {
            MOTORVISION_enableNewPollingVariable(msgData, 10);
        }
        else if (cmdByte == START_POLLING_11)
        {
            MOTORVISION_enableNewPollingVariable(msgData, 11);
        }
        else if (cmdByte == START_POLLING_12)
        {
            MOTORVISION_enableNewPollingVariable(msgData, 12);
        }
        else if (cmdByte == START_POLLING_13)
        {
            MOTORVISION_enableNewPollingVariable(msgData, 13);
        }
        else if (cmdByte == STOP_POLLING)
        {
            MOTORVISION_clearPollingVariables();
        }
        else if (cmdByte == PING)
        {
            /* Suppress the default echo ACK — PONG is sent in MOTORVISION_sendPlotData
             * with the combined stream-skip count payload. */
            MV_pingReceived = true;
            MV_nextTxCMD    = NO_UPDATE;
        }
        else
        {
            MV_nextTxCMD = PACKET_ERROR;
        }

        // Update MV_currentStreamState
        if (streamVarAdd)
        {
            switch (MV_currentStreamState)
            {
                case STREAM_IDLE:
                    MV_currentStreamState = STREAM1;
                    break;
                case STREAM1:
                    MV_currentStreamState = STREAM2;
                    break;
                case STREAM2:
                    MV_currentStreamState = STREAM3;
                    break;
                case STREAM3:
                    MV_currentStreamState = STREAM4;
                    break;
                case STREAM4:
                    MV_currentStreamState = STREAM4;
                    MV_nextTxCMD          = PACKET_ERROR;
                    break;
                default:
                    MV_currentStreamState = STREAM_IDLE;
            }
        }
        else if (streamVarSubtract)
        {
            switch (MV_currentStreamState)
            {
                case STREAM_IDLE:
                    MV_currentStreamState = STREAM_IDLE;
                    MV_nextTxCMD          = PACKET_ERROR;
                    break;
                case STREAM1:
                    MV_currentStreamState   = STREAM_IDLE;
                    MV_initiallyClearBuffer = true;
                    break;
                case STREAM2:
                    MV_currentStreamState = STREAM1;
                    break;
                case STREAM3:
                    MV_currentStreamState = STREAM2;
                    break;
                case STREAM4:
                    MV_currentStreamState = STREAM3;
                    break;
                default:
                    MV_currentStreamState = STREAM_IDLE;
            }
        }
    }
}
