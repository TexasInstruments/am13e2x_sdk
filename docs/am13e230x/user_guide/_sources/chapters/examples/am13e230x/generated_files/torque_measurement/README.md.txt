# Torque Measurement

## Introduction

AI-based prediction of rotor torque in Permanent Magnet Synchronous Motors (PMSM), which enables a substantial
reduction in the hardware sensors required for motor control.

## Dataset and Model Details

### Dataset

The dataset contains sensor measurements collected from a PMSM running on a controlled test bench. The
measurements were collected by the LEA department at Paderborn University at 2 Hz sampling rate.

| Parameter | Description |
|-------------|-------------|
| **i_d** | Current d-component (active) |
| **i_q** | Current q-component (reactive) |
| **u_d** | Voltage d-component (active) |
| **u_q** | Voltage q-component (reactive) |
| **motor_speed** | Motor speed |
| **ambient** | Ambient temperature |
| **torque** | Torque induced by current (target) |

### Model Architecture

- Regression model **REGR_10k** contains approximately 10,000 parameters with three convolutional layers (each
  with BatchNorm and ReLU) followed by two linear layers.
- Inference run on **Cortex M33 CPU**

### Input Features

The model takes 4D input (N,C,H,W):

- N (1): batch size which is restricted to 1
- C (10): channels for multiple parameters
- H (128): samples of timeseries data
- W (1): width of samples is restricted to 1 for timeseries applications

### Output Classes

This model produces a 1D output representing the continuous value of torque.

## Feature Extraction Configuration

For this torque measurement system, no FFT or frequency-domain feature extraction is applied. The model uses
normalization to convert floating point input into fixed point for efficient inference.

- **SKIP_NORMALIZE**: Converts floating point input into fixed point input for the AI model
