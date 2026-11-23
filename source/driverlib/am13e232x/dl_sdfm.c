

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

#include "dl_sdfm.h" /* SDFM DL header file */

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

void DL_SDFM_configComparator(SDFM_Regs *sdfmHwRegsPtr, uint16_t config1, uint32_t config2, uint16_t config3)
{
    DL_SDFM_FILTER_NUMBER filter;
    uint16_t              ratio;
    DL_SDFM_FILTER_TYPE   filterType;

    filter     = (DL_SDFM_FILTER_NUMBER)(DL_SDFM_GET_FILTER_NUMBER(config1));
    ratio      = DL_SDFM_GET_OSR(config1);
    filterType = (DL_SDFM_FILTER_TYPE)DL_SDFM_GET_FILTER_TYPE(config1);

    /* Limit the oversampling ratio */
    if (ratio > DL_SDFM_MAX_COMP_FILTER_OSR)
    {
        ratio = DL_SDFM_MAX_COMP_FILTER_OSR;
    }

    /* Set the comparator filter type */
    DL_SDFM_setComparatorFilterType(sdfmHwRegsPtr, filter, filterType);

    /* Set the comparator filter over sampling ratio */
    DL_SDFM_setCompFilterOverSamplingRatio(sdfmHwRegsPtr, filter, ratio);

    /* Set the comparator high threshold value */
    DL_SDFM_setCompFilterHighThreshold(sdfmHwRegsPtr, filter, DL_SDFM_GET_HIGH_THRESHOLD(config2));

    /* Set the comparator low threshold value */
    DL_SDFM_setCompFilterLowThreshold(sdfmHwRegsPtr, filter, DL_SDFM_GET_LOW_THRESHOLD(config2));

    /* If requested, enable and set the zero-cross high threshold value */
    if ((config3 & DL_SDFM_ZHIGH_ENABLE_MASK) != 0U)
    {
        DL_SDFM_setCompFilterZeroCrossThreshold(sdfmHwRegsPtr, filter, DL_SDFM_GET_ZHIGH_THRESHOLD(config3));
        DL_SDFM_enableZeroCrossEdgeDetect(sdfmHwRegsPtr, filter);
    }
}

void DL_SDFM_configEnhancedComparator(SDFM_Regs *sdfmHwRegsPtr, uint16_t filterConfig, uint32_t highLowThreshold1,
                                      uint32_t highLowThreshold2, uint16_t zeroCrossThreshold)
{
    DL_SDFM_FILTER_NUMBER filter;
    uint16_t              ratio;
    DL_SDFM_FILTER_TYPE   filterType;

    filter     = (DL_SDFM_FILTER_NUMBER)(DL_SDFM_GET_FILTER_NUMBER(filterConfig));
    ratio      = DL_SDFM_GET_OSR(filterConfig);
    filterType = (DL_SDFM_FILTER_TYPE)DL_SDFM_GET_FILTER_TYPE(filterConfig);

    /* Limit the oversampling ratio */
    if (ratio > DL_SDFM_MAX_COMP_FILTER_OSR)
    {
        ratio = DL_SDFM_MAX_COMP_FILTER_OSR;
    }

    /* Set the comparator filter type */
    DL_SDFM_setComparatorFilterType(sdfmHwRegsPtr, filter, filterType);

    /* Set the comparator filter over sampling ratio */
    DL_SDFM_setCompFilterOverSamplingRatio(sdfmHwRegsPtr, filter, ratio);

    /* Set the comparator high threshold value */
    DL_SDFM_setCompFilterHighThreshold(sdfmHwRegsPtr, filter,
                                       DL_SDFM_GET_HIGH_THRESHOLD_BOTH(highLowThreshold1, highLowThreshold2));

    /* Set the comparator low threshold value */
    DL_SDFM_setCompFilterLowThreshold(sdfmHwRegsPtr, filter,
                                      DL_SDFM_GET_LOW_THRESHOLD_BOTH(highLowThreshold1, highLowThreshold2));

    /* If requested, enable and set the zero-cross high threshold value */
    if ((zeroCrossThreshold & DL_SDFM_ZHIGH_ENABLE_MASK) != 0U)
    {
        DL_SDFM_setCompFilterZeroCrossThreshold(sdfmHwRegsPtr, filter, DL_SDFM_GET_ZHIGH_THRESHOLD(zeroCrossThreshold));
        DL_SDFM_enableZeroCrossEdgeDetect(sdfmHwRegsPtr, filter);
    }
}

void DL_SDFM_configDataFilter(SDFM_Regs *sdfmHwRegsPtr, uint16_t config1, uint16_t config2)
{
    DL_SDFM_FILTER_NUMBER filter;
    uint16_t              ratio;
    DL_SDFM_FILTER_TYPE   filterType;

    filter     = (DL_SDFM_FILTER_NUMBER)(DL_SDFM_GET_FILTER_NUMBER(config1));
    ratio      = DL_SDFM_GET_OSR(config1);
    filterType = (DL_SDFM_FILTER_TYPE)DL_SDFM_GET_FILTER_TYPE(config1);

    /* Limit the oversampling ratio */
    if (ratio > DL_SDFM_MAX_DATA_FILTER_OSR)
    {
        ratio = DL_SDFM_MAX_DATA_FILTER_OSR;
    }

    /* Set the comparator filter type */
    DL_SDFM_setFilterType(sdfmHwRegsPtr, filter, filterType);

    /* Set the data filter over sampling ratio */
    DL_SDFM_setFilterOverSamplingRatio(sdfmHwRegsPtr, filter, ratio);

    /* Set output data format */
    DL_SDFM_setOutputDataFormat(sdfmHwRegsPtr, filter, (DL_SDFM_OUTPUT_DATA_FORMAT)(config2 & 0x1U));

    /* Set the shift value if data is in 16-bit 2's complement format */
    if ((config2 & 0x1U) == (uint16_t)(DL_SDFM_DATA_FORMAT_16_BIT))
    {
        DL_SDFM_setDataShiftValue(sdfmHwRegsPtr, filter, DL_SDFM_GET_SHIFT_VALUE(config2));
    }
}

void DL_SDFM_configZeroCrossComparator(SDFM_Regs *sdfmHwRegsPtr, uint16_t config1, uint16_t config2)
{
    DL_SDFM_FILTER_NUMBER filter;
    uint16_t              ratio;
    DL_SDFM_FILTER_TYPE   filterType;

    filter     = (DL_SDFM_FILTER_NUMBER)(DL_SDFM_GET_FILTER_NUMBER(config1));
    ratio      = DL_SDFM_GET_OSR(config1);
    filterType = (DL_SDFM_FILTER_TYPE)DL_SDFM_GET_FILTER_TYPE(config1);

    /* Limit the oversampling ratio */
    if (ratio > DL_SDFM_MAX_COMP_FILTER_OSR)
    {
        ratio = DL_SDFM_MAX_COMP_FILTER_OSR;
    }

    /* Set the comparator filter type */
    DL_SDFM_setComparatorFilterType(sdfmHwRegsPtr, filter, filterType);

    /* Set the comparator filter over sampling ratio */
    DL_SDFM_setCompFilterOverSamplingRatio(sdfmHwRegsPtr, filter, ratio);

    /* Set the zero cross threshold value */
    DL_SDFM_setCompFilterZeroCrossThreshold(sdfmHwRegsPtr, filter, config2);
}

void DL_SDFM_configDataFilterFIFO(SDFM_Regs *sdfmHwRegsPtr, uint16_t config1, uint16_t config2)
{
    DL_SDFM_FILTER_NUMBER filter;
    uint16_t              ratio;
    uint16_t              fifoLevel;
    DL_SDFM_FILTER_TYPE   filterType;

    filter     = (DL_SDFM_FILTER_NUMBER)(DL_SDFM_GET_FILTER_NUMBER(config1));
    fifoLevel  = ((config2 >> 7U) & 0x1FU);
    ratio      = DL_SDFM_GET_OSR(config1);
    filterType = (DL_SDFM_FILTER_TYPE)DL_SDFM_GET_FILTER_TYPE(config1);

    /* Limit the oversampling ratio */
    if (ratio > DL_SDFM_MAX_DATA_FILTER_OSR)
    {
        ratio = DL_SDFM_MAX_DATA_FILTER_OSR;
    }

    /* Set the comparator filter type */
    DL_SDFM_setFilterType(sdfmHwRegsPtr, filter, filterType);

    /* Set the comparator filter over sampling ratio */
    DL_SDFM_setFilterOverSamplingRatio(sdfmHwRegsPtr, filter, ratio);

    /* If filter switch on */
    if ((config2 & DL_SDFM_FILTER_ENABLE) == DL_SDFM_FILTER_ENABLE)
    {
        DL_SDFM_enableFilter(sdfmHwRegsPtr, filter);
    }
    else
    {
        DL_SDFM_disableFilter(sdfmHwRegsPtr, filter);
    }

    /* Set output data format */
    DL_SDFM_setOutputDataFormat(sdfmHwRegsPtr, filter, (DL_SDFM_OUTPUT_DATA_FORMAT)(config2 & 0x1U));

    /* Set the shift value if data is in 16bit 2's complement format */
    if ((config2 & 0x1U) == (uint16_t)(DL_SDFM_DATA_FORMAT_16_BIT))
    {
        DL_SDFM_setDataShiftValue(sdfmHwRegsPtr, filter, DL_SDFM_GET_SHIFT_VALUE(config2));
    }

    /* Set the FIFO level */
    DL_SDFM_setFIFOInterruptLevel(sdfmHwRegsPtr, filter, fifoLevel);
    DL_SDFM_enableFIFOBuffer(sdfmHwRegsPtr, filter);
}

void DL_SDFM_configCompEventLowFilter(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                      const DL_SDFM_CompEventFilterConfig *config)
{
    ASSERT(config != NULL);

    if (config != NULL)
    {
        ASSERT((config->sampleWindow - 1U) <=
               (SDFM_SDCOMP1EVT1FLTCTL_SAMPWIN_MASK >> SDFM_SDCOMP1EVT1FLTCTL_SAMPWIN_OFS));
        ASSERT(config->threshold <= (SDFM_SDCOMP1EVT1FLTCTL_THRESH_MASK >> SDFM_SDCOMP1EVT1FLTCTL_THRESH_OFS));
        ASSERT(config->clkPrescale <= SDFM_SDCOMP1EVT1FLTCLKCTL_CLKPRESCALE_MASK);
        ASSERT(config->threshold > ((config->sampleWindow - 1U) / 2U));

        volatile uint16_t *regPtr1 = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCOMP1EVT2FLTCTL +
                                                           ((uint32_t)filterNumber * DL_SDFM_DIGFIL_OFFSET));
        volatile uint16_t *regPtr2 = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCOMP1EVT2FLTCLKCTL +
                                                           ((uint32_t)filterNumber * DL_SDFM_DIGFIL_OFFSET));
        /* Configure sample window & threshold. */
        DL_Common_reg16FldInsert(regPtr1, (config->sampleWindow - 1U), SDFM_SDCOMP1EVT2FLTCTL_SAMPWIN_OFS,
                                 SDFM_SDCOMP1EVT2FLTCTL_SAMPWIN_MASK);
        DL_Common_reg16FldInsert(regPtr1, config->threshold, SDFM_SDCOMP1EVT2FLTCTL_THRESH_OFS,
                                 SDFM_SDCOMP1EVT2FLTCTL_THRESH_MASK);

        /* Configure clock pre-scale. */
        DL_Common_reg16FldInsert(regPtr2, config->clkPrescale, SDFM_SDCOMP1EVT2FLTCLKCTL_CLKPRESCALE_OFS,
                                 SDFM_SDCOMP1EVT2FLTCLKCTL_CLKPRESCALE_MASK);
    }
}

void DL_SDFM_configCompEventHighFilter(SDFM_Regs *sdfmHwRegsPtr, DL_SDFM_FILTER_NUMBER filterNumber,
                                       const DL_SDFM_CompEventFilterConfig *config)
{
    ASSERT(config != NULL);

    if (config != NULL)
    {
        ASSERT((config->sampleWindow - 1U) <=
               (SDFM_SDCOMP1EVT1FLTCTL_SAMPWIN_MASK >> SDFM_SDCOMP1EVT1FLTCTL_SAMPWIN_OFS));
        ASSERT(config->threshold <= (SDFM_SDCOMP1EVT1FLTCTL_THRESH_MASK >> SDFM_SDCOMP1EVT1FLTCTL_THRESH_OFS));
        ASSERT(config->clkPrescale <= SDFM_SDCOMP1EVT1FLTCLKCTL_CLKPRESCALE_MASK);
        ASSERT(config->threshold > ((config->sampleWindow - 1U) / 2U));

        volatile uint16_t *regPtr1 = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCOMP1EVT1FLTCTL +
                                                           ((uint32_t)filterNumber * DL_SDFM_DIGFIL_OFFSET));
        volatile uint16_t *regPtr2 = (volatile uint16_t *)((uint32_t)sdfmHwRegsPtr + SDFM_SDCOMP1EVT1FLTCLKCTL +
                                                           ((uint32_t)filterNumber * DL_SDFM_DIGFIL_OFFSET));
        /* Configure sample window & threshold. */
        DL_Common_reg16FldInsert(regPtr1, (config->sampleWindow - 1U), SDFM_SDCOMP1EVT1FLTCTL_SAMPWIN_OFS,
                                 SDFM_SDCOMP1EVT1FLTCTL_SAMPWIN_MASK);
        DL_Common_reg16FldInsert(regPtr1, config->threshold, SDFM_SDCOMP1EVT1FLTCTL_THRESH_OFS,
                                 SDFM_SDCOMP1EVT1FLTCTL_THRESH_MASK);

        /* Configure clock pre-scale. */
        DL_Common_reg16FldInsert(regPtr2, config->clkPrescale, SDFM_SDCOMP1EVT1FLTCLKCTL_CLKPRESCALE_OFS,
                                 SDFM_SDCOMP1EVT1FLTCLKCTL_CLKPRESCALE_MASK);
    }
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
