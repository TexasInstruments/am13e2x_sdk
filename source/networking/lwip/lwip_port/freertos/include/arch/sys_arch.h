#ifndef ARCH_SYS_ARCH_H
#define ARCH_SYS_ARCH_H

#include "arch/sys_arch_types.h"
#include "lwipopts.h"
#include "FreeRTOS.h"
#include "queue.h"
#include "semphr.h"
#include "task.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Error code: scheduling needed */
#define SYS_ARCH_ERR_NEED_SCHED 1U

/* Thread object type
 *
 * Embedded control block with FreeRTOS task handle, static TCB, stack pointer,
 * and tier index. Returned by value from sys_thread_new().
 */
typedef struct
{
    TaskHandle_t ThreadHandle; /* FreeRTOS task handle */
    StaticTask_t TaskTcb;      /* Static task control block */
    StackType_t *StackPtr;     /* Pointer to stack array from tier pool */
    uint8_t      TierIdx;      /* Tier index this allocation came from */
} sys_thread_obj_t;

/* Thread handle type is pointer to sys_thread_obj_t */
typedef sys_thread_obj_t *sys_thread_t;

/* Protection level type
 *
 * Used by sys_arch_protect()/sys_arch_unprotect() for critical sections.
 * 32-bit unsigned integer matching FreeRTOS interrupt mask.
 */
typedef uint32_t sys_prot_t;

/* Semaphore type
 *
 * Embedded control block with FreeRTOS semaphore handle and static buffer.
 * Application must declare SYS_ARCH_SEM_POOL via LWIP_MEMPOOL_DECLARE().
 */
typedef struct
{
    SemaphoreHandle_t SemHandle; /* FreeRTOS semaphore handle */
    StaticSemaphore_t SemBuffer; /* Static semaphore buffer */
} sys_sem_t;

/* Mailbox type
 *
 * Embedded control block with FreeRTOS queue handle, static buffer,
 * storage pointer, and tier index.
 * Application must declare SYS_ARCH_MBOX_POOL and SYS_ARCH_MBOX_STORE_* pools.
 */
typedef struct
{
    QueueHandle_t MboxHandle; /* FreeRTOS queue handle */
    StaticQueue_t MboxBuffer; /* Static queue buffer */
    uint8_t      *StoragePtr; /* Pointer to storage array from tier pool */
    uint8_t       TierIdx;    /* Tier index this allocation came from */
} sys_mbox_t;

/* Mutex type
 *
 * Embedded control block with FreeRTOS mutex handle and static buffer.
 * Application must declare SYS_ARCH_MUTEX_POOL via LWIP_MEMPOOL_DECLARE().
 */
typedef struct
{
    SemaphoreHandle_t MutHandle; /* FreeRTOS mutex handle */
    StaticSemaphore_t MutBuffer; /* Static mutex buffer */
} sys_mutex_t;

/* Core locking API (conditionally compiled) */
#if LWIP_TCPIP_CORE_LOCKING

void sys_lock_tcpip_core(void);
void sys_unlock_tcpip_core(void);

#endif

#ifdef __cplusplus
}
#endif

#endif /* ARCH_SYS_ARCH_H */
