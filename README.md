# Welcome to the QNX Workshop!


In this workshop, you will develop a simplified pulse oximeter monitoring system using QNX on a Raspberry Pi, inspired by the NELLCOR N-560, a commercial bedside pulse oximeter.

Patient monitoring systems must continuously collect and process physiological signals while generating timely alarms when abnormal conditions are detected.

## QNX

QNX is a general-purpose RTOS owned by BlackBerry. It is widely used in industries where reliability and predictable timing are critical, particularly in medical devices, industrial automation, and other safety-critical systems.

One advantage of QNX in the medical device industry is that specialized versions of QNX are pre-certified to functional safety standards, helping simplify the development and certification of safety-critical systems.


## RTOS (Real-Time Operating System)

An RTOS (Real-Time Operating System) is an operating system designed for applications that require strict timing. Unlike conventional operating systems such as Windows and standard Linux, an RTOS prioritizes being predictable and meeting deadlines.

RTOS is an umbrella term that covers a wide range of real-time operating systems, from lightweight systems for microcontrollers like Arduinos to systems for more powerful computing platforms, such as the Raspberry Pi (a single-board computer), which will be used in this workshop.

## Required Materials
- Raspberry Pi 4 and its power supply
- Monitor
- Micro-HDMI to HDMI/VGA cable
- Ethernet cable (if using a wired network connection)
- MAX30102 pulse oximeter sensor
- Assorted jumper wires

## Table of Contents

### Setting up QNX Development Environment
1. [Download QNX Sofware Development Platform (SDP) 8.0](workshop/download-qnx-sdp.md)
2. [Set Up Your Project](workshop/set-up-project.md)
