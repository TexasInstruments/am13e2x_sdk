/**
 * \defgroup UART_SDL_AM13E230X UART SDL API
 * \ingroup SDL_AM13E230X
 *
 * @{
 */

#ifndef UART_SDL_H
#define UART_SDL_H

#include "Std_Types.h"
#include "Common_Sdl.h"
#include "dl_unicommuart.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/*                 Public Macros                                            */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */

/**
 * \brief Test configuration structure for the test
 */
typedef struct
{
    /** \brief Pointer to the peripheral instance */
    DL_UNICOMM_Inst_Regs *base;
} Uart_Sdl_LoopbackCfgType;

/**
 * \brief Executes the UART internal loopback test
 *
 * Relevant Mechanism: UART1
 *
 * Pre-conditions:
 *   * The peripheral is already powered on, enabled, and configured for
 *     normal use
 *   * This test will change the original UART configuration in order
 *     to run the test
 *
 * Post-conditions:
 *   * The user should re-initialize the peripheral for functional use.
 *
 * The UART internal loopback test enables the UART internal loopback
 * mode and transmits the predefined test data through the UART TX FIFO.
 *
 * The transmitted data is received through the UART RX FIFO. The received
 * data is stored in the receive buffer and compared with the transmitted
 * data to verify the correctness of UART transmission and reception.
 *
 */
Common_Sdl_StatusType Uart_Sdl_ExecuteLoopback(const Uart_Sdl_LoopbackCfgType *cfgPtr);

#ifdef __cplusplus
}
#endif

#endif /* UART_SDL_H */
/** @}*/
