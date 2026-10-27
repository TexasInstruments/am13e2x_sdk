# TIDA-010997 Jerk Detection with Edge AI Studio Live Capture and Preview

## Overview

This example uses the BMI270 accelerometer onboard the TIDA-010997 to perform jerk detection.
The following modes are supported in Edge AI Studio:

- Live Capture: Streams accelerometer readings from the BMI270 sensor to build datasets for training and
testing the jerk detection model.

<img src="./images/capture.png" alt="Live Capture" width="75%">

- Live Preview: Runs the trained jerk detection model on the TIDA-010997, and streams the inference results
to the Edge AI Studio in real-time

<img src="./images/preview.png" alt="Live Preview" width="75%">

## Dependencies

- Edge AI Studio v1.6.0 or later
- TIDA-010997 Edge AI Sensor Boosterpack

## Note

This example follows the generic timeseries classification pattern. The inference itself runs on live data, however
the test vector for the model has been provided for reference and testing purposes.
