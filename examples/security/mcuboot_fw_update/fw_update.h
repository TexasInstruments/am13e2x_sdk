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

#ifndef FW_UPDATE_H
#define FW_UPDATE_H

/* Std_Types.h provides uint8, uint16, uint32, sint32, boolean, NULL_PTR, etc. */
#include "Std_Types.h"

/* DL_FLASH_SECTOR_SIZE - sector buffer is sized to exactly one flash sector */
#include <dl_flash.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \defgroup FW_UPDATE Firmware Update
 * \brief Over-The-Air firmware update via UART with packet-based protocol
 * @{
 */

/* ========================================================================== */
/*                 Configuration Constants                                   */
/* ========================================================================== */

/** Payload size in bytes - fixed for all packets */
#define FW_UPDATE_PAYLOAD_SIZE_BYTES (256U)

/** Packet header size in bytes: PacketType(1) + SequenceNumber(1) + PayloadLengthBytes(2) + PacketCrc16(2) */
#define FW_UPDATE_PACKET_HEADER_SIZE (6U)

/** Total packet size: header + payload */
#define FW_UPDATE_PACKET_TOTAL_SIZE (262U)

/** ACK packet size: MagicByte(1) + SequenceNumber(1) + ErrorCode(1) + AckCrc(2) */
#define FW_UPDATE_ACK_PACKET_SIZE (5U)

/** ACK magic byte - must match FW_UPDATE_ACK_MAGIC_BYTE in host tool */
#define FW_UPDATE_ACK_MAGIC_BYTE (0xAAU)

/* ========================================================================== */
/*                 Enumerations                                               */
/* ========================================================================== */

/**
 * \brief Packet types for firmware update protocol
 */
typedef enum
{
    FW_UPDATE_PACKET_TYPE_START = 1U, /**< START packet - metadata */
    FW_UPDATE_PACKET_TYPE_DATA  = 2U, /**< DATA packet - firmware chunk */
    FW_UPDATE_PACKET_TYPE_END   = 3U, /**< END packet - finalize update */
    FW_UPDATE_PACKET_TYPE_PING  = 4U, /**< PING packet - query state, no side effects */
} FwUpdate_PacketTypeType;

#define FW_UPDATE_PACKET_TYPE_COUNT ((uint32)FW_UPDATE_PACKET_TYPE_PING + 1U)

/**
 * \brief State machine states for firmware update process
 */
typedef enum
{
    FW_UPDATE_STATE_IDLE        = 0U, /**< Waiting to start */
    FW_UPDATE_STATE_READY       = 1U, /**< Ready for data chunks */
    FW_UPDATE_STATE_DOWNLOADING = 2U, /**< Receiving chunks */
    FW_UPDATE_STATE_COMPLETE    = 3U, /**< Update complete */
    FW_UPDATE_STATE_ERROR       = 4U, /**< Error occurred */
} FwUpdate_StateType;

#define FW_UPDATE_STATE_COUNT ((uint32)FW_UPDATE_STATE_ERROR + 1U)

/**
 * \brief Error codes for firmware update operations
 */
typedef enum
{
    FW_UPDATE_ERROR_NONE = 0,

    /* START packet errors */
    FW_UPDATE_ERROR_START_CRC_FAILED = -1,

    /* DATA packet errors - immediate abort */
    FW_UPDATE_ERROR_DATA_CRC_FAILED     = -4,
    FW_UPDATE_ERROR_DATA_WRITE_FAILED   = -5,
    FW_UPDATE_ERROR_DATA_OUT_OF_BOUNDS  = -6,
    FW_UPDATE_ERROR_DATA_SEQUENCE_ERROR = -7,

    /* END packet errors */
    FW_UPDATE_ERROR_END_CRC_FAILED      = -8,
    FW_UPDATE_ERROR_IMAGE_CRC_FAILED    = -9,
    FW_UPDATE_ERROR_IMAGE_SIZE_MISMATCH = -10,

    /* Protocol errors */
    FW_UPDATE_ERROR_INVALID_PACKET_TYPE = -12,
    FW_UPDATE_ERROR_INVALID_STATE       = -14,
    FW_UPDATE_ERROR_INVALID_PAYLOAD     = -15,
    FW_UPDATE_ERROR_PING_CRC_FAILED     = -16,
} FwUpdate_ErrorCodeType;

/* ========================================================================== */
/*                 Packet Structures                                          */
/* ========================================================================== */

/**
 * \brief Incoming command packet from host - fixed 262 bytes
 * \details All command packets (START, DATA, END) use this structure.
 *          - Header: 6 bytes (type, seq, len, crc16)
 *          - Payload: 256 bytes (data varies by packet type)
 *          - Total: 262 bytes; packed to match wire layout exactly
 *          - CRC covers: PacketType + SequenceNumber + PayloadLengthBytes + Payload
 *            (PacketCrc16 field itself is NOT included in CRC calculation)
 */
typedef struct __attribute__((packed))
{
    uint8  PacketType;                            /**< \ref FwUpdate_PacketTypeType */
    uint8  SequenceNumber;                        /**< Flow control: 0, 1, 2, ... */
    uint16 PayloadLengthBytes;                    /**< Size of valid payload data */
    uint16 PacketCrc16;                           /**< CRC16 of type+seq+len+payload (excludes this field) */
    uint8  Payload[FW_UPDATE_PAYLOAD_SIZE_BYTES]; /**< 256 bytes payload */
} FwUpdate_CmdPacketType;

/**
 * \brief ACK packet - response from MCU
 * \details Sent by MCU after receiving each packet (START, DATA, END, PING).
 *          - MagicByte: 0xAA for validation
 *          - SequenceNumber: echo sequence from received packet
 *          - ErrorCode: 0 = success, <0 = error code - EXCEPT for a PING
 *            response, where this field instead carries the current
 *            FwUpdate_StateType value (always >= 0, so it can never be
 *            mistaken for an error code)
 *          - AckCrc: CRC of magic+seq+error (excludes this field)
 *          - Total: 5 bytes; packed to match wire layout exactly
 */
typedef struct __attribute__((packed))
{
    uint8  MagicByte;      /**< 0xAA - magic number for validation */
    uint8  SequenceNumber; /**< Echo sequence number from received packet (wraps at 256) */
    sint8  ErrorCode;      /**< 0 = success, <0 = error code; for PING, the current state instead */
    uint16 AckCrc;         /**< CRC16 of magic+seq+error (excludes this field) */
} FwUpdate_AckPacketType;

/* ========================================================================== */
/*                 Instance Structure                                         */
/* ========================================================================== */

/**
 * \brief Firmware update instance - maintains state during update
 * \details Packed for consistency with the wire-format structs in this header.
 */
typedef struct __attribute__((packed))
{
    FwUpdate_StateType CurrentState;                            /**< Current FSM state */
    uint32             TargetFlashAddressBytes;                 /**< Flash write address (from START) */
    uint32             TotalImageSizeBytes;                     /**< Total firmware size (from START) */
    uint16             ExpectedImageCrc;                        /**< Expected final CRC16 (from START) */
    uint32             BytesReceived;                           /**< Running count of bytes received */
    uint8              CurrentSequenceNumber;                   /**< Expected next sequence number; wraps at 256
                                                                      to match the wire SequenceNumber field, so
                                                                      images needing more than 255 DATA packets
                                                                      are supported */
    uint8              SectorBufferBytes[DL_FLASH_SECTOR_SIZE]; /**< Accumulates DATA payloads;
                                                      flushed to flash one sector at a time */
    uint32             SectorBufferedBytesCount;                /**< Valid bytes currently held in SectorBufferBytes */
    uint32             CurrentSectorAddressBytes;               /**< Flash address SectorBufferBytes flushes to next */
} FwUpdate_InstanceType;

/* ========================================================================== */
/*                 Public APIs                                                */
/* ========================================================================== */

/**
 * \brief Initialize firmware update instance
 *
 * \param[out] instancePtr              Pointer to instance structure
 * \param[in]  targetFlashAddressBytes  Flash address where the new image will
 *                                      be written. Must be non-zero and
 *                                      aligned to DL_FLASH_SECTOR_SIZE.
 *
 * \return 0 on success, else error code on failure
 *
 * \details Stores the target flash address and initializes the state machine.
 *          Does NOT erase flash — erasing happens lazily, one sector at a
 *          time, as DATA packets are processed via FwUpdate_ProcessPacket().
 */
sint32 FwUpdate_Init(FwUpdate_InstanceType *instancePtr, uint32 targetFlashAddressBytes);

/**
 * \brief De-initialize firmware update instance
 *
 * \param[in] instancePtr Pointer to instance structure
 *
 * \return 0 on success, else error code on failure
 */
sint32 FwUpdate_DeInit(FwUpdate_InstanceType *instancePtr);

/**
 * \brief Process received packet - route to appropriate handler
 *
 * \param[in] instancePtr Pointer to instance structure
 * \param[in] packetPtr   Pointer to received packet (262 bytes)
 *
 * \return 0 on success, else error code on failure - EXCEPT for PING, whose
 *         return value is the current FwUpdate_StateType, not an error code
 *         (see FwUpdate_AckPacketType)
 *
 * \details Dispatches to appropriate handler based on PacketType:
 *          - START: Payload carries TotalImageSizeBytes(4) + ExpectedImageCrc(2).
 *                   Target address is taken from the value set in FwUpdate_Init().
 *                   No flash access yet; transitions to READY.
 *          - DATA:  Buffers the chunk; once a full flash sector's worth has
 *                   accumulated, erases and programs that sector.
 *          - END:   Flushes any leftover partial sector, validates complete
 *                   image CRC, transitions to COMPLETE or ERROR.
 *          - PING:  Pure query, no side effects, valid in any state; returns
 *                   the current state so the host can poll status at any
 *                   time, including mid-transfer.
 */
sint32 FwUpdate_ProcessPacket(FwUpdate_InstanceType *instancePtr, const FwUpdate_CmdPacketType *packetPtr);

/**
 * \brief Build an ACK packet for a received sequence number and error code
 *
 * \param[in]  seqNum     Sequence number to echo back to the host
 * \param[in]  errorCode  0 = success, else error code to embed in the ACK
 * \param[out] ackPktPtr  Pointer to ACK packet structure to populate; must not be NULL_PTR
 *
 * \return 0 on success, else error code on failure
 *
 * \details Populates MagicByte, SequenceNumber and ErrorCode, then computes
 *          AckCrc over those three fields. Does not transmit the packet -
 *          the caller sends it (e.g. via Uart_Hal_TxInterrupt()).
 */
sint32 FwUpdate_CreateAckPacket(uint32 seqNum, sint32 errorCode, FwUpdate_AckPacketType *ackPktPtr);

/** @} */

#ifdef __cplusplus
}
#endif

#endif /* FW_UPDATE_H */
