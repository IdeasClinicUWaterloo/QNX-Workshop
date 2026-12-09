# Set Up Your Project

Before we start, we will set up our hardware, download the skeleton project and establish a connection to the Raspberry Pi running QNX.

This project contains pre-written files so you don't have to build everything from scratch.

You can the links below to jump to each section:
- [Hardware Setup](#hardware-setup)
- [Download Project Files](#download-project-files)
- [Setting Up the Development Environment](#setting-up-the-development-environment)
- [Compile, Deploy and Run Your Code](#compile-deploy-and-run-your-code)
- [Stop Your Programs](#stop-your-programs)
- [Summary: Making and Testing Code Changes](#summary-making-and-testing-code-changes)

---

## Hardware Set-up

### Build the Circuit

Build the following circuit using the Raspberry Pi and MAX30102 sensor. Please make sure that the Raspberry Pi is off while you connect the sensor. 

<p align="center">
  <img src="./assets/circuit-diagram.png" alt="circuit-diagram.png" width="50%">
</p>

>**Note:** 
> Refer to the [Raspberry Pi GPIO pinout diagram](https://www.raspberrypi.com/documentation/computers/raspberry-pi.html#:~:text=Raspberry%20Pi%20pinout%20diagram) if you need to verify any pin connections.

### Connect the Monitor

Connect the monitor to the Raspberry Pi using the provided micro-HDMI to HDMI cable or adapter.

Connect the Raspberry Pi to its power supply and wait for QNX to finish booting.

![QNX home](./assets/qnx-home.png)

---

## Download Project Files

1. Go to the [main page](https://github.com/IdeasClinicUWaterloo/F26-QNX-Workshop/tree/main) of this GitHub repository and click the green **<> Code** button to either download it as a ZIP file or clone the repository. Remember to extract the ZIP if downloaded.

![download-project-files.png](./assets/download-project-files.png)

2. Open the project folder in your preferred code or text editor (e.g., Visual Studio Code).

3. Locate the `src` folder in your editor's file explorer. **All source code for this project is located here.**

You've probably noticed that there are **a lot of files**, this is normal.

In this workshop, you will only:

- Complete sections of the provided skeleton code.
- Compile your code and deploy it to the Raspberry Pi.
- Ignore the remaining files unless instructed otherwise.

In short, you will build small components that integrate into a larger pulse-oximeter system and deploy them to a Raspberry Pi for testing.

---

## Setting Up the Development Environment

### Establish a Network Connection

#### Option 1: Wi-Fi Connection

Connect your computer to the `UW-Lab` Wi-Fi network.

#### Option 2: Ethernet Connection (If Wi-Fi Is Not Working)

If Wi-Fi is unavailable, connect your computer directly to the Raspberry Pi using an Ethernet cable.

If your computer does not have an Ethernet port, you will need a USB-to-Ethernet adapter.

1. Connect one end of the Ethernet cable to the Raspberry Pi's Ethernet port.
2. Connect the other end to your computer's Ethernet port. If you are using a USB-to-Ethernet adapter, connect the cable to the adapter and plug the adapter into your computer.
3. Wait for the Ethernet connection to establish.


For this workshop, you will use **two terminals**:

| **Terminal** | **Purpose** |
|---|---|
| **Raspberry Pi Terminal** | Used to connect to the Raspberry Pi via SSH and **run** your code. |
| **Development Terminal** | Used to **compile** your code and **transfer** the compiled files from your computer to the Raspberry Pi. |

The following sections will guide you through setting up each terminal.

### Raspberry Pi Terminal

Open a terminal on your computer. This can be PowerShell, Command Prompt, a Linux terminal or an integrated terminal in Visual Studio Code.

Connect to the Raspberry Pi using SSH:
```bash
ssh -m hmac-sha2-256 qnxuser@<Raspberry_Pi_IP>
```
For example, if your Raspberry Pi's IP address is 10.37.87.53, run:
```bash
ssh -m hmac-sha2-256 qnxuser@10.37.87.53
```
If this is your first time connecting to the Raspberry Pi, you may be asked to confirm the host's identity. Once you have verified that you are connecting to the correct device, enter `yes` to continue.

When prompted, enter the password provided by the workshop staff.

>**Note:**
> No characters will appear on the screen while you type your password. This is normal.

#### Switch to Root User
For this workshop, root privileges are required to access certain hardware interfaces, such as I²C.

Enter:

```bash
su -
```

Enter the workshop root password when prompted.

Keep this terminal open. This will be your **Raspberry Pi Terminal**.

### Development Terminal

Open a second terminal on your computer. This will be your **Development Terminal**.

1. Open the `.env` file located in this project's directory and replace the value of `RPI_IP_ADDR` with your Raspberry Pi's IP address written on its case.

The file should look like:

```env
RPI_IP_ADDR=<your-rpi-ip-address>
RPI_USER=qnxuser
BUILD_DIR=build/aarch64le-debug
```

#### Windows

Before compiling the project, you must initialize the QNX SDP development environment.

First, navigate to your QNX SDP installation folder:

```powershell
cd C:\Users\<your-username>\qnx800
```

Enter Command Prompt from the current terminal:

```powershell
cmd
```

You should now see a prompt similar to:

```text
C:\Users\<your-username>\qnx800>
```

Initialize the QNX SDP environment:

```cmd
qnxsdp-env.bat
```

Verify that the QNX compiler is available:

```cmd
qcc -V
```

If the command is successful, navigate back to the QNX Workshop project directory in the **same Command Prompt window**:

```cmd
cd <path-to-QNX-Workshop>
```

For example:

```cmd
cd C:\Users\<your-username>\Downloads\QNX-Workshop-main
```

> **Note:** Keep this Command Prompt open throughout the workshop. The QNX development environment is initialized for this terminal session. If you open a new terminal, you may need to run `qnxsdp-env.bat` again.

---

## Compile, Deploy, and Run Your Code

### Compile Your Code
In your Development Terminal, run:

```bash
make
```

This compiles the project into executable programs that can run on the Raspberry Pi under QNX.

### Deploy Your Code
After compiling successfully, run the provided deployment script to transfer the programs to the Raspberry Pi.

#### Windows
Run:

```powershell
.\deploy.bat
```

#### Linux:

Run:

```bash
./deploy.sh
```

Enter the workshop password when prompted.

### Run Your Programs
Switch to your **Raspberry Pi Terminal**.

Navigate to the directory containing the deployed programs:
```bash
cd /home/qnxuser
```
Give the programs execute permissions to run: 
```bash
chmod +x ./alarm-manager
chmod +x ./pulse-oximeter
chmod +x ./workshop-ui/ui_monitor
```
Start the UI and Pulse Oximeter processes:
```bash
(cd workshop-ui && ./ui_monitor) & ./pulse-oximeter
```
For now, we will only run these two processes. You will introduce the Alarm Manager in an activity.

### Testing Your Code

Place your fingertip on the MAX30102 sensor and hold it still.

You should see the UI displaying your infrared (IR) and red light readings from sensor as well as your heart rate and SpO₂ measurements.

**Try:**
- Removing your finger and see how the signals change.
- Moving your finger slightly and observe how movement affects the measurements.

![BPM and SPO2](./assets/bpm-spo2.png)

> **Note:**
> You may notice that the readings may randomly fluctuate or become inaccurate. We will explore some of these problems during the workshop.

## Stop Your Programs

Press `Ctrl + C` in your Raspberry Pi Terminal.

To stop any remaining workshop processes, run:
```bash
slay ui_monitor pulse-oximeter
```

---

## Summary: Making and Testing Code Changes

Throughout the workshop, you will repeat the following steps whenever you modify your code:

| Step | What it does | Where |
|---|---|---|
| 1. Edit | Modify your source code. | Code editor |
| 2. Compile | Run `make`. | Development Terminal |
| 3. Stop | Stop any running workshop processes. | Raspberry Pi Terminal |
| 4. Deploy | Run `deploy.bat` or `deploy.sh`. | Development Terminal |
| 5. Run | Start the programs. | Raspberry Pi Terminal |

> **Note:**
> You do not need to reconnect to the Raspberry Pi every time you make a change. Keep both terminals open and switch between them as needed.

---

Congratulations!

You have successfully compiled, deployed and run your first application on QNX!

---

<div style="display:flex; justify-content:center; position:relative;">
  <span style="position:absolute; left:0;">
    <b>Back:</b> <a href="./download-qnx-sdp.md">Download QNX SDP 8.0</a>
  </span>

  <span>
    <b><a href="../README.md">Top</a></b>
  </span>

  <span style="position:absolute; right:0;">
    <b>Next:</b> <a href="./activity-01.md">Activity 1: Pulse-Based Communication</a>
  </span>
</div>
