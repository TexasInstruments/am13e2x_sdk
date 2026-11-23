
/*
 * Copyright (c) 2026, Texas Instruments Incorporated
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

#include <dl_escss.h>

/* ========================================================================== */
/*  Private Definitions                                                       */
/* ========================================================================== */

/* Largest value accepted by each multi-bit configuration field */
#define DL_ESCSS_TIMEOUT_COUNT_MAX (ESCSS_ACCESS_CTRL_TIMEOUT_COUNT_MASK >> ESCSS_ACCESS_CTRL_TIMEOUT_COUNT_OFS)
#define DL_ESCSS_TX0_SHIFT_CONFIG_MAX \
    (ESCSS_MISC_CONFIG_TX0_SHIFT_CONFIG_MASK >> ESCSS_MISC_CONFIG_TX0_SHIFT_CONFIG_OFS)
#define DL_ESCSS_TX1_SHIFT_CONFIG_MAX \
    (ESCSS_MISC_CONFIG_TX1_SHIFT_CONFIG_MASK >> ESCSS_MISC_CONFIG_TX1_SHIFT_CONFIG_OFS)
#define DL_ESCSS_PHY_ADDRESS_MAX (ESCSS_MISC_CONFIG_PHY_ADDR_MASK >> ESCSS_MISC_CONFIG_PHY_ADDR_OFS)

/* ========================================================================== */
/*  Static Data                                                               */
/* ========================================================================== */

/* EEPROM size mapping: enum ordinal to MISC_CONFIG EEPROM_SIZE bit value */
static const uint32_t gDL_ESCSS_EepromSizeMap[DL_ESCSS_EEPROM_SIZE_TYPE_COUNT] = {
    [DL_ESCSS_EEPROM_SIZE_LESS_THAN_16K]  = 0x00U,
    [DL_ESCSS_EEPROM_SIZE_16K_OR_GREATER] = ESCSS_MISC_CONFIG_EEPROM_SIZE_MASK,
};

/*
 * GPIN group capture bit-field masks and offsets.
 * GPIN_GRP_CAP_SEL: four independent 3-bit fields.
 *   SEL0 [2:0], SEL1 [6:4], SEL2 [10:8], SEL3 [14:12]
 */
static const uint32_t gDL_ESCSS_GPINGrpCapSelMask[DL_ESCSS_GPIN_GRP_CAP_GROUP_TYPE_COUNT] = {
    [DL_ESCSS_GPIN_GRP_CAP_GROUP_0] = ESCSS_GPIN_GRP_CAP_SEL_GPI_GRP_CAP_SEL0_MASK,
    [DL_ESCSS_GPIN_GRP_CAP_GROUP_1] = ESCSS_GPIN_GRP_CAP_SEL_GPI_GRP_CAP_SEL1_MASK,
    [DL_ESCSS_GPIN_GRP_CAP_GROUP_2] = ESCSS_GPIN_GRP_CAP_SEL_GPI_GRP_CAP_SEL2_MASK,
    [DL_ESCSS_GPIN_GRP_CAP_GROUP_3] = ESCSS_GPIN_GRP_CAP_SEL_GPI_GRP_CAP_SEL3_MASK,
};

static const uint32_t gDL_ESCSS_GPINGrpCapSelOfs[DL_ESCSS_GPIN_GRP_CAP_GROUP_TYPE_COUNT] = {
    [DL_ESCSS_GPIN_GRP_CAP_GROUP_0] = ESCSS_GPIN_GRP_CAP_SEL_GPI_GRP_CAP_SEL0_OFS,
    [DL_ESCSS_GPIN_GRP_CAP_GROUP_1] = ESCSS_GPIN_GRP_CAP_SEL_GPI_GRP_CAP_SEL1_OFS,
    [DL_ESCSS_GPIN_GRP_CAP_GROUP_2] = ESCSS_GPIN_GRP_CAP_SEL_GPI_GRP_CAP_SEL2_OFS,
    [DL_ESCSS_GPIN_GRP_CAP_GROUP_3] = ESCSS_GPIN_GRP_CAP_SEL_GPI_GRP_CAP_SEL3_OFS,
};

/*
 * GPOUT group capture bit-field masks and offsets.
 * GPOUT_GRP_CAP_SEL: four independent 2-bit fields.
 *   SEL0 [1:0], SEL1 [5:4], SEL2 [9:8], SEL3 [13:12]
 */
static const uint32_t gDL_ESCSS_GPOUTGrpCapSelMask[DL_ESCSS_GPOUT_GRP_CAP_GROUP_TYPE_COUNT] = {
    [DL_ESCSS_GPOUT_GRP_CAP_GROUP_0] = ESCSS_GPOUT_GRP_CAP_SEL_GPO_GRP_CAP_SEL0_MASK,
    [DL_ESCSS_GPOUT_GRP_CAP_GROUP_1] = ESCSS_GPOUT_GRP_CAP_SEL_GPO_GRP_CAP_SEL1_MASK,
    [DL_ESCSS_GPOUT_GRP_CAP_GROUP_2] = ESCSS_GPOUT_GRP_CAP_SEL_GPO_GRP_CAP_SEL2_MASK,
    [DL_ESCSS_GPOUT_GRP_CAP_GROUP_3] = ESCSS_GPOUT_GRP_CAP_SEL_GPO_GRP_CAP_SEL3_MASK,
};

static const uint32_t gDL_ESCSS_GPOUTGrpCapSelOfs[DL_ESCSS_GPOUT_GRP_CAP_GROUP_TYPE_COUNT] = {
    [DL_ESCSS_GPOUT_GRP_CAP_GROUP_0] = ESCSS_GPOUT_GRP_CAP_SEL_GPO_GRP_CAP_SEL0_OFS,
    [DL_ESCSS_GPOUT_GRP_CAP_GROUP_1] = ESCSS_GPOUT_GRP_CAP_SEL_GPO_GRP_CAP_SEL1_OFS,
    [DL_ESCSS_GPOUT_GRP_CAP_GROUP_2] = ESCSS_GPOUT_GRP_CAP_SEL_GPO_GRP_CAP_SEL2_OFS,
    [DL_ESCSS_GPOUT_GRP_CAP_GROUP_3] = ESCSS_GPOUT_GRP_CAP_SEL_GPO_GRP_CAP_SEL3_OFS,
};

/* ========================================================================== */
/*  Init and Configuration                                                    */
/* ========================================================================== */

void DL_ESCSS_initParamsSetDefault(DL_ESCSS_Config *config)
{
    ASSERT(config != NULL);

    if (config != NULL)
    {
        config->waitStates      = 0U;
        config->enableTimeout   = false;
        config->timeoutCount    = 0U;
        config->latch0Source    = DL_ESCSS_LATCH_SOURCE_PIN_LATCH0;
        config->latch1Source    = DL_ESCSS_LATCH_SOURCE_PIN_LATCH1;
        config->interruptMask   = 0U;
        config->resetDestMask   = 0U;
        config->enableSync0NVIC = false;
        config->enableSync1NVIC = false;
        config->enableSync0DMA  = false;
        config->enableSync1DMA  = false;
    }
}

void DL_ESCSS_init(ESCSS_Regs *escss, const DL_ESCSS_Config *config)
{
    ASSERT(config != NULL);

    if (config != NULL)
    {
        ASSERT(config->waitStates <= DL_ESCSS_WAIT_STATES_MAX);
        ASSERT(config->timeoutCount <= DL_ESCSS_TIMEOUT_COUNT_MAX);
        ASSERT((uint32_t)config->latch0Source < DL_ESCSS_LATCH_SOURCE_TYPE_COUNT);
        ASSERT((uint32_t)config->latch1Source < DL_ESCSS_LATCH_SOURCE_TYPE_COUNT);
        ASSERT((config->interruptMask & ~DL_ESCSS_INTERRUPT_ALL) == 0U);

        uint32_t regVal;

        /*
         * Read-modify-write to preserve ENABLE_DEBUG_ACCESS (bit[9]), which is
         * managed by DL_ESCSS_enableDebugAccess(), DL_ESCSS_enableDebugAccessWithTimeout(),
         * and DL_ESCSS_disableDebugAccess().
         */
        regVal = DL_Common_regRd32(&escss->ACCESS_CTRL) &
                 ~(ESCSS_ACCESS_CTRL_WAIT_STATES_MASK | ESCSS_ACCESS_CTRL_EN_TIMEOUT_MASK |
                   ESCSS_ACCESS_CTRL_TIMEOUT_COUNT_MASK);

        regVal |= (config->waitStates & ESCSS_ACCESS_CTRL_WAIT_STATES_MASK);

        if (config->enableTimeout)
        {
            regVal |= DL_ESCSS_ACCESS_CTRL_EN_TIMEOUT_SET;
            regVal |=
                ((config->timeoutCount << ESCSS_ACCESS_CTRL_TIMEOUT_COUNT_OFS) & ESCSS_ACCESS_CTRL_TIMEOUT_COUNT_MASK);
        }

        DL_Common_regWr32(&escss->ACCESS_CTRL, regVal);

        /*
         * Each LATCH has a 5-bit mux select field (bits[4:0] for LATCH0,
         * bits[12:8] for LATCH1).
         */
        DL_Common_regWr32(&escss->LATCH_SEL,
                          ((uint32_t)config->latch0Source & ESCSS_LATCH_SEL_LATCH0_SELECT_MASK) |
                              (((uint32_t)config->latch1Source << ESCSS_LATCH_SEL_LATCH1_SELECT_OFS) &
                               ESCSS_LATCH_SEL_LATCH1_SELECT_MASK));

        /*
         * Full register write: sources absent from interruptMask are cleared.
         */
        DL_Common_regWr32(
            &escss->INTR_MASK,
            config->interruptMask & (ESCSS_INTR_MASK_SYNC0_MASK_MASK | ESCSS_INTR_MASK_SYNC1_MASK_MASK |
                                     ESCSS_INTR_MASK_IRQ_MASK_MASK | ESCSS_INTR_MASK_DMA_DONE_MASK_MASK |
                                     ESCSS_INTR_MASK_TIMEOUT_ERR_MASK_MASK | ESCSS_INTR_MASK_MASTER_RESET_MASK_MASK));

        /* RESET_DEST_CONFIG: write-key required. */
        DL_Common_regWr32(&escss->RESET_DEST_CONFIG,
                          (config->resetDestMask &
                           (ESCSS_RESET_DEST_CONFIG_CPU_RESET_EN_MASK | ESCSS_RESET_DEST_CONFIG_CPU_NMI_EN_MASK |
                            ESCSS_RESET_DEST_CONFIG_CPU_INT_EN_MASK | ESCSS_RESET_DEST_CONFIG_DEVICE_RESET_EN_MASK)) |
                              DL_ESCSS_WRITE_KEY_UNLOCK);

        /* SYNC0_CONFIG: write-key required. */
        regVal = 0U;

        if (config->enableSync0NVIC)
        {
            regVal |= DL_ESCSS_SYNC0_CONFIG_CPUX_INT_EN_SET;
        }

        if (config->enableSync0DMA)
        {
            regVal |= DL_ESCSS_SYNC0_CONFIG_DMAX_TRIG_EN_SET;
        }

        DL_Common_regWr32(&escss->SYNC0_CONFIG, regVal | DL_ESCSS_WRITE_KEY_UNLOCK);

        /* SYNC1_CONFIG: write-key required. */
        regVal = 0U;

        if (config->enableSync1NVIC)
        {
            regVal |= DL_ESCSS_SYNC1_CONFIG_CPUX_INT_EN_SET;
        }

        if (config->enableSync1DMA)
        {
            regVal |= DL_ESCSS_SYNC1_CONFIG_DMAX_TRIG_EN_SET;
        }

        DL_Common_regWr32(&escss->SYNC1_CONFIG, regVal | DL_ESCSS_WRITE_KEY_UNLOCK);
    }
}

void DL_ESCSS_ioConfigParamsSetDefault(DL_ESCSS_IOConfig *config)
{
    ASSERT(config != NULL);

    if (config != NULL)
    {
        config->phyPortCount        = DL_ESCSS_PHY_PORT_COUNT_TWO;
        config->enableTXClkAutoComp = true;
        config->enableEEPROMI2C     = true;
        config->eepromSize          = DL_ESCSS_EEPROM_SIZE_16K_OR_GREATER;
        config->phyAddress          = 0U;
        config->tx0ShiftConfig      = 0U;
        config->tx1ShiftConfig      = 0U;
    }
}

void DL_ESCSS_ioConfigInit(ESCSS_Regs *escss, const DL_ESCSS_IOConfig *config)
{
    ASSERT(config != NULL);
    ASSERT(!DL_ESCSS_isConfigRegistersLocked(escss));

    if (config != NULL)
    {
        ASSERT((uint32_t)config->phyPortCount < DL_ESCSS_PHY_PORT_COUNT_TYPE_COUNT);
        ASSERT((uint32_t)config->eepromSize < DL_ESCSS_EEPROM_SIZE_TYPE_COUNT);
        ASSERT(config->phyAddress <= DL_ESCSS_PHY_ADDRESS_MAX);
        ASSERT(config->tx0ShiftConfig <= DL_ESCSS_TX0_SHIFT_CONFIG_MAX);
        ASSERT(config->tx1ShiftConfig <= DL_ESCSS_TX1_SHIFT_CONFIG_MAX);

        uint32_t                 regVal;
        ESCSS_CONFIG_Regs *const cfgRegs = DL_ESCSS_getConfigRegs(escss);

        /*
         * PHY_IO_CONFIG: write-key required.
         * Configure PHY port count and TX_CLK auto-compensation.
         */
        regVal = (((uint32_t)config->phyPortCount << ESCSS_PHY_IO_CONFIG_PHY_PORT_CNT_OFS) &
                  ESCSS_PHY_IO_CONFIG_PHY_PORT_CNT_MASK);

        if (config->enableTXClkAutoComp)
        {
            regVal |= DL_ESCSS_PHY_IO_CONFIG_TX_CLK_AUTO_COMP_SET;
        }

        DL_Common_regWr32(&cfgRegs->PHY_IO_CONFIG, regVal | DL_ESCSS_WRITE_KEY_UNLOCK);

        /*
         * Configure EEPROM I2C pad connection.
         */
        regVal = 0U;

        if (config->enableEEPROMI2C)
        {
            regVal |= DL_ESCSS_MISC_IO_CONFIG_EEPROM_I2C_IO_EN_SET;
        }

        DL_Common_regWr32(&cfgRegs->MISC_IO_CONFIG, regVal | DL_ESCSS_WRITE_KEY_UNLOCK);

        /*
         * Configure EEPROM size, PHY address, and TX shift settings. The other
         * MISC_CONFIG fields are preserved.
         */
        regVal = (config->tx0ShiftConfig & ESCSS_MISC_CONFIG_TX0_SHIFT_CONFIG_MASK) |
                 ((config->tx1ShiftConfig << ESCSS_MISC_CONFIG_TX1_SHIFT_CONFIG_OFS) &
                  ESCSS_MISC_CONFIG_TX1_SHIFT_CONFIG_MASK) |
                 gDL_ESCSS_EepromSizeMap[config->eepromSize] |
                 ((config->phyAddress << ESCSS_MISC_CONFIG_PHY_ADDR_OFS) & ESCSS_MISC_CONFIG_PHY_ADDR_MASK);

        DL_Common_updateReg(&cfgRegs->MISC_CONFIG, regVal,
                            ESCSS_MISC_CONFIG_TX0_SHIFT_CONFIG_MASK | ESCSS_MISC_CONFIG_TX1_SHIFT_CONFIG_MASK |
                                ESCSS_MISC_CONFIG_EEPROM_SIZE_MASK | ESCSS_MISC_CONFIG_PHY_ADDR_MASK);
    }
}

void DL_ESCSS_lockConfig(ESCSS_Regs *escss)
{
    ESCSS_CONFIG_Regs *const cfgRegs = DL_ESCSS_getConfigRegs(escss);

    DL_Common_updateReg(&cfgRegs->CONFIG_LOCK, DL_ESCSS_CONFIG_LOCK_LOCK_ENABLE_SET | DL_ESCSS_WRITE_KEY_UNLOCK,
                        ESCSS_CONFIG_LOCK_LOCK_ENABLE_MASK | ESCSS_CONFIG_LOCK_WRITE_KEY_MASK);
}

void DL_ESCSS_enableIOConfig(ESCSS_Regs *escss)
{
    ESCSS_CONFIG_Regs *const cfgRegs = DL_ESCSS_getConfigRegs(escss);

    DL_Common_updateReg(&cfgRegs->CONFIG_LOCK, DL_ESCSS_CONFIG_LOCK_IO_CONFIG_ENABLE_SET | DL_ESCSS_WRITE_KEY_UNLOCK,
                        ESCSS_CONFIG_LOCK_IO_CONFIG_ENABLE_MASK | ESCSS_CONFIG_LOCK_WRITE_KEY_MASK);
}

void DL_ESCSS_disableIOConfig(ESCSS_Regs *escss)
{
    ESCSS_CONFIG_Regs *const cfgRegs = DL_ESCSS_getConfigRegs(escss);

    DL_Common_updateReg(&cfgRegs->CONFIG_LOCK, DL_ESCSS_WRITE_KEY_UNLOCK,
                        ESCSS_CONFIG_LOCK_IO_CONFIG_ENABLE_MASK | ESCSS_CONFIG_LOCK_WRITE_KEY_MASK);
}

/* ========================================================================== */
/*  Interrupt Management                                                      */
/* ========================================================================== */

void DL_ESCSS_forceInterruptStatus(ESCSS_Regs *escss, uint32_t interruptMask)
{
    ASSERT((interruptMask & ~DL_ESCSS_INTERRUPT_ALL) == 0U);

    DL_Common_regWr32(&escss->INTR_SET,
                      (interruptMask & (ESCSS_INTR_SET_SYNC0_SET_MASK | ESCSS_INTR_SET_SYNC1_SET_MASK |
                                        ESCSS_INTR_SET_IRQ_SET_MASK | ESCSS_INTR_SET_DMA_DONE_SET_MASK |
                                        ESCSS_INTR_SET_TIMEOUT_ERR_SET_MASK | ESCSS_INTR_SET_MASTER_RESET_SET_MASK)) |
                          DL_ESCSS_WRITE_KEY_UNLOCK);
}

/* ========================================================================== */
/*  Reset Destination Configuration                                           */
/* ========================================================================== */

void DL_ESCSS_configureResetDestination(ESCSS_Regs *escss, uint32_t destMask)
{
    DL_Common_regWr32(
        &escss->RESET_DEST_CONFIG,
        (destMask & (ESCSS_RESET_DEST_CONFIG_CPU_RESET_EN_MASK | ESCSS_RESET_DEST_CONFIG_CPU_NMI_EN_MASK |
                     ESCSS_RESET_DEST_CONFIG_CPU_INT_EN_MASK | ESCSS_RESET_DEST_CONFIG_DEVICE_RESET_EN_MASK)) |
            DL_ESCSS_WRITE_KEY_UNLOCK);
}

/* ========================================================================== */
/*  SYNC Routing                                                              */
/* ========================================================================== */

void DL_ESCSS_enableSync0NVICRoute(ESCSS_Regs *escss)
{
    DL_Common_updateReg(&escss->SYNC0_CONFIG, DL_ESCSS_SYNC0_CONFIG_CPUX_INT_EN_SET | DL_ESCSS_WRITE_KEY_UNLOCK,
                        ESCSS_SYNC0_CONFIG_CPUX_INT_EN_MASK | ESCSS_SYNC0_CONFIG_WRITE_KEY_MASK);
}

void DL_ESCSS_enableSync1NVICRoute(ESCSS_Regs *escss)
{
    DL_Common_updateReg(&escss->SYNC1_CONFIG, DL_ESCSS_SYNC1_CONFIG_CPUX_INT_EN_SET | DL_ESCSS_WRITE_KEY_UNLOCK,
                        ESCSS_SYNC1_CONFIG_CPUX_INT_EN_MASK | ESCSS_SYNC1_CONFIG_WRITE_KEY_MASK);
}

void DL_ESCSS_enableSync0DMATrigger(ESCSS_Regs *escss)
{
    DL_Common_updateReg(&escss->SYNC0_CONFIG, DL_ESCSS_SYNC0_CONFIG_DMAX_TRIG_EN_SET | DL_ESCSS_WRITE_KEY_UNLOCK,
                        ESCSS_SYNC0_CONFIG_DMAX_TRIG_EN_MASK | ESCSS_SYNC0_CONFIG_WRITE_KEY_MASK);
}

void DL_ESCSS_enableSync1DMATrigger(ESCSS_Regs *escss)
{
    DL_Common_updateReg(&escss->SYNC1_CONFIG, DL_ESCSS_SYNC1_CONFIG_DMAX_TRIG_EN_SET | DL_ESCSS_WRITE_KEY_UNLOCK,
                        ESCSS_SYNC1_CONFIG_DMAX_TRIG_EN_MASK | ESCSS_SYNC1_CONFIG_WRITE_KEY_MASK);
}

void DL_ESCSS_disableSync0NVICRoute(ESCSS_Regs *escss)
{
    DL_Common_updateReg(&escss->SYNC0_CONFIG, DL_ESCSS_WRITE_KEY_UNLOCK,
                        ESCSS_SYNC0_CONFIG_CPUX_INT_EN_MASK | ESCSS_SYNC0_CONFIG_WRITE_KEY_MASK);
}

void DL_ESCSS_disableSync1NVICRoute(ESCSS_Regs *escss)
{
    DL_Common_updateReg(&escss->SYNC1_CONFIG, DL_ESCSS_WRITE_KEY_UNLOCK,
                        ESCSS_SYNC1_CONFIG_CPUX_INT_EN_MASK | ESCSS_SYNC1_CONFIG_WRITE_KEY_MASK);
}

void DL_ESCSS_disableSync0DMATrigger(ESCSS_Regs *escss)
{
    DL_Common_updateReg(&escss->SYNC0_CONFIG, DL_ESCSS_WRITE_KEY_UNLOCK,
                        ESCSS_SYNC0_CONFIG_DMAX_TRIG_EN_MASK | ESCSS_SYNC0_CONFIG_WRITE_KEY_MASK);
}

void DL_ESCSS_disableSync1DMATrigger(ESCSS_Regs *escss)
{
    DL_Common_updateReg(&escss->SYNC1_CONFIG, DL_ESCSS_WRITE_KEY_UNLOCK,
                        ESCSS_SYNC1_CONFIG_DMAX_TRIG_EN_MASK | ESCSS_SYNC1_CONFIG_WRITE_KEY_MASK);
}

/* ========================================================================== */
/*  I/O Configuration                                                         */
/* ========================================================================== */

void DL_ESCSS_setTX0ShiftConfig(ESCSS_Regs *escss, uint32_t shiftConfig)
{
    ASSERT(shiftConfig <= DL_ESCSS_TX0_SHIFT_CONFIG_MAX);
    ASSERT(!DL_ESCSS_isConfigRegistersLocked(escss));

    ESCSS_CONFIG_Regs *const cfgRegs = DL_ESCSS_getConfigRegs(escss);

    DL_Common_updateReg(&cfgRegs->MISC_CONFIG, shiftConfig & ESCSS_MISC_CONFIG_TX0_SHIFT_CONFIG_MASK,
                        ESCSS_MISC_CONFIG_TX0_SHIFT_CONFIG_MASK);
}

void DL_ESCSS_setTX1ShiftConfig(ESCSS_Regs *escss, uint32_t shiftConfig)
{
    ASSERT(shiftConfig <= DL_ESCSS_TX1_SHIFT_CONFIG_MAX);
    ASSERT(!DL_ESCSS_isConfigRegistersLocked(escss));

    ESCSS_CONFIG_Regs *const cfgRegs = DL_ESCSS_getConfigRegs(escss);

    DL_Common_updateReg(
        &cfgRegs->MISC_CONFIG,
        ((shiftConfig << ESCSS_MISC_CONFIG_TX1_SHIFT_CONFIG_OFS) & ESCSS_MISC_CONFIG_TX1_SHIFT_CONFIG_MASK),
        ESCSS_MISC_CONFIG_TX1_SHIFT_CONFIG_MASK);
}

void DL_ESCSS_setEEPROMSize(ESCSS_Regs *escss, DL_ESCSS_EEPROM_SIZE size)
{
    ASSERT((uint32_t)size < DL_ESCSS_EEPROM_SIZE_TYPE_COUNT);
    ASSERT(!DL_ESCSS_isConfigRegistersLocked(escss));

    ESCSS_CONFIG_Regs *const cfgRegs = DL_ESCSS_getConfigRegs(escss);

    DL_Common_updateReg(&cfgRegs->MISC_CONFIG, gDL_ESCSS_EepromSizeMap[size], ESCSS_MISC_CONFIG_EEPROM_SIZE_MASK);
}

void DL_ESCSS_setPHYAddress(ESCSS_Regs *escss, uint32_t phyAddr)
{
    ASSERT(phyAddr <= DL_ESCSS_PHY_ADDRESS_MAX);
    ASSERT(!DL_ESCSS_isConfigRegistersLocked(escss));

    ESCSS_CONFIG_Regs *const cfgRegs = DL_ESCSS_getConfigRegs(escss);

    DL_Common_updateReg(&cfgRegs->MISC_CONFIG,
                        ((phyAddr << ESCSS_MISC_CONFIG_PHY_ADDR_OFS) & ESCSS_MISC_CONFIG_PHY_ADDR_MASK),
                        ESCSS_MISC_CONFIG_PHY_ADDR_MASK);
}

/* ========================================================================== */
/*  GPI/GPO Group Capture Trigger                                             */
/* ========================================================================== */

void DL_ESCSS_setGPINGroupCaptureTrigger(ESCSS_Regs *escss, DL_ESCSS_GPIN_GRP_CAP_GROUP group,
                                         DL_ESCSS_GPIN_GRP_CAP_TRIGGER trigger)
{
    ASSERT((uint32_t)group < DL_ESCSS_GPIN_GRP_CAP_GROUP_TYPE_COUNT);
    ASSERT((uint32_t)trigger < DL_ESCSS_GPIN_GRP_CAP_TRIGGER_TYPE_COUNT);

    DL_Common_updateReg(&escss->GPIN_GRP_CAP_SEL,
                        ((uint32_t)trigger << gDL_ESCSS_GPINGrpCapSelOfs[(uint32_t)group]) &
                            gDL_ESCSS_GPINGrpCapSelMask[(uint32_t)group],
                        gDL_ESCSS_GPINGrpCapSelMask[(uint32_t)group]);
}

void DL_ESCSS_setGPOUTGroupCaptureTrigger(ESCSS_Regs *escss, DL_ESCSS_GPOUT_GRP_CAP_GROUP group,
                                          DL_ESCSS_GPOUT_GRP_CAP_TRIGGER trigger)
{
    ASSERT((uint32_t)group < DL_ESCSS_GPOUT_GRP_CAP_GROUP_TYPE_COUNT);
    ASSERT((uint32_t)trigger < DL_ESCSS_GPOUT_GRP_CAP_TRIGGER_TYPE_COUNT);

    DL_Common_updateReg(&escss->GPOUT_GRP_CAP_SEL,
                        ((uint32_t)trigger << gDL_ESCSS_GPOUTGrpCapSelOfs[(uint32_t)group]) &
                            gDL_ESCSS_GPOUTGrpCapSelMask[(uint32_t)group],
                        gDL_ESCSS_GPOUTGrpCapSelMask[(uint32_t)group]);
}

/* ========================================================================== */
/*  GPI IO Pad Selection                                                      */
/* ========================================================================== */

void DL_ESCSS_setGPINIOSelect(ESCSS_Regs *escss, uint32_t pinMask, bool enable)
{
    ASSERT(!DL_ESCSS_isConfigRegistersLocked(escss));

    ESCSS_CONFIG_Regs *const cfgRegs = DL_ESCSS_getConfigRegs(escss);

    const uint32_t selMask = pinMask & DL_ESCSS_GPIN_PIN_ALL;

    DL_Common_updateReg(&cfgRegs->GPIN_SEL, enable ? selMask : 0U, selMask);
}

/* ========================================================================== */
/*  EtherCAT Interrupt Control                                                */
/* ========================================================================== */

void DL_ESCSS_enableEcatInterrupts(void)
{
    /* Enable the three EtherCAT interrupt sources at NVIC */
    NVIC_EnableIRQ(ECAT_INTn_INT_IRQn);
    NVIC_EnableIRQ(ECAT_SYNC0_INT_IRQn);
    NVIC_EnableIRQ(ECAT_SYNC1_INT_IRQn);
}

void DL_ESCSS_disableEcatInterrupts(void)
{
    /* Disable the three EtherCAT interrupt sources at NVIC */
    NVIC_DisableIRQ(ECAT_INTn_INT_IRQn);
    NVIC_DisableIRQ(ECAT_SYNC0_INT_IRQn);
    NVIC_DisableIRQ(ECAT_SYNC1_INT_IRQn);
}

/* ========================================================================== */
/*  EtherCAT Clock Configuration                                              */
/* ========================================================================== */

void DL_ESCSS_setEcatClock(bool enablePhyClk, bool enableEcat100Clk, DL_SYSCTL_ETHERCAT_CLK_DIV divider)
{
    /* Program the divider before the clocks are enabled */
    DL_SYSCTL_setEthercatClkDivider(divider);

    if (enablePhyClk)
    {
        DL_SYSCTL_enableEthercatPhyClk();
    }
    else
    {
        DL_SYSCTL_disableEthercatPhyClk();
    }

    if (enableEcat100Clk)
    {
        DL_SYSCTL_enableEthercat100Clk();
    }
    else
    {
        DL_SYSCTL_disableEthercat100Clk();
    }
}
