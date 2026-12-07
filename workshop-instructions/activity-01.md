# Activity 1: Pulse-Based Communication

For this workshop, our pulse oximeter system is divided into three independent process on the Raspberry Pi:

- **Pulse Oximeter**: Collects sensor readings from the MAX30102 and calculates BPM and SpO₂.
- **User Interface (UI)**: Displays sensor readings and active alarms.
- **Alarm Manager**: Monitors the system and determines whether an alarm should be triggered.

The user interface (UI) and code for the MAX30102 have already been provided. Run the programs and place your fingertip on the MAX30102 sensor. You should see your BPM and SpO2 displayed on the screen.

![BPM and SPO2](./assets/bpm-spo2.png)

## Inter-Process Communication (IPC)

Inter-Process Communication (IPC) allows separate processes to exchange information and work together. This is important in microkernel operating systems like QNX, where many operating system services run as independent processes outside the kernel.

### Synchronous Message Passing

Synchronous messaging (**Send/Receive/Reply**) is the main form of IPC in QNX.

The process sending the message is called the **client** and the process recieving the message is called the **server**. The client sends a message to the server and waits for a reply. The server receives the message, performs the requested task, and sends back a response. The client **cannot** continue execution on the sending thread until a reply is received.

In this activity, you will use synchronous messages to send alarms from the alarm manager to the UI.

### Pulses

QNX also has non-blocking messaging called pulses. A pulse is a tiny message with a payload that is 72 bits (an 8-bit code and 64 bits of data). 

In this activity, you will use pulses to send sensor readings from the MAX30102 to the alarm manager.

---

## 1. Receive Pulses

Navigate to `src/alarm-manager/main.c`

### 1.1. Create a channel to receive pulses

To communicate with the alarm manager, the alarm manager must create a channel. The sensor process can then connect to this channel and send messages containing sensor data.

In QNX, a server can register its name using: 

```C
name_attach_t *attach = name_attach(NULL, "server-name", 0);
```

This code: 
- Creates a channel for receiving messages under the name "server-name"
- Allows clients to find the server easily using its name

If successful, the function returns a pointer to a `name_attach_t` structure containing information about the channel. If it fails, it returns NULL.

**Your task:**

1. Complete the `init_channel()` function to create a named channel for the Alarm Manager. 
2. Call `init_channel()` inside `main()` and store its return value. You will need this value later when receiving pulses.

**Note:** 

The alarm manager channel name is already defined in `src/common/workshop_ipc_defs.h`


### 1.2. Receive pulses

Once a channel has been created, the alarm manager can wait for incoming pulses using `MsgReceive()`. 

In QNX, pulses can be received using: 

```C
struct _pulse pulse_msg;
int rcvid = MsgReceive(attach->chid, &pulse_msg, sizeof(pulse_msg), NULL);
```

This code: 
- Waits for a pulse to arrive and stores it in `pulse_msg`
- Returns a receive ID (`rcvid`) indicating what was received

**Your task:**

Wait for pulses in the main event loop. 

### 1.3. Handle Incoming Pulses

The value of `rcvid` can be used to determine what was received.

| rcvid | Meaning |
| :--- | ---: |
| 0 | Pulse was recieved |
| > 0 | A regular message was recieved |
| -1 | An error occurred |

The pulse information can be accessed using:

```C
// The type of pulse
pulse_msg.code

// The value carried by the pulse
pulse_msg.value.sival_int
```

You can parse received pulses using the following code:
```C
if (rcvid == 0) {
    // Parse data from sensor
    switch (pulse_msg.code) {

        case EVENT_A:
            int value_a = pulse_msg.value.sival_int;
            printf("Received value A: %d\n", value_a);

            break;

        case EVENT_B:
            int value_b = pulse_msg.value.sival_int;
            printf("Received value B: %d\n", value_b);
            
            break;

        default:
            break;
    }

} else if (rcvid == -1) {
    perror("Msg error");
    break;
}
```
**Your task:**

Parse incoming pulses in the main event loop and try simply printing these values to the console.

**Note:** 

The different type of pulse events for this workshop is already defined in `src/common/workshop_ipc_defs.h`

## 2. Send Pulses

Navigate to `src/pulse-oximeter/main.c`

### 2.1. Connect to the Alarm Manager

In QNX, a client can connect to a named server using:
```C
name_open("server-name", 0);
```

This code: 
- Finds the server by name 
- Returns a connection ID (coid) which can be used to send messages and pulses

**Your task:**

Using `connect_ui_channel()` as a reference, complete `connect_alarm_channel()` to establish a connection to the Alarm Manager.

### 2.2. Send sensor measurements

The Pulse Oximeter already sends sensor measurements to the UI using the provided `send_pulse()` function:

```C
send_pulse(ui_coid, EVENT_HEARTRATE, heartRate);
```

**Your task:**

Using the existing UI communication code as a reference:

1. Send the IR measurement to the Alarm Manager inside `onNewSample()`.
2. Send the heart rate and SpO₂ measurements to the Alarm Manager inside the main event loop.

## 3. Test Your Code

Compile and deploy your updated code to the Raspberry Pi.

Start the programs and place your fingertip on the MAX30102 sensor.

If your implementation is successful, the Alarm Manager should print the received heart rate, SpO₂ and IR measurements to the terminal.

---

You have now successfully established communication between two independent processes using QNX pulses!

<div style="display:flex; justify-content:center; position:relative;">
  <span style="position:absolute; left:0;">
    <b>Back:</b> <a href="./set-up-project.md">Set Up Your Project Coefficients</a>
  </span>

  <span>
    <b><a href="../README.md">Top</a></b>
  </span>

  <span style="position:absolute; right:0;">
    <b>Next:</b> <a href="./activity-02.md">Activity 2: Detecting Alarm Conditions</a>
  </span>
</div>