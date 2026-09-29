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

/* lwIP includes. */
#include "arch/sys_arch.h"
#include "lwip/memp.h"
#include "lwip/tcpip.h"

/* Global core lock mutex (defined in lwIP core tcpip.c) */
#if LWIP_TCPIP_CORE_LOCKING
extern sys_mutex_t lock_tcpip_core;
#endif

/* Set this to 1 to use a mutex for SYS_ARCH_PROTECT() critical regions.
 * Default is 0 and locks interrupts/scheduler for SYS_ARCH_PROTECT().
 */
#ifndef SYS_ARCH_FREERTOS_SYS_ARCH_PROTECT_USES_MUTEX
#define SYS_ARCH_FREERTOS_SYS_ARCH_PROTECT_USES_MUTEX 0U
#endif

/* Set this to 1 to include a sanity check that SYS_ARCH_PROTECT() and
 * SYS_ARCH_UNPROTECT() are called matching.
 */
#ifndef SYS_ARCH_FREERTOS_SYS_ARCH_PROTECT_SANITY_CHECK
#define SYS_ARCH_FREERTOS_SYS_ARCH_PROTECT_SANITY_CHECK 0U
#endif

/* Set this to 1 to let sys_mbox_free check that queues are empty when freed */
#ifndef SYS_ARCH_FREERTOS_CHECK_QUEUE_EMPTY_ON_FREE
#define SYS_ARCH_FREERTOS_CHECK_QUEUE_EMPTY_ON_FREE 0U
#endif

/* Set this to 1 to enable core locking check functions in this port.
 * For this to work, you'll have to define LWIP_ASSERT_CORE_LOCKED()
 * and LWIP_MARK_TCPIP_THREAD() correctly in your lwipopts.h! */
#ifndef SYS_ARCH_FREERTOS_CHECK_CORE_LOCKING
#define SYS_ARCH_FREERTOS_CHECK_CORE_LOCKING 0U
#endif

/* Forward declaration for sys_arch_msleep */
void sys_arch_msleep(u32_t delayMs);

/* FreeRTOS static allocation requirements */
#if !configSUPPORT_STATIC_ALLOCATION
#error "lwIP FreeRTOS static port requires configSUPPORT_STATIC_ALLOCATION=1"
#endif
#if !INCLUDE_vTaskDelay
#error "lwIP FreeRTOS port requires INCLUDE_vTaskDelay"
#endif
#if !INCLUDE_vTaskSuspend
#error "lwIP FreeRTOS port requires INCLUDE_vTaskSuspend"
#endif
#if SYS_ARCH_FREERTOS_SYS_ARCH_PROTECT_USES_MUTEX || !LWIP_COMPAT_MUTEX
#if !configUSE_MUTEXES
#error "lwIP FreeRTOS port requires configUSE_MUTEXES"
#endif
#if !configUSE_RECURSIVE_MUTEXES
#error "lwIP FreeRTOS static port requires configUSE_RECURSIVE_MUTEXES=1"
#endif
#endif

/* ================================================================
 * MEMORY POOL PROTOTYPES (extern references)
 *
 * The application MUST declare these pools using LWIP_MEMPOOL_DECLARE()
 * with the EXACT names shown below.
 *
 * e.g
 * LWIP_MEMPOOL_DECLARE(SYS_ARCH_MBOX_STORE_8_ITEMS  , 64, SYS_ARCH_MBOX_TIER_8_ITEMS   * sizeof(void *), "mbox buffer 8 items");
 * LWIP_MEMPOOL_DECLARE(SYS_ARCH_MBOX_STORE_16_ITEMS , 32, SYS_ARCH_MBOX_TIER_16_ITEMS  * sizeof(void *), "mbox buffer 16 items");
 * LWIP_MEMPOOL_DECLARE(SYS_ARCH_MBOX_STORE_32_ITEMS , 16, SYS_ARCH_MBOX_TIER_32_ITEMS  * sizeof(void *), "mbox buffer 32 items");
 * LWIP_MEMPOOL_DECLARE(SYS_ARCH_MBOX_STORE_64_ITEMS ,  8, SYS_ARCH_MBOX_TIER_64_ITEMS  * sizeof(void *), "mbox buffer 64 items");
 * LWIP_MEMPOOL_DECLARE(SYS_ARCH_MBOX_STORE_128_ITEMS,  4, SYS_ARCH_MBOX_TIER_128_ITEMS * sizeof(void *), "mbox buffer 128 items");
 *
 * LWIP_MEMPOOL_DECLARE(SYS_ARCH_STACK_128_WORDS , 4, SYS_ARCH_THREAD_TIER_128_WORDS  * sizeof(StackType_t), "task stack 128  words");
 * LWIP_MEMPOOL_DECLARE(SYS_ARCH_STACK_256_WORDS , 4, SYS_ARCH_THREAD_TIER_256_WORDS  * sizeof(StackType_t), "task stack 256  words");
 * LWIP_MEMPOOL_DECLARE(SYS_ARCH_STACK_512_WORDS , 4, SYS_ARCH_THREAD_TIER_512_WORDS  * sizeof(StackType_t), "task stack 512  words");
 * LWIP_MEMPOOL_DECLARE(SYS_ARCH_STACK_1024_WORDS, 4, SYS_ARCH_THREAD_TIER_1024_WORDS * sizeof(StackType_t), "task stack 1024 words");
 * LWIP_MEMPOOL_DECLARE(SYS_ARCH_STACK_2048_WORDS, 2, SYS_ARCH_THREAD_TIER_2048_WORDS * sizeof(StackType_t), "task stack 2048 words");
 *
 * LWIP_MEMPOOL_DECLARE(SYS_ARCH_THREAD_TYPE, 8, sizeof(sys_thread_obj_t), "task object");
 *
 * REQUIRED APPLICATION POOLS:
 * ================================================================ */

/* Mailbox storage tiers - application declares one per needed size */
LWIP_MEMPOOL_PROTOTYPE(SYS_ARCH_MBOX_STORE_8_ITEMS);
LWIP_MEMPOOL_PROTOTYPE(SYS_ARCH_MBOX_STORE_16_ITEMS);
LWIP_MEMPOOL_PROTOTYPE(SYS_ARCH_MBOX_STORE_32_ITEMS);
LWIP_MEMPOOL_PROTOTYPE(SYS_ARCH_MBOX_STORE_64_ITEMS);
LWIP_MEMPOOL_PROTOTYPE(SYS_ARCH_MBOX_STORE_128_ITEMS);

/* Thread stack tiers - application declares one per needed size */
LWIP_MEMPOOL_PROTOTYPE(SYS_ARCH_STACK_128_WORDS);
LWIP_MEMPOOL_PROTOTYPE(SYS_ARCH_STACK_256_WORDS);
LWIP_MEMPOOL_PROTOTYPE(SYS_ARCH_STACK_512_WORDS);
LWIP_MEMPOOL_PROTOTYPE(SYS_ARCH_STACK_1024_WORDS);
LWIP_MEMPOOL_PROTOTYPE(SYS_ARCH_STACK_2048_WORDS);

/* To allocated sys_thread_obj_t */
LWIP_MEMPOOL_PROTOTYPE(SYS_ARCH_THREAD_TYPE);

/* ================================================================
 * TIER CONSTANTS (ordered smallest to largest)
 * ================================================================ */

#define SYS_ARCH_NUM_THREAD_TIERS SYS_ARCH_THREAD_TIER_TYPE_COUNT
#define SYS_ARCH_NUM_MBOX_TIERS   SYS_ARCH_MBOX_TIER_TYPE_COUNT

/* ================================================================
 * MODULE CONTEXT (consolidates all file-scope statics)
 * ================================================================ */

typedef struct
{
#if SYS_LIGHTWEIGHT_PROT && SYS_ARCH_FREERTOS_SYS_ARCH_PROTECT_USES_MUTEX
    StaticSemaphore_t ProtectMutexBuffer;
    SemaphoreHandle_t ProtectMutex;
#endif
#if SYS_LIGHTWEIGHT_PROT && SYS_ARCH_FREERTOS_SYS_ARCH_PROTECT_SANITY_CHECK
    sys_prot_t ProtectNesting;
#endif
#if SYS_ARCH_FREERTOS_CHECK_CORE_LOCKING
#if LWIP_TCPIP_CORE_LOCKING
    u8_t         CoreLockCount;
    TaskHandle_t CoreLockHolderThread;
#endif
#if !NO_SYS
    TaskHandle_t TcpipThread;
#endif
#endif
} SysArch_ContextType;

static SysArch_ContextType SysArch_Context = {0};

/* Forward declarations for helper functions */
static uint8_t SysArch_AllocThreadTier(sys_thread_t threadPtr, uint8_t tierIdx);
static void    SysArch_FreeThreadTier(sys_thread_t threadPtr);
static uint8_t SysArch_AllocMboxTier(sys_mbox_t *mboxPtr, uint8_t tierIdx, UBaseType_t uxSize);
static void    SysArch_FreeMboxTier(sys_mbox_t *mboxPtr);
static void   *SysArch_AllocThreadStack(uint8_t tierIdx);
static void    SysArch_FreeThreadStack(uint8_t tierIdx, void *stackPtr);
static void   *SysArch_AllocMboxStorage(uint8_t tierIdx);
static void    SysArch_FreeMboxStorage(uint8_t tierIdx, void *storagePtr);

/* ================================================================
 * HELPER: Find tier index for request (smallest tier that fits)
 * ================================================================ */

static uint8_t SysArch_FindThreadTier(uint32_t neededWords)
{
    uint8_t               bestIdx                                               = SYS_ARCH_INVALID_TIER;
    static const uint32_t SysArch_ThreadTierMinWords[SYS_ARCH_NUM_THREAD_TIERS] = {
        [0] = SYS_ARCH_THREAD_TIER_128_WORDS,
        [1] = SYS_ARCH_THREAD_TIER_256_WORDS,
        [2] = SYS_ARCH_THREAD_TIER_512_WORDS,
        [3] = SYS_ARCH_THREAD_TIER_1024_WORDS,
        [4] = SYS_ARCH_THREAD_TIER_2048_WORDS};

    for (uint8_t i = 0U; i < SYS_ARCH_NUM_THREAD_TIERS; i++)
    {
        if (SysArch_ThreadTierMinWords[i] >= neededWords)
        {
            bestIdx = i;
            break;
        }
    }
    return bestIdx;
}

static uint8_t SysArch_FindMboxTier(uint32_t neededItems)
{
    uint8_t               bestIdx                                           = SYS_ARCH_INVALID_TIER;
    static const uint32_t SysArch_MboxTierMinItems[SYS_ARCH_NUM_MBOX_TIERS] = {[0] = SYS_ARCH_MBOX_TIER_8_ITEMS,
                                                                               [1] = SYS_ARCH_MBOX_TIER_16_ITEMS,
                                                                               [2] = SYS_ARCH_MBOX_TIER_32_ITEMS,
                                                                               [3] = SYS_ARCH_MBOX_TIER_64_ITEMS,
                                                                               [4] = SYS_ARCH_MBOX_TIER_128_ITEMS};

    for (uint8_t i = 0U; i < SYS_ARCH_NUM_MBOX_TIERS; i++)
    {
        if (SysArch_MboxTierMinItems[i] >= neededItems)
        {
            bestIdx = i;
            break;
        }
    }
    return bestIdx;
}

/* ================================================================
 * TIER-SPECIFIC ALLOCATION (uses compile-time pool names for macros)
 * ================================================================ */

/* Thread tier allocation with fallback - initializes caller's struct directly */
static uint8_t SysArch_AllocThreadTier(sys_thread_t threadPtr, uint8_t tierIdx)
{
    uint8_t allocatedTier = SYS_ARCH_INVALID_TIER;

    if ((threadPtr != NULL) && (tierIdx != SYS_ARCH_INVALID_TIER))
    {
        for (uint8_t i = tierIdx; i < SYS_ARCH_NUM_THREAD_TIERS; i++)
        {
            void *stackPtr = SysArch_AllocThreadStack(i);

            if (stackPtr != NULL)
            {
                threadPtr->StackPtr = (StackType_t *)stackPtr;
                threadPtr->TierIdx  = i;
                allocatedTier       = i;
                break;
            }
        }
    }

    return allocatedTier;
}

/* Helper: allocate thread stack for given tier */
static void *SysArch_AllocThreadStack(uint8_t tierIdx)
{
    void *stackPtr = NULL;

    if (tierIdx < SYS_ARCH_NUM_THREAD_TIERS)
    {
        switch (tierIdx)
        {
            case 0:
            {
                stackPtr = LWIP_MEMPOOL_ALLOC(SYS_ARCH_STACK_128_WORDS);
                break;
            }
            case 1:
            {
                stackPtr = LWIP_MEMPOOL_ALLOC(SYS_ARCH_STACK_256_WORDS);
                break;
            }
            case 2:
            {
                stackPtr = LWIP_MEMPOOL_ALLOC(SYS_ARCH_STACK_512_WORDS);
                break;
            }
            case 3:
            {
                stackPtr = LWIP_MEMPOOL_ALLOC(SYS_ARCH_STACK_1024_WORDS);
                break;
            }
            case 4:
            {
                stackPtr = LWIP_MEMPOOL_ALLOC(SYS_ARCH_STACK_2048_WORDS);
                break;
            }
            default:
            {
                /* MISRA required default */
                break;
            }
        }
    }

    return stackPtr;
}

/* Helper: free thread stack for given tier */
static void SysArch_FreeThreadStack(uint8_t tierIdx, void *stackPtr)
{
    if (tierIdx < SYS_ARCH_NUM_THREAD_TIERS)
    {
        switch (tierIdx)
        {
            case 0:
            {
                LWIP_MEMPOOL_FREE(SYS_ARCH_STACK_128_WORDS, stackPtr);
                break;
            }
            case 1:
            {
                LWIP_MEMPOOL_FREE(SYS_ARCH_STACK_256_WORDS, stackPtr);
                break;
            }
            case 2:
            {
                LWIP_MEMPOOL_FREE(SYS_ARCH_STACK_512_WORDS, stackPtr);
                break;
            }
            case 3:
            {
                LWIP_MEMPOOL_FREE(SYS_ARCH_STACK_1024_WORDS, stackPtr);
                break;
            }
            case 4:
            {
                LWIP_MEMPOOL_FREE(SYS_ARCH_STACK_2048_WORDS, stackPtr);
                break;
            }
            default:
            {
                /* MISRA required default */
                break;
            }
        }
    }
}

static void SysArch_FreeThreadTier(sys_thread_t threadPtr)
{
    void   *stackPtr      = NULL;
    uint8_t threadTierIdx = 0U;

    if ((threadPtr != NULL) && (threadPtr->StackPtr != NULL))
    {
        stackPtr      = (void *)threadPtr->StackPtr;
        threadTierIdx = threadPtr->TierIdx;

        if (threadTierIdx < SYS_ARCH_NUM_THREAD_TIERS)
        {
            SysArch_FreeThreadStack(threadTierIdx, stackPtr);
        }
    }
}

/* Mailbox tier allocation with fallback - initializes caller's struct directly */
static uint8_t SysArch_AllocMboxTier(sys_mbox_t *mboxPtr, uint8_t tierIdx, UBaseType_t uxSize)
{
    uint8_t allocatedTier = SYS_ARCH_INVALID_TIER;
    void   *storagePtr    = NULL;
    uint8_t i             = 0U;
    bool    stepSuccess   = true;

    /* Guard evaluation: Only proceed if tierIdx is within bounds */
    if ((mboxPtr != NULL) && (tierIdx != SYS_ARCH_INVALID_TIER))
    {
        for (i = tierIdx; i < SYS_ARCH_NUM_MBOX_TIERS; i++)
        {
            /* Reset tracking variables at the start of each iteration loop */
            storagePtr  = NULL;
            stepSuccess = true;

            /* Step 1: Allocate backplane storage block */
            storagePtr = SysArch_AllocMboxStorage(i);
            if (storagePtr == NULL)
            {
                stepSuccess = false;
            }

            /* Step 2: Construct FreeRTOS queue object safely */
            if (stepSuccess)
            {
                mboxPtr->StoragePtr = (uint8_t *)storagePtr;
                mboxPtr->MboxHandle =
                    xQueueCreateStatic(uxSize, sizeof(void *), mboxPtr->StoragePtr, &(mboxPtr->MboxBuffer));

                if (mboxPtr->MboxHandle != NULL)
                {
                    mboxPtr->TierIdx = i;
                    allocatedTier    = i;
                    break; /* Success: breaks loop with valid mboxPtr */
                }
                else
                {
                    stepSuccess = false;
                }
            }

            /* Step 3: Clean up current iteration ONLY if initialization completely
             * failed */
            if (!stepSuccess)
            {
                if (storagePtr != NULL)
                {
                    SysArch_FreeMboxStorage(i, storagePtr);
                }
            }
        }
    }

    return allocatedTier;
}

/* Helper: allocate mailbox storage for given tier */
static void *SysArch_AllocMboxStorage(uint8_t tierIdx)
{
    void *storagePtr = NULL;

    if (tierIdx < SYS_ARCH_NUM_MBOX_TIERS)
    {
        switch (tierIdx)
        {
            case 0:
            {
                storagePtr = LWIP_MEMPOOL_ALLOC(SYS_ARCH_MBOX_STORE_8_ITEMS);
                break;
            }
            case 1:
            {
                storagePtr = LWIP_MEMPOOL_ALLOC(SYS_ARCH_MBOX_STORE_16_ITEMS);
                break;
            }
            case 2:
            {
                storagePtr = LWIP_MEMPOOL_ALLOC(SYS_ARCH_MBOX_STORE_32_ITEMS);
                break;
            }
            case 3:
            {
                storagePtr = LWIP_MEMPOOL_ALLOC(SYS_ARCH_MBOX_STORE_64_ITEMS);
                break;
            }
            case 4:
            {
                storagePtr = LWIP_MEMPOOL_ALLOC(SYS_ARCH_MBOX_STORE_128_ITEMS);
                break;
            }
            default:
            {
                /* MISRA required default */
                break;
            }
        }
    }

    return storagePtr;
}

/* Helper: free mailbox storage for given tier */
static void SysArch_FreeMboxStorage(uint8_t tierIdx, void *storagePtr)
{
    if (tierIdx < SYS_ARCH_NUM_MBOX_TIERS)
    {
        switch (tierIdx)
        {
            case 0:
            {
                LWIP_MEMPOOL_FREE(SYS_ARCH_MBOX_STORE_8_ITEMS, storagePtr);
                break;
            }
            case 1:
            {
                LWIP_MEMPOOL_FREE(SYS_ARCH_MBOX_STORE_16_ITEMS, storagePtr);
                break;
            }
            case 2:
            {
                LWIP_MEMPOOL_FREE(SYS_ARCH_MBOX_STORE_32_ITEMS, storagePtr);
                break;
            }
            case 3:
            {
                LWIP_MEMPOOL_FREE(SYS_ARCH_MBOX_STORE_64_ITEMS, storagePtr);
                break;
            }
            case 4:
            {
                LWIP_MEMPOOL_FREE(SYS_ARCH_MBOX_STORE_128_ITEMS, storagePtr);
                break;
            }
            default:
            {
                /* MISRA required default */
                break;
            }
        }
    }
}

static void SysArch_FreeMboxTier(sys_mbox_t *mboxPtr)
{
    void   *storagePtr  = NULL;
    uint8_t mboxTierIdx = 0U;

    if (mboxPtr != NULL)
    {
        vQueueDelete(mboxPtr->MboxHandle);

        storagePtr  = (void *)mboxPtr->StoragePtr;
        mboxTierIdx = mboxPtr->TierIdx;

        if ((storagePtr != NULL) && (mboxTierIdx < SYS_ARCH_NUM_MBOX_TIERS))
        {
            SysArch_FreeMboxStorage(mboxTierIdx, storagePtr);
        }
    }
}

/* ================================================================
 * INITIALIZATION
 * ================================================================ */

void sys_init(void)
{
    /* Initialize external application-defined memory pools for mailbox/thread tiered allocation */
    LWIP_MEMPOOL_INIT(SYS_ARCH_MBOX_STORE_8_ITEMS);
    LWIP_MEMPOOL_INIT(SYS_ARCH_MBOX_STORE_16_ITEMS);
    LWIP_MEMPOOL_INIT(SYS_ARCH_MBOX_STORE_32_ITEMS);
    LWIP_MEMPOOL_INIT(SYS_ARCH_MBOX_STORE_64_ITEMS);
    LWIP_MEMPOOL_INIT(SYS_ARCH_MBOX_STORE_128_ITEMS);
    LWIP_MEMPOOL_INIT(SYS_ARCH_STACK_128_WORDS);
    LWIP_MEMPOOL_INIT(SYS_ARCH_STACK_256_WORDS);
    LWIP_MEMPOOL_INIT(SYS_ARCH_STACK_512_WORDS);
    LWIP_MEMPOOL_INIT(SYS_ARCH_STACK_1024_WORDS);
    LWIP_MEMPOOL_INIT(SYS_ARCH_STACK_2048_WORDS);

    LWIP_MEMPOOL_INIT(SYS_ARCH_THREAD_TYPE);

#if SYS_LIGHTWEIGHT_PROT && SYS_ARCH_FREERTOS_SYS_ARCH_PROTECT_USES_MUTEX
    SysArch_Context.ProtectMutex = xSemaphoreCreateRecursiveMutexStatic(&SysArch_Context.ProtectMutexBuffer);
    (void)SysArch_Context.ProtectMutex; /* Suppress unused warning when sanity check disabled */
#endif
}

/* ================================================================
 * TIME FUNCTIONS
 * ================================================================ */

#ifdef configUSE_16_BIT_TICKS
#if (configUSE_16_BIT_TICKS == 1)
#error "This port requires 32 bit ticks or timer overflow will fail"
#endif
#endif

u32_t sys_now(void)
{
    return (u32_t)((uint32_t)xTaskGetTickCount() * (uint32_t)portTICK_PERIOD_MS);
}

u32_t sys_jiffies(void)
{
    return (u32_t)xTaskGetTickCount();
}

/* ================================================================
 * CRITICAL SECTION PROTECTION (SYS_LIGHTWEIGHT_PROT)
 * ================================================================ */
#if SYS_LIGHTWEIGHT_PROT

sys_prot_t sys_arch_protect(void)
{
    sys_prot_t retVal     = 1U;
    sys_prot_t nestingVal = 0U;
    BaseType_t lockRet    = pdFALSE;

#if SYS_ARCH_FREERTOS_SYS_ARCH_PROTECT_USES_MUTEX
    if (SysArch_Context.ProtectMutex != NULL)
    {
        lockRet = xSemaphoreTakeRecursive(SysArch_Context.ProtectMutex, portMAX_DELAY);
        if (lockRet != pdTRUE)
        {
            retVal = 0U; /* Failure to acquire mutex */
        }
    }
    else
    {
        retVal = 0U; /* Mutex uninitialized */
    }
#else
    taskENTER_CRITICAL();
#endif

#if SYS_ARCH_FREERTOS_SYS_ARCH_PROTECT_SANITY_CHECK
    /* Process sanity checks ONLY if the core lock mechanism succeeded */
    if (retVal != 0U)
    {
        nestingVal = SysArch_Context.ProtectNesting;

        if (nestingVal < UINT32_MAX)
        {
            SysArch_Context.ProtectNesting++;
            retVal = nestingVal; /* Return the old level before this increment */
        }
        else
        {
            retVal = 0U; /* Overflow error condition */
        }
    }
#endif

    return retVal;
}

void sys_arch_unprotect(sys_prot_t pval)
{
    /* Ensure pval is marked used immediately to avoid unused parameter warnings
     */
    (void)pval;

#if SYS_ARCH_FREERTOS_SYS_ARCH_PROTECT_SANITY_CHECK
    if (SysArch_Context.ProtectNesting > 0U)
    {
        SysArch_Context.ProtectNesting--;
    }
#endif

#if SYS_ARCH_FREERTOS_SYS_ARCH_PROTECT_USES_MUTEX
    if (SysArch_Context.ProtectMutex != NULL)
    {
        BaseType_t unlockRet = xSemaphoreGiveRecursive(SysArch_Context.ProtectMutex);
        (void)unlockRet; /* Suppress unused variable compiler warnings */
    }
#else
    taskEXIT_CRITICAL();
#endif
}

#endif /* SYS_LIGHTWEIGHT_PROT */

/* ================================================================
 * SLEEP
 * ================================================================ */

void sys_arch_msleep(u32_t delayMs)
{
    TickType_t delayTicks = delayMs / portTICK_PERIOD_MS;
    vTaskDelay(delayTicks);
}

/* ================================================================
 * MUTEX API (!LWIP_COMPAT_MUTEX)
 * ================================================================ */
#if !LWIP_COMPAT_MUTEX

err_t sys_mutex_new(sys_mutex_t *mutex)
{
    err_t retVal = (err_t)ERR_OK;

    /* Step 1: Validate input parameters immediately */
    if (mutex == NULL)
    {
        retVal = (err_t)ERR_VAL;
    }

    /* Step 2: Create FreeRTOS static recursive mutex safely */
    if (retVal == (err_t)ERR_OK)
    {
        mutex->MutHandle = xSemaphoreCreateRecursiveMutexStatic(&(mutex->MutBuffer));

        if (mutex->MutHandle == NULL)
        {
            retVal = (err_t)ERR_MEM;
        }
    }

    return retVal;
}

void sys_mutex_lock(sys_mutex_t *mutex)
{
    BaseType_t ret = pdFALSE;

    if (mutex != NULL)
    {
        ret = xSemaphoreTakeRecursive(mutex->MutHandle, portMAX_DELAY);
        (void)ret; /* Checked in debug via LWIP_ASSERT if needed */
    }
}

void sys_mutex_unlock(sys_mutex_t *mutex)
{
    BaseType_t ret = pdFALSE;

    if (mutex != NULL)
    {
        ret = xSemaphoreGiveRecursive(mutex->MutHandle);
        (void)ret; /* Checked in debug via LWIP_ASSERT if needed */
    }
}

void sys_mutex_free(sys_mutex_t *mutex)
{
    if (mutex != NULL)
    {
        vSemaphoreDelete(mutex->MutHandle);
        mutex->MutHandle = NULL;
    }
}

#endif /* !LWIP_COMPAT_MUTEX */

/* ================================================================
 * SEMAPHORE API
 * ================================================================ */

err_t sys_sem_new(sys_sem_t *sem, u8_t count)
{
    err_t      retVal = (err_t)ERR_OK;
    BaseType_t ret;

    /* 1. Validate input parameters */
    if ((sem == NULL) || ((count != 0U) && (count != 1U)))
    {
        retVal = (err_t)ERR_VAL;
    }

    /* 2. Create FreeRTOS static semaphore */
    if (retVal == (err_t)ERR_OK)
    {
        sem->SemHandle = xSemaphoreCreateBinaryStatic(&sem->SemBuffer);
        if (sem->SemHandle == NULL)
        {
            retVal = (err_t)ERR_MEM;
        }
    }

    /* 3. Handle initial token count safely */
    if ((retVal == (err_t)ERR_OK) && (count == 1U))
    {
        ret = xSemaphoreGive(sem->SemHandle);
        if (ret != pdTRUE)
        {
            vSemaphoreDelete(sem->SemHandle);
            sem->SemHandle = NULL;
            retVal         = (err_t)ERR_VAL;
        }
    }

    return retVal;
}

void sys_sem_signal(sys_sem_t *sem)
{
    BaseType_t ret = pdFALSE;

    if (sem != NULL)
    {
        ret = xSemaphoreGive(sem->SemHandle);
        (void)ret; /* Result ignored but checked in debug */
    }
}

u32_t sys_arch_sem_wait(sys_sem_t *sem, u32_t timeout)
{
    u32_t      retVal       = SYS_ARCH_TIMEOUT;
    BaseType_t ret          = pdFALSE;
    TickType_t timeoutTicks = 0;

    if (sem != NULL)
    {
        if (timeout == 0U)
        {
            ret = xSemaphoreTake(sem->SemHandle, portMAX_DELAY);
            if (ret == pdTRUE)
            {
                retVal = 1U;
            }
        }
        else
        {
            timeoutTicks = timeout / (TickType_t)portTICK_PERIOD_MS;
            ret          = xSemaphoreTake(sem->SemHandle, timeoutTicks);
            if (ret == pdTRUE)
            {
                retVal = 1U;
            }
        }
    }

    return retVal;
}

void sys_sem_free(sys_sem_t *sem)
{
    if (sem != NULL)
    {
        vSemaphoreDelete(sem->SemHandle);
        sem->SemHandle = NULL;
    }
}

/* ================================================================
 * MAILBOX (QUEUE) API - TIERED ALLOCATION WITH FALLBACK
 * ================================================================ */

err_t sys_mbox_new(sys_mbox_t *mbox, int size)
{
    err_t       retVal = (err_t)ERR_OK;
    UBaseType_t uxSize;
    uint8_t     tierIdx;

    if ((mbox != NULL) && (size > 0))
    {
        uxSize  = (UBaseType_t)size;
        tierIdx = SysArch_FindMboxTier((uint32_t)size);

        if (tierIdx != SYS_ARCH_INVALID_TIER)
        {
            if (SysArch_AllocMboxTier(mbox, tierIdx, uxSize) != SYS_ARCH_INVALID_TIER)
            {
                /* mbox initialized directly */
            }
            else
            {
                retVal = (err_t)ERR_MEM;
            }
        }
        else
        {
            retVal = (err_t)ERR_VAL; /* Request exceeds largest tier */
        }
    }
    else
    {
        retVal = (err_t)ERR_VAL;
    }

    return retVal;
}

void sys_mbox_post(sys_mbox_t *mbox, void *msg)
{
    BaseType_t ret = pdFALSE;

    if (mbox != NULL)
    {
        ret = xQueueSendToBack(mbox->MboxHandle, &msg, portMAX_DELAY);
        (void)ret; /* Result ignored but checked in debug */
    }
}

err_t sys_mbox_trypost(sys_mbox_t *mbox, void *msg)
{
    err_t      retVal = (err_t)ERR_MEM;
    BaseType_t ret    = pdFALSE;

    if (mbox != NULL)
    {
        ret = xQueueSendToBack(mbox->MboxHandle, &msg, 0U);
        if (ret == pdTRUE)
        {
            retVal = (err_t)ERR_OK;
        }
    }

    return retVal;
}

u32_t sys_arch_mbox_fetch(sys_mbox_t *mbox, void **msg, u32_t timeout)
{
    u32_t      retVal       = 0xFFFFFFFFU;
    void      *msgDummy     = NULL;
    void     **msgPtr       = NULL;
    BaseType_t ret          = pdFALSE;
    TickType_t timeoutTicks = 0;

    if (mbox != NULL)
    {
        msgPtr = (msg != NULL) ? msg : &msgDummy;

        if (timeout == 0U)
        {
            ret = xQueueReceive(mbox->MboxHandle, msgPtr, portMAX_DELAY);
            if (ret == pdTRUE)
            {
                retVal = 1U;
            }
        }
        else
        {
            timeoutTicks = timeout / (TickType_t)portTICK_PERIOD_MS;
            ret          = xQueueReceive(mbox->MboxHandle, msgPtr, timeoutTicks);
            if (ret == pdTRUE)
            {
                retVal = 1U;
            }
            else
            {
                *msgPtr = NULL;
            }
        }
    }

    return retVal;
}

u32_t sys_arch_mbox_tryfetch(sys_mbox_t *mbox, void **msg)
{
    u32_t      retVal   = 0xFFFFFFFFU;
    void      *msgDummy = NULL;
    void     **msgPtr   = NULL;
    BaseType_t ret      = pdFALSE;

    if (mbox != NULL)
    {
        msgPtr = (msg != NULL) ? msg : &msgDummy;

        ret = xQueueReceive(mbox->MboxHandle, msgPtr, 0U);
        if (ret == pdTRUE)
        {
            retVal = 1U;
        }
    }

    return retVal;
}

void sys_mbox_free(sys_mbox_t *mbox)
{
    if (mbox != NULL)
    {
        SysArch_FreeMboxTier(mbox);
        mbox->MboxHandle = NULL;
        mbox->StoragePtr = NULL;
        mbox->TierIdx    = 0U;
    }
}

/* ================================================================
 * THREAD API - TIERED ALLOCATION WITH FALLBACK
 * ================================================================ */

sys_thread_t sys_thread_new(const char *name, lwip_thread_fn thread, void *arg, int stacksize, int prio)
{
    sys_thread_t  lwipHandle = NULL;
    uint32_t      stackWords = 0U;
    uint8_t       tierIdx    = SYS_ARCH_INVALID_TIER;
    TaskHandle_t  h          = NULL;

    if (stacksize > 0)
    {
        stackWords = ((uint32_t)stacksize) / ((uint32_t)sizeof(StackType_t));

        lwipHandle = (sys_thread_t)LWIP_MEMPOOL_ALLOC(SYS_ARCH_THREAD_TYPE);

        tierIdx = SysArch_FindThreadTier(stackWords);

        if ((lwipHandle != NULL) && (tierIdx != SYS_ARCH_INVALID_TIER))
        {
            if (SysArch_AllocThreadTier(lwipHandle, tierIdx) != SYS_ARCH_INVALID_TIER)
            {
                h = xTaskCreateStatic(thread, name, (configSTACK_DEPTH_TYPE)stackWords, arg, prio, lwipHandle->StackPtr,
                                      &lwipHandle->TaskTcb);
                if (h != NULL)
                {
                    lwipHandle->ThreadHandle = h;
                }
                else
                {
                    SysArch_FreeThreadTier(lwipHandle);
                    lwipHandle = NULL;
                }
            }
        }
    }

    return lwipHandle;
}

/* ================================================================
 * CORE LOCKING CHECKS (SYS_ARCH_FREERTOS_CHECK_CORE_LOCKING)
 * ================================================================ */
#if SYS_ARCH_FREERTOS_CHECK_CORE_LOCKING
#if LWIP_TCPIP_CORE_LOCKING

void sys_lock_tcpip_core(void)
{
    sys_mutex_lock(&lock_tcpip_core);
    if (SysArch_Context.CoreLockCount == 0U)
    {
        SysArch_Context.CoreLockHolderThread = xTaskGetCurrentTaskHandle();
    }

    if (SysArch_Context.CoreLockCount < UINT8_MAX)
    {
        SysArch_Context.CoreLockCount++;
    }
}

void sys_unlock_tcpip_core(void)
{
    if (SysArch_Context.CoreLockCount > 0U)
    {
        SysArch_Context.CoreLockCount--;
    }
    if (SysArch_Context.CoreLockCount == 0U)
    {
        SysArch_Context.CoreLockHolderThread = NULL;
    }
    sys_mutex_unlock(&lock_tcpip_core);
}

#endif

void sys_mark_tcpip_thread(void)
{
#if !NO_SYS
    SysArch_Context.TcpipThread = xTaskGetCurrentTaskHandle();
#endif
}

void sys_check_core_locking(void)
{
    taskENTER_CRITICAL();
    taskEXIT_CRITICAL();
}

#endif /* SYS_ARCH_FREERTOS_CHECK_CORE_LOCKING */

/* ================================================================
 * MAILBOX VALIDATION
 * ================================================================ */

int sys_mbox_valid(sys_mbox_t *mbox)
{
    int32_t retVal = 0;
    if ((mbox != NULL) && (mbox->MboxHandle != NULL))
    {
        retVal = 1;
    }
    return retVal;
}
