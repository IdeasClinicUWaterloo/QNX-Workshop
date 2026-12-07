#include <stdbool.h>
#include <stdint.h>
#include <time.h>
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
    },
    [ALARM_MEASUREMENT_TIMEOUT] = {
        .id = ALARM_MEASUREMENT_TIMEOUT, 
        .priority = PRIORITY_LOW, 
        .state = STATE_INACTIVE, 
        .message = "No recent measurements"
    }
};

static bool set_alarm_state(Alarm_Id_t id, bool condition) {
    if (id >= ALARM_COUNT) return false;

    Alarm_State_t new_state = condition ? STATE_ACTIVE : STATE_INACTIVE;
    if (alarms[id].state != new_state) {
        alarms[id].state = new_state;
        return true;
    }

    return false;
}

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

static bool is_timed_out(struct timespec last_time) {
    struct timespec current_time;
    clock_gettime(CLOCK_MONOTONIC, &current_time);

    int64_t elapsed_us =
        ((int64_t)current_time.tv_sec - last_time.tv_sec) * 1000000LL +
        ((int64_t)current_time.tv_nsec - last_time.tv_nsec) / 1000LL;

    return elapsed_us >= TIMEOUT_US;
}

bool update_alarm_states(Alarm_Parameters_t *params) {
    bool is_updated = false; 

    // Loss of pulse
    is_updated |= set_alarm_state(ALARM_LOSS_PULSE, is_pulse_missing(params));

    // SPO2 and Heartrate 
    if(params->spo2 != INVALID_READING){
        is_updated |= set_alarm_state(ALARM_SPO2_LOW, params->spo2 < SPO2_LO_LIMIT);
    }

    // SPO2 and Heartrate 
    if(params->heartRate != INVALID_READING){
        is_updated |= set_alarm_state(ALARM_BPM_LOW, params->heartRate < BPM_LO_LIMIT);
        is_updated |= set_alarm_state(ALARM_BPM_HIGH, params->heartRate > BPM_HI_LIMIT);
    }
    
    // Sensor disconnected
    is_updated |= set_alarm_state(ALARM_SENSOR_OFF, !is_sensor_connected());

    // Sensor has not given measurement recently
    bool measurement_timeout = is_timed_out(params->last_bpm_us) ||  is_timed_out(params->last_spo2_us);
    is_updated |= set_alarm_state(ALARM_MEASUREMENT_TIMEOUT, measurement_timeout);

    return is_updated; 
}

void get_alarms(AlarmMessage_t *msg) {
    msg->code = EVENT_ALARM;
    memcpy(msg->alarms, alarms, sizeof(msg->alarms));
}