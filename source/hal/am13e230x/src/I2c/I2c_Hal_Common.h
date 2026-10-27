
#ifndef I2C_HAL_COMMON
#define I2C_HAL_COMMON

#include <Std_Types.h>

#ifdef __cplusplus
extern "C" {
#endif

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
/*                 Public Definitions and Macros                              */
/* ========================================================================== */

sint32 I2c_Hal_ControllerTransferSetup(I2c_Hal_ControllerInstanceType*          controllerInstancePtr,
                                       const I2c_Hal_ControllerTransactionType* controllerTransactionPtr,
                                       I2c_Hal_TransactionStatusType* transferStatusPtr, bool isInterruptMode);

sint32 I2c_Hal_TargetTransferSetup(I2c_Hal_TargetInstanceType*          targetInstancePtr,
                                   const I2c_Hal_TargetTransactionType* targetTransactionPtr,
                                   I2c_Hal_TransactionStatusType* transferStatusPtr, bool isInterruptMode);
#ifdef __cplusplus
}
#endif

#endif /* I2C_HAL_COMMON */
