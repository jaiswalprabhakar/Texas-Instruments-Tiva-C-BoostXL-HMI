#include "ui_lock.h"
#include "ebike_config.h"
#include <string.h>

static uint8_t g_digits[OTP_LENGTH];
static uint8_t g_cursor = 0;
static bool    g_show_err = false;

static void draw_digit_box(tContext *ctx, uint8_t idx, bool active)
{
    tRectangle r;
    char buf[2];
    int16_t x0 = (int16_t)(16 + (idx * 48));
    int16_t y0 = 96;

    r.i16XMin = x0;
    r.i16YMin = y0;
    r.i16XMax = x0 + 40;
    r.i16YMax = y0 + 54;

    GrContextForegroundSet(ctx, active ? COL_CARD : COL_BG);
    GrRectFill(ctx, &r);

    GrContextForegroundSet(ctx, active ? COL_ACCENT : COL_BORDER);
    GrRectDraw(ctx, &r);

    /* Thicker highlight border for active digit */
    if (active) {
        r.i16XMin += 1; r.i16YMin += 1;
        r.i16XMax -= 1; r.i16YMax -= 1;
        GrRectDraw(ctx, &r);
    }

    buf[0] = (char)('0' + g_digits[idx]);
    buf[1] = '\0';

    GrContextFontSet(ctx, g_psFontCmss24b);
    GrContextForegroundSet(ctx, active ? COL_ACCENT : COL_TEXT);
    GrContextBackgroundSet(ctx, active ? COL_CARD : COL_BG);
    GrStringDrawCentered(ctx, buf, -1, x0 + 20, y0 + 27, true);
}

static void draw_status_line(tContext *ctx, const char *msg, uint32_t color)
{
    tRectangle r;
    r.i16XMin = 0;
    r.i16YMin = 166;
    r.i16XMax = SCREEN_W - 1;
    r.i16YMax = 192;

    GrContextForegroundSet(ctx, COL_BG);
    GrRectFill(ctx, &r);

    GrContextFontSet(ctx, g_psFontCmss14);
    GrContextForegroundSet(ctx, color);
    GrContextBackgroundSet(ctx, COL_BG);
    GrStringDrawCentered(ctx, msg, -1, SCREEN_W / 2, 179, true);
}

void ui_lock_reset(void)
{
    uint8_t i;
    for (i = 0; i < OTP_LENGTH; i++) {
        g_digits[i] = 0;
    }
    g_cursor   = 0;
    g_show_err = false;
}

void ui_lock_draw_full(tContext *ctx)
{
    tRectangle r;
    uint8_t i;

    /* Clear screen */
    r.i16XMin = 0; r.i16YMin = 0;
    r.i16XMax = SCREEN_W - 1; r.i16YMax = SCREEN_H - 1;
    GrContextForegroundSet(ctx, COL_BG);
    GrRectFill(ctx, &r);

    /* Top brand header */
    r.i16XMin = 0; r.i16YMin = 0;
    r.i16XMax = SCREEN_W - 1; r.i16YMax = 40;
    GrContextForegroundSet(ctx, COL_CARD);
    GrRectFill(ctx, &r);

    GrContextFontSet(ctx, g_psFontCmss20b);
    GrContextForegroundSet(ctx, COL_ACCENT);
    GrContextBackgroundSet(ctx, COL_CARD);
    GrStringDrawCentered(ctx, EBIKE_BRAND_NAME "  LOCKED", -1,
                         SCREEN_W / 2, 20, true);

    /* Subtitle */
    GrContextFontSet(ctx, g_psFontCmss14);
    GrContextForegroundSet(ctx, COL_MUTED);
    GrContextBackgroundSet(ctx, COL_BG);
    GrStringDrawCentered(ctx, "ENTER 6-DIGIT UNLOCK OTP", -1,
                         SCREEN_W / 2, 68, true);

    /* 6 OTP Digit Boxes */
    for (i = 0; i < OTP_LENGTH; i++) {
        draw_digit_box(ctx, i, (i == g_cursor));
    }

    /* Status / Hint bar */
    if (g_show_err) {
        draw_status_line(ctx, "INVALID OTP - TRY AGAIN", COL_ERR);
    } else {
        draw_status_line(ctx, "Test PIN: " PHASE1_TEST_OTP, COL_MUTED);
    }

    /* Bottom controls legend */
    r.i16XMin = 0; r.i16YMin = 208;
    r.i16XMax = SCREEN_W - 1; r.i16YMax = SCREEN_H - 1;
    GrContextForegroundSet(ctx, COL_CARD);
    GrRectFill(ctx, &r);

    GrContextFontSet(ctx, g_psFontCmss12);
    GrContextForegroundSet(ctx, COL_TEXT);
    GrContextBackgroundSet(ctx, COL_CARD);
#if (USE_EXTERNAL_BUTTONS == 0)
    GrStringDrawCentered(ctx, "SW1: Digit+ (Hold:Back)  |  SW2: Next/OK",
                         -1, SCREEN_W / 2, 224, true);
#else
    GrStringDrawCentered(ctx, "UP/DN: Digit  |  SEL: Next/OK  |  BACK: Prev",
                         -1, SCREEN_W / 2, 224, true);
#endif
}

static bool verify_otp(void)
{
    char entered[OTP_LENGTH + 1];
    uint8_t i;

    for (i = 0; i < OTP_LENGTH; i++) {
        entered[i] = (char)('0' + g_digits[i]);
    }
    entered[OTP_LENGTH] = '\0';

    return (strcmp(entered, PHASE1_TEST_OTP) == 0);
}

void ui_lock_handle_event(tContext *ctx, ebike_state_t *st, btn_event_t evt)
{
    uint8_t prev_cursor = g_cursor;

    if (evt == BTN_EVT_NONE) {
        return;
    }

    if (g_show_err) {
        g_show_err = false;
        draw_status_line(ctx, "Test PIN: " PHASE1_TEST_OTP, COL_MUTED);
    }

    switch (evt) {
    case BTN_EVT_UP:
        g_digits[g_cursor] = (uint8_t)((g_digits[g_cursor] + 1) % 10);
        draw_digit_box(ctx, g_cursor, true);
        break;

    case BTN_EVT_DOWN:
        g_digits[g_cursor] = (uint8_t)((g_digits[g_cursor] + 9) % 10);
        draw_digit_box(ctx, g_cursor, true);
        break;

    case BTN_EVT_BACK:
        if (g_cursor > 0) {
            g_cursor--;
            draw_digit_box(ctx, prev_cursor, false);
            draw_digit_box(ctx, g_cursor, true);
        }
        break;

    case BTN_EVT_SELECT:
        if (g_cursor < (OTP_LENGTH - 1)) {
            g_cursor++;
            draw_digit_box(ctx, prev_cursor, false);
            draw_digit_box(ctx, g_cursor, true);
        } else {
            /* Submitted on last digit */
            if (verify_otp()) {
                st->is_locked         = false;
                st->screen            = SCREEN_DASHBOARD;
                st->needs_full_redraw = true;
            } else {
                ui_lock_reset();
                g_show_err = true;
                ui_lock_draw_full(ctx);
            }
        }
        break;

    default:
        break;
    }
}
