#include "telemetry.h"
#include <math.h>
#include <stddef.h>

bool telemetry_init(TelemetryPacket *pkt) {
    if (pkt == NULL) {
        return false;
    }
    pkt->timestamp_ms = 0U;
    pkt->roll_deg = 8.0;
    pkt->pitch_deg = -5.0;
    pkt->battery_pct = 85.0;
    pkt->mode = MODE_POINTING;
    return true;
}

bool telemetry_is_valid(const TelemetryPacket *pkt) {
    if (pkt == NULL) {
        return false;
    }
    if (isnan(pkt->roll_deg) || isnan(pkt->pitch_deg) || isnan(pkt->battery_pct)) {
        return false;
    }
    if (fabs(pkt->roll_deg) > MAX_ANGLE_ABS_DEG || fabs(pkt->pitch_deg) > MAX_ANGLE_ABS_DEG) {
        return false;
    }

    return true;
}

bool telemetry_step(TelemetryPacket *pkt, double dt_s, double torque_cmd) {
    if (pkt == NULL || dt_s <= 0.0) {
        return false;
    }

    pkt->timestamp_ms += (uint32_t)(dt_s * 1000.0);
    pkt->roll_deg += torque_cmd * dt_s * 2.0;
    pkt->pitch_deg -= torque_cmd * dt_s * 1.0;

    double drain_rate = (pkt->mode == MODE_SAFE) ? 0.05 : (0.15 + fabs(torque_cmd) * 0.1);
    pkt->battery_pct -= drain_rate * dt_s;

    if (pkt->battery_pct < BATTERY_MIN_PCT) {
        pkt->battery_pct = BATTERY_MIN_PCT;
    }

    if (pkt->battery_pct <= BATTERY_SAFE_THRESHOLD_PCT) {
        pkt->mode = MODE_SAFE;
    }

    return telemetry_is_valid(pkt);
}

const char *telemetry_mode_name(FlightMode mode) {
    switch (mode) {
        case MODE_STANDBY:
            return "STANDBY";
        case MODE_POINTING:
            return "POINTING";
        case MODE_SAFE:
            return "SAFE";
        default:
            return "UNKNOWN";
    }
}
