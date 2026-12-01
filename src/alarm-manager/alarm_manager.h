#ifndef ALARM_MANAGER_H
#define ALARM_MANAGER_H

#include <stdbool.h>
#include <stdint.h>
#include <time.h>

#define BUFFER_SIZE 512
#define INVALID_READING (-999)

// Alarm types
typedef enum {
    // Physiological alarms
    ALARM_LOSS_PULSE = 0,
    ALARM_SPO2_LOW,
    ALARM_BPM_LOW,
    ALARM_BPM_HIGH,

    // Technical alarms
    ALARM_SENSOR_OFF,
    ALARM_MEASUREMENT_TIMEOUT,

    ALARM_COUNT
} Alarm_Id_t;

// Severity
typedef enum {
    PRIORITY_LOW = 0,
    PRIORITY_MEDIUM,
    PRIORITY_HIGH
} Alarm_Priority_t;

// Current states
typedef enum {
    STATE_INACTIVE = 0,
    STATE_ACTIVE,        
} Alarm_State_t;

typedef struct{
    Alarm_Id_t id; 
    Alarm_Priority_t priority;
    Alarm_State_t state;
    char message[BUFFER_SIZE];
} Alarm_t;

typedef struct {
    int32_t spo2;
    int32_t heartRate;
    int32_t ir;
    struct timespec last_bpm_us;
    struct timespec last_spo2_us;
} Alarm_Parameters_t;

typedef struct {
    uint16_t code; 
    Alarm_t alarms[ALARM_COUNT];
} AlarmMessage_t;

bool update_alarm_states(Alarm_Parameters_t *params);

void get_alarms(AlarmMessage_t *msg);

#endif