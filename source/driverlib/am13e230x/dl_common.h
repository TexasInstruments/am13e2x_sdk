
/*
 * Copyright (c) 2024, Texas Instruments Incorporated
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

/**
 * @defgroup DL_COMMON_AM13E230X  Driverlib common API
 * @ingroup DL_AM13E230X
 *
 * APIs used across multiple DriverLib modules
 *
 * @{
 */

#ifndef DL_COMMON_H
#define DL_COMMON_H

#include <soc.h>

#ifdef __cplusplus
extern "C" {
#endif

/** @brief STATUS OK  */

#define DL_STATUS_OK (0)

/** @brief STATUS FAIL  */

#define DL_STATUS_FAIL (1)

/** @brief Reads a register as uint32_t */
#define HWREG(x)  (*((volatile uint32_t *)(x)))
/** @brief Reads a register as uint16_t */
#define HWREGH(x) (*((volatile uint16_t *)(x)))
/** @brief Reads a register as uint8_t */
#define HWREGB(x) (*((volatile uint8_t *)(x)))

/** @brief Assertion macro. __error__ should be defined by application */
#define ASSERT(expr)                   \
    if (!(expr))                       \
    {                                  \
        __error__(__FILE__, __LINE__); \
    }

/** @brief RAMFUNC macro is added before a function to execute the
    function from RAM */
#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define RAMFUNC __attribute__((section(".TI.ramfunc"))) __attribute__((noinline))
#elif defined(__GNUC__)
#define RAMFUNC __attribute__((section(".TI.ramfunc"))) __attribute__((noinline))
#elif defined(__IAR_SYSTEMS_ICC__)
#define RAMFUNC __ramfunc __attribute__((noinline))
#elif defined(__ARMCC_VERSION)
#define RAMFUNC __attribute__((section(".TI.ramfunc"))) __attribute__((noinline))
#else
#error "Compiler not supported for this function"
#endif

/**
 *  @brief Error function that is called when an invalid argument is passed to an API
 *
 *  It is the application's responsibility to define the __error__ function.
 *  A weak definition of the function is available in dl_common.c file
 *
 *  @param[in] filename File Name
 *  @param[in] line     Line number
 *
 */
extern void __error__(const char *filename, uint32_t line);

/**
 * @brief   Writes value to specified register - retaining bits unaffected by mask.
 *
 * @param[in] reg     Pointer to the register overlay for the peripheral.
 * @param[in] val     Value to be written to the register.
 * @param[in] mask    Mask defines which bits will be altered.
 */
__STATIC_INLINE void DL_Common_updateReg(volatile uint32_t *reg, uint32_t val, uint32_t mask)
{
    uint32_t tmp;

    tmp  = *reg;
    tmp  = tmp & ~mask;
    *reg = tmp | (val & mask);
}

/**
 * @brief   Write a 32-bit value to a hardware register.
 *
 * @param[in] regPtr  Pointer to the register overlay for the peripheral.
 * @param[in] val     Unsigned 32-bit value to be written to the register.
 */
__STATIC_INLINE void DL_Common_regWr32(volatile uint32_t *regPtr, uint32_t val)
{
    *regPtr = val;
}

/**
 * @brief   Write a 16-bit value to a hardware register.
 *
 * @param[in] regPtr  Pointer to the register overlay for the peripheral.
 * @param[in] val     Unsigned 16-bit value to be written to the register.
 */
__STATIC_INLINE void DL_Common_regWr16(volatile uint16_t *regPtr, uint16_t val)
{
    *regPtr = val;
}

/**
 * @brief   Write a 8-bit value to a hardware register.
 *
 * @param[in] regPtr  Pointer to the register overlay for the peripheral.
 * @param[in] val     Unsigned 8-bit value to be written to the register.
 */
__STATIC_INLINE void DL_Common_regWr8(volatile uint8_t *regPtr, uint8_t val)
{
    *regPtr = val;
}

/**
 * @brief   Read a 32-bit value from a hardware register and returns the value.
 *
 * @param[in] regPtr     Pointer to the register overlay for the peripheral.
 *
 * @return  Unsigned 32-bit value read from the register.
 */
__STATIC_INLINE uint32_t DL_Common_regRd32(const volatile uint32_t *regPtr)
{
    uint32_t val = *regPtr;
    return (val);
}

/**
 * @brief   Read a 16-bit value from a hardware register and returns the value.
 *
 * @param[in] regPtr     Pointer to the register overlay for the peripheral.
 *
 * @return  Unsigned 16-bit value read from the register.
 */
__STATIC_INLINE uint16_t DL_Common_regRd16(const volatile uint16_t *regPtr)
{
    uint16_t val = *regPtr;
    return (val);
}

/**
 * @brief   Read a 8-bit value from a hardware register and returns the value.
 *
 * @param[in] regPtr     Pointer to the register overlay for the peripheral.
 *
 * @return  Unsigned 8-bit value read from the register.
 */
__STATIC_INLINE uint8_t DL_Common_regRd8(const volatile uint8_t *regPtr)
{
    uint8_t val = *regPtr;
    return (val);
}

/**
 * @brief   Write a 32-bit value to a hardware register at an offset.
 *
 * @param[in] regPtr     Pointer to the base register overlay for the peripheral.
 * @param[in] wordOffset Offset to be added to the register pointer (in terms of 32-bit words).
 * @param[in] val        Unsigned 32-bit value to be written to the register.
 */
__STATIC_INLINE void DL_Common_regWr32WithOffset(volatile uint32_t *regPtr, uint32_t wordOffset, uint32_t val)
{
    DL_Common_regWr32(regPtr + wordOffset, val);
}

/**
 * @brief   Write a 16-bit value to a hardware register at an offset.
 *
 * @param[in] regPtr         Pointer to the base register overlay for the peripheral.
 * @param[in] halfWordOffset Offset to be added to the register pointer (in terms of 16-bit words).
 * @param[in] val            Unsigned 16-bit value to be written to the register.
 */
__STATIC_INLINE void DL_Common_regWr16WithOffset(volatile uint16_t *regPtr, uint32_t halfWordOffset, uint16_t val)
{
    DL_Common_regWr16(regPtr + halfWordOffset, val);
}

/**
 * @brief   Write a 8-bit value to a hardware register at an offset.
 *
 * @param[in] regPtr     Pointer to the base register overlay for the peripheral.
 * @param[in] byteOffset Offset to be added to the register pointer (in terms of bytes).
 * @param[in] val        Unsigned 8-bit value to be written to the register.
 */
__STATIC_INLINE void DL_Common_regWr8WithOffset(volatile uint8_t *regPtr, uint32_t byteOffset, uint8_t val)
{
    DL_Common_regWr8(regPtr + byteOffset, val);
}

/**
 * @brief   Read a 32-bit value from a hardware register at an offset and returns the value.
 *
 * @param[in] regPtr     Pointer to the base register overlay for the peripheral.
 * @param[in] wordOffset Offset to be added to the register pointer (in terms of 32-bit words).
 *
 * @return  Unsigned 32-bit value read from the register.
 */
__STATIC_INLINE uint32_t DL_Common_regRd32WithOffset(const volatile uint32_t *regPtr, uint32_t wordOffset)
{
    return DL_Common_regRd32(regPtr + wordOffset);
}

/**
 * @brief   Read a 16-bit value from a hardware register at an offset and returns the value.
 *
 * @param[in] regPtr         Pointer to the base register overlay for the peripheral.
 * @param[in] halfWordOffset Offset to be added to the register pointer (in terms of 16-bit words).
 *
 * @return  Unsigned 16-bit value read from the register.
 */
__STATIC_INLINE uint16_t DL_Common_regRd16WithOffset(const volatile uint16_t *regPtr, uint32_t halfWordOffset)
{
    return DL_Common_regRd16(regPtr + halfWordOffset);
}

/**
 * @brief   Read a 8-bit value from a hardware register at an offset and returns the value.
 *
 * @param[in] regPtr     Pointer to the base register overlay for the peripheral.
 * @param[in] byteOffset Offset to be added to the register pointer (in terms of bytes).
 *
 * @return  Unsigned 8-bit value read from the register.
 */
__STATIC_INLINE uint8_t DL_Common_regRd8WithOffset(const volatile uint8_t *regPtr, uint32_t byteOffset)
{
    return DL_Common_regRd8(regPtr + byteOffset);
}

/**
 * @brief   Insert value to the specified field of the 32 bit register.
 *
 * This function reads a 32 bit register, modifies specific set of
 *           bits and writes back to the register.
 *
 * @param[in] regPtr  Pointer to the register overlay for the peripheral.
 * @param[in] val     Value to be written to the field.
 * @param[in] shift   Bit field shift from LSB.
 * @param[in] mask    Mask define which bits will be altered.
 */
__STATIC_INLINE void DL_Common_reg32FldInsert(volatile uint32_t *regPtr, uint32_t val, uint32_t shift, uint32_t mask)
{
    uint32_t regVal;

    regVal  = DL_Common_regRd32(regPtr);
    regVal &= ~mask;
    regVal |= (val << shift) & mask;
    DL_Common_regWr32(regPtr, regVal);
}

/**
 * @brief   Insert value to the specified field of the 16 bit register.
 *
 * This function reads a 16 bit register, modifies specific set of
 *           bits and writes back to the register.
 *
 * @param[in] regPtr  Pointer to the register overlay for the peripheral.
 * @param[in] val     Value to be written to the field.
 * @param[in] shift   Bit field shift from LSB.
 * @param[in] mask    Mask define which bits will be altered.
 */
__STATIC_INLINE void DL_Common_reg16FldInsert(volatile uint16_t *regPtr, uint16_t val, uint32_t shift, uint16_t mask)
{
    uint16_t regVal;

    regVal  = DL_Common_regRd16(regPtr);
    regVal &= ~mask;
    regVal |= (val << shift) & mask;
    DL_Common_regWr16(regPtr, regVal);
}

/**
 * @brief   Insert value to the specified field of the 8 bit register.
 *
 * This function reads a 8 bit register, modifies specific set of
 *           bits and writes back to the register.
 *
 * @param[in] regPtr  Pointer to the register overlay for the peripheral.
 * @param[in] val     Value to be written to the field.
 * @param[in] shift   Bit field shift from LSB.
 * @param[in] mask    Mask define which bits will be altered.
 */
__STATIC_INLINE void DL_Common_reg8FldInsert(volatile uint8_t *regPtr, uint8_t val, uint32_t shift, uint8_t mask)
{
    uint8_t regVal;

    regVal  = DL_Common_regRd8(regPtr);
    regVal &= ~mask;
    regVal |= (val << shift) & mask;
    DL_Common_regWr8(regPtr, regVal);
}

/**
 * @brief   Extract value from a specified field of the 32 bit register.
 *
 * This function reads a 32 bit register, masks specific set of bits
 *           and returns the bit field value.
 *
 * @param[in] regPtr  Pointer to the register overlay for the peripheral.
 * @param[in] shift   Bit field shift from LSB.
 * @param[in] mask    Mask define which bits will be altered.
 *
 * @return  Bit-field value (absolute value - shifted to LSB position).
 */
__STATIC_INLINE uint32_t DL_Common_reg32FldExtract(const volatile uint32_t *regPtr, uint32_t shift, uint32_t mask)
{
    uint32_t regVal = DL_Common_regRd32(regPtr);
    regVal          = (regVal & mask) >> shift;
    return (regVal);
}

/**
 * @brief   Extract value from a specified field of the 16 bit register.
 *
 * This function reads a 16 bit register, masks specific set of bits
 *           and returns the bit field value.
 *
 * @param[in] regPtr  Pointer to the register overlay for the peripheral.
 * @param[in] shift   Bit field shift from LSB.
 * @param[in] mask    Mask define which bits will be altered.
 *
 * @return  Bit-field value (absolute value - shifted to LSB position).
 */
__STATIC_INLINE uint16_t DL_Common_reg16FldExtract(const volatile uint16_t *regPtr, uint32_t shift, uint16_t mask)
{
    uint16_t regVal = DL_Common_regRd16(regPtr);
    regVal          = (regVal & mask) >> shift;
    return (regVal);
}

/**
 * @brief   Extract value from a specified field of the 8 bit register.
 *
 * This function reads a 8 bit register, masks specific set of bits
 *           and returns the bit field value.
 *
 * @param[in] regPtr  Pointer to the register overlay for the peripheral.
 * @param[in] shift   Bit field shift from LSB.
 * @param[in] mask    Mask define which bits will be altered.
 *
 * @return  Bit-field value (absolute value - shifted to LSB position).
 */
__STATIC_INLINE uint8_t DL_Common_reg8FldExtract(const volatile uint8_t *regPtr, uint32_t shift, uint8_t mask)
{
    uint8_t regVal = DL_Common_regRd8(regPtr);
    regVal         = (regVal & mask) >> shift;
    return (regVal);
}

/**
 * @brief   Insert value to the specified field of a 32 bit register at an offset.
 *
 * This function reads a 32 bit register at the given offset, modifies specific
 *           set of bits and writes back to the register.
 *
 * @param[in] regPtr     Pointer to the base register overlay for the peripheral.
 * @param[in] wordOffset Offset to be added to the register pointer (in terms of 32-bit words).
 * @param[in] val        Value to be written to the field.
 * @param[in] shift      Bit field shift from LSB.
 * @param[in] mask       Mask define which bits will be altered.
 */
__STATIC_INLINE void DL_Common_reg32FldInsertWithOffset(volatile uint32_t *regPtr, uint32_t wordOffset, uint32_t val,
                                                        uint32_t shift, uint32_t mask)
{
    uint32_t regVal;

    regVal  = DL_Common_regRd32WithOffset(regPtr, wordOffset);
    regVal &= ~mask;
    regVal |= (val << shift) & mask;
    DL_Common_regWr32WithOffset(regPtr, wordOffset, regVal);
}

/**
 * @brief   Insert value to the specified field of a 16 bit register at an offset.
 *
 * This function reads a 16 bit register at the given offset, modifies specific
 *           set of bits and writes back to the register.
 *
 * @param[in] regPtr         Pointer to the base register overlay for the peripheral.
 * @param[in] halfWordOffset Offset to be added to the register pointer (in terms of 16-bit words).
 * @param[in] val            Value to be written to the field.
 * @param[in] shift          Bit field shift from LSB.
 * @param[in] mask           Mask define which bits will be altered.
 */
__STATIC_INLINE void DL_Common_reg16FldInsertWithOffset(volatile uint16_t *regPtr, uint32_t halfWordOffset,
                                                        uint16_t val, uint32_t shift, uint16_t mask)
{
    uint16_t regVal;

    regVal  = DL_Common_regRd16WithOffset(regPtr, halfWordOffset);
    regVal &= ~mask;
    regVal |= (val << shift) & mask;
    DL_Common_regWr16WithOffset(regPtr, halfWordOffset, regVal);
}

/**
 * @brief   Insert value to the specified field of an 8 bit register at an offset.
 *
 * This function reads an 8 bit register at the given offset, modifies specific
 *           set of bits and writes back to the register.
 *
 * @param[in] regPtr     Pointer to the base register overlay for the peripheral.
 * @param[in] byteOffset Offset to be added to the register pointer (in terms of bytes).
 * @param[in] val        Value to be written to the field.
 * @param[in] shift      Bit field shift from LSB.
 * @param[in] mask       Mask define which bits will be altered.
 */
__STATIC_INLINE void DL_Common_reg8FldInsertWithOffset(volatile uint8_t *regPtr, uint32_t byteOffset, uint8_t val,
                                                       uint32_t shift, uint8_t mask)
{
    uint8_t regVal;

    regVal  = DL_Common_regRd8WithOffset(regPtr, byteOffset);
    regVal &= ~mask;
    regVal |= (val << shift) & mask;
    DL_Common_regWr8WithOffset(regPtr, byteOffset, regVal);
}

/**
 * @brief   Extract value from a specified field of a 32 bit register at an offset.
 *
 * This function reads a 32 bit register at the given offset, masks specific
 *           set of bits and returns the bit field value.
 *
 * @param[in] regPtr     Pointer to the base register overlay for the peripheral.
 * @param[in] wordOffset Offset to be added to the register pointer (in terms of 32-bit words).
 * @param[in] shift      Bit field shift from LSB.
 * @param[in] mask       Mask define which bits will be extracted.
 *
 * @return  Bit-field value (absolute value - shifted to LSB position).
 */
__STATIC_INLINE uint32_t DL_Common_reg32FldExtractWithOffset(const volatile uint32_t *regPtr, uint32_t wordOffset,
                                                             uint32_t shift, uint32_t mask)
{
    uint32_t regVal = DL_Common_regRd32WithOffset(regPtr, wordOffset);
    regVal          = (regVal & mask) >> shift;
    return (regVal);
}

/**
 * @brief   Extract value from a specified field of a 16 bit register at an offset.
 *
 * This function reads a 16 bit register at the given offset, masks specific
 *           set of bits and returns the bit field value.
 *
 * @param[in] regPtr         Pointer to the base register overlay for the peripheral.
 * @param[in] halfWordOffset Offset to be added to the register pointer (in terms of 16-bit words).
 * @param[in] shift          Bit field shift from LSB.
 * @param[in] mask           Mask define which bits will be extracted.
 *
 * @return  Bit-field value (absolute value - shifted to LSB position).
 */
__STATIC_INLINE uint16_t DL_Common_reg16FldExtractWithOffset(const volatile uint16_t *regPtr, uint32_t halfWordOffset,
                                                             uint32_t shift, uint16_t mask)
{
    uint16_t regVal = DL_Common_regRd16WithOffset(regPtr, halfWordOffset);
    regVal          = (regVal & mask) >> shift;
    return (regVal);
}

/**
 * @brief   Extract value from a specified field of an 8 bit register at an offset.
 *
 * This function reads an 8 bit register at the given offset, masks specific
 *           set of bits and returns the bit field value.
 *
 * @param[in] regPtr     Pointer to the base register overlay for the peripheral.
 * @param[in] byteOffset Offset to be added to the register pointer (in terms of bytes).
 * @param[in] shift      Bit field shift from LSB.
 * @param[in] mask       Mask define which bits will be extracted.
 *
 * @return  Bit-field value (absolute value - shifted to LSB position).
 */
__STATIC_INLINE uint8_t DL_Common_reg8FldExtractWithOffset(const volatile uint8_t *regPtr, uint32_t byteOffset,
                                                           uint32_t shift, uint8_t mask)
{
    uint8_t regVal = DL_Common_regRd8WithOffset(regPtr, byteOffset);
    regVal         = (regVal & mask) >> shift;
    return (regVal);
}

/**
 * @brief   Set the bits specified by the mask for a 32 bit register.
 *
 * This function reads a 32 bit register, sets the specified set of
 *           bits and writes back to the register.
 *
 * @param[in] regPtr  Pointer to the register overlay for the peripheral.
 * @param[in] mask    Mask define which bits will be set.
 */
__STATIC_INLINE void DL_Common_reg32SetBits(volatile uint32_t *regPtr, uint32_t mask)
{
    uint32_t regVal;

    regVal  = DL_Common_regRd32(regPtr);
    regVal |= mask;
    DL_Common_regWr32(regPtr, regVal);
}

/**
 * @brief   Set the bits specified by the mask for a 16 bit register.
 *
 * This function reads a 16 bit register, sets the specified set of
 *           bits and writes back to the register.
 *
 * @param[in] regPtr  Pointer to the register overlay for the peripheral.
 * @param[in] mask    Mask define which bits will be set.
 */
__STATIC_INLINE void DL_Common_reg16SetBits(volatile uint16_t *regPtr, uint16_t mask)
{
    uint16_t regVal;

    regVal  = DL_Common_regRd16(regPtr);
    regVal |= mask;
    DL_Common_regWr16(regPtr, regVal);
}

/**
 * @brief   Set the bits specified by the mask for a 8 bit register.
 *
 * This function reads a 8 bit register, sets the specified set of
 *           bits and writes back to the register.
 *
 * @param[in] regPtr  Pointer to the register overlay for the peripheral.
 * @param[in] mask    Mask define which bits will be set.
 */
__STATIC_INLINE void DL_Common_reg8SetBits(volatile uint8_t *regPtr, uint8_t mask)
{
    uint8_t regVal;

    regVal  = DL_Common_regRd8(regPtr);
    regVal |= mask;
    DL_Common_regWr8(regPtr, regVal);
}

/**
 * @brief   Clear the bits specified by the mask for a 32 bit register.
 *
 * This function reads a 32 bit register, clears the specified set of
 *           bits and writes back to the register.
 *
 * @param[in] regPtr  Pointer to the register overlay for the peripheral.
 * @param[in] mask    Mask define which bits will be cleared.
 */
__STATIC_INLINE void DL_Common_reg32ClearBits(volatile uint32_t *regPtr, uint32_t mask)
{
    uint32_t regVal;

    regVal  = DL_Common_regRd32(regPtr);
    regVal &= ~mask;
    DL_Common_regWr32(regPtr, regVal);
}

/**
 * @brief   Clear the bits specified by the mask for a 16 bit register.
 *
 * This function reads a 16 bit register, clears the specified set of
 *           bits and writes back to the register.
 *
 * @param[in] regPtr  Pointer to the register overlay for the peripheral.
 * @param[in] mask    Mask define which bits will be cleared.
 */
__STATIC_INLINE void DL_Common_reg16ClearBits(volatile uint16_t *regPtr, uint16_t mask)
{
    uint16_t regVal;

    regVal  = DL_Common_regRd16(regPtr);
    regVal &= ~mask;
    DL_Common_regWr16(regPtr, regVal);
}

/**
 * @brief   Clear the bits specified by the mask for a 8 bit register.
 *
 * This function reads a 8 bit register, clears the specified set of
 *           bits and writes back to the register.
 *
 * @param[in] regPtr  Pointer to the register overlay for the peripheral.
 * @param[in] mask    Mask define which bits will be cleared.
 */
__STATIC_INLINE void DL_Common_reg8ClearBits(volatile uint8_t *regPtr, uint8_t mask)
{
    uint8_t regVal;

    regVal  = DL_Common_regRd8(regPtr);
    regVal &= ~mask;
    DL_Common_regWr8(regPtr, regVal);
}

/**
 * @brief   Set the bits specified by the mask for a 32 bit register at an offset.
 *
 * This function reads a 32 bit register at the given offset, sets the specified
 *           set of bits and writes back to the register.
 *
 * @param[in] regPtr     Pointer to the base register overlay for the peripheral.
 * @param[in] wordOffset Offset to be added to the register pointer (in terms of 32-bit words).
 * @param[in] mask       Mask define which bits will be set.
 */
__STATIC_INLINE void DL_Common_reg32SetBitsWithOffset(volatile uint32_t *regPtr, uint32_t wordOffset, uint32_t mask)
{
    uint32_t regVal;

    regVal  = DL_Common_regRd32WithOffset(regPtr, wordOffset);
    regVal |= mask;
    DL_Common_regWr32WithOffset(regPtr, wordOffset, regVal);
}

/**
 * @brief   Set the bits specified by the mask for a 16 bit register at an offset.
 *
 * This function reads a 16 bit register at the given offset, sets the specified
 *           set of bits and writes back to the register.
 *
 * @param[in] regPtr         Pointer to the base register overlay for the peripheral.
 * @param[in] halfWordOffset Offset to be added to the register pointer (in terms of 16-bit words).
 * @param[in] mask           Mask define which bits will be set.
 */
__STATIC_INLINE void DL_Common_reg16SetBitsWithOffset(volatile uint16_t *regPtr, uint32_t halfWordOffset, uint16_t mask)
{
    uint16_t regVal;

    regVal  = DL_Common_regRd16WithOffset(regPtr, halfWordOffset);
    regVal |= mask;
    DL_Common_regWr16WithOffset(regPtr, halfWordOffset, regVal);
}

/**
 * @brief   Set the bits specified by the mask for a 8 bit register at an offset.
 *
 * This function reads an 8 bit register at the given offset, sets the specified
 *           set of bits and writes back to the register.
 *
 * @param[in] regPtr     Pointer to the base register overlay for the peripheral.
 * @param[in] byteOffset Offset to be added to the register pointer (in terms of bytes).
 * @param[in] mask       Mask define which bits will be set.
 */
__STATIC_INLINE void DL_Common_reg8SetBitsWithOffset(volatile uint8_t *regPtr, uint32_t byteOffset, uint8_t mask)
{
    uint8_t regVal;

    regVal  = DL_Common_regRd8WithOffset(regPtr, byteOffset);
    regVal |= mask;
    DL_Common_regWr8WithOffset(regPtr, byteOffset, regVal);
}

/**
 * @brief   Clear the bits specified by the mask for a 32 bit register at an offset.
 *
 * This function reads a 32 bit register at the given offset, clears the specified
 *           set of bits and writes back to the register.
 *
 * @param[in] regPtr     Pointer to the base register overlay for the peripheral.
 * @param[in] wordOffset Offset to be added to the register pointer (in terms of 32-bit words).
 * @param[in] mask       Mask define which bits will be cleared.
 */
__STATIC_INLINE void DL_Common_reg32ClearBitsWithOffset(volatile uint32_t *regPtr, uint32_t wordOffset, uint32_t mask)
{
    uint32_t regVal;

    regVal  = DL_Common_regRd32WithOffset(regPtr, wordOffset);
    regVal &= ~mask;
    DL_Common_regWr32WithOffset(regPtr, wordOffset, regVal);
}

/**
 * @brief   Clear the bits specified by the mask for a 16 bit register at an offset.
 *
 * This function reads a 16 bit register at the given offset, clears the specified
 *           set of bits and writes back to the register.
 *
 * @param[in] regPtr         Pointer to the base register overlay for the peripheral.
 * @param[in] halfWordOffset Offset to be added to the register pointer (in terms of 16-bit words).
 * @param[in] mask           Mask define which bits will be cleared.
 */
__STATIC_INLINE void DL_Common_reg16ClearBitsWithOffset(volatile uint16_t *regPtr, uint32_t halfWordOffset,
                                                        uint16_t mask)
{
    uint16_t regVal;

    regVal  = DL_Common_regRd16WithOffset(regPtr, halfWordOffset);
    regVal &= ~mask;
    DL_Common_regWr16WithOffset(regPtr, halfWordOffset, regVal);
}

/**
 * @brief   Clear the bits specified by the mask for a 8 bit register at an offset.
 *
 * This function reads an 8 bit register at the given offset, clears the specified
 *           set of bits and writes back to the register.
 *
 * @param[in] regPtr     Pointer to the base register overlay for the peripheral.
 * @param[in] byteOffset Offset to be added to the register pointer (in terms of bytes).
 * @param[in] mask       Mask define which bits will be cleared.
 */
__STATIC_INLINE void DL_Common_reg8ClearBitsWithOffset(volatile uint8_t *regPtr, uint32_t byteOffset, uint8_t mask)
{
    uint8_t regVal;

    regVal  = DL_Common_regRd8WithOffset(regPtr, byteOffset);
    regVal &= ~mask;
    DL_Common_regWr8WithOffset(regPtr, byteOffset, regVal);
}

/**
 * @brief   Check if a specific bit is set in a 32 bit register.
 *
 * This function reads a 32 bit register and returns true if the bit at
 * the specified position is set, false otherwise.
 *
 * @param[in] regPtr      Pointer to the register overlay for the peripheral.
 * @param[in] bitPosition Bit position to check (0-31).
 *
 * @return  true if the bit is set, false otherwise.
 */
__STATIC_INLINE bool DL_Common_reg32CheckBit(const volatile uint32_t *regPtr, uint8_t bitPosition)
{
    uint32_t regVal = DL_Common_regRd32(regPtr);
    return ((regVal & (((uint32_t)0x1U) << bitPosition)) != 0U) ? true : false;
}

/**
 * @brief   Check if a specific bit is set in a 16 bit register.
 *
 * This function reads a 16 bit register and returns true if the bit at
 * the specified position is set, false otherwise.
 *
 * @param[in] regPtr      Pointer to the register overlay for the peripheral.
 * @param[in] bitPosition Bit position to check (0-15).
 *
 * @return  true if the bit is set, false otherwise.
 */
__STATIC_INLINE bool DL_Common_reg16CheckBit(const volatile uint16_t *regPtr, uint8_t bitPosition)
{
    uint16_t regVal = DL_Common_regRd16(regPtr);
    return ((regVal & (((uint16_t)0x1U) << bitPosition)) != 0U) ? true : false;
}

/**
 * @brief   Check if a specific bit is set in an 8 bit register.
 *
 * This function reads an 8 bit register and returns true if the bit at
 * the specified position is set, false otherwise.
 *
 * @param[in] regPtr      Pointer to the register overlay for the peripheral.
 * @param[in] bitPosition Bit position to check (0-7).
 *
 * @return  true if the bit is set, false otherwise.
 */
__STATIC_INLINE bool DL_Common_reg8CheckBit(const volatile uint8_t *regPtr, uint8_t bitPosition)
{
    uint8_t regVal = DL_Common_regRd8(regPtr);
    return ((regVal & (((uint8_t)0x1U) << bitPosition)) != 0U) ? true : false;
}

/**
 * @brief   Check if a specific bit is set in a 32 bit register at an offset.
 *
 * This function reads a 32 bit register at the given offset and returns true if the bit at
 * the specified position is set, false otherwise.
 *
 * @param[in] regPtr      Pointer to the base register overlay for the peripheral.
 * @param[in] wordOffset  Offset to be added to the register pointer (in terms of 32-bit words).
 * @param[in] bitPosition Bit position to check (0-31).
 *
 * @return  true if the bit is set, false otherwise.
 */
__STATIC_INLINE bool DL_Common_reg32CheckBitWithOffset(const volatile uint32_t *regPtr, uint32_t wordOffset,
                                                       uint8_t bitPosition)
{
    uint32_t regVal = DL_Common_regRd32WithOffset(regPtr, wordOffset);
    return ((regVal & (((uint32_t)0x1U) << bitPosition)) != 0U) ? true : false;
}

/**
 * @brief   Check if a specific bit is set in a 16 bit register at an offset.
 *
 * This function reads a 16 bit register at the given offset and returns true if the bit at
 * the specified position is set, false otherwise.
 *
 * @param[in] regPtr         Pointer to the base register overlay for the peripheral.
 * @param[in] halfWordOffset Offset to be added to the register pointer (in terms of 16-bit words).
 * @param[in] bitPosition    Bit position to check (0-15).
 *
 * @return  true if the bit is set, false otherwise.
 */
__STATIC_INLINE bool DL_Common_reg16CheckBitWithOffset(const volatile uint16_t *regPtr, uint32_t halfWordOffset,
                                                       uint8_t bitPosition)
{
    uint16_t regVal = DL_Common_regRd16WithOffset(regPtr, halfWordOffset);
    return ((regVal & (((uint16_t)0x1U) << bitPosition)) != 0U) ? true : false;
}

/**
 * @brief   Check if a specific bit is set in an 8 bit register at an offset.
 *
 * This function reads an 8 bit register at the given offset and returns true if the bit at
 * the specified position is set, false otherwise.
 *
 * @param[in] regPtr     Pointer to the base register overlay for the peripheral.
 * @param[in] byteOffset Offset to be added to the register pointer (in terms of bytes).
 * @param[in] bitPosition Bit position to check (0-7).
 *
 * @return  true if the bit is set, false otherwise.
 */
__STATIC_INLINE bool DL_Common_reg8CheckBitWithOffset(const volatile uint8_t *regPtr, uint32_t byteOffset,
                                                      uint8_t bitPosition)
{
    uint8_t regVal = DL_Common_regRd8WithOffset(regPtr, byteOffset);
    return ((regVal & (((uint8_t)0x1U) << bitPosition)) != 0U) ? true : false;
}

/**
 * @brief   Consumes the number of CPU cycles specified.
 *
 * @param[in] cycles  Floor number of cycles to delay.
 *                    Specifying zero will result in the maximum
 *                    possible delay. Note that guarantees at least
 *                    this number of cycles will be delayed,
 *                    not that exactly this number of cycles will be
 *                    delayed. If a more precise number of cycle delay value
 *                    is needed, GPTimer is recommended.
 *
 *                    Typical variance from this function is 10 cycles or
 *                    less assuming that the function is located in flash and
 *                    that caching is enabled. Disabling caching may result in
 *                    wait-states when fetching from flash.
 *                    Other variance occurs due:
 *                      - Amount of register stacking/unstacking around API entry/exit
 *                      - Value of cycles relative to 4-cycle loop counter
 *                      - Placement of code on a 2- or 4-byte aligned boundary
 */
void DL_Common_delayCycles(uint32_t cycles);

#ifdef __cplusplus
}
#endif

#endif /* DL_COMMON_H */
/** @}*/

/**
 * @defgroup DL_AM13E230X  Driverlib (AM13E230X) APIs
 */
