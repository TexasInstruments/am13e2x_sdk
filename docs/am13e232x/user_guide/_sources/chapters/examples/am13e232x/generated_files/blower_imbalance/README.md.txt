# Blower Imbalance Detection

## Introduction

Blower imbalance detection is a classification problem, where the goal is to identify whether the fans of a
running motor have any imbalance in rotation or not. This example uses current readings to perform the
classification, instead of relying on additional sensors.

## Dataset and Model Details

### Dataset

TI has created a specialized blower imbalance dataset containing AC current measurements.

| Parameter | Value |
|-----------|-------|
| **Sensor** | Current Meter |
| **Channels** | 3 (AC Current - 3 phases) |
| **Sampling Rates** | 20 Hz, 30 Hz, 50 Hz, 60 Hz (variable) |
| **Samples per File** | Variable: 36,000 - 90,000 samples |
| **Total Files** | 123 files (69 normal, 54 fault) |

### Model Architecture

- Lightweight classification model **CLS_1k_NPU** - ~ 1,000 parameters and follows a streamlined architecture
  consisting of four convolutional layers (each enhanced with BatchNorm and ReLU activation functions)
  followed by a single linear layer.
- Inference run on **TinyEngine NPU**

### Input Features

The model takes 4D input (N,C,H,W)

- N (1): batch size which is restricted to 1
- C (3): channels which is 3 for 3-phase AC current
- H (128): samples of timeseries AC current which is 128 in this example
- W (1): width of samples is restricted to 1 for timeseries applications

### Output Classes

- Class 0 - Normal Operation
- Class 1 - Blower Imbalance

## Feature Extraction Configuration

The feature extraction pipeline uses FFT-based frequency analysis:

- **FE_FFT**: Performs Fast Fourier Transform (256-point)
- **FE_DC_REM**: Removes DC component
- **FE_BIN**: Groups frequencies into 16 bins (bin size 8)
- **FE_BIN_NORMALIZE**: Normalizes bin values
- **FE_LOG**: Applies logarithmic scaling
- **FE_CONCAT**: Combines 8 frames for temporal context

The pipeline processes 256-sample frames per channel, producing 16 features per frame, concatenated across 8 frames
for 128 total features per channel.
