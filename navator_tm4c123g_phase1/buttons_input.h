#ifndef BUTTONS_INPUT_H_
#define BUTTONS_INPUT_H_

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    BTN_EVT_NONE = 0,
    BTN_EVT_UP,          /* Increment digit / PAS+ */
    BTN_EVT_DOWN,        /* Decrement digit / PAS- */
    BTN_EVT_SELECT,      /* Next digit / Confirm */
    BTN_EVT_BACK,        /* Prev digit / Clear */
    BTN_EVT_LONG_SELECT  /* Lock bike / Reset */
} btn_event_t;

void        buttons_init(void);
btn_event_t buttons_poll(uint32_t now_ms);

#endif /* BUTTONS_INPUT_H_ */
