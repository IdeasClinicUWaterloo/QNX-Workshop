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

    // TODO: Determine whether a finger is present

    // TODO: Determine whether a pulse is being detected

    return false;
}

// Check whether the MAX30102 is connected
bool is_sensor_connected(void) {
    uint8_t part_id = 0;

    int resp = smbus_read_byte_data(
        BUS,
        MAX30102_IIC_ADDRESS,
        MAX30102_PARTID,
        &part_id
    );

    if (resp != I2C_SUCCESS) return false;

    return part_id == MAX30102_EXPECTED_PARTID;
}

// Check whether a measurement has timed out
static bool is_timed_out(struct timespec last_time) {
    struct timespec current_time;
    clock_gettime(CLOCK_MONOTONIC, &current_time);

    int64_t elapsed_us =
        ((int64_t)current_time.tv_sec - last_time.tv_sec) * 1000000LL +
        ((int64_t)current_time.tv_nsec - last_time.tv_nsec) / 1000LL;

    return elapsed_us >= TIMEOUT_US;
}

// Evaluate all alarm conditions
// Returns true if any alarm state has changed
bool update_alarm_states(Alarm_Parameters_t *params) {
    bool is_updated = false;

    // TODO: Loss of pulse alarm

    // TODO: Low SpO2 alarm

    // TODO: Low heart rate alarm

    // TODO: High heart rate alarm

    // TODO: Sensor disconnected alarm

    return is_updated;
}

// Package the current alarm states into an IPC message
void get_alarms(AlarmMessage_t *msg) {
    msg->code = EVENT_ALARM;
    memcpy(msg->alarms, alarms, sizeof(msg->alarms));
}