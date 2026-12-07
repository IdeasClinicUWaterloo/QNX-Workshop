# Activity 4: Digital Signal Processing

You may have noticed throughout this workshop that the heart rate and blood oxygen measurements from the MAX30102 fluctuate and sometimes produce unrealistic results.

One reason for this is **motion artifacts**. When your finger moves, the pressure between the sensor and skin changes, and varying amounts of ambient light may reach the photodetector. These disturbances can be much larger than the physiological signal we are trying to measure.

We can improve signal quality using a **band-pass filter** with a frequency range of approximately 0.8–6 Hz. A commonly used filter design for biomedical signal processing is the Butterworth filter, which provides a smooth frequency response within its passband.

## Why 0.8–6 Hz?

The band-pass filter preserves the frequency range containing the pulsatile component of the PPG signal while attenuating unwanted frequency components.

The relationship between frequency and heart rate is given by:

$$
BPM = f \times 60
$$

| Frequency | Heart Rate |
|---|---|
| 0.8 Hz | 48 BPM |
| 1 Hz | 60 BPM |
| 2 Hz | 120 BPM |
| 3 Hz | 180 BPM |
| 6 Hz | 360 BPM |

The lower cutoff frequency helps remove the DC component and slow baseline fluctuations, while the upper cutoff frequency helps reduce high-frequency noise and preserve important features of the pulse waveform.

Although filtering can improve signal quality, it cannot completely remove motion artifacts that overlap with the frequency range of the physiological signal.

## 1. Create the Band-Pass Filter

Navigate to `src/pulse-oximeter/max30102_dsp.c`.

### 1.1. Fourth-Order IIR Filter

For this workshop, we will implement a fourth-order Infinite Impulse Response (IIR) filter.

Instead of implementing one large, complicated filter, we divide it into two smaller second-order filter sections and connect them sequentially. This is called **cascading**.

The output of the first filter becomes the input of the second filter.

```
Raw Signal → 2nd-Order Filter → 2nd-Order Filter → Filtered Signal
```

This approach simplifies implementation and debugging and improves numerical stability compared to implementing a higher-order filter directly.

**What you will be doing:**

- Implement a second-order IIR filter.
- Cascade two second-order filter sections to create a fourth-order filter.

### 1.2. Difference Equation

A second-order IIR filter can be described using the following difference equation:

$$
y[n] = b_0x[n] + b_1x[n-1] + b_2x[n-2] - a_1y[n-1] - a_2y[n-2]
$$

Where:

| Variable | Description |
|---|---|
| $x[n]$ | Current input sample |
| $x[n-1]$ | Previous input sample |
| $x[n-2]$ | Input sample from two iterations ago |
| $y[n]$ | Current output sample |
| $y[n-1]$ | Previous output sample |
| $y[n-2]$ | Output sample from two iterations ago |
| $b_0, b_1, b_2, a_1, a_2$ | Filter coefficients |

Different coefficient values produce different filter characteristics. These coefficients can be calculated using filter design tools such as MATLAB.

For this workshop, the coefficients have already been calculated for you so that you can focus on implementing the filter.

### 1.3. Implement the Second-Order Filter

Locate the `update_iir()` function.

You are provided with a structure called `IIR_4th_t`, which stores the filter coefficients and previous input and output samples for an individual filter section.

The variables in the difference equation correspond to the following variables in the code:

| Difference Equation | Code |
|---|---|
| $x[n]$ | `x` |
| $x[n-1]$ | `iir->xn_1` |
| $x[n-2]$ | `iir->xn_2` |
| $y[n]$ | `y` |
| $y[n-1]$ | `iir->yn_1` |
| $y[n-2]$ | `iir->yn_2` |
| $b_0, b_1, b_2$ | `iir->b0`, `iir->b1`, `iir->b2` |
| $a_1, a_2$ | `iir->a1`, `iir->a2` |

After calculating the output, the previous input and output samples must be updated so that they can be used when processing the next sample.

**Your task:**

Complete the `update_iir()` function by implementing the difference equation.

The code for updating the input and output history has already been provided.

### 1.4. Implement the Fourth-Order Filter

Locate the `update_iir4()` function.

Now that you have implemented a second-order filter, you can reuse `update_iir()` to create a fourth-order filter.

You are provided with an array containing two filter sections:

```c
IIR_4th_t iir[2]
```

Each section contains its own filter coefficients and sample history.

**Your task:**

Complete the `update_iir4()` function by:

1. Passing the input sample through the first filter section.
2. Passing the output of the first section through the second filter section.
3. Returning the final filtered output as an `int32_t`.

## 2. Enable the Band-Pass Filter

Navigate to `src/pulse-oximeter/main.c`.

Uncomment the following code to initialize and enable your filter:

```c
IIR_4th_t bpf[2] = {0};

init_iir4(bpf);
MAX30102_setFilter(bpf);
```

The provided `init_iir4()` function initializes the coefficients and sample history for both filter sections.

## 3. Test Your Filter

Compile, deploy and run your updated program.

Place your fingertip on the MAX30102 sensor and observe the signal displayed on the UI.

Compare the signal before and after enabling the band-pass filter.

<div style="display:flex; justify-content:center; position:relative;">

  <span style="position:absolute; left:0;">
    <b>Back:</b> <a href="./activity-03.md">Activity 3: Introduction to QPLMS</a>
  </span>
  
  <span>
    <b><a href="../README.md">Top</a></b>
  </span>
</div>