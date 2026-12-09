#include <stdbool.h>
#include <stdint.h>
#include <sys/neutrino.h>
#include <unistd.h>
#include "workshop_ipc_defs.h"
#include "max30102.h"
#include "max30102_dsp.h"

// Connection IDs
static int ui_coid = -1;
static int alarm_coid = -1;

bool connect_channels(void) {

    if (ui_coid == -1) {
        ui_coid = name_open(UI_NAME, 0);

        if (ui_coid == -1) {
            perror("UI name_open");
        }
    }

    if (alarm_coid == -1) {

        // TODO 3: Connect to the Alarm Manager
        alarm_coid = -1;

        if (alarm_coid == -1) {
            perror("Alarm Manager name_open");
        }
    }

    // TODO 3：Add Alarm Manager to return
    return ui_coid != -1;
}


bool send_pulse(int coid, int code, int32_t value) {
    int status = MsgSendPulse(coid, -1, code, value);
    return status != -1;
}

// Send IR and RED sensor samples to the UI
void onNewSample(uint32_t ir, uint32_t red) {
    send_pulse(ui_coid, EVENT_IR, ir);
    send_pulse(ui_coid, EVENT_RED, red);

    // TODO 6: Send IR to the Alarm Manager

}

int main(void) {

    // Wait to connect to UI and Alarm Manager
    while (!connect_channels()) {
        usleep(100000);
    }

    // Wait for MAX30102 sensor to initialize
    while (!MAX30102_begin()) {
        usleep(100000);
    }

    // Configure sensor
    if (!MAX30102_sensorConfiguration(
        /*ledBrightness=*/50,
        /*sampleAverage=*/MAX30102_SAMPLEAVG_1,
        /*ledMode=*/MAX30102_MODE_RED_IR,
        /*sampleRate=*/MAX30102_SAMPLERATE_200,
        /*pulseWidth=*/MAX30102_PULSEWIDTH_411,
        /*adcRange=*/MAX30102_ADCRANGE_16384
    )) {
        perror("Sensor configuration failed");
        return 1;
    }

    // Register callback
    MAX30102_setSampleCallback(onNewSample);

    /*IIR_4th_t bpf[2] = {0};
    init_iir4(bpf);
    MAX30102_setFilter(bpf);*/

    // Continuously calculate heartrate and SPO2
    for (;;) {
        int32_t SPO2;
        int8_t SPO2Valid;
        int32_t heartRate;
        int8_t heartRateValid;

        MAX30102_heartrateAndOxygenSaturation(
            &SPO2, &SPO2Valid,
            &heartRate, &heartRateValid
        );

        // Send heart rate and SPO2 to the UI
        send_pulse(ui_coid, EVENT_HEARTRATE, heartRate);

        // TODO 4: Send heart rate to the Alarm Manager

        // Send SPO2 to the UI
        send_pulse(ui_coid, EVENT_SPO2, SPO2);

        // TODO 5: Send SPO2 to the Alarm Manager

    }
}
