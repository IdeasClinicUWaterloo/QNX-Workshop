# Activity 3: Introduction to QPLMS

## QPLMS (QNX Process Launch and Monitor Service)

Earlier, we talked about how QNX uses a microkernel architecture, where only essential functions run inside the kernel and many operating system services run as independent processes.

This architecture helps isolate software failures, allowing individual processes to be restarted without restarting the entire operating system. This is particularly important in medical devices.

One way to manage process recovery in QNX is through QPLMS (QNX Process Launch and Monitor Service). QPLMS is a safety-certified service designed to launch, monitor and recover processes in safety-critical and high-availability systems.

In this activity, you will use QPLMS to automatically launch the three processes in our pulse oximeter system and recover them if they terminate unexpectedly.

## 1. Write the Configuration File

Open `workshop.cfg`.

QPLMS uses a configuration file to define which processes to launch, their dependencies and how they should recover from failures.

### 1.1. Create Components

In QPLMS, each service you want to start and monitor is defined as a component. For this workshop, each of our three processes will be represented by its own component.


A component is defined using the following syntax:

```
component "process-A" {

}

component "process-B" {

}

component "process-C" {

}
```

**Your task:**

Create a component for each of the three processes in our project:

- `ui`
- `alarm-manager`
- `pulse-oximeter`

**Note:**

Since the Alarm Manager communicates with the UI, add the following dependency inside the `alarm-manager` component:

```
depend = ["ui:session"]
```

Since the Pulse Oximeter sends measurements to both the UI and the Alarm Manager, add the following dependencies inside the `pulse-oximeter` component:

```
depend = ["ui:session", "alarm-manager:session"]
```

These dependencies ensure that the prerequisite components are started first. Session dependencies also allow QPLMS to restart dependent components when a prerequisite component is restarted, enabling them to re-establish their IPC connections.
### 1.2. Create Main Tasks

The main task defines how a process is launched.

It has the following properties: 


| Property | Description |
| :--- | :--- |
| `command` | Path to the executable. |
| `cwd` | Working directory of the process. |
| `stdout` | Destination for standard output. |
| `stderr` | Destination for standard error. |
| `priority` | Scheduling priority of the process (optional). |
| `exec()` | Launches the program using the specified settings. |


For example, the UI component can be configured as:

```
component "ui" {
    task "main" {
        command = "/home/qnxuser/workshop-ui/ui_monitor"
        cwd = "/home/qnxuser/workshop-ui"

        stdout = "/tmp/ui_stdout.log:a"
        stderr = "/tmp/ui_stderr.log:a"

        exec()
    }
}
```
The `:a` suffix appends new output to the log file instead of overwriting its existing contents.

**Your task:**

Using the UI component as a reference, create a main task for the Alarm Manager and Pulse Oximeter.

**Note:**

The executable paths are:

- `ui`: /home/qnxuser/workshop-ui/ui_monitor
- `alarm-manager`: /home/qnxuser/alarm-manager
- `pulse-oximeter`: /home/qnxuser/pulse-oximeter

For the Alarm Manager and Pulse Oximeter, use `/home/qnxuser` as the working directory.

Use separate log files for each process:

| Component | Standard Output | Standard Error |
| :--- | :--- | :--- |
| `alarm-manager` | `/tmp/alarm_stdout.log:a` | `/tmp/alarm_stderr.log:a` |
| `pulse-oximeter` | `/tmp/pulse_stdout.log:a` | `/tmp/pulse_stderr.log:a` |

### 1.3. Define the Start Sequence

The `start_sequence` property defines which tasks are executed, and in what order, when a component starts.

```
start_sequence = ["main"]
```

For example, the UI component can be configured as:

```
component "ui" {
    task "main" {
        command = "/home/qnxuser/workshop-ui/ui_monitor"
        cwd = "/home/qnxuser/workshop-ui"

        stdout = "/tmp/ui_stdout.log:a"
        stderr = "/tmp/ui_stderr.log:a"

        exec()
    }

    start_sequence = ["main"]
}
```

**Your task:**

Add a start sequence to each component.


## 2. Test Your Configuration File

Save your updated `workshop.cfg` file.

### 2.1. Deploy the Configuration File

Open a terminal on your computer and navigate to the workshop project directory.

Transfer the configuration file to the Raspberry Pi using:

```bash
scp workshop.cfg qnxuser@<PI_IP>:/home/qnxuser/
```

Replace `<PI_IP>` with the IP address of your Raspberry Pi.

### 2.2. Stop Previously Running Processes

Connect to the Raspberry Pi through SSH.

Follow the instructions in [SSH Setup](./ssh-setup.md) to connect to your Raspberry Pi.

Check whether any workshop processes are already running:

```bash
pidin ar
```

If you manually launched the workshop processes in the previous activity, stop them using:

If QPLMS is already running, stop it by following the instructions in [Section 5](#5-stop-the-system) before launching a new instance.

```bash
slay -s SIGTERM ui_monitor alarm-manager pulse-oximeter
```

If any of these processes are still running, terminate the remaining workshop processes before continuing.

### 2.3. Launch QPLMS

In your Raspberry Pi terminal, run:

```bash
plms -s all /home/qnxuser/workshop.cfg &
```

The `&` runs QPLMS in the background so that you can continue using the terminal.

Check that all three workshop processes are running:

```bash
pidin ar
```

Place your fingertip on the MAX30102 sensor. You should see your heart rate and SpO₂ measurements displayed on the UI.

### 2.4. Check the Log Files

Since QPLMS redirects standard output and standard error to log files, you can inspect each process using the following commands.

**User Interface:**

```bash
cat /tmp/ui_stdout.log
cat /tmp/ui_stderr.log
```

**Alarm Manager:**

```bash
cat /tmp/alarm_stdout.log
cat /tmp/alarm_stderr.log
```

**Pulse Oximeter:**

```bash
cat /tmp/pulse_stdout.log
cat /tmp/pulse_stderr.log
```

Stop the system by following the instructions in [Section 5](#5-stop-the-system) before proceeding to the next section.

## 3. Automatic Recovery

A recovery task defines what QPLMS should do when a monitored process terminates unexpectedly.

For example:

```
task "recovery" {
        repair = "RESTART"
        max_tries = 5
        wait_time = 500
    }
```

The following recovery actions are relevant to this workshop:

| Recovery Action | Description |
| :--- | :--- |
| NONE | Performs no recovery action. |
| STOP | Stops the component and its session-dependent components. |
| RESTART | Restarts the component and its session-dependent components. |
| FAULT | Places the failed component in a fault state. |

When using `RESTART`:
- `max_tries`: The maximum number of recovery attempts before the component enters a fault state.
- `wait_time`: The time to wait before restarting the component (in milliseconds).

**Your task:**

Add a recovery task to all three components so that QPLMS automatically attempts to recover them when they terminate unexpectedly.

**Note:** Define the recovery task inside each component. Do not include it in the `start_sequence`.

## 4. Test Automatic Recovery

Save and deploy your updated configuration file to the Raspberry Pi by following the instructions in [Section 2.1](#21-deploy-the-configuration-file).

Make sure the previous QPLMS instance and workshop processes have stopped before continuing.

Run all remaining commands in this section on the Raspberry Pi through SSH.

Launch QPLMS again:

```bash
plms -s all /home/qnxuser/workshop.cfg &
```

Once the system is running, check the process IDs:

```bash
pidin ar
```

Terminate the UI process:

```bash
slay -s SIGKILL ui_monitor
```

Observe the system and verify that:

- The UI restarts automatically.
- The session-dependent processes restart.
- Heart rate and SpO₂ measurements continue to update after recovery.
- Alarm functionality is restored.

Check the process IDs again:

```bash
pidin ar
```

The restarted processes should have new process IDs.

Repeat the recovery test by terminating the Alarm Manager:

```bash
slay -s SIGKILL alarm-manager
```

Then test the Pulse Oximeter:

```bash
slay -s SIGKILL pulse-oximeter
```

Allow the system to recover completely between each test.

## 5. Stop the System

To shut down the workshop's QPLMS instance, run:

```bash
plmsctrl shutdown
```

Check that the workshop processes have stopped:

```bash
pidin ar
```

If the shutdown command is unavailable or the system does not stop properly, you can forcibly terminate QPLMS using:

```bash
slay -s SIGKILL plms
```

Then terminate any remaining workshop processes:

```bash
slay -s SIGKILL ui_monitor alarm-manager pulse-oximeter
```

Only use these commands when no other applications depend on the QPLMS instance. This is a forced cleanup rather than a graceful system shutdown.

---

You have now successfully configured QPLMS to automatically launch, monitor, and recover the processes in your pulse oximeter system!

<div>
  <b>Back:</b> <a href="./activity-02.md">Activity 2: Detecting Alarm Conditions</a>
  &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;
  <b><a href="../README.md">Top</a></b>
  &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;
  <b>Next:</b> <a href="./activity-04.md">Activity 4: Digital Signal Processing</a>
</div>
