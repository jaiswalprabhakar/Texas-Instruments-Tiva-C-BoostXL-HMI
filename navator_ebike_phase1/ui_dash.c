#include "ui_dash.h"
#include "ui_lock.h"
#include "ebike_config.h"
#include <stdio.h>

/* Cached previous values to avoid unnecessary SPI traffic & flicker */
static uint8_t  prev_speed = 255;
static uint8_t  prev_batt  = 255;
static uint16_t prev_power = 65535;
static uint32_t prev_odo   = 0xFFFFFFFF;
static uint32_t prev_trip  = 0xFFFFFFFF;
static uint8_t  prev_pas   = 255;

static void draw_battery_widget(tContext *ctx, uint8_t pct)
{
    tRectangle r;
    char buf[8];
    uint32_t bar_col;
    int16_t fill_w;

    if (pct > 50)      bar_col = COL_OK;
    else if (pct > 20) bar_col = COL_WARN;
    else               bar_col = COL_ERR;

    /* Battery outline */
    r.i16XMin = 212; r.i16YMin = 10;
    r.i16XMax = 254; r.i16YMax = 28;
    GrContextForegroundSet(ctx, COL_BG);
    GrRectFill(ctx, &r);
    GrContextForegroundSet(ctx, COL_TEXT);
    GrRectDraw(ctx, &r);

    /* Battery terminal nub */
    r.i16XMin = 255; r.i16YMin = 15;
    r.i16XMax = 258; r.i16YMax = 23;
    GrRectFill(ctx, &r);

    /* Fill level */
    fill_w = (int16_t)((pct * 38) / 100);
    if (fill_w > 0) {
        r.i16XMin = 214; r.i16YMin = 12;
        r.i16XMax = (int16_t)(214 + fill_w); r.i16YMax = 26;
        GrContextForegroundSet(ctx, bar_col);
        GrRectFill(ctx, &r);
    }

    /* Percentage text */
    sprintf(buf, "%3u%%", (unsigned int)pct);
    GrContextFontSet(ctx, g_psFontCmss14);
    GrContextForegroundSet(ctx, COL_TEXT);
    GrContextBackgroundSet(ctx, COL_CARD);
    GrStringDraw(ctx, buf, -1, 264, 12, true);
}

void ui_dash_draw_static(tContext *ctx)
{
    tRectangle r;

    /* Clear screen */
    r.i16XMin = 0; r.i16YMin = 0;
    r.i16XMax = SCREEN_W - 1; r.i16YMax = SCREEN_H - 1;
    GrContextForegroundSet(ctx, COL_BG);
    GrRectFill(ctx, &r);

    /* Top Header Bar */
    r.i16XMin = 0; r.i16YMin = 0;
    r.i16XMax = SCREEN_W - 1; r.i16YMax = 38;
    GrContextForegroundSet(ctx, COL_CARD);
    GrRectFill(ctx, &r);

    GrContextFontSet(ctx, g_psFontCmss20b);
    GrContextForegroundSet(ctx, COL_ACCENT);
    GrContextBackgroundSet(ctx, COL_CARD);
    GrStringDraw(ctx, EBIKE_BRAND_NAME, -1, 12, 9, true);

    /* Center Speed Card */
    r.i16XMin = 12; r.i16YMin = 48;
    r.i16XMax = 198; r.i16YMax = 162;
    GrContextForegroundSet(ctx, COL_CARD);
    GrRectFill(ctx, &r);
    GrContextForegroundSet(ctx, COL_BORDER);
    GrRectDraw(ctx, &r);

    GrContextFontSet(ctx, g_psFontCmss14);
    GrContextForegroundSet(ctx, COL_MUTED);
    GrContextBackgroundSet(ctx, COL_CARD);
    GrStringDrawCentered(ctx, "SPEED (km/h)", -1, 105, 146, true);

    /* Right Power & PAS Cards */
    r.i16XMin = 208; r.i16YMin = 48;
    r.i16XMax = 308; r.i16YMax = 102;
    GrContextForegroundSet(ctx, COL_CARD);
    GrRectFill(ctx, &r);
    GrContextForegroundSet(ctx, COL_BORDER);
    GrRectDraw(ctx, &r);

    GrContextFontSet(ctx, g_psFontCmss12);
    GrContextForegroundSet(ctx, COL_MUTED);
    GrContextBackgroundSet(ctx, COL_CARD);
    GrStringDrawCentered(ctx, "POWER", -1, 258, 59, true);

    r.i16XMin = 208; r.i16YMin = 108;
    r.i16XMax = 308; r.i16YMax = 162;
    GrContextForegroundSet(ctx, COL_CARD);
    GrRectFill(ctx, &r);
    GrContextForegroundSet(ctx, COL_BORDER);
    GrRectDraw(ctx, &r);

    GrContextFontSet(ctx, g_psFontCmss12);
    GrContextForegroundSet(ctx, COL_MUTED);
    GrContextBackgroundSet(ctx, COL_CARD);
    GrStringDrawCentered(ctx, "PAS LEVEL", -1, 258, 119, true);

    /* Bottom ODO / TRIP Bar */
    r.i16XMin = 12; r.i16YMin = 172;
    r.i16XMax = 308; r.i16YMax = 212;
    GrContextForegroundSet(ctx, COL_CARD);
    GrRectFill(ctx, &r);
    GrContextForegroundSet(ctx, COL_BORDER);
    GrRectDraw(ctx, &r);

    /* Footer hint */
    GrContextFontSet(ctx, g_psFontCmss12);
    GrContextForegroundSet(ctx, COL_MUTED);
    GrContextBackgroundSet(ctx, COL_BG);
#if (USE_EXTERNAL_BUTTONS == 0)
    GrStringDrawCentered(ctx, "SW1: PAS+  |  Hold SW2: Lock Bike",
                         -1, SCREEN_W / 2, 228, true);
#else
    GrStringDrawCentered(ctx, "UP/DN: PAS  |  Hold SEL: Lock Bike",
                         -1, SCREEN_W / 2, 228, true);
#endif

    /* Invalidate cache so first dynamic draw paints everything */
    prev_speed = 255;
    prev_batt  = 255;
    prev_power = 65535;
    prev_odo   = 0xFFFFFFFF;
    prev_trip  = 0xFFFFFFFF;
    prev_pas   = 255;
}

void ui_dash_draw_dynamic(tContext *ctx, const ebike_state_t *st, bool force)
{
    char buf[24];

    if (force || st->battery_pct != prev_batt) {
        prev_batt = st->battery_pct;
        draw_battery_widget(ctx, st->battery_pct);
    }

    if (force || st->speed_kmh != prev_speed) {
        prev_speed = st->speed_kmh;
        sprintf(buf, " %02u ", (unsigned int)st->speed_kmh);
        GrContextFontSet(ctx, g_psFontCmss48b);
        GrContextForegroundSet(ctx, COL_TEXT);
        GrContextBackgroundSet(ctx, COL_CARD);
        GrStringDrawCentered(ctx, buf, -1, 105, 96, true);
    }

    if (force || st->power_w != prev_power) {
        prev_power = st->power_w;
        sprintf(buf, " %4uW ", (unsigned int)st->power_w);
        GrContextFontSet(ctx, g_psFontCmss18b);
        GrContextForegroundSet(ctx, COL_ACCENT);
        GrContextBackgroundSet(ctx, COL_CARD);
        GrStringDrawCentered(ctx, buf, -1, 258, 82, true);
    }

    if (force || st->pas_level != prev_pas) {
        prev_pas = st->pas_level;
        sprintf(buf, "  %u  ", (unsigned int)st->pas_level);
        GrContextFontSet(ctx, g_psFontCmss24b);
        GrContextForegroundSet(ctx, COL_WARN);
        GrContextBackgroundSet(ctx, COL_CARD);
        GrStringDrawCentered(ctx, buf, -1, 258, 142, true);
    }

    if (force || st->odo_tenths != prev_odo) {
        prev_odo = st->odo_tenths;
        sprintf(buf, "ODO: %lu.%lu km ",
                (unsigned long)(st->odo_tenths / 10),
                (unsigned long)(st->odo_tenths % 10));
        GrContextFontSet(ctx, g_psFontCmss14);
        GrContextForegroundSet(ctx, COL_TEXT);
        GrContextBackgroundSet(ctx, COL_CARD);
        GrStringDraw(ctx, buf, -1, 24, 185, true);
    }

    if (force || st->trip_tenths != prev_trip) {
        prev_trip = st->trip_tenths;
        sprintf(buf, "TRIP: %lu.%lu km ",
                (unsigned long)(st->trip_tenths / 10),
                (unsigned long)(st->trip_tenths % 10));
        GrContextFontSet(ctx, g_psFontCmss14);
        GrContextForegroundSet(ctx, COL_TEXT);
        GrContextBackgroundSet(ctx, COL_CARD);
        GrStringDraw(ctx, buf, -1, 174, 185, true);
    }
}

void ui_dash_handle_event(ebike_state_t *st, btn_event_t evt)
{
    switch (evt) {
    case BTN_EVT_UP:
#if (USE_EXTERNAL_BUTTONS == 0)
        /* On 2-button mode, wrap PAS 0..5 with SW1 */
        st->pas_level = (uint8_t)((st->pas_level + 1) % 6);
#else
        if (st->pas_level < 5) st->pas_level++;
#endif
        break;

    case BTN_EVT_DOWN:
        if (st->pas_level > 0) st->pas_level--;
        break;

    case BTN_EVT_LONG_SELECT:
        /* Lock the bike and return to OTP screen */
        st->is_locked         = true;
        st->screen            = SCREEN_LOCK;
        st->needs_full_redraw = true;
        ui_lock_reset();
        break;

    default:
        break;
    }
}
