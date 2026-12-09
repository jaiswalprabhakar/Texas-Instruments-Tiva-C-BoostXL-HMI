#ifndef EBIKE_STATE_H_
#define EBIKE_STATE_H_

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    SCREEN_LOCK = 0,
    SCREEN_DASHBOARD
} ebike_screen_t;

typedef struct {
    ebike_screen_t screen;
    bool           needs_full_redraw;
    bool           is_locked;

    /* Live telemetry (mocked in Phase 1, real sensors in Phase 4) */
    uint8_t        speed_kmh;     /* 0 - 99 km/h */
    uint8_t        battery_pct;   /* 0 - 100 % */
    uint16_t       power_w;       /* 0 - 1500 W */
    uint32_t       odo_tenths;    /* e.g., 1245 -> 124.5 km */
    uint32_t       trip_tenths;   /* e.g., 32   -> 3.2 km */
    uint8_t        pas_level;     /* 0 - 5 */
} ebike_state_t;

void ebike_state_init(ebike_state_t *st);
void ebike_state_sim_step(ebike_state_t *st);

#endif /* EBIKE_STATE_H_ */
