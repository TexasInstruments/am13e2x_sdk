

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

#include "dl_epi.h"

void DL_EPI_SDRAM_initParamsSetDefault(DL_EPI_SDRAM_Config *config)
{
    config->size            = DL_EPI_SDRAM_SIZE_512M;
    config->freq            = DL_EPI_SDRAM_FREQ_30M;
    config->refreshCount    = 750U;
    config->baudCount0      = 1U;
    config->addrMap.ramAddr = DL_EPI_RAM_ADDR_0x80000000;
    config->addrMap.ramSize = DL_EPI_ADDR_SIZE_16MB;
    config->addrMap.perAddr = DL_EPI_PER_ADDR_NOT_MAPPED;
    config->addrMap.perSize = DL_EPI_ADDR_SIZE_256B;
}

void DL_EPI_SDRAM_init(const DL_EPI_SDRAM_Config *config)
{
    /* Configuring Baud rate — EPI clock = MCLK/4 / (COUNT0+1)  */
    EPI0SDRAM->EPIBAUD = config->baudCount0 & EPI_BAUD_COUNT0_MASK;

    /* Set SDRAM mode then enable — writing EPICFG resets EPISDRAMCFG */
    DL_EPI_setMode(DL_EPI_MODE_SDRAM);
    DL_EPI_enable();

    /* SDRAM parameters — written AFTER EPICFG to avoid being reset */
    EPI0SDRAM->EPISDRAMCFG =
        ((uint32_t)config->size) |
        (((uint32_t)config->refreshCount << EPI_EPISDRAMCFG_RFSH_OFS) & EPI_EPISDRAMCFG_RFSH_MASK) |
        ((uint32_t)config->freq);

    /* Address map — ERADR[1-0], ERSZ shifted by 2,
     *                       EPADR[5-4] pre-shifted, EPSZ shifted by 6 */
    EPI0SDRAM->EPIADDRMAP =
        ((uint32_t)config->addrMap.ramAddr) | (((uint32_t)config->addrMap.ramSize) << EPI_ADDRMAP_ERSZ_OFS) |
        ((uint32_t)config->addrMap.perAddr) | (((uint32_t)config->addrMap.perSize) << EPI_ADDRMAP_EPSZ_OFS);
}

void DL_EPI_setMode(DL_EPI_MODE mode)
{
    /*
     * Set the operating mode in EPICFG.MODE[3-0].
     * IMPORTANT- Any write to EPICFG resets the mode-specific register at
     * offset 0x010 (EPISDRAMCFG / EPIGPCFG / EPIHB8CFG / EPIHB16CFG).
     * After calling this function, reconfigure the mode-specific register
     * before performing any bus accesses.
     */
    EPI0->EPICFG = (EPI0->EPICFG & ~EPI_CFG_MODE_MASK) | (mode & EPI_CFG_MODE_MASK);
}

void DL_EPI_SDRAM_configure(uint32_t size, uint32_t freq, uint32_t refresh)
{
    /*
     * Write EPISDRAMCFG with raw field values.
     *   size    - bits [1-0]  — 0=64Mb, 1=128Mb, 2=256Mb, 3=512Mb
     *   freq    - bits [31-30]— 0=0-15MHz, 1=15-30MHz, 2=30-50MHz, 3=50-100MHz
     *   refresh - bits [26-16]— RFSH count (≤ tRefresh_us/rows/clkPeriod_us)
     *
     * Note- This MUST be called AFTER DL_EPI_setMode() or DL_EPI_enable(), because
     * any EPICFG write resets EPISDRAMCFG to its reset value.
     */
    EPI0SDRAM->EPISDRAMCFG = (size & EPI_EPISDRAMCFG_SIZE_MASK) |
                             (((uint32_t)refresh << EPI_EPISDRAMCFG_RFSH_OFS) & EPI_EPISDRAMCFG_RFSH_MASK) |
                             (((uint32_t)freq << EPI_EPISDRAMCFG_FREQ_OFS) & EPI_EPISDRAMCFG_FREQ_MASK);
}

void DL_EPI_setAddressMapRaw(uint32_t ramAddr, uint32_t ramSize, uint32_t perAddr, uint32_t perSize)
{
    /*
     * Configure EPIADDRMAP with raw field values (0–3 for each parameter).
     *   ramAddr [1-0]  - 0=not mapped, 1=0x60000000, 2=0x80000000, 3=quad CS
     *   ramSize [3-2]  - 0=256B, 1=64KB, 2=16MB, 3=256MB
     *   perAddr [5-4]  - 0=not mapped, 1=0xA0000000, 2=0xC0000000, 3=quad CS
     *   perSize [7-6]  - 0=256B, 1=64KB, 2=16MB, 3=256MB
     *
     */
    EPI0->EPIADDRMAP = ((ramAddr << EPI_ADDRMAP_ERADR_OFS) & EPI_ADDRMAP_ERADR_MASK) |
                       ((ramSize << EPI_ADDRMAP_ERSZ_OFS) & EPI_ADDRMAP_ERSZ_MASK) |
                       ((perAddr << EPI_ADDRMAP_EPADR_OFS) & EPI_ADDRMAP_EPADR_MASK) |
                       ((perSize << EPI_ADDRMAP_EPSZ_OFS) & EPI_ADDRMAP_EPSZ_MASK);
}

bool DL_EPI_SDRAM_initAndWait(const DL_EPI_SDRAM_Config *config)
{
    DL_EPI_SDRAM_init(config);

    /*
     * Block until INITSEQ clears (SDRAM initialization complete, > 100 µs).
     * Timeout guards against a permanent hang if the SDRAM never responds
     * (e.g. missing clock, incorrect pin mux, or hardware fault).
     * DL_EPI_SDRAM_INIT_TIMEOUT_COUNT provides ~500 µs margin at 200 MHz MCLK.
     */
    bool     status  = true;
    uint32_t timeout = DL_EPI_SDRAM_INIT_TIMEOUT_COUNT;
    while (DL_EPI_SDRAM_isInitializing())
    {
        if (--timeout == 0U)
        {
            status = false; /* Timeout — SDRAM initialization did not complete */
            break;
        }
    }
    return status;
}

uint32_t DL_EPI_SDRAM_calculateRefreshCount(uint32_t epiClkHz, uint32_t numRows, uint32_t refreshPeriodUs)
{
    uint32_t rfsh;

    /*
     *   RFSH <= (tRefresh_us / numRows) / extClkPeriod_us
     *        == (refreshPeriodUs * epiClkHz) / (numRows * 1_000_000)
     *  default- 50 MHz / 4096 rows / 64 ms ->
     *   raw = 781, with margin = 749 .
     */
    rfsh = (uint32_t)(((uint64_t)refreshPeriodUs * (uint64_t)epiClkHz) / ((uint64_t)numRows * 1000000ULL));

    /* RFSH field is 11 bits; clamp to [1, 2047] */
    if (rfsh == 0U)
    {
        rfsh = 1U;
    }
    else if (rfsh > 2047U)
    {
        rfsh = 2047U;
    }

    return rfsh;
}

uint32_t DL_EPI_readNBRFIFO32(uint32_t count, uint32_t *pBuf)
{
    uint32_t nRead = 0U;

    /*
     * Drain entries deposited by the EPI non-blocking read engine
     */
    while ((DL_EPI_getNBRFIFOCount() > 0U) && (count > 0U))
    {
        *pBuf++ = EPI0->EPIREADFIFO0;
        nRead++;
        count--;
    }

    return nRead;
}

uint32_t DL_EPI_readNBRFIFO16(uint32_t count, uint16_t *pBuf)
{
    uint32_t nRead = 0U;

    while ((DL_EPI_getNBRFIFOCount() > 0U) && (count > 0U))
    {
        *pBuf++ = (uint16_t)(EPI0->EPIREADFIFO0 & 0xFFFFU);
        nRead++;
        count--;
    }

    return nRead;
}

uint32_t DL_EPI_readNBRFIFO8(uint32_t count, uint8_t *pBuf)
{
    uint32_t nRead = 0U;

    while ((DL_EPI_getNBRFIFOCount() > 0U) && (count > 0U))
    {
        *pBuf++ = (uint8_t)(EPI0->EPIREADFIFO0 & 0xFFU);
        nRead++;
        count--;
    }

    return nRead;
}
