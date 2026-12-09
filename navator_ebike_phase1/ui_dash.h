#ifndef UI_DASH_H_
#define UI_DASH_H_

#include <stdint.h>
#include <stdbool.h>
#include "grlib/grlib.h"
#include "ebike_state.h"
#include "buttons_input.h"

void ui_dash_draw_static(tContext *ctx);
void ui_dash_draw_dynamic(tContext *ctx, const ebike_state_t *st, bool force);
void ui_dash_handle_event(ebike_state_t *st, btn_event_t evt);

#endif /* UI_DASH_H_ */
