#include "ebike_state.h"

void ebike_state_init(ebike_state_t *st)
{
    st->screen            = SCREEN_LOCK;
    st->needs_full_redraw = true;
    st->is_locked         = true;

    st->speed_kmh         = 0;
    st->battery_pct       = 86;
    st->power_w           = 0;
    st->odo_tenths        = 1245;  /* 124.5 km */
    st->trip_tenths       = 0;     /* 0.0 km */
    st->pas_level         = 1;
}

/*
 * Phase 1 simulator: smoothly ramps speed & power based on PAS level
 * so you can verify zero-flicker dashboard updates without sensors.
 */
void ebike_state_sim_step(ebike_state_t *st)
{
    static uint8_t dist_accum = 0;
    uint8_t target_speed;

    if (st->is_locked) {
        st->speed_kmh = 0;
        st->power_w   = 0;
        return;
    }

    target_speed = (uint8_t)(st->pas_level * 6); /* PAS 0..5 -> 0..30 km/h */

    if (st->speed_kmh < target_speed) {
        st->speed_kmh++;
    } else if (st->speed_kmh > target_speed) {
        st->speed_kmh--;
    }

    st->power_w = (uint16_t)(st->speed_kmh * 14);

    if (st->speed_kmh > 0) {
        dist_accum++;
        if (dist_accum >= 20) {
            dist_accum = 0;
            st->trip_tenths++;
            st->odo_tenths++;
        }
    }
}
