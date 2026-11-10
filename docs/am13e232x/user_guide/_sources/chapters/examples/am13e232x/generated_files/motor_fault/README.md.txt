# Motor Fault Detection

## Introduction

AI-based motor fault detection system, which enables early hazard detection by performing real-time mechanical
motor fault classification.

## Dataset and Model Details

### Dataset

TI has created a specialized motor fault dataset containing vibrational measurements. The dataset is divided into
six classes representing different bearing conditions.

| Parameter | Value |
|-----------|-------|
| **Sensor** | 3-axis accelerometer (X, Y, Z axes) |
| **Sampling Rates** | Variable: 10 Hz, 20 Hz, 30 Hz, 40 Hz |
| **Channels** | 3 |
| **Samples per File** | Variable: 24,000 - 144,000 samples |
| **Total Files** | 216 files (36 files in each of the 6 classes) |

### Model Architecture

- Lightweight classification model **CLS_1k_NPU** has ~1,000 parameters and follows a streamlined architecture
  consisting of four convolutional layers (each enhanced with BatchNorm and ReLU activation functions) followed
  by a single linear layer.
- Inference run on **TinyEngine NPU**

### Input Features

The model takes 4D input (N,C,H,W):

- N (1): batch size which is restricted to 1
- C (3): channels which is 3 for 3-axis vibration data
- H (128): samples of timeseries vibrations which is 128 in this example
- W (1): width of samples is restricted to 1 for timeseries applications

### Output Classes

- Class 0: Bearing Normal
- Class 1: Bearing Contaminated
- Class 2: Bearing Erosion
- Class 3: Bearing Flaking
- Class 4: Bearing No Lubrication
- Class 5: Bearing Localized Fault

## Feature Extraction Configuration

The feature extraction pipeline uses FFT to identify frequencies, followed by binning and logarithmic scaling.

- **FE_FFT**: Performs Fast Fourier Transform, converting time-domain signal into frequency components
- **FE_DC_REM**: Removes the DC component from Fourier transform
- **FE_BIN**: Groups frequencies into bins (size 8), reducing dimensionality
- **FE_BIN_NORMALIZE**: Normalizes the bin values
- **FE_LOG**: Applies logarithmic scaling to compress dynamic range
- **FE_CONCAT**: Combines outputs from 8 frames for temporal context
