# Activity 2: Detecting Alarm Conditions
## Pulse Oximeter Alarm Types

Navigate to the folder, `src/alarm-manager`, where you will find two additional files:

- `alarm_manager.h`: Defines the alarm types, priorities, states, and data structures.
- `alarm_manager.c`: Contains the logic used to detect alarm conditions and update alarm states.

Inside `alarm_manager.c`, you will find an array defining the alarms used in this workshop that are inspired by the Nellcor N-560;

| Alarm Name | Priority  |
| :--- | :--- |
| Loss of Pulse | High |
| SpO2 Low | Medium  | 
| BPM Low | Medium | 
| BPM High | Medium  | 
| Sensor Off | Low | 
| Measurement Timeout | Low |

The alarm manager is responsible for evaluating incoming sensor data, activating alarms when necessary, and clearing alarms once the condition is resolved.


---


## 1. Alarms 

We provided `set_alarm_state()` that sets the alarm to either `STATE_INACTIVE` or `STATE_ACTIVE` based on a given condiiton. The method returns `true` is the alarm has changed state and `false` otherwise. 

You are also provided with a structure called `Alarm_Parameters_t` which stores the sensor readings used to determine if an alarm should be activated or cleared.

As you implement each alarm, test your program using simulated measurements or by temporarily adjusting the alarm thresholds. Print a message to the terminal to verify that the alarm is working as expected.

### 1.1. Update the Alarm Parameters

**Your task:**

Instead of printing incoming pulses to the console, store the recieved readings in `Alarm_Parameters_t` as they arrive. 

### 1.2. Loss of Pulse

The AC component of the infrared (IR) and red light of the sensor represents flucating blood volume caused by each heartbeat and is used to calculate both heart rate and oxygen saturation (SpO₂). Loss of pulse can result in a very small or absent AC component. Signal processing techniques, such as filtering, can be used to help detect this.

For this workshop, we will use a simplified approach. The loss-of-pulse alarm will be activated when both heart rate and SpO₂ measurements are invalid for three consecutive measurement updates while a finger is still detected on the sensor.

Finger presence is estimated by checking whether the reflected IR light measurement exceeds `IR_THRESHOLD`.

**Your task:**
Complete the loss-of-pulse section of `update_alarm_states()`.

**Provided constants:**

- `INVALID_READING`
- `IR_THRESHOLD`
- `PULSE_LOSS_MAX_INVALID_COUNT`

### 1.3. SPO2 Alarms

Blood oxygen saturation (SpO₂) in healthy individuals is typically between 95% and 100%. However, many bedside pulse oximeters, such as the Nellcor N-560, use a default lower alarm limit of approximately 85%. This lower threshold helps reduce alarm fatigue by avoiding alarms caused by brief desaturations, motion artifacts, or etc.

For this workshop, an SpO₂ Low alarm should be activated whenever the measured SpO₂ value falls below 85% and cleared once it returns to the acceptable range.

**Your task:**

Complete the SPO2 section of `update_alarm_states()`

**Provided constant:** `SPO2_LO_LIMIT`

### 1.4. Heartrate Alarms

A typical adult resting heart rate is between 60 and 100 BPM. However, heart rate can vary depending on physical activity, age and medical conditions.

For this workshop, we will use an upper alarm limit of 170 BPM and a lower alarm limit of 40 BPM to math the Nellcor N-560.

**Your task:**

Complete the heart rate section of `update_alarm_states()` to activate the appropriate alarm when a valid heart rate measurement falls outside these limits.

**Provided constants:**
- `BPM_HI_LIMIT`
- `BPM_LO_LIMIT`


### 1.5. Sensor Disconnection Alarm

Unlike the previous alarms, sensor disconnection is a technical alarm rather than a physiological alarm.

The MAX30102 communicates with the Raspberry Pi using I²C. We can check whether the sensor is responding by attempting to read its part ID register.

Using the provided I²C client API, we can perform this check with:

<pre><code class="language-c">int resp = smbus_read_byte_data(BUS, MAX30102_IIC_ADDRESS, MAX30102_PARTID, &part_id);</code></pre>


This method: 
- Reads one byte from a specific address (`MAX30102_IIC_ADDRESS`) and a specific register (`MAX30102_PARTID`)
- Returns in `resp` if the call was successful and stores the part ID in `part_id`

If the read operation fails or the returned part ID does not match the expected value, the sensor may be disconnected or unresponsive.


**Your task:**

Using the provided `is_sensor_connected()` function, complete the sensor disconnection section of `update_alarm_states()`.
## 3. Send Alarms to the UI

Navigate to `src/alarm-manager/main.c`

You will use synchronous messaging to send the array of the alarms that are stored in a structure of `AlarmMessage_t` that has a code type of `EVENT_ALARM` and contains the array of alarms. It is used because the size of the alarms is greater than 64 bits and ...

In QNX, you can send synchronous messages using: 
```C
TestMessage_t msg;
int status = MsgSend( coid, &msg, sizeof(msg), NULL, 0);
```

**This code:**
- Sends the contents of data to a server channel from coid.
- Blocks the client until the server processes the request and replies.
- Returns the status value provided by MsgReply(), or an error if the message transaction fails.


**Your task:**

Send alarms to the UI from `main.c` using `AlarmMessage_t alarm_msg`
## 4. Test Your Code

Compile and deploy your updated code to the Raspberry Pi.

Start the programs and place your fingertip on the MAX30102 sensor.

You can change thresholds and you should see alarms popup on the screen like you can move finger or change thresholds.

You can run in terminal using: 

```html
<insert commands here />
```

---

You have now successfully create alarms!

<div style="display:flex; justify-content:center; position:relative;">

  <span style="position:absolute; left:0;">
    <b>Back:</b> <a href="./activity-01.md">Activity 1: Pulse-Based Communication</a>
  </span>
  
  <span>
    <b><a href="../README.md">Top</a></b>
  </span>

  <span style="position:absolute; right:0;">
    <b>Next:</b> <a href="./activity-03.md">Activity 3: Introduction to QPLMS</a>
  </span>
</div>