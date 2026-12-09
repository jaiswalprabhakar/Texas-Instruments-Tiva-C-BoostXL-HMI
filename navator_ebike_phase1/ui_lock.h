#ifndef UI_LOCK_H_
#define UI_LOCK_H_

#include <stdint.h>
#include <stdbool.h>
#include "grlib/grlib.h"
#include "ebike_state.h"
#include "buttons_input.h"

void ui_lock_reset(void);
void ui_lock_draw_full(tContext *ctx);
void ui_lock_handle_event(tContext *ctx, ebike_state_t *st, btn_event_t evt);

#endif /* UI_LOCK_H_ */
