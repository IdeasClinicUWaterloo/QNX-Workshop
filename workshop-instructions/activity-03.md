# Activity 3: Introduction to QPLMS

In the previous activities, you created communication between the Pulse Oximeter, Alarm Manager, and User Interface (UI).

But what happens if one of these processes unexpectedly stops running?

In this activity, you will explore process failures and configure QNX to automatically recover failed processes.

## What You'll Learn in This Activity

- How to automatically launch and monitor processes using QPLMS.
- How to define dependencies between processes.
- How to configure and test automatic process recovery.

---

## What Happens When a Process Fails?

Recall from Activity 1 that our pulse oximeter system is divided into three independent processes.

Separating functionalities into independent processes helps isolate software failures. However, we still need a way to detect when a process fails and recover it.

As a small experiement, let's see what happens when one of our processes unexpectedly terminates.

1. Compile, deploy, and run your programs using the same steps as Activity 1 and Activity 2. 
2. Place your fingertip on the MAX30102 sensor and verify that the system is working.
3. Now, simulate a process failure by forcibly terminating the pulse oximeter by pressing `Ctrl C` and running:

```bash
slay -s SIGKILL pulse-oximeter
```
Observe that when the pulse-oximeter process is terminated, the sensor measurements on the UI stop updating. To resume normal operation, you must stop the remaining workshop processes and restart the entire system. To avoid doing this manually, we will learn in this activity how to use QPLMS to automatically restart processes.

4. Stop the remaining workshop processes:

```bash
slay ui_monitor pulse-oximeter
```

---

## QNX Process Launch and Monitor Service (QPLMS)

QPLMS is a safety-certified service provided by QNX to manage launching, monitoring and recovering processes.

For our system, QPLMS will be responsible for:

- Launching the three processes.
- Managing dependencies between the processes.
- Monitoring processes for unexpected termination.
- Attempting to recover failed processes.

QPLMS uses a configuration file to determine how these tasks should be performed rather than manually launching each process and restarting it when it fails.

---

## Configuring QPLMS

Open `workshop.cfg` in the project directory.

### Components

In QPLMS, each application or service that we want to manage is represented by a **component**.

We have already defined three components for our pulse oximeter system:

```text
component "ui" {

}

component "alarm-manager" {

}

component "pulse-oximeter" {

}
```

Inside each component, we can specify how it should be launched and what should happen if it fails.

### Main Tasks

A main task defines how QPLMS launches and monitors a process.

The main task for the UI has already been completed for you:

```text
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

| Property | Purpose |
| :--- | :--- |
| `command` | Path to the executable being launched. |
| `cwd` | Working directory of the process. |
| `stdout` | File containing the program's output. |
| `stderr` | File containing error messages. |
| `exec()` | Launches the executable using the specified settings. |
| `start_sequence` | Specifies which tasks to execute when the component starts. |

#### You will:

Use the UI configuration as a reference for the remaining two components:

1. Configure the Alarm Manager

Locate **TODO 1** inside the `alarm-manager` component and complete the `command` and `cwd` properties using the following information:

| Property | Path |
| :--- | :--- |
| Executable | `/home/qnxuser/alarm-manager` |
| Working directory | `/home/qnxuser` |

2. Configure the Pulse Oximeter

Locate **TODO 2** inside the `pulse-oximeter` component.

Using the Alarm Manager configuration as a reference, configure the main task for the Pulse Oximeter.

| Property | Path |
| :--- | :--- |
| Executable | `/home/qnxuser/pulse-oximeter` |
| Working directory | `/home/qnxuser` |

### Process Dependencies

Recall that the Pulse Oximeter communicates with both the UI and the Alarm Manager. The Alarm Manager also communicates with the UI. These relationships can be represented in QPLMS using **dependencies**.

A dependency tells QPLMS that one component relies on another component.

For example, if `process-B` depends on `process-A`, we can write:

```text
component "process-B" {

    depend = ["process-A:session"]

}
```

This tells QPLMS to start `process-A` before starting `process-B`.

#### You will

Locate **TODO 3** inside the `alarm-manager` component and add a session dependency on the `ui` component.

---

## Checkpoint: Test Automatic Process Launching

Make sure all previously launched workshop processes have been stopped.

Deploy your updated configuration file using your **Development Terminal**.

You have only modified the configuration file so you do not need to recompile your C code.

Switch to your **Raspberry Pi Terminal** and run:

```bash
plms -s all /home/qnxuser/workshop.cfg &
```

> **Note:**
> The `-s all` option instructs QPLMS to start all configured components.


If the configuration file is correct, you should see

- The UI should appear on the monitor.
- The Pulse Oximeter should begin collecting sensor measurements.
- The Alarm Manager should begin monitoring measurements.

You no longer need to launch each process manually!

### Stop Your System

Before continuing, stop the workshop's QPLMS instance and any remaining workshop processes:

```bash
slay -s SIGKILL plms ui_monitor alarm-manager pulse-oximeter
```

---

## Automatic Process Recovery

QPLMS can launch our processes, but we also need to specify what it should do when a process unexpectedly terminates.

A **recovery task** defines how QPLMS should respond to a process failure.

For example:

```text
task "recovery" {
    repair = "RESTART"
    max_tries = 5
    wait_time = 500
}
```

| Property | Purpose |
| :--- | :--- |
| `repair` | Specifies the recovery action. |
| `max_tries` | Maximum number of recovery attempts. |
| `wait_time` | Time to wait before restarting, in milliseconds. |

Some of the available recovery actions are:

| Recovery Action | Description |
| :--- | :--- |
| `NONE` | Does not attempt recovery. |
| `STOP` | Stops the failed component and its session-dependent components. |
| `RESTART` | Attempts to restart the failed component and its session-dependent components. |
| `FAULT` | Places the failed component in a fault state. |

For this workshop, we want QPLMS to automatically attempt to restart failed processes.

### You will

Use the UI configuration as a reference for the remaining two components:

1. Locate **TODO 5** inside the `alarm-manager` component and add the recovery action so that QPLMS attempts to restart the UI if it unexpectedly terminates.
2. Repeat for the `pulse-oximeter` component.

All three components should now be configured to automatically recover from unexpected process termination.

---

## Checkpoint: Test Automatic Recovery

Deploy your updated configuration file using your **Development Terminal**.

Switch to your **Raspberry Pi Terminal** and launch QPLMS again:

```bash
plms -s all /home/qnxuser/workshop.cfg &
```

Place your fingertip on the MAX30102 sensor and verify that the system is working.

### Simulate a UI Failure

First, find the UI process and its process ID (PID):

```bash
pidin ar | grep ui_monitor
```

Record the PID.

Now, simulate the same process failure as before:

```bash
slay -s SIGKILL ui_monitor
```

Observe what happens to the UI.

After the UI reappears, run:

```bash
pidin ar | grep ui_monitor
```

If your configuration file is correct you should see a different process ID which indicates that a new instance of the UI has been launched.


### Stop Your System

Once you have finished testing, run:

```bash
slay -s SIGKILL plms ui_monitor alarm-manager pulse-oximeter
```

This is a forced cleanup for the workshop environment, not a graceful system shutdown.

---

Congratulations!

You have successfully configured QPLMS to automatically launch, monitor and recover the processes in your pulse oximeter system!

---

<div>
  <b>Back:</b> <a href="./activity-02.md">Activity 2: Detecting Alarm Conditions</a>
  &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;
  <b><a href="../README.md">Top</a></b>
  &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;
  <b>Next:</b> <a href="./activity-04.md">Activity 4: Digital Signal Processing</a>
</div>
