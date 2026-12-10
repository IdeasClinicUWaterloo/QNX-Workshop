# Activity 1: Pulse-Based Communication

In this activity, you will set up communication between independent QNX processes by sending sensor readings from the Pulse Oximeter to the Alarm Manager.


## What You'll Learn in This Activity

- Why embedded systems can benefit from being divided into independent processes.
- How channels and connections are used for inter-process communication in QNX.
- How to send, receive and interpret pulses between processes.

---

## What is a Process?
A process is an isolated program running in its own protected memory space.

Traditional operating systems place most of their core services into a single monolithic kernel. QNX uses a unique microkernel architecture that moves most services, such as device drivers and file systems, outside the kernel to run as separate processes that communicate through message passing. This architecture ensures that if one component crashes, it can be restarted independently without bringing down the entire system.

Think of a monolithic kernel as one large building containing many services. If a fire breaks out, everything in the room is affected. In QNX, each service lives in its own fireproof house (a process) and communicates with other services by passing notes under the door (message passing). If one house catches fire, the damage is more easily contained.

This project is divided into three independent processes:

| Process | Description |
| :--- | :--- |
| Pulse Oximeter | Collects sensor readings from the MAX30102 and calculates BPM and SpO₂. |
| User Interface (UI) | Displays sensor readings and active alarms. |
| Alarm Manager | Monitors the system and determines whether an alarm should be triggered. |

## Inter-Process Communication (IPC)

IPC allows separate processes to exchange information. 

### Channels and Connections

A process must create a channel to receive incoming messages. Other processes can create a connection to that channel to send information.

- Server: The process that creates a channel and receives information.
- Client: The process that connects to the channel and sends information.

For this activity, the Pulse Oximeter will act as the client and the Alarm Manager will act as the server. To create communication between these processes:

1. The Alarm Manager creates a channel.
2. The Pulse Oximeter connects to the channel.
3. The Pulse Oximeter sends data through the connection.
4. The Alarm Manager receives the data.

### Pulses

In this activity, we will use a form of IPC called **pulses**. A pulse is a small, non-blocking message. In our implementation, each pulse contains:

- A code identifying the type of information being sent.
- An integer value containing the information itself.

For example, a pulse carrying heart rate data might contain:
| | Value |
| --- | --- |
| Code | `EVENT_HEARTRATE` |
| Value | 75 |

---

## Receiving Pulses

Navigate to `src/alarm-manager/main.c`

### Create a Channel

Before the Pulse Oximeter can send data to the Alarm Manager, the Alarm Manager must create a channel to receive them.

In QNX, a named channel can be created using:
```C
name_attach_t *attach = name_attach(NULL, "server-name", 0);
```

This function creates a channel with the name: "server-name" and returns a pointer containing information about the channel. Other processes can use this name to locate the channel.

#### You will:
Locate `TODO 1` inside `init_channel()`. Replace `NULL` with a call to `name_attach()` using the Alarm Manager's channel name.

**Hint:** 
- The Alarm Manager's channel name is already defined in `src/common/workshop_ipc_defs.h`.

### Receive Incoming Pulses

Now that the Alarm Manager has a channel, it needs to listen for incoming information.

In QNX, we can receive pulses using:
```C
struct _pulse pulse_msg;
int rcvid = MsgReceive(attach->chid, &pulse_msg, sizeof(pulse_msg), NULL);
```

| Parameter | Purpose |
| :--- | :--- |
| `attach->chid` | ID of the channel receiving information |
| `pulse_msg` | Stores the received pulse |
| `rcvid` | Indicates what was received or whether an error occurred |

#### You will:

Locate `TODO 2` inside the main event loop:
```C
// TODO 2: Receive incoming pulses
int rcvid = -1;
```
Replace -1 with a call to `MsgReceive()`. The `pulse_msg` structure has already been declared for you.

### Handling Incoming Pulses

The return value of `MsgReceive()` indicates what was received:

| `rcvid` | Meaning |
| :--- | ---: |
| 0 | Pulse was received |
| > 0 | A regular message was received |
| -1 | An error occurred |

Once a pulse has been received, its code and integer value can be accessed using:
```C
// The type of information received
pulse_msg.code

// The value carried by the pulse
pulse_msg.value.sival_int
```
We have provided a switch statement that uses the pulse code to determine type of data was received and prints its value to the terminal.

For example, when a heart rate pulse is received, the following code executes:

```C
case EVENT_HEARTRATE:
    printf("Received BPM: %d\n", pulse_msg.value.sival_int);
    break;
```
You do **NOT** need to implement this, it has been provided to help you verify that pulse communication is working correctly.

---

## Sending Pulses

Navigate to `src/pulse-oximeter/main.c`.

The Pulse Oximeter already communicates with the UI using pulses. You will use this existing implementation as a reference to communicate with the Alarm Manager.

### Connect to the Alarm Manager
Before a client can send information to a named channel, it must establish a connection using name_open().
```C
name_open("server-name", 0);
```
This function locates a named channel and returns a connection ID (coid) that can be used to send information.
If the function fails, it returns -1.

#### You will:

Locate `TODO 3` inside `connect_channels()`. Replace -1 with a call to `name_open()` using the Alarm Manager's channel name. You will also include the Alarm Manager's connection ID in the function's return value.

**Hint:** 
- Use the existing code for the UI channel as a reference.

### Send Sensor Measurements

In QNX, a pulse can be sent using:
```C
MsgSendPulse(coid, -1, code, value);
```

| Parameter | Purpose |
| :--- | :--- |
| `coid` | ID of the connection we are sending information to |
| `-1` | Use the sending thread's priority |
| `code` | Identify the type of information |
| `value` | Integer value being sent |

For this workshop, we have already provided a helper function called `send_pulse()`.

For example, the Pulse Oximeter sends heart rate readings to the UI using:
```C
send_pulse(ui_coid, EVENT_HEARTRATE, heartRate);
```

#### You will: 

Locate `TODO 4` inside the main event loop:
```C
// Send heart rate to the UI
send_pulse(ui_coid, EVENT_HEARTRATE, heartRate);

// TODO 4: Send heart rate to the Alarm Manager
```

Using the existing code as a reference, send the same heart rate to the Alarm Manager.

**Hint:** 
- Only the destination of the pulse needs to change.


> **Note:** 
> The Pulse Oximeter should continue sending data to the UI as before.

---

## Checkpoint: Test Pulse Communication

1. Stop any ongoing processes by pressing `Ctrl C` and running:
 
```bash
slay ui_monitor pulse-oximeter alarm-manager
```
2. Compile and deploy your updated code using your **Development Terminal**.

3. Switch to your **Raspberry Pi Terminal** and run:

```bash
(cd workshop-ui && ./ui_monitor) & ./pulse-oximeter & ./alarm-manager
```

Place your fingertip on the MAX30102 sensor, hold it still, and wait. The UI should continue displaying sensor readings, and the Alarm Manager should print heart rate data to the terminal.

For example:
```
Received BPM: 75
```

### Stop Your Programs

Press `Ctrl + C` and then run:
```bash
slay ui_monitor alarm-manager pulse-oximeter
```
---

## Extend Your Implementation

Now that you can send heart rate data to the Alarm Manager, you can use the same approach to send other sensor readings.

Open `src/pulse-oximeter/main.c`.

1.  Locate `TODO 5` inside the main event loop and send SpO₂ readings to the Alarm Manager.
2.  Locate `TODO 6` inside `onNewSample()` and send infrared (IR) readings to the Alarm Manager.

> **Note:**
> You will notice that IR messages are received much more frequently than heart rate (BPM) and SpO₂ messages. This is because IR readings are raw sensor data, while heart rate and SpO₂ are calculated using a collection of IR and red light readings over time.
---

Congratulations!

You have successfully established communication between independent processes using QNX pulses!

---

<table>
  <tr>
    <td width="400" align="left">
      <b>Back:</b> <a href="./set-up-project.md">Set Up Your Project</a>
    </td>
    <td width="400" align="center">
      <b><a href="../README.md">Top</a></b>
    </td>
    <td width="400" align="right">
      <b>Next:</b> <a href="./activity-02.md">Activity 2: Detecting Alarm Conditions</a>
    </td>
  </tr>
</table>
