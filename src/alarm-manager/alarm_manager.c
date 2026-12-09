#include <stdbool.h>
#include <stdint.h>
#include <time.h>
#include <string.h>
#include <rpi_i2c.h>

#include "alarm_manager.h"
#include "workshop_ipc_defs.h"
#include "max30102.h"

// Alarm limits
#define BPM_HI_LIMIT 170
#define BPM_LO_LIMIT 40
#define SPO2_LO_LIMIT 85

#define PULSE_LOSS_MAX_INVALID_COUNT 2
#define TIMEOUT_US 5000000

// Alarm Table
static Alarm_t alarms[ALARM_COUNT] = {
    [ALARM_LOSS_PULSE] = {
        .id = ALARM_LOSS_PULSE,
        .priority = PRIORITY_HIGH,
        .state = STATE_INACTIVE,
        .message = "Loss of Pulse"
    },
    [ALARM_SPO2_LOW] = {
        .id = ALARM_SPO2_LOW,
        .priority = PRIORITY_MEDIUM,
        .state = STATE_INACTIVE,
        .message = "SpO2 Low"
    },
    [ALARM_BPM_LOW] = {
        .id = ALARM_BPM_LOW,
        .priority = PRIORITY_MEDIUM,
        .state = STATE_INACTIVE,
        .message = "BPM Low"
    },
    [ALARM_BPM_HIGH] = {
        .id = ALARM_BPM_HIGH,
        .priority = PRIORITY_MEDIUM,
        .state = STATE_INACTIVE,
        .message = "BPM High"
    },
    [ALARM_SENSOR_OFF] = {
        .id = ALARM_SENSOR_OFF,
        .priority = PRIORITY_LOW,
        .state = STATE_INACTIVE,
        .message = "Sensor disconnected"
    }
};

// Update an alarm state and return true if its state changed
static bool set_alarm_state(Alarm_Id_t id, bool condition) {
    if (id >= ALARM_COUNT) return false;

    Alarm_State_t new_state = condition ? STATE_ACTIVE : STATE_INACTIVE;

    if (alarms[id].state != new_state) {
        alarms[id].state = new_state;
        return true;
    }

    return false;
}

// Check whether a pulse can be detected
static bool is_pulse_missing(const Alarm_Parameters_t *params) {
    static uint8_t invalid_count = 0;

    // Reset counter if no finger is detected
    if (params == NULL || params->ir <= IR_THRESHOLD) {
        invalid_count = 0;
        return false;
    }

    // Invalid readings
    if (params->heartRate == INVALID_READING && params->spo2 == INVALID_READING) {
        if (invalid_count <= PULSE_LOSS_MAX_INVALID_COUNT) {
            invalid_count++;
        }
    } else {
        invalid_count = 0;
    }

    return (invalid_count > PULSE_LOSS_MAX_INVALID_COUNT);
}

// Check whether the MAX30102 is connected
bool is_sensor_connected() {
    uint8_t part_id = 0;
    int resp = smbus_read_byte_data(
        BUS,
        MAX30102_IIC_ADDRESS, MAX30102_PARTID,
        &part_id
    );

    if (resp != I2C_SUCCESS) return false;

    return part_id == MAX30102_EXPECTED_PARTID;
}

// Evaluate all alarm conditions
// Returns true if any alarm state has changed
bool update_alarm_states(Alarm_Parameters_t *params) {
    bool is_updated = false; 

    // Loss of pulse
    bool no_pulse = is_pulse_missing(params);
    is_updated |= set_alarm_state(ALARM_LOSS_PULSE, no_pulse);

    // SPO2 
    if(params->spo2 != INVALID_READING) {
        // TODO 9: Detect low SpO2
        bool spo2_condition = false;

        is_updated |= set_alarm_state(ALARM_SPO2_LOW, spo2_condition);
    }

    // Heart rate 
    if(params->heartRate != INVALID_READING) {
        // TODO 10: Detect low and high heart rate
        bool bpm_lo_condition = false; 
        bool bpm_hi_condition = false; 

        is_updated |= set_alarm_state(ALARM_BPM_LOW, bpm_lo_condition);
        is_updated |= set_alarm_state(ALARM_BPM_HIGH, bpm_hi_condition);
    }
    
    // Sensor disconnected
    // TODO 11: Detect sensor disconnection
    bool sensor_off = false;
    is_updated |= set_alarm_state(ALARM_SENSOR_OFF, sensor_off);

    return is_updated; 
}

// Package the current alarm states into an IPC message
void get_alarms(AlarmMessage_t *msg) {
    msg->code = EVENT_ALARM;
    memcpy(msg->alarms, alarms, sizeof(msg->alarms));

    // TODO 12: Send alarms to the UI
    
}