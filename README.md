# Smart Respiratory Monitoring using Deep Learning

## Project Overview

This project explores **real-time respiratory sound classification** using deep learning, with the goal of enabling **on-device health monitoring** through resource-constrained microcontrollers (MCUs). It demonstrates how embedded AI can process breathing sounds locally—without relying on cloud computation—offering faster and more private diagnostics.

## Purpose

The work serves as a **proof of concept** for deploying lightweight neural networks on MCUs to classify different breathing patterns in near real time (≈10 seconds delay). It aims to validate the feasibility of running audio classification tasks fully on-edge while maintaining acceptable accuracy and performance.

## Key Objectives

* **Model Development:** Train a deep learning model to classify breathing sounds, preserving both spatial and temporal features.
* **Model Optimization:** Compress and quantize the model for efficient inference on constrained hardware.
* **Deployment:** Integrate the optimized model into an embedded firmware environment for real-time inference.
* **Demonstration:** Achieve low-latency classification and live output via serial communication.

## Technical Stack

* **Deep Learning Frameworks:** TensorFlow / Keras
* **Embedded Toolchain:** STM32CubeIDE, X-Cube-AI
* **Programming Languages:** Python, C
* **Dataset:** Public Kaggle dataset for breathing disease detection
* **Hardware:** STM32 microcontroller, digital MEMS microphone

## Results Summary

After optimization and compression, the deployed model achieved:

* **Model size reduction:** from ~2.2 MB → ~785 kB
* **Compatibility:** successfully executed on STM32 MCU using X-Cube-AI
* **Latency:** inference within ~10 seconds per sample

## Future Scope

* Extend classification to additional health vitals such as heart rate, SpO₂, or body temperature.
* Integrate embedded AI into broader IoT and healthcare ecosystems.
* Explore predictive maintenance and local intelligence for industrial IoT applications.

## Conclusion

This project illustrates how **embedded AI** can merge the worlds of **IoT and deep learning**, paving the way for intelligent, autonomous, and privacy-preserving health devices. 

## Special Note:

All proprietary data and content associated with the company collaboration have been removed.
This repository uses a[ public Kaggle dataset](https://www.kaggle.com/datasets/vbookshelf/respiratory-sound-database) for breathing disease detection and demonstrates implementation on common STM32 boards for reference purposes.
