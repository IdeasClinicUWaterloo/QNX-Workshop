#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <unistd.h>
#include <stdint.h>
#include <errno.h>
#include "alarm_manager.h"
#include "max30102.h"
#include "workshop_ipc_defs.h"

#include <time.h>

// Connection IDs
static int ui_coid = -1;
static int alarm_coid = -1;

// Create channel
name_attach_t* init_channel(void) {
    name_attach_t *attach = name_attach(NULL, ALARM_NAME, 0);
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

    // Check for tripped alarms
    Alarm_Parameters_t params = {
        .heartRate = INVALID_READING,
        .spo2      = INVALID_READING,
        .ir        = 0
    };

    for(;;) {

        //Timeout 
        TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_RECEIVE,NULL,NULL,NULL);

        // Poll for messages
        struct _pulse pulse_msg;
        int rcvid = MsgReceive(attach->chid, &pulse_msg, sizeof(pulse_msg), NULL);

        if (rcvid > 0) {
            MsgReply(rcvid, 0, NULL, 0);

        } else if (rcvid == 0) {
            // Parse data from sensor
            switch (pulse_msg.code) {
                case EVENT_HEARTRATE:
                    params.heartRate = pulse_msg.value.sival_int;
                    clock_gettime(CLOCK_MONOTONIC, &params.last_bpm_us);
                    break;

                case EVENT_SPO2:
                    params.spo2 = pulse_msg.value.sival_int;
                    clock_gettime(CLOCK_MONOTONIC, &params.last_spo2_us);
                    break;

                case EVENT_IR:
                    params.ir = pulse_msg.value.sival_int;
                    break;

                default:
                    break;
            }

        } else if (errno != ETIMEDOUT && errno != EINTR) {
            perror("MsgReceive");
            break;
        }

        // Send updated alarms to UI
        if(update_alarm_states(&params)) {
            AlarmMessage_t alarm_msg;
            get_alarms(&alarm_msg);

            MsgSend(ui_coid, &alarm_msg, sizeof(alarm_msg) , NULL, 0);
        }

    }
}