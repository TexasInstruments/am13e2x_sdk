# Fan Blade Anomaly Detection

## Introduction

AI-based fan blade anomaly detection, which enables early detection of faults such as imbalance, damage, and
obstructions. It uses an autoencoder model trained only on normal vibration data to detect deviations that indicate
potential faults - including fault types never seen during training.

## Dataset and Model Details

### Dataset

TI has created a fan blade vibration dataset collected using a 3-axis ADXL355 accelerometer. The dataset captures
both normal operation and various fault conditions.

| Parameter | Value |
|-----------|-------|
| **Sensor** | ADXL355 3-axis Accelerometer |
| **Sampling Rate** | 4 kHz |
| **Channels** | 3 (Vibration X, Y, Z axes) |
| **Samples per File** | 20,000 samples (~5 seconds of data) |
| **Total Files** | 287 files (100 Normal, 187 Anomaly) |

### Model Architecture

- Autoencoder model **AD_17k** with ~17,000 parameters. The encoder compresses the input vibration features into a
compact representation, and the decoder reconstructs the features. When presented with anomalous vibration data,
the reconstruction error is significantly higher than for normal data.
- Inference run on **Cortex M33 CPU**

### Input Features

The model takes 4D input (N,C,H,W)

- N (1): batch size which is restricted to 1
- C (3): channels which is 3 for vibration X, Y, Z axes
- H (64): features per channel (16 frequency bins x 4 concatenated frames)
- W (1): width of samples is restricted to 1 for timeseries applications

### Output

The model produces a reconstructed feature vector of the same shape as the input (1, 3, 64, 1). The reconstruction
error (MSE between input and output) is compared against a threshold to determine if anomaly is detected.

## Feature Extraction Configuration

The feature extraction pipeline uses FFT-based frequency analysis on 3-axis vibration data:

- **FE_FFT**: Performs Fast Fourier Transform (256-point)
- **FE_DC_REM**: Removes DC component
- **FE_BIN**: Groups frequencies into 16 bins
- **FE_BIN_NORMALIZE**: Normalizes bin values
- **FE_LOG**: Applies logarithmic scaling
- **FE_CONCAT**: Combines 4 frames for temporal context

The pipeline produces 16 features per frame x 4 frames = 64 features per channel. With 3 channels (X, Y, Z),
the total input is 192 features.
