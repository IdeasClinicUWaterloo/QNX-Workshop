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

Since the Alarm Manager communicates with the UI, add the following dependency inside the alarm-manager component:

```
depend = ["ui:session"]
```

To ensure that the UI component starts before the Alarm Manager. It also allows QPLMS to restart the Alarm Manager alongside the UI if the UI fails and is restarted.

### 1.2. Create Main Tasks

The main task defines how a process is launched.

It has the following properties: 


| Properties |  |
| :--- | :--- |
| `command` | Path to the executable. |
| `cwd` | Working directory of the process. |
| `stdout` | Destination for standard output. |
| `stderr` | Destination for error messages. |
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

**Your task:**

Using the UI component as a reference, create a main task for the Alarm Manager and Pulse Oximeter.

**Note:**

The executable paths are:

- `ui`: /home/qnxuser/workshop-ui/ui_monitor
- `alarm-manager`: /home/qnxuser/alarm-manager
- `pulse-oximeter`: /home/qnxuser/pulse-oximeter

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

Deploy your updated configuration file to the Raspberry Pi. 

**Note:** Remeber to stop any previously launched workshop processes.

In your Raspberry Pi terminal, run:

```
plms -s all /home/qnxuser/workshop.cfg &
```

Place your fingertip on the MAX30102 sensor. You should see your measurements displayed on the monitor.

You can stop it with: 

```
slay -s plms ui_monitor alarm-manager pulse-oximeter
```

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

These are the recovery actions:

| | |
| :--- | :--- |
| NONE | Performs no recovery action. |
| STOP | Stops the component and its session-dependent components. |
| RESTART | Restarts the component and its session-dependent components. |
| FAULT | Places the failed component in a fault state. |

When using `RESTART`:
- `max_tries`: the maximum number of recovery attempts.
- `wait_time`: how long to wait before restarting the component (in milliseconds).

**Your task:**

Add a recovery task to all three components so that QPLMS automatically attempts to recover them when they terminate unexpectedly.

## 4. Test Automatic Recovery

Deploy your updated configuration file and launch QPLMS again:

```
plms -s all /home/qnxuser/workshop.cfg &
```

Once the system is running, terminate the UI process:

```
slay -s SIGKILL ui_monitor
```

## 5. Stop the System

For this workshop, you can forcibly terminate the workshop's QPLMS instance and all three application processes using:

```
slay -s SIGKILL plms ui_monitor alarm-manager pulse-oximeter
```

Only use this command when you are finished testing and no other applications depend on that QPLMS instance. This is a forced cleanup rather than a graceful system shutdown.

<div style="display:flex; justify-content:center; position:relative;">

  <span style="position:absolute; left:0;">
    <b>Back:</b> <a href="./activity-02.md">Activity 2: Detecting Alarm Conditions</a>
  </span>
  
  <span>
    <b><a href="../README.md">Top</a></b>
  </span>

  <span style="position:absolute; right:0;">
    <b>Next:</b> <a href="./activity-04.md">Activity 4: Digital Signal Processing</a>
  </span>
</div>