/*
 * Copyright (c) 2026, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * * Redistributions of source code must retain the above copyright notice,
 *   this list of conditions and the following disclaimer.
 *
 * * Redistributions in binary form must reproduce the above copyright notice,
 *   this list of conditions and the following disclaimer in the documentation
 *   and/or other materials provided with the distribution.
 *
 * * Neither the name of Texas Instruments Incorporated nor the names of
 *   its contributors may be used to endorse or promote products derived
 *   from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF
 * ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef LWIP_LWIPOPTS_OS_H
#define LWIP_LWIPOPTS_OS_H

/* Enable lwIP with OS awareness (threading, semaphores, mutexes,
 * mailboxes)
 *
 * NO_SYS==0 enables the use of threaded APIs (socket, netconn) along with
 * callback-style raw API. Multiple contexts can access lwIP
 * functions/structures.
 */
#define NO_SYS 0U

/* The following defines must be done even in OPTTEST mode: */
#if !defined(NO_SYS) || !NO_SYS /* default is 0 */

/* Function prototype for core locking check */
void sys_check_core_locking(void);
/* Assert macro to verify core is locked */
#define LWIP_ASSERT_CORE_LOCKED() sys_check_core_locking()

/* Function prototype for marking TCP/IP thread */
void sys_mark_tcpip_thread(void);
/* Macro to mark current thread as TCP/IP thread */
#define LWIP_MARK_TCPIP_THREAD() sys_mark_tcpip_thread()

#endif /* !defined(NO_SYS) || !NO_SYS */

/* FreeRTOS specific config options */
/* Enable core locking checks */
#define SYS_ARCH_FREERTOS_CHECK_CORE_LOCKING            1U
/* Use mutex for SYS_ARCH_PROTECT critical regions */
#define SYS_ARCH_FREERTOS_SYS_ARCH_PROTECT_USES_MUTEX   1U
/* Enable sanity checks for SYS_ARCH_PROTECT/UNPROTECT matching */
#define SYS_ARCH_FREERTOS_SYS_ARCH_PROTECT_SANITY_CHECK 1U
/* Check queues are empty when freed */
#define SYS_ARCH_FREERTOS_CHECK_QUEUE_EMPTY_ON_FREE     1U

#endif /* LWIP_LWIPOPTS_OS_H */
