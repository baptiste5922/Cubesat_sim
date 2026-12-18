#include <stdio.h>
#include "attitude.h"
#include "telemetry.h"

int main(void) {
    TelemetryPacket pkt;
    AttitudeController ctrl;
    const double dt_s = 0.5;
    const int steps = 20;

    printf("Initialisation de %s...\n", SAT_NAME);

    if (!telemetry_init(&pkt) || !attitude_init(&ctrl, 12.0)) {
        printf("Erreur d'initialisation de la simulation\n");
        return 1;
    }

    for (int i = 0; i < steps; ++i) {
        attitude_apply_safety(&ctrl, &pkt);
        double torque_cmd = attitude_compute_torque(&ctrl, &pkt);

        if (!telemetry_step(&pkt, torque_cmd, dt_s) || !telemetry_is_valid(&pkt)) {
            printf("Erreur ou etat invalide a l'iteration %d\n", i);
            return 1;
        }

        printf("t=%5u ms | mode=%-8s | roll=%6.2f deg | batt=%5.1f%% | torque=%6.3f\n",
               pkt.timestamp_ms,
               telemetry_mode_name(pkt.mode),
               pkt.roll_deg,
               pkt.battery_pct,
               torque_cmd);
    }

    return 0;
}