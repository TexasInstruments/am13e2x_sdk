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

/**
 * \file  app_cfg.h
 * \brief Board-specific configuration for the hal_uart_dma_loopback example
 *        targeting the AM13E230X System-on-Module (am13e230x_som).
 *
 * Loopback topology:
 *   UC1 (TX instance) ──► SPG0 loopback ──► UC2 (RX instance)
 *
 * UC1 is the SPGSS loopback target (TX side).
 * UC2 is the SPGSS loopback controller (RX side).
 * SPG0 provides the on-chip connection — no external jumper wires required.
 */

#ifndef APP_CFG_H
#define APP_CFG_H

/* ========================================================================== */
/*                 Includes                                                   */
/* ========================================================================== */

#include "dl_spgss.h"

/* ========================================================================== */
/*                 UART Instance Assignments                                 */
/* ========================================================================== */

/** \brief TX UART hardware register base pointer */
#define APP_UART_DMA_TX_INSTANCE (UC1_INST_PTR)

/** \brief TX UART peripheral interrupt request number */
#define APP_UART_DMA_TX_IRQn (UC1_INT_IRQn)

/** \brief RX UART hardware register base pointer */
#define APP_UART_DMA_RX_INSTANCE (UC2_INST_PTR)

/** \brief RX UART peripheral interrupt request number */
#define APP_UART_DMA_RX_IRQn (UC2_INT_IRQn)

/* ========================================================================== */
/*                 DMA Assignments                                           */
/* ========================================================================== */

/** \brief DMA controller instance shared by TX and RX channels */
#define APP_UART_DMA_DMA_INSTANCE (DMA0)

/** \brief DMA channel allocated for UART TX */
#define APP_UART_DMA_TX_DMA_CHANNEL (0U)

/** \brief DMA channel allocated for UART RX */
#define APP_UART_DMA_RX_DMA_CHANNEL (1U)

/** \brief DMA controller interrupt request number */
#define APP_UART_DMA_DMA_IRQn (DMA0_INT_IRQn)

/* ========================================================================== */
/*                 SPGSS Loopback Configuration                              */
/* ========================================================================== */

/** \brief SPGSS base used to create the internal loopback path */
#define APP_UART_DMA_SPGSS_BASE (SPG0)

/** \brief SPGSS loopback controller endpoint (UC2 — RX side) */
#define APP_UART_DMA_SPGSS_LPBK_CONTROLLER (DL_SPGSS_LPBK0_CONTROLLER_UC2_)

/** \brief SPGSS loopback target endpoint (UC1 — TX side) */
#define APP_UART_DMA_SPGSS_LPBK_TARGET (DL_SPGSS_LPBK0_TARGET_UC1_)

/* ========================================================================== */
/*                 Loopback Helper Functions                                 */
/* ========================================================================== */

/* Enable the on-chip SPGSS loopback: UC1 TX feeds UC2 RX. */
static inline void App_UartDma_LoopbackInit(void)
{
    DL_SPGSS_LoopbackConfig loopbackConfig;

    loopbackConfig.controller = APP_UART_DMA_SPGSS_LPBK_CONTROLLER;
    loopbackConfig.target     = APP_UART_DMA_SPGSS_LPBK_TARGET;

    DL_SPGSS_enableLoopback(APP_UART_DMA_SPGSS_BASE);
    DL_SPGSS_setLoopbackConfig(APP_UART_DMA_SPGSS_BASE, &loopbackConfig);
}

/* Disable the on-chip SPGSS loopback. */
static inline void App_UartDma_LoopbackDeInit(void)
{
    DL_SPGSS_disableLoopback(APP_UART_DMA_SPGSS_BASE);
}

#endif /* APP_CFG_H */
