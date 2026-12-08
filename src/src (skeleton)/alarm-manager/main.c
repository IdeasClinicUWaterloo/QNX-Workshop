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

name_attach_t* init_channel(void) {
    // TODO: Create channel for alarm manager

}

// Connect to channel
bool connect_channel(void) {

}

// Send alarms to UI
bool send_ui_pulse(int code, int32_t value) {

}

int main(void) {

    // TODO: Create channel in main()

    // Default sensor readings used to evaluate alarm conditions
    Alarm_Parameters_t params = {
        .heartRate = INVALID_READING,
        .spo2      = INVALID_READING,
        .ir        = 0
    };

    // Event loop
    for(;;) {

       // TODO: Wait for pulses
    

       // TODO: Parse incoming pulses
    }

    // Evaluate alarm conditions
    if(update_alarm_states(&params)) {
        AlarmMessage_t alarm_msg;
        get_alarms(&alarm_msg);

        // TODO: Send updated alarm states to the UI
        
    }
}