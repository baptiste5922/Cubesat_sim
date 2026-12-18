#include "attitude.h"
#include <math.h>
#include <stddef.h>

static double clamp_torque(double torque, double max_abs) {
    if (torque > max_abs) {
        return max_abs;
    }
    if (torque < -max_abs) {
        return -max_abs;
    }
    return torque;
}

bool attitude_init(AttitudeController *ctrl, double target_roll_deg) {
    if (ctrl == NULL || isnan(target_roll_deg)) {
        return false;
    }
    if (fabs(target_roll_deg) > MAX_ANGLE_ABS_DEG) {
        return false;
    }

    ctrl->target_roll_deg = target_roll_deg;
    ctrl->kp = KP_ROLL;
    ctrl->max_torque = MAX_TORQUE_CMD;
    return true;
}

double attitude_compute_torque(const AttitudeController *ctrl, const TelemetryPacket *pkt) {
    if (ctrl == NULL || pkt == NULL || !telemetry_is_valid(pkt)) {
        return 0.0;
    }

    if (pkt->mode == MODE_SAFE || pkt->mode == MODE_STANDBY) {
        return 0.0;
    }

    double error_deg = ctrl->target_roll_deg - pkt->roll_deg;
    double raw_torque = ctrl->kp * error_deg;
    return clamp_torque(raw_torque, ctrl->max_torque);
}

void attitude_apply_safety(AttitudeController *ctrl, TelemetryPacket *pkt) {
    if (ctrl == NULL || pkt == NULL) {
        return;
    }

    if (pkt->battery_pct <= BATTERY_SAFE_THRESHOLD_PCT) {
        pkt->mode = MODE_SAFE;
        ctrl->target_roll_deg = 0.0;
    }
}