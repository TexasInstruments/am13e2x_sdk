/*
Copyright 2018 Embedded Microprocessor Benchmark Consortium (EEMBC)

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.

Original Author: Shay Gal-on
*/

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

#include "coremark.h"
#include "core_portme.h"

/* SDK includes */
#include "arch_counter.h"
#include "app_cfg.h"

#if (MEM_METHOD == MEM_MALLOC)
/* Function: portable_malloc
    Provide malloc() functionality in a platform specific way.
*/
void *portable_malloc(size_t size)
{
    return malloc(size);
}
/* Function: portable_free
    Provide free() functionality in a platform specific way.
*/
void portable_free(void *p)
{
    free(p);
}
#else
void *portable_malloc(size_t size)
{
    return NULL;
}
void portable_free(void *p)
{
    p = NULL;

    (void)p;
}
#endif

#if VALIDATION_RUN
volatile ee_s32 seed1_volatile = 0x3415;
volatile ee_s32 seed2_volatile = 0x3415;
volatile ee_s32 seed3_volatile = 0x66;
#endif

#if PERFORMANCE_RUN
volatile ee_s32 seed1_volatile = 0x0;
volatile ee_s32 seed2_volatile = 0x0;
volatile ee_s32 seed3_volatile = 0x66;
#endif

#if PROFILE_RUN
volatile ee_s32 seed1_volatile = 0x8;
volatile ee_s32 seed2_volatile = 0x8;
volatile ee_s32 seed3_volatile = 0x8;
#endif

volatile ee_s32 seed4_volatile = ITERATIONS;
volatile ee_s32 seed5_volatile = 0;

/* Porting: Timing functions
    Use the SDK DWT cycle counter (Arch_Counter) for high-resolution timing.
    Arch_Counter_Read32() returns the current 32-bit CPU cycle count.
    CLOCKS_PER_SEC must match the actual CPU clock frequency (see core_portme.h).
*/

#define GETMYTIME(_t)              (*_t = (CORETIMETYPE)Arch_Counter_Read32())
#define MYTIMEDIFF(fin, ini)       Arch_Counter_CalcDiff32(ini, fin)
#define TIMER_RES_DIVIDER          1
#define SAMPLE_TIME_IMPLEMENTATION 1
#define EE_TICKS_PER_SEC           (CLOCKS_PER_SEC / TIMER_RES_DIVIDER)

/** Define Host specific (POSIX), or target specific global time variables. */
static CORETIMETYPE start_time_val, stop_time_val;

/* Function : start_time
    This function will be called right before starting the timed portion of
    the benchmark.
*/
void start_time(void)
{
    GETMYTIME(&start_time_val);
}

/* Function : stop_time
    This function will be called right after ending the timed portion of the
    benchmark.
*/
void stop_time(void)
{
    GETMYTIME(&stop_time_val);
}

/* Function : get_time
    Return an abstract "ticks" number that signifies time on the system.
    Returns CPU cycle count difference between stop and start.
*/
CORE_TICKS get_time(void)
{
    CORE_TICKS elapsed = (CORE_TICKS)(MYTIMEDIFF(stop_time_val, start_time_val));
    return elapsed;
}

/* Function : time_in_secs
    Convert the value returned by get_time to seconds.
    Divides the cycle count by the CPU clock frequency.
*/
secs_ret time_in_secs(CORE_TICKS ticks)
{
    secs_ret retval = ((secs_ret)ticks) / (secs_ret)EE_TICKS_PER_SEC;
    return retval;
}

ee_u32 default_num_contexts = 1;

/* Function : portable_init
    Target specific initialization code.
    Configures the PLL to 200 MHz and flash wait states, then initializes
    the device (interrupts, DWT counter, DMA, FPU, UART).
*/
void portable_init(core_portable *p, int *argc, char *argv[])
{
    App_Init();

    if (sizeof(ee_ptr_int) != sizeof(ee_u8 *))
    {
        ee_printf(
            "ERROR! Please define ee_ptr_int to a type that holds a "
            "pointer!\n");
    }
    if (sizeof(ee_u32) != 4)
    {
        ee_printf("ERROR! Please define ee_u32 to a 32b unsigned type!\n");
    }
    p->portable_id = 1;
}

/* Function : portable_fini
    Target specific final code.
*/
void portable_fini(core_portable *p)
{
    p->portable_id = 0;
}
