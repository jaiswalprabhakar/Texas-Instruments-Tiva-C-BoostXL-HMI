#include <stdint.h>
#include <stdbool.h>

#include "driverlib/fpu.h"
#include "driverlib/sysctl.h"
#include "driverlib/systick.h"
#include "driverlib/interrupt.h"
#include "grlib/grlib.h"
#include "drivers/Kentec320x240x16_SSD2119_SPI.h"

#include "ebike_config.h"
#include "ebike_state.h"
#include "buttons_input.h"
#include "ui_lock.h"
#include "ui_dash.h"

static volatile uint32_t g_ms_ticks = 0;

void SysTickIntHandler(void)
{
    g_ms_ticks++;
}

static void init_systick_1ms(uint32_t sys_clock)
{
    SysTickPeriodSet(sys_clock / 1000);
    SysTickIntRegister(SysTickIntHandler);
    SysTickIntEnable();
    SysTickEnable();
}

int main(void)
{
    uint32_t      ui32SysClock;
    tContext      sContext;
    ebike_state_t state;
    uint32_t      last_ui_ms  = 0;
    uint32_t      last_sim_ms = 0;
    uint32_t      now_ms;
    btn_event_t   evt;

    /* Enable Floating-Point Unit */
    FPUEnable();
    FPULazyStackingEnable();

    /* Run TM4C123G at 80 MHz from 16 MHz crystal via PLL */
    SysCtlClockSet(SYSCTL_SYSDIV_2_5 | SYSCTL_USE_PLL |
                   SYSCTL_OSC_MAIN   | SYSCTL_XTAL_16MHZ);
    ui32SysClock = SysCtlClockGet();

    /* Initialize 1 ms system tick */
    init_systick_1ms(ui32SysClock);
    IntMasterEnable();

    /* Initialize Kentec 3.5" SPI Display */
    Kentec320x240x16_SSD2119Init(ui32SysClock);
    GrContextInit(&sContext, &g_sKentec320x240x16_SSD2119);

    /* Initialize Push Buttons and E-Bike State */
    buttons_init();
    ebike_state_init(&state);
    ui_lock_reset();

    while (1) {
        now_ms = g_ms_ticks;

        /* 1. Poll debounced push buttons */
        evt = buttons_poll(now_ms);
        if (evt != BTN_EVT_NONE) {
            if (state.screen == SCREEN_LOCK) {
                ui_lock_handle_event(&sContext, &state, evt);
            } else {
                ui_dash_handle_event(&state, evt);
            }
        }

        /* 2. Handle screen transitions (full redraw once) */
        if (state.needs_full_redraw) {
            state.needs_full_redraw = false;
            if (state.screen == SCREEN_LOCK) {
                ui_lock_draw_full(&sContext);
            } else {
                ui_dash_draw_static(&sContext);
                ui_dash_draw_dynamic(&sContext, &state, true);
            }
        }

        /* 3. Phase 1 mock telemetry tick */
        if ((now_ms - last_sim_ms) >= SIM_TICK_MS) {
            last_sim_ms = now_ms;
            ebike_state_sim_step(&state);
        }

        /* 4. Zero-flicker partial dashboard refresh */
        if (state.screen == SCREEN_DASHBOARD &&
            (now_ms - last_ui_ms) >= UI_REFRESH_MS) {
            last_ui_ms = now_ms;
            ui_dash_draw_dynamic(&sContext, &state, false);
        }
    }
}
