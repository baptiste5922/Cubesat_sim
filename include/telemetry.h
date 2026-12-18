#ifndef TELEMETRY_H
#define TELEMETRY_H

#include <stdbool.h>
#include <stdint.h>

#define SAT_NAME "CUBE-ALPHA"
#define BATTERY_MIN_PCT 0.0
#define BATTERY_MAX_PCT 100.0 
#define BATTERY_SAFE_THRESHOLD_PCT 15.0
#define MAX_ANGLE_ABS_DEG 90.0

typedef enum {
    MODE_STANDBY = 0,
    MODE_POINTING = 1,
    MODE_SAFE = 2
} FlightMode;

typedef struct {
    uint32_t timestamp_ms;
    double roll_deg;
    double pitch_deg;
    double battery_pct;
    FlightMode mode;
} TelemetryPacket;

bool telemetry_init(TelemetryPacket *pkt);
bool telemetry_step(TelemetryPacket *pkt, double dt_s, double torque_cmd);
bool telemetry_is_valid(const TelemetryPacket *pkt);
const char *telemetry_mode_name(FlightMode mode);


#endif