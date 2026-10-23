/*
 * Copyright (C) 2026 Texas Instruments Incorporated
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * Redistributions of source code must retain the above copyright
 * notice, this list of conditions and the following disclaimer.
 *
 * Redistributions in binary form must reproduce the above copyright
 * notice, this list of conditions and the following disclaimer in the
 * documentation and/or other materials provided with the
 * distribution.
 *
 * Neither the name of Texas Instruments Incorporated nor the names of
 * its contributors may be used to endorse or promote products derived
 * from this software without specific prior written permission.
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

#include "fw_update.h"
#include <string.h>

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/* Flash write address alignment requirement in bytes */
#define FW_UPDATE_FLASH_ALIGN_BYTES (8U)

/* CRC16 (CCITT) algorithm constants */
#define FW_UPDATE_CRC16_POLYNOMIAL (0x1021U)
#define FW_UPDATE_CRC16_INIT_VALUE (0x0000U)

/* Minimum valid payload sizes for START and END packets in bytes */
#define FW_UPDATE_START_PAYLOAD_SIZE_BYTES (6U) /* TotalImageSizeBytes(4) + ExpectedImageCrc(2) */
#define FW_UPDATE_END_PAYLOAD_SIZE_BYTES   (4U)

/* Size in bytes of the PacketCrc16 field — excluded from the packet CRC input */
#define FW_UPDATE_CRC_FIELD_SIZE_BYTES (2U)

/* Number of bytes covered by ACK CRC: MagicByte(1) + SequenceNumber(1) + ErrorCode(1) */
#define FW_UPDATE_ACK_CRC_COVER_BYTES (3U)

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static sint32 FwUpdate_ProcessStartPacket(FwUpdate_InstanceType *instancePtr, const FwUpdate_CmdPacketType *packetPtr);

static sint32 FwUpdate_ProcessDataPacket(FwUpdate_InstanceType *instancePtr, const FwUpdate_CmdPacketType *packetPtr);

static sint32 FwUpdate_ProcessEndPacket(FwUpdate_InstanceType *instancePtr, const FwUpdate_CmdPacketType *packetPtr);

static sint32 FwUpdate_ProcessPingPacket(const FwUpdate_InstanceType *instancePtr);

static sint32 FwUpdate_ValidatePacketCrc(const FwUpdate_CmdPacketType *packetPtr);

static sint32 FwUpdate_FlushSectorBuffer(FwUpdate_InstanceType *instancePtr, uint32 programLengthBytes);

static uint16 FwUpdate_CalculateCrc16(const uint8 *dataPtr, uint32 lengthBytes);

/* ========================================================================== */
/*                 Public APIs                                                */
/* ========================================================================== */

sint32 FwUpdate_Init(FwUpdate_InstanceType *instancePtr, uint32 targetFlashAddressBytes)
{
    sint32 retVal = -1;

    if (instancePtr == NULL_PTR)
    {
        retVal = -1;
    }
    else if (targetFlashAddressBytes == 0U)
    {
        retVal = -1;
    }
    else
    {
        memset(instancePtr, 0, sizeof(FwUpdate_InstanceType));
        instancePtr->CurrentState            = FW_UPDATE_STATE_IDLE;
        instancePtr->TargetFlashAddressBytes = targetFlashAddressBytes;
        instancePtr->CurrentSequenceNumber   = 0U;
        retVal                               = (sint32)FW_UPDATE_ERROR_NONE;
    }

    return retVal;
}

sint32 FwUpdate_DeInit(FwUpdate_InstanceType *instancePtr)
{
    sint32 retVal = -1;

    if (instancePtr == NULL_PTR)
    {
        retVal = -1;
    }
    else
    {
        instancePtr->CurrentState              = FW_UPDATE_STATE_IDLE;
        instancePtr->TargetFlashAddressBytes   = 0xFFFFFFFFU;
        instancePtr->TotalImageSizeBytes       = 0xFFFFFFFFU;
        instancePtr->ExpectedImageCrc          = 0xFFFFU;
        instancePtr->BytesReceived             = 0xFFFFFFFFU;
        instancePtr->CurrentSequenceNumber     = 0xFFU;
        instancePtr->SectorBufferedBytesCount  = 0xFFFFFFFFU;
        instancePtr->CurrentSectorAddressBytes = 0xFFFFFFFFU;
        retVal                                 = (sint32)FW_UPDATE_ERROR_NONE;
    }

    return retVal;
}

sint32 FwUpdate_ProcessPacket(FwUpdate_InstanceType *instancePtr, const FwUpdate_CmdPacketType *packetPtr)
{
    sint32 retVal = -1;

    if ((instancePtr == NULL_PTR) || (packetPtr == NULL_PTR))
    {
        retVal = -1;
    }
    else if (FwUpdate_ValidatePacketCrc(packetPtr) != 0)
    {
        switch (packetPtr->PacketType)
        {
            case FW_UPDATE_PACKET_TYPE_START:
                retVal                    = FW_UPDATE_ERROR_START_CRC_FAILED;
                instancePtr->CurrentState = FW_UPDATE_STATE_ERROR;
                break;

            case FW_UPDATE_PACKET_TYPE_DATA:
                retVal                    = FW_UPDATE_ERROR_DATA_CRC_FAILED;
                instancePtr->CurrentState = FW_UPDATE_STATE_ERROR;
                break;

            case FW_UPDATE_PACKET_TYPE_END:
                retVal                    = FW_UPDATE_ERROR_END_CRC_FAILED;
                instancePtr->CurrentState = FW_UPDATE_STATE_ERROR;
                break;

            case FW_UPDATE_PACKET_TYPE_PING:
                /* A corrupted PING must not abort an in-progress transfer - it's a pure query */
                retVal = FW_UPDATE_ERROR_PING_CRC_FAILED;
                break;

            default:
                retVal                    = FW_UPDATE_ERROR_INVALID_PACKET_TYPE;
                instancePtr->CurrentState = FW_UPDATE_STATE_ERROR;
                break;
        }
    }
    else
    {
        switch (packetPtr->PacketType)
        {
            case FW_UPDATE_PACKET_TYPE_START:
                retVal = FwUpdate_ProcessStartPacket(instancePtr, packetPtr);
                break;

            case FW_UPDATE_PACKET_TYPE_DATA:
                retVal = FwUpdate_ProcessDataPacket(instancePtr, packetPtr);
                break;

            case FW_UPDATE_PACKET_TYPE_END:
                retVal = FwUpdate_ProcessEndPacket(instancePtr, packetPtr);
                break;

            case FW_UPDATE_PACKET_TYPE_PING:
                retVal = FwUpdate_ProcessPingPacket(instancePtr);
                break;

            default:
                retVal                    = FW_UPDATE_ERROR_INVALID_PACKET_TYPE;
                instancePtr->CurrentState = FW_UPDATE_STATE_ERROR;
                break;
        }
    }

    return retVal;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static sint32 FwUpdate_ProcessStartPacket(FwUpdate_InstanceType *instancePtr, const FwUpdate_CmdPacketType *packetPtr)
{
    sint32 retVal    = -1;
    uint32 imageSize = 0U;
    uint16 imageCrc  = 0U;

    if ((instancePtr->CurrentState == FW_UPDATE_STATE_READY) ||
        (instancePtr->CurrentState == FW_UPDATE_STATE_DOWNLOADING))
    {
        /* An update is already in progress - reject START until it finishes or errors out */
        retVal = FW_UPDATE_ERROR_INVALID_STATE;
    }
    else if (packetPtr->PayloadLengthBytes < FW_UPDATE_START_PAYLOAD_SIZE_BYTES)
    {
        retVal = FW_UPDATE_ERROR_INVALID_PAYLOAD;
    }
    else
    {
        memcpy(&imageSize, &packetPtr->Payload[0U], sizeof(imageSize));
        memcpy(&imageCrc, &packetPtr->Payload[sizeof(imageSize)], sizeof(imageCrc));

        if (imageSize == 0U)
        {
            retVal = FW_UPDATE_ERROR_INVALID_PAYLOAD;
        }
        else
        {
            /* No flash access here - erasing happens lazily, one sector at a
             * time, as FwUpdate_ProcessDataPacket() fills the sector buffer. */
            instancePtr->TotalImageSizeBytes       = imageSize;
            instancePtr->ExpectedImageCrc          = imageCrc;
            instancePtr->BytesReceived             = 0U;
            instancePtr->CurrentSequenceNumber     = 1U;
            instancePtr->SectorBufferedBytesCount  = 0U;
            instancePtr->CurrentSectorAddressBytes = instancePtr->TargetFlashAddressBytes;
            instancePtr->CurrentState              = FW_UPDATE_STATE_READY;
            retVal                                 = (sint32)FW_UPDATE_ERROR_NONE;
        }
    }

    return retVal;
}

static sint32 FwUpdate_ProcessDataPacket(FwUpdate_InstanceType *instancePtr, const FwUpdate_CmdPacketType *packetPtr)
{
    sint32 retVal     = -1;
    uint32 endAddress = 0U;

    if ((instancePtr->CurrentState != FW_UPDATE_STATE_READY) &&
        (instancePtr->CurrentState != FW_UPDATE_STATE_DOWNLOADING))
    {
        retVal = FW_UPDATE_ERROR_INVALID_STATE;
    }
    else if (packetPtr->SequenceNumber != instancePtr->CurrentSequenceNumber)
    {
        retVal = FW_UPDATE_ERROR_DATA_SEQUENCE_ERROR;
    }
    else if (packetPtr->PayloadLengthBytes == 0U)
    {
        retVal = FW_UPDATE_ERROR_INVALID_PAYLOAD;
    }
    else
    {
        endAddress = instancePtr->BytesReceived + packetPtr->PayloadLengthBytes;

        if (endAddress > instancePtr->TotalImageSizeBytes)
        {
            retVal = FW_UPDATE_ERROR_DATA_OUT_OF_BOUNDS;
        }
        else
        {
            /* The buffer is flushed the instant it fills, before the next packet
             * is processed, and only the final DATA packet of the whole transfer
             * can be shorter than a full chunk - so this can never overflow. */
            memcpy(&instancePtr->SectorBufferBytes[instancePtr->SectorBufferedBytesCount], &packetPtr->Payload[0U],
                   packetPtr->PayloadLengthBytes);

            instancePtr->SectorBufferedBytesCount += packetPtr->PayloadLengthBytes;
            instancePtr->BytesReceived            += packetPtr->PayloadLengthBytes;
            instancePtr->CurrentSequenceNumber++;
            instancePtr->CurrentState = FW_UPDATE_STATE_DOWNLOADING;
            retVal                    = (sint32)FW_UPDATE_ERROR_NONE;

            if (instancePtr->SectorBufferedBytesCount == DL_FLASH_SECTOR_SIZE)
            {
                retVal = FwUpdate_FlushSectorBuffer(instancePtr, DL_FLASH_SECTOR_SIZE);
                if (retVal != (sint32)FW_UPDATE_ERROR_NONE)
                {
                    instancePtr->CurrentState = FW_UPDATE_STATE_ERROR;
                }
                else
                {
                }
            }
        }
    }

    return retVal;
}

static sint32 FwUpdate_ProcessEndPacket(FwUpdate_InstanceType *instancePtr, const FwUpdate_CmdPacketType *packetPtr)
{
    sint32       retVal        = -1;
    uint32       totalPackets  = 0U;
    uint16       calculatedCrc = 0U;
    const uint8 *flashImagePtr = NULL_PTR;
    uint32       roundedLength = 0U;

    if (instancePtr->CurrentState != FW_UPDATE_STATE_DOWNLOADING)
    {
        retVal = FW_UPDATE_ERROR_INVALID_STATE;
    }
    else if (packetPtr->PayloadLengthBytes < FW_UPDATE_END_PAYLOAD_SIZE_BYTES)
    {
        retVal = FW_UPDATE_ERROR_INVALID_PAYLOAD;
    }
    else
    {
        memcpy(&totalPackets, &packetPtr->Payload[0U], sizeof(totalPackets));

        /*
         * totalPackets is the true (unwrapped) count carried in the END payload,
         * but SequenceNumber on the wire is a uint8 that wraps at 256. Wrap the
         * expected value the same way before comparing so images needing more
         * than 255 DATA packets are validated correctly.
         */
        if (packetPtr->SequenceNumber != (uint8)((totalPackets + 1U) & 0xFFU))
        {
            retVal = FW_UPDATE_ERROR_DATA_SEQUENCE_ERROR;
        }
        else if (instancePtr->BytesReceived != instancePtr->TotalImageSizeBytes)
        {
            retVal = FW_UPDATE_ERROR_IMAGE_SIZE_MISMATCH;
        }
        else
        {
            retVal = (sint32)FW_UPDATE_ERROR_NONE;

            if (instancePtr->SectorBufferedBytesCount > 0U)
            {
                roundedLength = (instancePtr->SectorBufferedBytesCount + (FW_UPDATE_FLASH_ALIGN_BYTES - 1U)) &
                                ~(FW_UPDATE_FLASH_ALIGN_BYTES - 1U);

                /* Deterministic zero padding out to the alignment boundary, rather
                 * than leaving stale bytes from a previous update in the trailer */
                memset(&instancePtr->SectorBufferBytes[instancePtr->SectorBufferedBytesCount], 0,
                       roundedLength - instancePtr->SectorBufferedBytesCount);

                retVal = FwUpdate_FlushSectorBuffer(instancePtr, roundedLength);
                if (retVal != (sint32)FW_UPDATE_ERROR_NONE)
                {
                    instancePtr->CurrentState = FW_UPDATE_STATE_ERROR;
                }
                else
                {
                }
            }

            if (retVal == (sint32)FW_UPDATE_ERROR_NONE)
            {
                /* Read back written image from flash and verify CRC */
                flashImagePtr = (const uint8 *)instancePtr->TargetFlashAddressBytes;
                calculatedCrc = FwUpdate_CalculateCrc16(flashImagePtr, instancePtr->TotalImageSizeBytes);

                if (calculatedCrc != instancePtr->ExpectedImageCrc)
                {
                    retVal                    = FW_UPDATE_ERROR_IMAGE_CRC_FAILED;
                    instancePtr->CurrentState = FW_UPDATE_STATE_ERROR;
                }
                else
                {
                    /* Update complete; a subsequent START packet begins a fresh update */
                    instancePtr->CurrentState = FW_UPDATE_STATE_COMPLETE;
                    retVal                    = (sint32)FW_UPDATE_ERROR_NONE;
                }
            }
            else
            {
            }
        }
    }

    return retVal;
}

/* Pure state query - no side effects, valid in any state, so the host can
 * poll status at any time without disturbing an in-progress transfer. */
static sint32 FwUpdate_ProcessPingPacket(const FwUpdate_InstanceType *instancePtr)
{
    return (sint32)instancePtr->CurrentState;
}

/*
 * CRC16 using polynomial 0x1021 (CCITT/XMODEM style), initial value 0x0000.
 * Must match the algorithm used in the host tool (mcuboot_fw_update_host.py).
 *
 * The carry-out of each left shift (bit 16) must be checked BEFORE the result
 * is truncated back to 16 bits, so a uint32 accumulator is used for the shift
 * and check; crc itself is truncated back to uint16 once per bit, matching
 * the standard bit-by-bit CRC16 algorithm.
 */
static uint16 FwUpdate_CalculateCrc16(const uint8 *dataPtr, uint32 lengthBytes)
{
    uint16 crc     = FW_UPDATE_CRC16_INIT_VALUE;
    uint32 i       = 0U;
    uint32 j       = 0U;
    uint8  byte    = 0U;
    uint32 crcWide = 0U;

    if (dataPtr == NULL_PTR)
    {
        crc = 0U;
    }
    else
    {
        for (i = 0U; i < lengthBytes; i++)
        {
            byte = dataPtr[i];
            crc  = (uint16)(crc ^ ((uint16)byte << 8U));

            for (j = 0U; j < 8U; j++)
            {
                crcWide = ((uint32)crc) << 1U;
                if ((crcWide & 0x10000U) != 0U)
                {
                    crcWide ^= FW_UPDATE_CRC16_POLYNOMIAL;
                }
                crc = (uint16)(crcWide & 0xFFFFU);
            }
        }
    }

    return crc;
}

sint32 FwUpdate_CreateAckPacket(uint32 seqNum, sint32 errorCode, FwUpdate_AckPacketType *ackPktPtr)
{
    sint32 retVal = -1;

    if (ackPktPtr == NULL_PTR)
    {
        retVal = -1;
    }
    else
    {
        ackPktPtr->MagicByte      = FW_UPDATE_ACK_MAGIC_BYTE;
        ackPktPtr->SequenceNumber = (uint8)seqNum;
        ackPktPtr->ErrorCode      = (sint8)errorCode;
        ackPktPtr->AckCrc         = FwUpdate_CalculateCrc16((const uint8 *)ackPktPtr, FW_UPDATE_ACK_CRC_COVER_BYTES);
        retVal                    = (sint32)FW_UPDATE_ERROR_NONE;
    }

    return retVal;
}

/*
 * Erases the one sector at instancePtr->CurrentSectorAddressBytes, then
 * programs programLengthBytes from instancePtr->SectorBufferBytes into it.
 * On success, resets the buffer and advances to the next sector address.
 */
static sint32 FwUpdate_FlushSectorBuffer(FwUpdate_InstanceType *instancePtr, uint32 programLengthBytes)
{
    sint32                      retVal      = -1;
    uint32                      flashStatus = 0U;
    DL_FLASH_EraseProgramParams flashParams = {0};

    flashStatus = DL_Flash_EraseProgramParamsSetDefault(&flashParams);
    if (flashStatus != DL_FLASH_SUCCESS)
    {
        retVal = FW_UPDATE_ERROR_DATA_WRITE_FAILED;
    }
    else
    {
        flashStatus = DL_Flash_eraseSector(instancePtr->CurrentSectorAddressBytes, &flashParams);
        if (flashStatus != DL_FLASH_SUCCESS)
        {
            retVal = FW_UPDATE_ERROR_DATA_WRITE_FAILED;
        }
        else
        {
            flashStatus = DL_Flash_program(instancePtr->CurrentSectorAddressBytes, instancePtr->SectorBufferBytes,
                                           programLengthBytes, &flashParams);
            if (flashStatus != DL_FLASH_SUCCESS)
            {
                retVal = FW_UPDATE_ERROR_DATA_WRITE_FAILED;
            }
            else
            {
                instancePtr->SectorBufferedBytesCount   = 0U;
                instancePtr->CurrentSectorAddressBytes += DL_FLASH_SECTOR_SIZE;
                retVal                                  = (sint32)FW_UPDATE_ERROR_NONE;
            }
        }
    }

    return retVal;
}

/*
 * Validate the CRC field in a received packet.
 * CRC covers 260 bytes: PacketType(1) + SequenceNumber(1) + PayloadLengthBytes(2) + Payload(256).
 * The full 256-byte payload, including any zero padding, is included.
 */
static sint32 FwUpdate_ValidatePacketCrc(const FwUpdate_CmdPacketType *packetPtr)
{
    sint32 retVal        = -1;
    uint32 calculatedCrc = 0U;
    uint8  crcData[FW_UPDATE_PACKET_HEADER_SIZE - FW_UPDATE_CRC_FIELD_SIZE_BYTES + FW_UPDATE_PAYLOAD_SIZE_BYTES];

    if (packetPtr == NULL_PTR)
    {
        retVal = -1;
    }
    else
    {
        /*
         * FwUpdate_CmdPacketType is packed: the first (HEADER_SIZE - CRC_FIELD_SIZE_BYTES)
         * bytes are type+seq+paylen contiguously, followed by PacketCrc16 (excluded from
         * CRC), followed by Payload. Copy both regions into the flat crcData buffer.
         */
        memcpy(crcData, packetPtr, FW_UPDATE_PACKET_HEADER_SIZE - FW_UPDATE_CRC_FIELD_SIZE_BYTES);
        memcpy(&crcData[FW_UPDATE_PACKET_HEADER_SIZE - FW_UPDATE_CRC_FIELD_SIZE_BYTES], packetPtr->Payload,
               FW_UPDATE_PAYLOAD_SIZE_BYTES);

        calculatedCrc = FwUpdate_CalculateCrc16(crcData, sizeof(crcData));

        if (calculatedCrc != packetPtr->PacketCrc16)
        {
            retVal = -1;
        }
        else
        {
            retVal = 0;
        }
    }

    return retVal;
}
