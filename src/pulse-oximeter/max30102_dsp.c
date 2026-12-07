#include <stdbool.h>
#include <stdint.h>
#include <max30102_dsp.h>

// Initialize the sample history of an IIR filter section
void init_iir(IIR_4th_t *iir) {
    iir->xn = 0;
    iir->xn_1 = 0;
    iir->xn_2 = 0;

    iir->yn = 0;
    iir->yn_1 = 0;
    iir->yn_2 = 0;
}

// Process a new sample through a second-order IIR filter
double update_iir(IIR_4th_t *iir, double x) {
    double y = 0;

    // TODO: Calculate the output using the IIR difference equation


    // TODO: Update the input sample history


    // TODO: Update the output sample history


    return y;
}

// Initialize the fourth-order IIR filter
void init_iir4(IIR_4th_t iir[2]) {
    // Section 1
    // TODO: Enter the filter coefficients
    iir[0].b0 = 0;
    iir[0].b1 = 0;
    iir[0].b2 = 0;

    iir[0].a1 = 0;
    iir[0].a2 = 0;

    // Section 2
    // TODO: Enter the filter coefficients
    iir[1].b0 = 0;
    iir[1].b1 = 0;
    iir[1].b2 = 0;

    iir[1].a1 = 0;
    iir[1].a2 = 0;

    init_iir(&iir[0]);
    init_iir(&iir[1]);
}

// Reset the sample history of both filter sections
void reset_iir4(IIR_4th_t iir[2]) {
    init_iir(&iir[0]);
    init_iir(&iir[1]);
}

// Process a new sample through the fourth-order IIR filter
int32_t update_iir4(IIR_4th_t iir[2], int32_t input) {
    double output = 0;

    // TODO: Pass the input through the first filter section


    // TODO: Pass the result through the second filter section


    return (int32_t)output;
}