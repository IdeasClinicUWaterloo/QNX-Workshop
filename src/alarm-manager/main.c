#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>
#include "alarm_manager.h"
#include "max30102.h"
#include "workshop_ipc_defs.h"

// Connection IDs
static int ui_coid = -1;
static int alarm_coid = -1;

// TODO 1: Create a named channel
name_attach_t* init_channel(void) {

    name_attach_t *attach = NULL;

    if (attach == NULL) {
        perror("name_attach");
    }

    return attach;
}

// Connect to channel
bool connect_channel(void) {
    ui_coid = name_open(UI_NAME, 0);

    if (ui_coid == -1) {
        perror("name_open");
        return false;
    }

    return true;
}

// Send alarms to UI
bool send_ui_pulse(int code, int32_t value) {
    int status = MsgSendPulse(ui_coid, -1, code, value);
    return status != -1;
}

int main(void) {

    // Create channel
    name_attach_t *attach = init_channel();
    usleep(1000);

     // Wait to connect to UI
    while (!connect_channel()) {
        usleep(100000);
    }

    // Default sensor readings used to evaluate alarm conditions
    Alarm_Parameters_t params = {
        .heartRate = INVALID_READING,
        .spo2      = INVALID_READING,
        .ir        = 0
    };

    // Event loop
    for(;;) {

        // TODO 2: Receive incoming pulses
        struct _pulse pulse_msg;
        int rcvid =  -1;

        // Handle recieved data from MAX30102
        if (rcvid > 0) {
            MsgReply(rcvid, 0, NULL, 0);

        } else if (rcvid == 0) {

            switch (pulse_msg.code) {
                case EVENT_HEARTRATE:
                    params.heartRate = pulse_msg.value.sival_int;
                    printf("Received BPM: %d\n", pulse_msg.value.sival_int);
                    break;

                case EVENT_SPO2:
                    // TODO 7: Store SPO2 data

                    printf("Received SpO2: %d\n", pulse_msg.value.sival_int);
                    break;

                case EVENT_IR:
                    // TODO 8: Store IR data

                    printf("Received IR: %d\n", pulse_msg.value.sival_int);
                    break;

                default:
                    break;
            }

        } else if (errno != ETIMEDOUT && errno != EINTR) {
            perror("MsgReceive");
            break;
        }

        // Evaluate alarm conditions
        if(update_alarm_states(&params)) {
            AlarmMessage_t alarm_msg;
            get_alarms(&alarm_msg);
            
            // TODO 12: Send alarms to the UI
            
        }
    }
}
