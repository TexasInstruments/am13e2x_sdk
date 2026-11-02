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
 * \defgroup ARCH_COUNTER CPU Architecture Counter API
 * \ingroup ARCH
 *
 * This includes APIs for initializing, reading, and managing a CPU cycle counter.
 * The cycle counter is typically used for timing and profiling purposes.
 *
 * Notes,
 * - \ref Arch_Counter_Init must be called once before using other APIs in this module.
 *   This enables and start the CPU cycle counter (free-running).
 * - The cycle counter is a free-running counter that increments with each CPU clock cycle.
 * - The counter is typically a 32-bit register that wraps around to zero upon reaching its maximum value.
 *   - For a CPU running at 200MHz, the 32-bit counter will overflow in about 21.5 seconds, whereas
 *     for a CPU running at 1GHz, it will overflow in about 4.3 seconds.
 *   - This should be good enough for most timing and profiling use cases.
 * - \ref Arch_Counter_Read32 reads the current value of the cycle counter.
 * - \ref Arch_Counter_CalcDiff32 computes the difference between two counter values, correctly
 *   handling counter rollover.
 * - \note For most use cases, simply reading the counter with \ref Arch_Counter_Read32 and using the utility
 *   function \ref Arch_Counter_CalcDiff32 is recommended, as it correctly handles a single overflow.
 *   Reset API \ref Arch_Counter_Reset should be used only if absolutely necessary.
 * - For examples, a typical profiling use-case would look like:-
 *
 *   \code{.c}
 *      uint32_t startCycles, endCycles, diffCycles;
 *
 *      Arch_Counter_Init();    // Call once at the start of application, typically part of Device_init()
 *
 *      startCycles = Arch_Counter_Read32();
 *      do_something();         // Code section to be profiled
 *      endCycles = Arch_Counter_Read32();
 *
 *      diffCycles = Arch_Counter_CalcDiff32(startCycles, endCycles);
 *
 *      printf("do_something() took %u cycles\n", diffCycles);
 *    \endcode
 *
 * **CPU architecture specific notes,**
 *
 * - *C29*,
 *   - Uses Embedded Real-time Analysis and Diagnostic (ERAD) - System Event Counter (SEC).
 *   - \ref Arch_Counter_Init claims SEC unit ownership and enables the cycle counter in free-running mode.
 *   - \ref Arch_Counter_Read64 is not supported.
 *
 * - **R52**,
 *   - Uses Performance Monitor Unit (PMU) - Cycle Counter
 *   - \ref Arch_Counter_Init enables user mode access to PMU registers, enables the PMU and the cycle counter.
 *   - Following APIs should be used only from a privileged mode.
 *     This is due to access restrictions in User mode to read/modify various system registers.
 *     - \ref Arch_Counter_Init
 *     - \ref Arch_Counter_Reset
 *
 * - **M33**,
 *   - Uses Data Watchpoint and Trace (DWT) unit - Cycle Count.
 *   - \ref Arch_Counter_Init enables trace (global enable for DWT) and the DWT cycle counter.
 *   - \ref Arch_Counter_Read64 is not supported.
 *     - Usage of the APIs will cause linking errors.
 *   - All APIs should be used only from privileged mode.
 *     - This is due to DWT and CoreDebug registers usage constraints - Privileged access only.
 * @{
 */

#ifndef ARCH_COUNTER_H
#define ARCH_COUNTER_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"
#include "stdbool.h"

#include "Compiler.h"
#include "arch_cpu_cfg.h"

/* ========================================================================== */
/*                 Public Definitions and Macros                              */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/** \brief Initialize the cycle counter
 *
 * \note Some CPUs will have access restrictions with the execution mode. Refer CPU specific notes for details.
 */
void Arch_Counter_Init(void);

/** \brief Reset the cycle counter value
 *
 * \note Some CPUs will have access restrictions with the execution mode. Refer CPU specific notes for details.
 */
void Arch_Counter_Reset(void);

/**
 * \brief Read the current cycle counter value
 *
 * \pre \ref Arch_Counter_Init must be called before this API.
 *
 * \note Some CPUs will have access restrictions with the execution mode. Refer CPU specific notes for details.
 *
 * \return Current cycle count
 */
uint32_t Arch_Counter_Read32(void);

/**
 * \brief Read the 64-bit current cycle counter value
 *
 * \pre \ref Arch_Counter_Init must be called before this API.
 *
 * \note Some CPUs may not support this. Refer CPU specific notes for details.
 *
 * \return Current cycle count
 */
uint64_t Arch_Counter_Read64(void);

/**
 * \brief Calculate the difference between two counter values
 *
 * This computes difference between two counter values, handling counter rollover.
 *
 * \param[in] startCycles     Start counter value
 * \param[in] endCycles       End counter value
 *
 * \return Difference between start and end counter values
 */
LOCAL_INLINE uint32_t Arch_Counter_CalcDiff32(uint32_t startCycles, uint32_t endCycles)
{
    uint32_t diffCycles = 0U;

    if (endCycles >= startCycles)
    {
        diffCycles = endCycles - startCycles;
    }
    else
    {
        /* Handle counter rollover */
        diffCycles = (0xFFFFFFFFU - startCycles) + endCycles + 1U;
    }

    return diffCycles;
}

/**
 * \brief Convert microseconds to CPU cycles
 *
 * This function converts a time value in microseconds to the equivalent number of
 * CPU cycles based on the CPU frequency value set in arch_cpu_cfg.h.
 *
 * \param[in] usec  Time value in microseconds
 *
 * \return Number of CPU cycles equivalent to the given microseconds.
 *         Returns 0 if ARCH_CPU_CFG_FREQ_HZ is not defined.
 */
LOCAL_INLINE uint32_t Arch_Counter_UsecToCycles(uint32_t usec)
{
    return (uint32_t)((uint64_t)ARCH_CPU_CFG_FREQ_HZ * usec / 1000000U);
}

/**
 * \brief Convert milliseconds to CPU cycles
 *
 * This function converts a time value in milliseconds to the equivalent number of
 * CPU cycles based on the CPU frequency value set in arch_cpu_cfg.h.
 *
 * \param[in] msec  Time value in milliseconds
 *
 * \return Number of CPU cycles equivalent to the given milliseconds.
 *         Returns 0 if ARCH_CPU_CFG_FREQ_HZ is not defined.
 */
LOCAL_INLINE uint32_t Arch_Counter_MsecToCycles(uint32_t msec)
{
    return (uint32_t)((uint64_t)ARCH_CPU_CFG_FREQ_HZ * msec / 1000U);
}

/**
 * \brief Convert CPU cycles to nanoseconds
 *
 * This function converts a cycle count to the equivalent time in nanoseconds
 * based on the CPU frequency value set in arch_cpu_cfg.h.
 *
 * \param[in] cycles  CPU cycle count
 *
 * \return Time in nanoseconds equivalent to the given number of CPU cycles.
 */
LOCAL_INLINE uint32_t Arch_Counter_CyclesToNsec(uint32_t cycles)
{
    return (uint32_t)((uint64_t)cycles * 1000000000U / ARCH_CPU_CFG_FREQ_HZ);
}

/**
 * \brief Convert CPU cycles to microseconds
 *
 * This function converts a cycle count to the equivalent time in microseconds
 * based on the CPU frequency value set in arch_cpu_cfg.h.
 *
 * \param[in] cycles  CPU cycle count
 *
 * \return Time in microseconds equivalent to the given number of CPU cycles.
 */
LOCAL_INLINE uint32_t Arch_Counter_CyclesToUsec(uint32_t cycles)
{
    return (uint32_t)((uint64_t)cycles * 1000000U / ARCH_CPU_CFG_FREQ_HZ);
}

/**
 * \brief Convert CPU cycles to milliseconds
 *
 * This function converts a cycle count to the equivalent time in milliseconds
 * based on the CPU frequency value set in arch_cpu_cfg.h.
 *
 * \param[in] cycles  CPU cycle count
 *
 * \return Time in milliseconds equivalent to the given number of CPU cycles.
 */
LOCAL_INLINE uint32_t Arch_Counter_CyclesToMsec(uint32_t cycles)
{
    return (uint32_t)((uint64_t)cycles * 1000U / ARCH_CPU_CFG_FREQ_HZ);
}

#ifdef __cplusplus
}
#endif

#endif /* ARCH_COUNTER_H */

/** @} */
