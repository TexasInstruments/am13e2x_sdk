
/*
 * Copyright (c) 2024, Texas Instruments Incorporated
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
 * @defgroup DL_EPI_AM13E230X  Driverlib EPI API
 * @ingroup DL_AM13E230X
 *
 *@{
 */

#ifndef DL_EPI_H
#define DL_EPI_H

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "soc.h"
#include "dl_common.h"
#include "hw_epi.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/*                             Macros & Typedefs                              */
/* ========================================================================== */

/**
 * @name DL_EPI_INTERRUPT
 * @anchor DL_EPI_INTERRUPT
 * @{
 */
/*! @brief EPI error interrupt (WFIFO full, read stall, or timeout) */
#define DL_EPI_INTERRUPT_ERROR   (EPI_IM_ERRIM_MASK)
/*! @brief EPI NBRFIFO at or above read trigger level interrupt */
#define DL_EPI_INTERRUPT_RD_FIFO (EPI_IM_RDIM_MASK)
/*! @brief EPI WFIFO at or below write trigger level interrupt */
#define DL_EPI_INTERRUPT_WR_FIFO (EPI_IM_WRIM_MASK)
/*! @brief EPI read DMA done interrupt */
#define DL_EPI_INTERRUPT_DMA_RD  (EPI_IM_DMARDIM_MASK)
/*! @brief EPI write DMA done interrupt */
#define DL_EPI_INTERRUPT_DMA_WR  (EPI_IM_DMAWRIM_MASK)
/** @}*/

/**
 * @name DL_EPI_STATUS
 * @anchor DL_EPI_STATUS
 * @{
 */
/*! @brief EPI is active (WFIFO not empty or write/NBR read in progress) */
#define DL_EPI_STATUS_ACTIVE  (EPI_STAT_ACTIVE_MASK)
/*! @brief EPI non-blocking read is busy */
#define DL_EPI_STATUS_NBRBUSY (EPI_STAT_NBRBUSY_MASK)
/*! @brief EPI write is busy */
#define DL_EPI_STATUS_WBUSY   (EPI_STAT_WBUSY_MASK)
/*! @brief SDRAM initialization sequence in progress */
#define DL_EPI_STATUS_INITSEQ (EPI_STAT_INITSEQ_MASK)
/*! @brief External FIFO is signaling empty */
#define DL_EPI_STATUS_XFEMPTY (EPI_STAT_XFEMPTY_MASK)
/*! @brief External FIFO is signaling full */
#define DL_EPI_STATUS_XFFULL  (EPI_STAT_XFFULL_MASK)
/** @}*/

/**
 * @name DL_EPI_SDRAM_INIT_TIMEOUT
 * @anchor DL_EPI_SDRAM_INIT_TIMEOUT
 * @{
 */
/*!
 * @brief Timeout iteration count for SDRAM initialization spin-wait
 *
 * Used by @ref DL_EPI_SDRAM_initAndWait and @ref DL_EPI_SDRAM_waitInit to
 * prevent an infinite hang if the SDRAM initialization sequence never
 * completes (e.g. missing EPI clock, incorrect pin mux, or hardware fault).
 *
 * SDRAM power-up requirement is >100 µs.
 * At 250 MHz MCLK, each loop iteration takes ~4 ns, so 100 000 iterations
 * provides a ~400 µs timeout — 4× the SDRAM power-up requirement.
 * Override this macro before including dl_epi.h if a different timeout is needed.
 */
#ifndef DL_EPI_SDRAM_INIT_TIMEOUT_COUNT
#define DL_EPI_SDRAM_INIT_TIMEOUT_COUNT (100000U)
#endif
/** @}*/

/**
 * @name DL_EPI_ERROR
 * @anchor DL_EPI_ERROR
 * @{
 */
/*! @brief XFIFO timeout error occurred */
#define DL_EPI_ERROR_TIMEOUT    (EPI_EISC_TOUT_MASK)
/*! @brief Read stalled error- read attempted while WFIFO not empty */
#define DL_EPI_ERROR_READ_STALL (EPI_EISC_RSTALL_MASK)
/*! @brief Write FIFO full error */
#define DL_EPI_ERROR_WRITE_FULL (EPI_EISC_WTFULL_MASK)
/** @}*/

/**
 * @name DL_EPI_SDRAM_FIXED_PARAMS
 * @anchor DL_EPI_SDRAM_FIXED_PARAMS
 * @{
 */
/*!
 * @brief SDRAM CAS latency programmed by EPI hardware (not user-configurable)
 *
 * During the SDRAM initialization sequence the EPI automatically issues a
 * LOAD MODE REGISTER command with value @ref DL_EPI_SDRAM_LOAD_MODE_REG_VAL
 * (0x27), which sets CAS latency = 2 and full-page sequential burst length.
 * These parameters cannot be changed through the EPI register interface.
 */
#define DL_EPI_SDRAM_CAS_LATENCY (2U)

/*!
 * @brief LOAD MODE REGISTER value sent by EPI hardware during SDRAM init
 *
 * Encoding (JEDEC SDR SDRAM)-
 *  - Bits [2-0] = 111 - Burst length = full page (sequential)
 *  - Bit  [3]   = 0   - Burst type   = sequential
 *  - Bits [6-4] = 010 - CAS latency  = 2
 *  - Bit  [9]   = 0   - Write burst  = programmed burst length
 */
#define DL_EPI_SDRAM_LOAD_MODE_REG_VAL (0x27U)
/** @}*/

/*! @brief EPI operating mode */
typedef enum
{
    /*! General-Purpose mode- wide parallel interface to CPLDs/FPGAs */
    DL_EPI_MODE_GENERAL_PURPOSE = EPI_CFG_MODE_CFG_MODE_GP,
    /*! SDRAM mode- x16 single data rate SDRAM up to 50 MHz */
    DL_EPI_MODE_SDRAM           = EPI_CFG_MODE_CFG_MODE_SDRAM,
    /*! Host-Bus 8-bit mode- 8-bit MCU-style bus */
    DL_EPI_MODE_HB8             = EPI_CFG_MODE_CFG_MODE_HB8,
    /*! Host-Bus 16-bit mode- standard SRAM-style 16-bit bus */
    DL_EPI_MODE_HB16            = EPI_CFG_MODE_CFG_MODE_HB16
} DL_EPI_MODE;

/*! @brief EPI address map external RAM area selection */
typedef enum
{
    /*! External RAM area not mapped */
    DL_EPI_RAM_ADDR_NOT_MAPPED = EPI_ADDRMAP_ERADR_ADDR_MEM_NO_MAP,
    /*!
     * External RAM mapped at 0x60000000.
     * @warning NOT supported on AM13E2x — this region is not available on this
     *          device. Use @ref DL_EPI_RAM_ADDR_0x80000000 instead.
     */
    DL_EPI_RAM_ADDR_0x60000000 = EPI_ADDRMAP_ERADR_ADDR_MEM_MAP_60000000,
    /*! External RAM mapped at 0x80000000 (0x8000_0000 – 0x9FFF_FFFF). Code execution allowed. */
    DL_EPI_RAM_ADDR_0x80000000 = EPI_ADDRMAP_ERADR_ADDR_MEM_MAP_80000000,
    /*! Quad chip select- CS0n not supported on AM13E2x; CS1n at 0x80000000 */
    DL_EPI_RAM_ADDR_QUAD       = EPI_ADDRMAP_ERADR_ADDR_MEM_DUAL_MAP
} DL_EPI_RAM_ADDR;

/*! @brief EPI address map external peripheral area selection */
typedef enum
{
    /*! External peripheral area not mapped */
    DL_EPI_PER_ADDR_NOT_MAPPED = EPI_ADDRMAP_EPADR_ADDR_PERIPH_NO_MAP,
    /*! External peripheral mapped at 0xA0000000 */
    DL_EPI_PER_ADDR_0xA0000000 = EPI_ADDRMAP_EPADR_ADDR_PERIPH_MAP_60000000,
    /*! External peripheral mapped at 0xC0000000 */
    DL_EPI_PER_ADDR_0xC0000000 = EPI_ADDRMAP_EPADR_ADDR_PERIPH_MAP_80000000,
    /*! Quad chip select- CS2n at 0xA0000000, CS3n at 0xC0000000 */
    DL_EPI_PER_ADDR_QUAD       = EPI_ADDRMAP_EPADR_ADDR_PERIPH_DUAL_MAP
} DL_EPI_PER_ADDR;

/*! @brief EPI address map size selection (applies to RAM, peripheral, and code areas) */
typedef enum
{
    /*! 256 bytes */
    DL_EPI_ADDR_SIZE_256B  = 0x0U,
    /*! 64 KB */
    DL_EPI_ADDR_SIZE_64KB  = 0x1U,
    /*! 16 MB */
    DL_EPI_ADDR_SIZE_16MB  = 0x2U,
    /*! 256 MB */
    DL_EPI_ADDR_SIZE_256MB = 0x3U
} DL_EPI_ADDR_SIZE;

/*! @brief EPI non-blocking read transaction size */
typedef enum
{
    /*! Byte (8-bit) transactions */
    DL_EPI_NBR_SIZE_BYTE  = EPI_RSIZE0_SIZE_SIZE_8_BIT,
    /*! Half-word (16-bit) transactions */
    DL_EPI_NBR_SIZE_HWORD = EPI_RSIZE0_SIZE_SIZE_16_BIT,
    /*! Word (32-bit) transactions */
    DL_EPI_NBR_SIZE_WORD  = EPI_RSIZE0_SIZE_SIZE_32_BIT
} DL_EPI_NBR_SIZE;

/*! @brief EPI NBRFIFO trigger level (for read interrupt/DMA) */
typedef enum
{
    /*! Trigger when NBRFIFO has >= 1 entry */
    DL_EPI_RD_FIFO_TRIG_1 = EPI_FIFOLVL_RDFIFO_FIFOLVL_1_ENTRY_TRIG_READ,
    /*! Trigger when NBRFIFO has >= 2 entries */
    DL_EPI_RD_FIFO_TRIG_2 = EPI_FIFOLVL_RDFIFO_FIFOLVL_2_ENTRY_TRIG_READ,
    /*! Trigger when NBRFIFO has >= 4 entries */
    DL_EPI_RD_FIFO_TRIG_4 = EPI_FIFOLVL_RDFIFO_FIFOLVL_4_ENTRY_TRIG_READ,
    /*! Trigger when NBRFIFO has >= 6 entries */
    DL_EPI_RD_FIFO_TRIG_6 = EPI_FIFOLVL_RDFIFO_FIFOLVL_6_ENTRY_TRIG_READ,
    /*! Trigger when NBRFIFO has >= 7 entries */
    DL_EPI_RD_FIFO_TRIG_7 = EPI_FIFOLVL_RDFIFO_FIFOLVL_7_ENTRY_TRIG_READ,
    /*! Trigger when NBRFIFO has 8 entries (full) */
    DL_EPI_RD_FIFO_TRIG_8 = EPI_FIFOLVL_RDFIFO_FIFOLVL_8_ENTRY_TRIG_READ
} DL_EPI_RD_FIFO_TRIG;

/*! @brief EPI WFIFO trigger level (for write interrupt/DMA) */
typedef enum
{
    /*! Trigger while WFIFO is empty (optimized for burst of 4) */
    DL_EPI_WR_FIFO_TRIG_EMPTY   = EPI_FIFOLVL_WRFIFO_FIFOLVL_WRFIFO_EMPTY_TRIG_WRITE,
    /*! Trigger until 2 slots available (optimized for burst of 2) */
    DL_EPI_WR_FIFO_TRIG_2SLOTS  = EPI_FIFOLVL_WRFIFO_FIFOLVL_2_ENTRY_TRIG_WRITE,
    /*! Trigger until 1 slot available (for single writes) */
    DL_EPI_WR_FIFO_TRIG_1SLOT   = EPI_FIFOLVL_WRFIFO_FIFOLVL_1_ENTRY_TRIG_WRITE,
    /*! Trigger while WFIFO is not full */
    DL_EPI_WR_FIFO_TRIG_NOTFULL = EPI_FIFOLVL_WRFIFO_FIFOLVL_NOT_FULL_TRIG_WRITE
} DL_EPI_WR_FIFO_TRIG;

/*! @brief EPI General-Purpose mode data bus width */
typedef enum
{
    /*! 8-bit data bus (EPI0S0-EPI0S7) */
    DL_EPI_GP_DSIZE_8  = EPI_EPIGPCFG_DSIZE_GPCFG_BUS_SIZE_8,
    /*! 16-bit data bus (EPI0S0-EPI0S15) */
    DL_EPI_GP_DSIZE_16 = EPI_EPIGPCFG_DSIZE_GPCFG_BUS_SIZE_16,
    /*! 24-bit data bus (EPI0S0-EPI0S23) */
    DL_EPI_GP_DSIZE_24 = EPI_EPIGPCFG_DSIZE_GPCFG_BUS_SIZE_24,
    /*! 32-bit data bus (EPI0S0-EPI0S31) - cannot use with clock/frame/address */
    DL_EPI_GP_DSIZE_32 = EPI_EPIGPCFG_DSIZE_GPCFG_BUS_SIZE_32
} DL_EPI_GP_DSIZE;

/*! @brief EPI General-Purpose mode address bus width */
typedef enum
{
    /*! No address bus */
    DL_EPI_GP_ASIZE_NONE = EPI_EPIGPCFG_ASIZE_GPCFG_ADDR_SIZE_NONE,
    /*! Up to 4-bit address (EPI0S[27-24]) */
    DL_EPI_GP_ASIZE_4    = EPI_EPIGPCFG_ASIZE_GPCFG_ADDR_SIZE_4,
    /*! Up to 12-bit address (EPI0S[27-16]) - cannot use with 24-bit data */
    DL_EPI_GP_ASIZE_12   = EPI_EPIGPCFG_ASIZE_GPCFG_ADDR_SIZE_12,
    /*! Up to 20-bit address (EPI0S[27-8]) - only with 8-bit data */
    DL_EPI_GP_ASIZE_20   = EPI_EPIGPCFG_ASIZE_GPCFG_ADDR_SIZE_20
} DL_EPI_GP_ASIZE;

/*! @brief EPI SDRAM memory capacity */
typedef enum
{
    /*! 64 megabits (8 MB) */
    DL_EPI_SDRAM_SIZE_64M  = EPI_EPISDRAMCFG_SIZE_SDRAMCFG_SIZE_64MBITS,
    /*! 128 megabits (16 MB) */
    DL_EPI_SDRAM_SIZE_128M = EPI_EPISDRAMCFG_SIZE_SDRAMCFG_SIZE_128MBITS,
    /*! 256 megabits (32 MB) */
    DL_EPI_SDRAM_SIZE_256M = EPI_EPISDRAMCFG_SIZE_SDRAMCFG_SIZE_256MBITS,
    /*! 512 megabits (64 MB) */
    DL_EPI_SDRAM_SIZE_512M = EPI_EPISDRAMCFG_SIZE_SDRAMCFG_SIZE_512MBITS
} DL_EPI_SDRAM_SIZE;

/*! @brief EPI SDRAM frequency range (affects internal timing delays) */
typedef enum
{
    /*! EPI clock 0 to 15 MHz */
    DL_EPI_SDRAM_FREQ_15M  = EPI_EPISDRAMCFG_FREQ_SDRAMCFG_0_TO_15_MHZ,
    /*! EPI clock 15 to 30 MHz */
    DL_EPI_SDRAM_FREQ_30M  = EPI_EPISDRAMCFG_FREQ_SDRAMCFG_15_TO_30_MHZ,
    /*! EPI clock 30 to 50 MHz */
    DL_EPI_SDRAM_FREQ_50M  = EPI_EPISDRAMCFG_FREQ_SDRAMCFG_30_TO_50_MHZ,
    /*! EPI clock 50 to 100 MHz */
    DL_EPI_SDRAM_FREQ_100M = EPI_EPISDRAMCFG_FREQ_SDRAMCFG_50_TO_100_MHZ
} DL_EPI_SDRAM_FREQ;

/*!
 * @brief EPI address mapping configuration
 */
typedef struct
{
    /*! External RAM address (used in SDRAM, HB8, HB16 modes) */
    DL_EPI_RAM_ADDR  ramAddr;
    /*! External RAM size */
    DL_EPI_ADDR_SIZE ramSize;
    /*! External peripheral address (used in HB8, HB16 modes) */
    DL_EPI_PER_ADDR  perAddr;
    /*! External peripheral size */
    DL_EPI_ADDR_SIZE perSize;
} DL_EPI_AddrMapConfig;

/*!
 * @brief EPI General-Purpose mode configuration
 */
typedef struct
{
    /*! Data bus width */
    DL_EPI_GP_DSIZE dataSize;
    /*! Address bus width */
    DL_EPI_GP_ASIZE addrSize;
    /*! Enable two-cycle reads (address on cycle 1, data captured cycle 2) */
    bool            enableRd2Cyc;
    /*! Enable two-cycle writes (address+WR strobe cycle 1, data cycle 2) */
    bool            enableWr2Cyc;
    /*! Enable EPI clock output on EPI0S31 */
    bool            enableClkPin;
    /*! Gate EPI clock during idle (only valid if enableClkPin is true) */
    bool            enableClkGate;
    /*! Enable external iRDY input (EPI0S27) for ready-gating */
    bool            enableReadyInput;
    /*! Enable 50/50 FRAME duty cycle; false = single-pulse FRAME */
    bool            frm50;
    /*! FRAME counter value- FRAME pulse occurs every (frmCnt+1) transactions */
    uint32_t        frmCnt;
    /*! EPI clock divide factor (0 = system clock, N = system_clock/(N+1)) */
    uint32_t        baudCount0;
} DL_EPI_GPConfig;

/*!
 * @brief EPI SDRAM mode configuration
 */
typedef struct
{
    /*! SDRAM size (affects address pin mapping) */
    DL_EPI_SDRAM_SIZE    size;
    /*! EPI frequency range (for internal timing calibration) */
    DL_EPI_SDRAM_FREQ    freq;
    /*! Refresh count in EPI clock cycles (use formula- tRefresh/(rows*clkPeriod)) */
    uint32_t             refreshCount;
    /*! EPI clock divide factor (COUNT0 in EPIBAUD; 0 = system clock) */
    uint32_t             baudCount0;
    /*! Address mapping configuration */
    DL_EPI_AddrMapConfig addrMap;
} DL_EPI_SDRAM_Config;

/* ========================================================================== */
/*                         Function Declarations                              */
/* ========================================================================== */

/**
 * @brief Initialize EPI SDRAM mode with default parameters
 *
 * @param[out] config   Pointer to the SDRAM config structure to initialize
 */
void DL_EPI_SDRAM_initParamsSetDefault(DL_EPI_SDRAM_Config *config);

/**
 * @brief Initialize EPI in SDRAM mode
 *
 * Configures EPIBAUD, EPISDRAMCFG, EPIADDRMAP, then writes EPICFG to enable
 * SDRAM mode, which immediately triggers the hardware initialization sequence.
 *
 * @note EPI SDRAM interface maximum clock is 60 MHz. If MCLK/4 > 60 MHz,
 *       set config->baudCount0 >= 1 to divide the clock further.
 *
 * @param[in] config  Pointer to the SDRAM configuration
 */
void DL_EPI_SDRAM_init(const DL_EPI_SDRAM_Config *config);

/**
 * @brief Initialize EPI SDRAM mode and block until initialization is complete
 *
 * Calls @ref DL_EPI_SDRAM_init then spins on EPISTAT.INITSEQ until the hardware
 * initialization sequence finishes (> 100 µs), or until
 * @ref DL_EPI_SDRAM_INIT_TIMEOUT_COUNT iterations have elapsed.
 *
 * @note Use @ref DL_EPI_SDRAM_calculateRefreshCount to derive the correct
 *       @p config->refreshCount value from the EPI external clock frequency
 *       and SDRAM device row count.
 *
 * @param[in] config  Pointer to the SDRAM configuration
 *
 * @return true  if SDRAM initialization completed successfully (INITSEQ cleared)
 * @return false if the timeout expired before INITSEQ cleared — hardware fault,
 *               missing EPI clock, or incorrect pin mux
 */
bool DL_EPI_SDRAM_initAndWait(const DL_EPI_SDRAM_Config *config);

/**
 * @brief Calculate the RFSH field value for EPISDRAMCFG
 *
 * Computes the maximum safe refresh counter value using the formula from the
 *
 * @code
 *   RFSH <= (tRefresh_us / numRows) / extClkPeriod_us
 *        == (refreshPeriodUs * epiClkHz) / (numRows * 1_000_000)
 * @endcode
 *
 * @note default value of Refresh count is 750
 * @param[in] epiClkHz       EPI external interface clock in Hz
 *                           (= MCLK/4 / (COUNT0 + 1) for AM13E2x)
 * @param[in] numRows        Number of SDRAM rows per bank (typically 4096 or 8192)
 * @param[in] refreshPeriodUs  SDRAM refresh period in microseconds
 *                           (typically 64000 µs = 64 ms for standard SDR SDRAM)
 *
 * @return Computed RFSH value to store in config->refreshCount, clamped to [1, 2047]
 */
uint32_t DL_EPI_SDRAM_calculateRefreshCount(uint32_t epiClkHz, uint32_t numRows, uint32_t refreshPeriodUs);

/**
 * @brief Set EPI operating mode in EPICFG
 *
 * Writes the MODE field (bits[3-0]) in EPICFG. Any write to EPICFG resets the
 * mode-specific register at offset 0x010 (EPISDRAMCFG when mode=SDRAM, etc.).
 * Always reconfigure the mode-specific register after calling this function.
 *
 * @param[in] mode  One of @ref DL_EPI_MODE
 */
void DL_EPI_setMode(DL_EPI_MODE mode);

/**
 * @brief Configure SDRAM parameters (raw field values)
 *
 * Writes EPISDRAMCFG directly from raw SIZE, FREQ and RFSH field values.
 * Must be called AFTER DL_EPI_enable() / DL_EPI_setMode(), because any
 * EPICFG write resets EPISDRAMCFG to its reset value.
 *
 * @param[in] size     SDRAM size field- 0=64Mb, 1=128Mb, 2=256Mb, 3=512Mb
 * @param[in] freq     Frequency field-  0=0-15MHz, 1=15-30MHz, 2=30-50MHz, 3=50-100MHz
 * @param[in] refresh  RFSH count (0–2047)- use DL_EPI_SDRAM_calculateRefreshCount()
 */
void DL_EPI_SDRAM_configure(uint32_t size, uint32_t freq, uint32_t refresh);

/**
 * @brief Configure address map using raw field values
 *
 * Sets EPIADDRMAP directly from raw 2-bit field values for each parameter.
 * Use this when you have bare field values (0–3) rather than the enum constants.
 *
 *
 * @param[in] ramAddr  RAM address field- 0=not mapped, 1=0x60000000, 2=0x80000000, 3=quad
 * @param[in] ramSize  RAM size field-    0=256B, 1=64KB, 2=16MB, 3=256MB
 * @param[in] perAddr  PER address field- 0=not mapped, 1=0xA0000000, 2=0xC0000000, 3=quad
 * @param[in] perSize  PER size field-    0=256B, 1=64KB, 2=16MB, 3=256MB
 */
void DL_EPI_setAddressMapRaw(uint32_t ramAddr, uint32_t ramSize, uint32_t perAddr, uint32_t perSize);

/**
 * @brief Drain up to @p count 32-bit words from the NBRFIFO
 *
 * Reads entries deposited by the EPI non-blocking read engine
 * Unlike a normal read, the CPU is NOT stalled; data arrives asynchronously
 * in the NBRFIFO (max 8 entries) and is drained here.
 *
 * Call @ref DL_EPI_setupNonBlockingRead0 first to start the transfer.
 *
 * @param[in]  count  Maximum number of words to drain
 * @param[out] pBuf   Destination buffer
 *
 * @return Number of words actually drained (0 if NBRFIFO was empty)
 */
uint32_t DL_EPI_readNBRFIFO32(uint32_t count, uint32_t *pBuf);

/**
 * @brief Drain up to @p count 16-bit half-words from the NBRFIFO
 *
 * Same non-blocking read engine as @ref DL_EPI_readNBRFIFO32.
 * Each NBRFIFO entry holds the lower 16 bits of EPIREADFIFO0.
 *
 * @param[in]  count  Maximum number of half-words to drain
 * @param[out] pBuf   Destination buffer
 *
 * @return Number of half-words actually drained
 */
uint32_t DL_EPI_readNBRFIFO16(uint32_t count, uint16_t *pBuf);

/**
 * @brief Drain up to @p count bytes from the NBRFIFO
 *
 * Same non-blocking read engine as @ref DL_EPI_readNBRFIFO32.
 * Each NBRFIFO entry holds the lower 8 bits of EPIREADFIFO0.
 *
 * @param[in]  count  Maximum number of bytes to drain
 * @param[out] pBuf   Destination buffer
 *
 * @return Number of bytes actually drained
 */
uint32_t DL_EPI_readNBRFIFO8(uint32_t count, uint8_t *pBuf);

/**
 * @brief Enable the EPI block
 *
 * Sets the BLKEN bit in EPICFG. After setting mode and configuration
 * registers, call this to enable the EPI controller.
 */
__STATIC_INLINE void DL_EPI_enable(void)
{
    EPI0->EPICFG |= EPI_CFG_BLKEN_MASK;
}

/**
 * @brief Disable the EPI block
 *
 * @note Do NOT disable SDRAM mode once enabled or SDRAM contents will be lost.
 */
__STATIC_INLINE void DL_EPI_disable(void)
{
    EPI0->EPICFG &= ~EPI_CFG_BLKEN_MASK;
}

/**
 * @brief Check if EPI block is enabled
 *
 * @return true if EPI is enabled, false otherwise
 */
__STATIC_INLINE bool DL_EPI_isEnabled(void)
{
    return ((EPI0->EPICFG & EPI_CFG_BLKEN_MASK) == EPI_CFG_BLKEN_MASK);
}

/**
 * @brief Get the EPI status register value
 *
 * Use DL_EPI_STATUS_xxx masks to check individual status bits.
 *
 * @return EPI status register value
 */
__STATIC_INLINE uint32_t DL_EPI_getStatus(void)
{
    return EPI0->EPISTAT;
}

/**
 * @brief Check if EPI is busy (write in progress or NBR read busy)
 *
 * @return true if EPI write or non-blocking read is in progress
 */
__STATIC_INLINE bool DL_EPI_isBusy(void)
{
    return ((EPI0->EPISTAT & (EPI_STAT_WBUSY_MASK | EPI_STAT_NBRBUSY_MASK)) != 0U);
}

/**
 * @brief Check if SDRAM initialization sequence is complete
 *
 * After enabling SDRAM mode, the SDRAM requires >100µs initialization.
 * Poll this function before performing read/write accesses.
 *
 * @return true if SDRAM initialization is complete (INITSEQ = 0)
 */
__STATIC_INLINE bool DL_EPI_SDRAM_isInitDone(void)
{
    return ((EPI0SDRAM->EPISTAT & EPI_STAT_INITSEQ_MASK) == 0U);
}

/**
 * @brief Check if SDRAM initialization sequence is still running
 *
 * Returns true while EPISTAT.INITSEQ is set (init in progress).
 * This is the inverse of @ref DL_EPI_SDRAM_isInitDone.
 * Use in polling loops- while (DL_EPI_SDRAM_isInitializing()) {}
 *
 * @return true if SDRAM initialization is still in progress
 */
__STATIC_INLINE bool DL_EPI_SDRAM_isInitializing(void)
{
    return ((EPI0SDRAM->EPISTAT & EPI_STAT_INITSEQ_MASK) != 0U);
}

/**
 * @brief Blocking poll until SDRAM initialization sequence is complete
 *
 * Spins on EPISTAT.INITSEQ until the EPI hardware finishes the SDRAM
 * power-up sequence (> 100 µs), or until
 * @ref DL_EPI_SDRAM_INIT_TIMEOUT_COUNT iterations have elapsed.
 * Use when you want to separate the non-blocking @ref DL_EPI_SDRAM_init call
 * from the wait:
 *
 * @code
 * DL_EPI_SDRAM_init(&myCfg);          // kick off init
 * // ... do other boot-time work here ...
 * bool ok = DL_EPI_SDRAM_waitInit();    // block until SDRAM is ready
 * if (!ok) { // handle hardware fault }
 * @endcode
 *
 * @note If you have no other work to do between init and first access, use
 *       @ref DL_EPI_SDRAM_initAndWait instead.
 *
 * @return true  if SDRAM initialization completed successfully (INITSEQ cleared)
 * @return false if the timeout expired before INITSEQ cleared
 */
__STATIC_INLINE bool DL_EPI_SDRAM_waitInit(void)
{
    bool     status  = true;
    uint32_t timeout = DL_EPI_SDRAM_INIT_TIMEOUT_COUNT;
    while (DL_EPI_SDRAM_isInitializing())
    {
        /* Spin until SDRAM initialization sequence completes (> 100 µs).
         * The EPI controller issues: power-up idle, PRECHARGE ALL,
         * two AUTO-REFRESHes, and LOAD MODE REGISTER (0x27). */
        if (--timeout == 0U)
        {
            status = false; /* Timeout — SDRAM initialization did not complete */
            break;
        }
    }
    return status;
}

/**
 * @brief Get the number of available slots in the WFIFO
 *
 * @return Number of available WFIFO write slots (0-4; 0 = full/stall(4 writes pending), 4=FIFO empty.)
 */
__STATIC_INLINE uint32_t DL_EPI_getWFIFOAvailableSlots(void)
{
    return (EPI0->EPIWFIFOCNT & EPI_WFIFOCNT_WTAV_MASK);
}

/**
 * @brief Busy-wait until all pending EPI writes complete
 *
 * Spins until EPISTAT.WBUSY=0 (no write in progress) AND
 * EPIWFIFOCNT.WTAV=4 (write FIFO fully drained). Call this after
 * a burst of writes to SDRAM space before the first read.
 */
__STATIC_INLINE void DL_EPI_waitForReady(void)
{
    while ((DL_EPI_getWFIFOAvailableSlots() != 4U) || DL_EPI_isBusy())
    {
        /* Spin until WFIFO is fully drained and no write is in progress */
    }
}

/**
 * @brief Configure EPI address mapping
 *
 * @param[in] config  Address map configuration
 */
__STATIC_INLINE void DL_EPI_setAddressMap(const DL_EPI_AddrMapConfig *config)
{
    EPI0->EPIADDRMAP = ((uint32_t)config->ramAddr) | (((uint32_t)config->ramSize) << EPI_ADDRMAP_ERSZ_OFS) |
                       ((uint32_t)config->perAddr) | (((uint32_t)config->perSize) << EPI_ADDRMAP_EPSZ_OFS);
}

/**
 * @brief Set EPI clock divider (baud rate)
 *
 * Programs COUNT0 (and optionally COUNT1) in the EPIBAUD register.
 * A value of 0 passes the system clock through unchanged.
 *
 * @param[in] count0  CS0n clock divider (0 = sys_clk)
 * @param[in] count1  CS1n clock divider; only used when CSBAUD=1 in HB modes
 */
__STATIC_INLINE void DL_EPI_setBaudRate(uint32_t count0, uint32_t count1)
{
    EPI0->EPIBAUD = ((count1 << EPI_BAUD_COUNT1_OFS) & EPI_BAUD_COUNT1_MASK) | (count0 & EPI_BAUD_COUNT0_MASK);
}

/**
 * @brief Set EPI baud rate for CS2n and CS3n (quad chip select modes)
 *
 * @param[in] count0  CS2n clock divider
 * @param[in] count1  CS3n clock divider
 */
__STATIC_INLINE void DL_EPI_setBaudRate2(uint32_t count0, uint32_t count1)
{
    EPI0->EPIBAUD2 = ((count1 << EPI_BAUD2_COUNT1_OFS) & EPI_BAUD2_COUNT1_MASK) | (count0 & EPI_BAUD2_COUNT0_MASK);
}

/**
 * @brief Set up and start non-blocking read channel 0
 *
 * Writing a non-zero count to EPIRPSTD0 arms the EPI non-blocking read engine.
 * The hardware then autonomously executes @p count SDRAM
 * read transactions
 * Results are deposited in the NBRFIFO (up to 8 entries); the CPU is not
 * stalled. Poll @ref DL_EPI_getNBRFIFOCount or use the NBRFIFO interrupt to
 * know when entries are available, then drain with @ref DL_EPI_readNBRFIFO32.
 *
 * @param[in] address  Starting byte address for the non-blocking read
 * @param[in] size     Transaction size- byte (8-bit), halfword (16-bit), or word (32-bit)
 * @param[in] count    Number of transactions (1-8191); 0 cancels active read
 */
__STATIC_INLINE void DL_EPI_setupNonBlockingRead0(uint32_t address, DL_EPI_NBR_SIZE size, uint32_t count)
{
    EPI0->EPIRSIZE0 = (uint32_t)size & EPI_RSIZE0_SIZE_MASK;
    EPI0->EPIRADDR0 = address;
    EPI0->EPIRPSTD0 = count & EPI_RPSTD0_POSTCNT_MASK;
}

/**
 * @brief Set up non-blocking read channel 1
 *
 * When channel 0 completes, channel 1 activates. Both channels can be used
 * for ping-pong operation.
 *
 * @param[in] address  Starting byte address
 * @param[in] size     Transaction size
 * @param[in] count    Number of transactions (1-8191); 0 cancels active read
 */
__STATIC_INLINE void DL_EPI_setupNonBlockingRead1(uint32_t address, DL_EPI_NBR_SIZE size, uint32_t count)
{
    EPI0->EPIRSIZE1 = (uint32_t)size & EPI_RSIZE0_SIZE_MASK;
    EPI0->EPIRADDR1 = address;
    EPI0->EPIRPSTD1 = count & EPI_RPSTD0_POSTCNT_MASK;
}

/**
 * @brief Cancel non-blocking read channel 0
 *
 * Writes 0 to EPIRPSTD0 to cancel any pending or active non-blocking read.
 * After cancelling, drain the NBRFIFO of any values already read.
 */
__STATIC_INLINE void DL_EPI_cancelNonBlockingRead0(void)
{
    EPI0->EPIRPSTD0 = 0U;
}

/**
 * @brief Cancel non-blocking read channel 1
 */
__STATIC_INLINE void DL_EPI_cancelNonBlockingRead1(void)
{
    EPI0->EPIRPSTD1 = 0U;
}

/**
 * @brief Get remaining count for non-blocking read channel 0
 *
 * @return Current value of EPIRPSTD0 (remaining read count)
 */
__STATIC_INLINE uint32_t DL_EPI_getNonBlockingReadCount0(void)
{
    return (EPI0->EPIRPSTD0 & EPI_RPSTD0_POSTCNT_MASK);
}

/**
 * @brief Get remaining count for non-blocking read channel 1
 *
 * @return Current value of EPIRPSTD1 (remaining read count)
 */
__STATIC_INLINE uint32_t DL_EPI_getNonBlockingReadCount1(void)
{
    return (EPI0->EPIRPSTD1 & EPI_RPSTD0_POSTCNT_MASK);
}

/**
 * @brief Get the number of valid entries in the NBRFIFO
 *
 * @return Number of filled NBRFIFO entries (0-8)
 */
__STATIC_INLINE uint32_t DL_EPI_getNBRFIFOCount(void)
{
    return (EPI0->EPIRFIFOCNT & EPI_RFIFOCNT_COUNT_MASK);
}

/**
 * @brief Configure FIFO trigger levels
 *
 * @param[in] rdTrigger  NBRFIFO trigger level for read interrupt/DMA
 * @param[in] wrTrigger  WFIFO trigger level for write interrupt/DMA
 */
__STATIC_INLINE void DL_EPI_setFIFOTriggerLevels(DL_EPI_RD_FIFO_TRIG rdTrigger, DL_EPI_WR_FIFO_TRIG wrTrigger)
{
    EPI0->EPIFIFOLVL = (EPI0->EPIFIFOLVL & ~(EPI_FIFOLVL_RDFIFO_MASK | EPI_FIFOLVL_WRFIFO_MASK)) |
                       ((uint32_t)rdTrigger & EPI_FIFOLVL_RDFIFO_MASK) |
                       ((uint32_t)wrTrigger & EPI_FIFOLVL_WRFIFO_MASK);
}

/**
 * @brief Enable error interrupts for WFIFO full and read stall conditions
 *
 * @param[in] enableWrFull  true = interrupt when write attempted to full WFIFO
 * @param[in] enableRdStall true = interrupt when read stalled by non-empty WFIFO
 */
__STATIC_INLINE void DL_EPI_setErrorInterruptConfig(bool enableWrFull, bool enableRdStall)
{
    uint32_t mask = EPI0->EPIFIFOLVL & ~(EPI_FIFOLVL_WFERR_MASK | EPI_FIFOLVL_RSERR_MASK);

    if (enableWrFull)
    {
        mask |= EPI_FIFOLVL_WFERR_MASK;
    }
    if (enableRdStall)
    {
        mask |= EPI_FIFOLVL_RSERR_MASK;
    }
    EPI0->EPIFIFOLVL = mask;
}

/**
 * @brief Set EPI DMA transmit count
 *
 * Programs the total number of DMA write transfers to the EPI WFIFO.
 * Asserts a DMA request when WFIFO is at or below the programmed trigger level.
 *
 * @param[in] count  Number of transfers (0-65535); 0 disables DMA write requests
 */
__STATIC_INLINE void DL_EPI_setDMATxCount(uint32_t count)
{
    EPI0->EPIDMATXCNT = count & EPI_DMATXCNT_TXCNT_MASK;
}

/**
 * @brief Enable EPI interrupts
 *
 * @param[in] interruptMask Bitwise OR of DL_EPI_INTERRUPT_xxx flags
 */
__STATIC_INLINE void DL_EPI_enableInterrupt(uint32_t interruptMask)
{
    EPI0->EPIIM |= interruptMask;
}

/**
 * @brief Disable EPI interrupts
 *
 * @param[in] interruptMask Bitwise OR of DL_EPI_INTERRUPT_xxx flags
 */
__STATIC_INLINE void DL_EPI_disableInterrupt(uint32_t interruptMask)
{
    EPI0->EPIIM &= ~interruptMask;
}

/**
 * @brief Get enabled interrupt status (EPIMIS - masked interrupt status)
 *
 * Returns the bitwise AND of the raw interrupt status and the interrupt mask.
 * Use DL_EPI_INTERRUPT_xxx masks to check individual bits.
 *
 * @param[in] interruptMask Bitwise OR of DL_EPI_INTERRUPT_xxx flags to check
 *
 * @return Non-zero if any of the specified masked interrupts are pending
 */
__STATIC_INLINE uint32_t DL_EPI_getEnabledInterruptStatus(uint32_t interruptMask)
{
    return (EPI0->EPIMIS & interruptMask);
}

/**
 * @brief Get raw interrupt status (EPIRIS - regardless of mask)
 *
 * @param[in] interruptMask Bitwise OR of DL_EPI_INTERRUPT_xxx flags to check
 *
 * @return Non-zero if any of the specified raw interrupts are pending
 */
__STATIC_INLINE uint32_t DL_EPI_getRawInterruptStatus(uint32_t interruptMask)
{
    return (EPI0->EPIRIS & interruptMask);
}

/**
 * @brief Clear EPI error interrupt flags
 *
 * Write 1 to clear one or more error/interrupt bits in EPIEISC.
 * Use DL_EPI_ERROR_xxx masks to identify which errors to clear.
 * Also use EPI_EISC_DMARDIC_MASK or EPI_EISC_DMAWRIC_MASK to clear DMA done flags.
 *
 * @param[in] errorMask Bitwise OR of DL_EPI_ERROR_xxx or EPI_EISC_xxx_MASK flags
 */
__STATIC_INLINE void DL_EPI_clearInterruptStatus(uint32_t errorMask)
{
    EPI0->EPIEISC = errorMask;
}

/**
 * @brief Get EPI error status
 *
 * Returns the current error bits from EPIEISC.
 * Use DL_EPI_ERROR_xxx masks to check individual error conditions.
 *
 * @param[in] errorMask Bitwise OR of DL_EPI_ERROR_xxx flags to check
 *
 * @return Non-zero if any of the specified errors have occurred
 */
__STATIC_INLINE uint32_t DL_EPI_getErrorStatus(uint32_t errorMask)
{
    return (EPI0->EPIEISC & errorMask);
}

/**
 * @brief Enable SDRAM sleep (self-refresh) mode
 *
 * Sets EPISDRAMCFG.SLEEP to put the SDRAM into low-power self-refresh.
 *
 * @par Prerequisites before calling-
 *  - All non-blocking reads must be cancelled and the NBRFIFO drained
 *  - Wait until both WBUSY and NBRBUSY in EPISTAT are clear
 *  - No new reads or writes may be in flight
 *
 * @note To wake the SDRAM, call @ref DL_EPI_SDRAM_wakeFromSleep which clears
 *       the SLEEP bit AND enforces the mandatory post-wake stall period.
 */
__STATIC_INLINE void DL_EPI_SDRAM_enableSleep(void)
{
    EPI0SDRAM->EPISDRAMCFG |= EPI_EPISDRAMCFG_SLEEP_MASK;
}

/**
 * @brief Wake SDRAM from self-refresh and enforce mandatory post-wake stall
 * Clears EPISDRAMCFG.SLEEP and then waits at least 5 EPI clock cycles
 * The stall is implemented as 5 consecutive reads of EPISTAT.
 */
__STATIC_INLINE void DL_EPI_SDRAM_wakeFromSleep(void)
{
    /* Exit self-refresh */
    EPI0SDRAM->EPISDRAMCFG &= ~EPI_EPISDRAMCFG_SLEEP_MASK;

    /* Post-wake mandatory stall- 5 dummy reads >= 5 EPI clock cycles.*/

    (void)EPI0SDRAM->EPISTAT;
    (void)EPI0SDRAM->EPISTAT;
    (void)EPI0SDRAM->EPISTAT;
    (void)EPI0SDRAM->EPISTAT;
    (void)EPI0SDRAM->EPISTAT;
}

/**
 * @brief Disable SDRAM sleep mode
 * Clears EPISDRAMCFG.SLEEP
 */
__STATIC_INLINE void DL_EPI_SDRAM_disableSleep(void)
{
    EPI0SDRAM->EPISDRAMCFG &= ~EPI_EPISDRAMCFG_SLEEP_MASK;
}

/**
 * @brief Set SDRAM refresh counter
 *
 *   RFSH <= (tRefresh_us / numRows) / extClkPeriod_us
 *
 * For a 50 MHz EPI clock with 4096-row SDRAM-
 *   RFSH = (64000 / 4096) / 0.02 = 781.25 -> use 750 (default) for safety margin.
 *
 * @param[in] count  Refresh counter value
 */
__STATIC_INLINE void DL_EPI_SDRAM_setRefreshCount(uint32_t count)
{
    EPI0SDRAM->EPISDRAMCFG = (EPI0SDRAM->EPISDRAMCFG & ~EPI_EPISDRAMCFG_RFSH_MASK) |
                             ((count << EPI_EPISDRAMCFG_RFSH_OFS) & EPI_EPISDRAMCFG_RFSH_MASK);
}

#ifdef __cplusplus
}
#endif

#endif /* DL_EPI_H */
/** @}*/
