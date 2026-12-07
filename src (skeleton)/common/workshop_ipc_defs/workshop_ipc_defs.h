#ifndef WORKSHOP_IPC_DEFS_H
#define WORKSHOP_IPC_DEFS_H

#include <sys/neutrino.h>

// IPC channel names
#define ALARM_NAME "alarm_manager"
#define UI_NAME    "workshop_ui"

// IPC pulse event codes
enum pulse_oximeter_event_t {
    EVENT_HEARTRATE = _PULSE_CODE_MINAVAIL,
    EVENT_SPO2,
    EVENT_IR,
    EVENT_RED,
    EVENT_ALARM,
    EVENT_SET_BPM_HIGH,
    EVENT_SET_BPM_LOW,
    EVENT_SET_SPO2_LOW
};

#endif