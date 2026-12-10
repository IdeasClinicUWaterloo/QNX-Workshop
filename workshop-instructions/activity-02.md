# Activity 2: Detecting Alarm Conditions

In the previous activity, you created communication between the Pulse Oximeter and the Alarm Manager.

In this activity, you will use the received data to detect alarm conditions and communicate them to the User Interface (UI).

## What You'll Learn in This Activity
- How to detect alarm conditions based on sensor data.
- How to send structured information between processes using synchronous messaging in QNX.

---

## Pulse Oximeter Alarms

Patient monitoring devices use alarms to notify healthcare professionals of abnormal measurements or technical problems.

Our pulse oximeter system contains six alarms inspired by the Nellcor N-560:

| Alarm | Priority | Condition |
| :--- | :--- | :--- |
| Loss of Pulse | High | A finger is detected, but repeated measurements are invalid. |
| SpO₂ Low | Medium | SpO₂ is below 85%. |
| BPM Low | Medium | Heart rate is below 40 BPM. |
| BPM High | Medium | Heart rate is above 170 BPM. |
| Sensor Off | Low | The sensor is disconnected or unresponsive. |


The Alarm Manager is responsible for evaluating these conditions, activating alarms when necessary and clearing alarms when their conditions are resolved.

> **Note:** 
> These alarm conditions and thresholds are simplified for this workshop and are not intended for clinical use.


Each alarm can be in one of two states:

| State | Description |
| :--- | :--- |
| `STATE_INACTIVE` | The alarm condition is not present. |
| `STATE_ACTIVE` | The alarm condition is present. |

For example, if the measured SpO₂ falls below 85%, the SpO₂ Low alarm becomes active. Once the measured SpO₂ returns to 85% or above, the alarm becomes inactive.

## Storing Sensor Data

Navigate to `src/alarm-manager/main.c`.

In Activity 1, we printed incoming sensor data to the terminal. To detect alarm conditions, the Alarm Manager needs to store sensor data as it is received. We have provided a structure called `Alarm_Parameters_t` to store this information.

An instance of this structure called `params` has already been created for you.

|  | Value |
| :--- | :--- |
| `params.heartRate` | Most recent heart rate measurement. |
| `params.spo2` | Most recent SpO₂ measurement. |
| `params.ir` | Most recent IR measurement. |


For example, when a heart rate pulse is received, we can store its value using:

```C
params.heartRate = pulse_msg.value.sival_int;
```

This updates the stored heart rate data whenever a new heart rate pulse is received.

#### You will: 

1. Locate `TODO 7` inside the `EVENT_SPO2` case of the main event loop. Using the heart rate implementation as a reference, store the received SpO₂ measurement in `params`.
2. Locate `TODO 8` inside the `EVENT_IR` case of the main event loop. Using the same approach as above, store the received IR measurement in `params`.

## Detecting Alarm Conditions

Open `src/alarm-manager/alarm_manager.c`.

Inside this file, you will find the function `update_alarm_states()`, which evaluates the most recent sensor measurements and updates the alarm states.

We have provided a helper function called `set_alarm_state()`.

```C
set_alarm_state(alarm_id, condition);
```

| Parameter | Purpose |
| :--- | :--- |
| `alarm_id` | Identifies which alarm to update. |
| `condition` | A Boolean expression that determines whether the alarm should be active. |

If the condition is true, the alarm becomes active. If the condition is false, the alarm becomes inactive. The function returns true if the alarm changes state and false otherwise.

### Loss of Pulse

For this workshop, we use a simplified approach that checks whether a finger is still detected but both heart rate and SpO₂ measurements are invalid for consecutive measurement updates. This has already been implemented for you and can be used as a reference when implementing the remaining alarms.

```C
bool no_pulse = is_pulse_missing(params);
is_updated |= set_alarm_state(ALARM_LOSS_PULSE, no_pulse);
```

The variable `is_updated` keeps track of whether any alarm has changed state.

### Low SpO₂

For this workshop, the SpO₂ Low alarm should activate whenever a valid SpO₂ measurement falls below 85%.

The lower limit has already been defined for you:
```C
#define SPO2_LO_LIMIT 85
```

#### You will:

Locate `TODO 9` inside `update_alarm_states()`:
```C
if(params->spo2 != INVALID_READING) {
  // TODO 9: Detect low SpO2
  bool spo2_condition = false;
        
  is_updated |= set_alarm_state(ALARM_SPO2_LOW, spo2_condition);
}
```
Replace false with a Boolean expression that checks whether the SpO₂ measurement is below `SPO2_LO_LIMIT`. The remaining code will automatically activate or clear the alarm based on your condition.

**Hint:** 
- The `->` operator accesses a member of a structure through a pointer. For example, `params->spo2` gives you the stored SpO₂ measurement.

### Heart Rate Limits

The upper and lower limit has already been defined for you:
```C
#define BPM_HI_LIMIT 170
#define BPM_LO_LIMIT 40
```

#### You will:

Locate `TODO 10` inside `update_alarm_states()` and replace both false values with the appropriate Boolean expressions.

**Hint:**
- Use your low SpO₂ implementation as a reference.

### Sensor Disconnection

Unlike the previous alarms, sensor disconnection is a technical alarm rather than a physiological alarm.

The MAX30102 communicates with the Raspberry Pi using I²C. We can check whether the sensor is responding by attempting to read its part ID register. 

We have provided a function called `is_sensor_connected()` that performs this check.

#### You will:

Locate `TODO 11` inside `update_alarm_states()` and replace false with a condition that uses `is_sensor_connected()` to detect whether the sensor is disconnected.

**Hint:** 
- The ! operator reverses a Boolean value.

---

## Checkpoint: Test Your Alarm Conditions

Before sending alarms to the UI, let's verify that the Alarm Manager can detect alarm conditions.

1. Stop all currently running workshop processes by pressing `Ctrl C` and running:
```bash
slay ui_monitor pulse-oximeter alarm-manager
```
2. Compile, deploy, and run your programs using the same steps as Activity 1.
3. Comment out the `printf()` statements added in the previous activity. These messages are printed frequently and may obscure the alarm messages you will be observing in this activity.
4. Add debug messages inside `update_alarm_states()` to test your implementation. This function is already called for you in `src/alarm-manager/main.c`, so no additional function calls are needed. Inside `update_alarm_states()`, add temporary `printf()` statements to display when alarm conditions are detected. For example:
```C
printf("SpO2 Low Alarm Active\n");
```
5. Test an alarm by temporarily adjusting one of the alarm thresholds. For example, change the SpO₂ lower limit to:
```C
#define SPO2_LO_LIMIT 101
```
6. Compile, deploy, and run your updated programs using the same steps as Activity 1.
7. Place your fingertip on the MAX30102 sensor and observe the terminal output. Your temporary debug messages should appear when the corresponding alarm conditions are detected.
8. Repeat this process to test all the alarms you implemented by temporarily adjusting their respective thresholds. To test the sensor disconnection alarm, carefully disconnect and reconnect the sensor's power wire while the system is running.

> **Note:** 
> Always restore the original alarm thresholds after testing.

> **Note:** 
> These printf() statements are intended only for testing and debugging. You can remove them after verifying that your alarm detection logic is working correctly.

---

## Sending Alarms to the UI

Navigate to `src/alarm-manager/main.c` 

The Alarm Manager can now detect alarm conditions. However, the user should not need to look at the terminal to determine whether an alarm is active.

We will establish communication between the Alarm Manager and the UI so that alarms can be displayed directly on the screen.

### Synchronous Messaging

In Activity 1, we used pulses to send individual sensor measurements.

Synchronous message passing is the primary form of IPC in QNX. Unlike pulses, synchronous messages **block** the sending thread until the receiving thread calls `MsgReceive()`, processes the message, and sends a reply using `MsgReply()`. Synchronous messages can also be used to transfer larger or more complex data structures than pulses.

In synchronous messaging:

1. The client sends a message using `MsgSend()`.
2. The server receives the message using `MsgReceive()`.
3. The server responds using `MsgReply()`.
4. The sending thread can continue execution once the reply is received.

For this part of the activity, the Alarm Manager acts as the client and the UI acts as the server. The code for receiving and displaying alarm information in the UI has already been provided.

### Alarm Messages

We have provided a structure called `AlarmMessage_t` that contains the alarm information we want to send. Additionally, there is a provided a function called `get_alarms()` that fills this structure with the current alarm information.

In QNX, a synchronous message can be sent using:
```C
TestMessage_t msg;
int status = MsgSend(coid, &msg, sizeof(msg), NULL, 0);
```

| Parameter | Purpose |
| :--- | :--- |
| `coid` | Connection ID of the receiving process. |
| `&msg` | Address of the message being sent. |
| `sizeof(msg)` | Size of the message in bytes. |
| `NULL` | No reply data needs to be stored. |
| `0` | Size of the reply buffer. |

The sending thread still waits for a reply, even when no reply data is required.

#### You will:

Locate `TODO 12` in the section of the main event loop that sends updated alarm information and use `MsgSend()` to send `alarm_msg` to the UI.

**Hint:** 
- The connection to the UI has already been created. Its connection ID is stored in `ui_coid`.

---

## Checkpoint: Test Synchronous Communication

1. Stop all currently running workshop processes by pressing `Ctrl C` and running:
```bash
slay ui_monitor pulse-oximeter alarm-manager
```
2. Compile, deploy, and run your programs using the same steps as Activity 1.

If your implementation is successful:

- The UI should continue displaying sensor measurements.
- The Alarm Manager should detect alarm conditions.
- Active alarms should appear on the UI.

Temporarily adjust an alarm threshold as you did in the previous checkpoint and verify that the corresponding alarm appears on the screen.

> **Note:** 
> Always restore the original alarm thresholds after testing.

Below is an example of the UI displaying a high heart rate (BPM) alarm.

![BPM High Alarm](./assets/bpm-alarm.png)

## Challenge (Optional)

Our alarm conditions use fixed thresholds.

In practice, measurements may fluctuate around a threshold, causing an alarm to repeatedly activate and clear.

How could you modify the alarm detection logic to prevent this?

---

Congratulations!

You have successfully implemented alarm conditions and established communication between all three processes in the pulse oximeter system!

---

<table>
  <tr>
    <td width="400" align="left">
      <b>Back:</b> <a href="./activity-01.md">Activity 1: Pulse-Based Communication</a>
    </td>
    <td width="400" align="center">
      <b><a href="../README.md">Top</a></b>
    </td>
    <td width="400" align="right">
      <b>Next:</b> <a href="./activity-03.md">Activity 3: Introduction to QPLMS</a>
    </td>
  </tr>
</table>
