# CMSIS-DSP FFT Example

## Overview

This example demonstrates the use of ARM CMSIS-DSP library functions to perform Fast Fourier Transform (FFT)
analysis on a signal. The FFT is one of the most important algorithms in digital signal processing, used for:

- Frequency spectrum analysis
- Audio signal processing
- Vibration analysis
- Communications systems
- Image processing
- Condition monitoring

## What the Example Does

The example:

1. Initializes a Complex FFT (CFFT) instance
2. Processes a test signal containing a sinusoid with white noise
3. Performs FFT to convert the time-domain signal to frequency domain
4. Calculates the magnitude of each frequency bin
5. Identifies the frequency bin with maximum energy
6. Validates that the maximum energy occurs at the expected frequency bin
7. Reports SUCCESS or FAILURE based on the result

## Usage Notes

### Customization

You can modify the example to:

- Change FFT size (supported sizes: 16, 32, 64, 128, 256, 512, 1024, 2048, 4096)
- Use different test signals (modify <code>testInput_f32_10khz</code> array)
- Perform inverse FFT by setting <code>ifftFlag = 1</code>
- Disable bit reversal by setting <code>doBitReverse = 0</code> (output in bit-reversed order)
- Process real-valued signals using RFFT functions instead

## External Connections

None required. This is a software-only computational example.
