# Some Background
## What is a Pulse Oximeter?

A pulse oximeter measures your blood oxygen saturation (SPO2) and heart rate (BPM). It does this using a photodetector after emitting two wavelengths of light from two LEDs: one red and one infrared (IR) alongside a photodetector to measure the amount of light reflected back by your tissue. 

Traditional pulse oximeters like the Nellcor N-560 uses a finger probe that contains these LEDs and a photodetector. For this workshop, we will be using the the MAX30102, a sensor that combines pulse oximetry (measuring the oxygen level of blood) and heart rate monitoring in one sensor.

## RTOS (Real-Time Operating System)

An RTOS (Real-Time Operating System) is an operating system designed for applications that require strict timing. Unlike conventional operating systems such as Windows and standard Linux, an RTOS prioritizes being predictable and meeting deadlines.

RTOS is an umbrella term that covers a wide range of real-time operating systems, from lightweight systems for microcontrollers like Arduinos to systems for more powerful computing platforms, such as the Raspberry Pi (a single-board computer), which will be used in this workshop.

## QNX

QNX is a general-purpose RTOS owned by BlackBerry. It is widely used in industries where reliability and predictable timing are critical, particularly in medical devices, industrial automation, and other safety-critical systems.

One advantage of QNX in the medical device industry is that specialized versions of QNX are pre-certified to functional safety standards, helping simplify the development and certification of safety-critical systems.

## QNX Architecture
One of the most important concepts to understand about QNX is its microkernel architecture. A kernel is the core part of an operating system. In many operating systems, services such as networking, graphics, and file systems are all built directly into the kernel. This is called a monolithic kernel.

QNX takes a different approach by holding only the most essential functions inside the kernel. This is called a microkernel. Most services run as separate processes outside of it and communicate using message passing. 

If an application or service crashes, QNX's architecture allows it to be restarted without affecting the rest of the system. This is especially important in medical device that must continue functioning even when individual components fail.

A useful analogy is a restaurant. A monolithic kernel is like having everyone at one giant table. If a problem occurs at that table, it can disrupt everyone. A microkernel is like having many separate tables, each with its own waiter. Even if one table has a problem, the rest of the restaurant can continue normally.
# Activity 1: Alarm management
For this workshop, our pulse oximeter system is divided into three components:

- **Pulse Oximeter**: Collects sensor readings from the MAX30102 and calculates BPM and SpO₂.
- **User Interface (UI)**: Displays physiological signals, measurements and active alarms.
- **Alarm Manager**: Monitors patient measurements and determines whether an alarm should be triggered.

Each of these components runs as an independent process on the Raspberry Pi.

The graphical user interface (UI) and code for the MAX30102 have already been provided. Run the programs and place your fingertip on the MAX30102 sensor. You should see your BPM and SpO2 displayed on the screen.

![BPM and SPO2](./assets/bpm-spo2.png)
## Inter-Process Communication (IPC)

Inter-Process Communication (IPC) allows separate processes to exchange information and work together. This is important in microkernel operating systems like QNX, where many operating system services run as independent processes outside the kernel.

In our system, the sensor process sends measurements from the MAX30102 to the UI process which displays it on the monitor. In this activity, you creat the IPC for the alarm management process.

### Synchronous Message Passing

The most basic form of IPC in the QNX RTOS is synchronous message passing, also referred to as **Send/Receive/Reply**.

In synchronous message passing, the process requesting a service is called the **client**, and the process providing the service is called the **server**.

The client sends a message to the server and waits for a reply. The server receives the message, performs the requested task, and sends back a response. The client cannot continue execution on the sending thread until a reply is received.

In this activity, you will use synchronous messages to send alarms from the alarm manager to the UI.