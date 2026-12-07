# Appendix A: Key Concepts and Terminology

## What is a Pulse Oximeter?

A pulse oximeter measures your blood oxygen saturation (SPO2) and heart rate (BPM). It does this by emitting two wavelengths of light from two LEDs: one red and one infrared (IR) and uses a photodetector to measure the amount of light reflected back by your tissue. 

Blood oxygen saturation is given as a percentage because it is defined as the ratio of oxyhemoglobin to the total hemoglobin concentration. In layman's terms, SPO2 is a percentage of how full your red blood cells are with oxygen.

## RTOS (Real-Time Operating System)

An RTOS (Real-Time Operating System) is an operating system designed for applications that require strict timing. Unlike operating systems like Windows and standard Linux, an RTOS prioritizes being predictable and meeting deadlines.

## QNX

QNX is a general-purpose RTOS owned by BlackBerry. It is popular in industries where safety and timing are critical such as in medical devices, automotive systems, etc. This is because there are specialized versions of QNX that are already pre-approved for safety standards, saving time and effort when building safety critical devices.   

## QNX Architecture
One of the most important concepts to understand about QNX is its microkernel architecture. A kernel is the core part of an operating system. In many operating systems, services such as networking, graphics, and file systems are all built directly into the kernel. This is called a monolithic kernel.

QNX takes a different approach by holding only the most essential functions inside the kernel. This is called a microkernel. Most services run as separate processes outside of it and communicate using message passing. 

If an application or service crashes, QNX's architecture allows it to be restarted without affecting the rest of the system. This is especially important in medical device that must continue functioning even when individual components fail.