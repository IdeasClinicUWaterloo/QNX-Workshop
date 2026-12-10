# Activity 4: Digital Signal Processing

Throughout this workshop, you may have noticed that the heart rate and blood oxygen saturation measurements from the MAX30102 fluctuate and sometimes produce unrealistic results.

In this activity, you will implement a digital filter to improve the quality of the signal used to calculate these measurements.

## What You'll Learn in This Activity

- How a bandpass filter can improve signal quality.
- How to implement an Infinite Impulse Response (IIR) filter in C.
- How to evaluate the effects of filtering on sensor measurements.

---

## Why Do We Need Filtering?

When you place your fingertip on the MAX30102 sensor, the sensor measures changes in reflected light caused by changes in blood volume. This produces a photoplethysmography (PPG) signal.

However, the measured signal also contains unwanted components caused by factors such as:

- Finger movement.
- Changes in pressure between the sensor and skin.
- Ambient light.

This can make it difficult to accurately identify individual heartbeats. As a result, we can use digital signal processing (DSP) techniques to help isolate the physiological signal we are interested in.

## Bandpass Filters

A bandpass filter allows a selected range of frequencies to pass through while attenuating frequencies outside that range.

For this workshop, we will use a fourth-order Butterworth bandpass filter with a frequency range of approximately 0.8–6 Hz.

### Why 0.8–6 Hz?

The cutoff frequencies were chosen so that the filter passes only the range of frequencies that could reasonably correspond to human heartbeat.

The relationship between the frequency of a heartbeat and heart rate is given by:

$$
BPM = f \times 60
$$

where $f$ is the frequency in Hertz (Hz).

| Frequency | Heart Rate |
| :--- | :--- |
| 0.8 Hz | 48 BPM |
| 1 Hz | 60 BPM |
| 2 Hz | 120 BPM |
| 3 Hz | 180 BPM |

> **Note:** 
> While filtering can improve signal quality, but it cannot completely remove motion artifacts that overlap with the frequency range of the physiological signal.

---

## Implement the Bandpass Filter

Navigate to `src/pulse-oximeter/max30102_dsp.c`.

### Fourth-Order IIR Filter

For this workshop, we will implement a fourth-order Infinite Impulse Response (IIR) filter.

An IIR filter calculates its output using the current input, previous inputs and previous outputs.

Rather than implementing one large filter, we divide it into two smaller second-order filter sections and connect them sequentially. This is called **cascading**.

The output of the first filter becomes the input of the second filter. You will implement a function for a single second-order filter section and then reuse it to create the fourth-order filter.

### Second-order IIR Difference Equation

A second-order IIR filter can be described using the following difference equation:

$$
y[n] = b_0x[n] + b_1x[n-1] + b_2x[n-2] - a_1y[n-1] - a_2y[n-2]
$$

Where:

- $x[n]$ is the current input sample.
- $y[n]$ is the current output sample.
- $n-1$ represents the previous sample.
- $n-2$ represents the sample before that.
- $b_0$, $b_1$, $b_2$, $a_1$ and $a_2$ are the filter coefficients.

You are provided with a structure called `IIR_4th_t` that stores the coefficients and sample history for an individual filter section.

The variables in the difference equation correspond to the following variables in the code:

| Difference Equation | Code |
| :--- | :--- |
| $x[n]$ | `x` |
| $x[n-1]$ | `iir->xn_1` |
| $x[n-2]$ | `iir->xn_2` |
| $y[n]$ | `y` |
| $y[n-1]$ | `iir->yn_1` |
| $y[n-2]$ | `iir->yn_2` |
| $b_0$ | `iir->b0` |
| $b_1$ | `iir->b1` |
| $b_2$ | `iir->b2` |
| $a_1$ | `iir->a1` |
| $a_2$ | `iir->a2` |

Each time `update_iir()` is called, the filter:

1. Calculates the output using the current sample and previous samples.
2. Updates the stored input and output history.
3. Returns the filtered output.

#### You will

Locate **TODO 1** inside `update_iir()`. 

The first two terms of the difference equation have already been implemented for you. Complete the calculation of `y` by adding the remaining three terms of the difference equation.

Use the table above to identify the corresponding variables.

**Hint:** 
- Pay attention to the positive and negative signs in the equation.

The code for updating the input and output history has already been provided. You do not need to modify it.

### Cascade Two Filter Sections

Now that you have implemented a second-order filter, you can reuse `update_iir()` to create a fourth-order filter.

You are provided with an array containing two filter sections:

```c
IIR_4th_t iir[2];
```

| Filter Section | Description |
| :--- | :--- |
| `iir[0]` | First second-order filter section. |
| `iir[1]` | Second second-order filter section. |

Each section has its own coefficients and sample history.

#### You will: 

Locate **TODO 2** inside `update_iir4()`.

Replace the value assigned to `y2` with a call to `update_iir()` that passes the output of the first filter section through the second filter section.

**Hint:** 
- The input to the second filter section is `y1`, not the original input sample.

The final filtered output will then be returned as an integer.

---

## Enabling the Bandpass Filter

Open `src/pulse-oximeter/main.c`.

### Initialize and Enable the Filter

Locate **TODO 3** inside `main()`.

Uncomment the following lines:

```c
IIR_4th_t bpf[2] = {0};

init_iir4(bpf);
MAX30102_setFilter(bpf);
```

| Function | Purpose |
| :--- | :--- |
| `init_iir4()` | Initializes the coefficients and sample history of both filter sections. |
| `MAX30102_setFilter()` | Enables the filter in the sensor processing code. |

The filter will now be applied to incoming samples through the provided signal processing code.

---

## Checkpoint: Testing and Validation

Before testing your filter, recall how the signal behaved in the previous activities. You may have noticed unstable measurements when moving your finger.

1. Stop all currently running workshop processes by pressing `Ctrl C` and running:
```bash
slay -s SIGKILL plms ui_monitor alarm-manager pulse-oximeter
```
2. Compile, deploy, and run your programs using the same steps as the previous activity.
3. Place your fingertip on the MAX30102 sensor and hold it still. Allow the filter and measurement calculations to settle. Observe the signal displayed on the UI.

It should look similar to the image below but the exact results will depend on the sensor readings and the amount of movement of your finger.

![Graph of filtered ir and red light signals](./assets/filtered-signals.png)

### Try:

1. Holding your finger still and observe the filtered signal.
2. Moving your finger slightly and observe how the signal changes.
3. Holding your finger still again and observe how the signal settles.

Does the filter completely remove the effects of movement?

### Compare Your Results

Compare the signal before and after enabling the bandpass filter.

If you want to repeat the comparison, temporarily comment out the call to `MAX30102_setFilter()` and compile, deploy and run your programs again.

---

## Challenge (Optional)

Our filter is designed to preserve a selected range of frequencies.

What do you think would happen if we increased the lower cutoff frequency or decreased the upper cutoff frequency?

Consider how these changes might affect our ability to detect individual heartbeats.

---

Congratulations!

You have successfully implemented a fourth-order IIR bandpass filter and integrated it into your pulse oximeter system.

Throughout this workshop, you have explored how inter-process communication, alarm management, automatic process recovery and digital signal processing can be combined to build an embedded system on QNX.

---

<table>
  <tr>
    <td width="400" align="left">
      <b>Back:</b> <a href="./activity-03.md">Activity 3: Introduction to QPLMS</a>
    </td>
    <td width="400" align="center">
      <b><a href="../README.md">Top</a></b>
    </td>
    <td width="400" align="right" />
      
  </tr>
</table>
