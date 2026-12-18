#ifndef ATTITUDE_H
#define ATTITUDE_H

#include <stdbool.h>
#include "telemetry.h"

#define MAX_TORQUE_CMD 1.5
#define KP_ROLL 0.15

typedef struct {
    double target_roll_deg;
    double kp;
    double max_torque;
} AttitudeController;

bool attitude_init(AttitudeController *ctrl, double target_roll_deg);
double attitude_compute_torque(const AttitudeController *ctrl, const TelemetryPacket *pkt);
void attitude_apply_safety(AttitudeController *ctrl, TelemetryPacket *pkt);

#endif