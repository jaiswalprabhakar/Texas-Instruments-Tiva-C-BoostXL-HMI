#include "buttons_input.h"
#include "ebike_config.h"

#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

typedef struct {
    uint32_t port_base;
    uint8_t  pin_mask;
    bool     last_raw;
    bool     stable_pressed;
    bool     long_fired;
    uint32_t last_change_ms;
    uint32_t press_start_ms;
} btn_channel_t;

#if (USE_EXTERNAL_BUTTONS == 0)
/* Onboard LaunchPad buttons: SW1 = PF4, SW2 = PF0 */
#define NUM_BUTTONS 2
static btn_channel_t g_btns[NUM_BUTTONS] = {
    { GPIO_PORTF_BASE, GPIO_PIN_4, false, false, false, 0, 0 }, /* 0: SW1 */
    { GPIO_PORTF_BASE, GPIO_PIN_0, false, false, false, 0, 0 }  /* 1: SW2 */
};
#else
/* 4 External Handlebar buttons on Port C (free on BOOSTXL-K350QVG-S1) */
#define NUM_BUTTONS 4
static btn_channel_t g_btns[NUM_BUTTONS] = {
    { GPIO_PORTC_BASE, GPIO_PIN_4, false, false, false, 0, 0 }, /* 0: UP     */
    { GPIO_PORTC_BASE, GPIO_PIN_5, false, false, false, 0, 0 }, /* 1: DOWN   */
    { GPIO_PORTC_BASE, GPIO_PIN_6, false, false, false, 0, 0 }, /* 2: SELECT */
    { GPIO_PORTC_BASE, GPIO_PIN_7, false, false, false, 0, 0 }  /* 3: BACK   */
};
#endif

void buttons_init(void)
{
#if (USE_EXTERNAL_BUTTONS == 0)
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {}

    /* Unlock PF0 (SW2) because it defaults to NMI on TM4C123G */
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = GPIO_LOCK_KEY;
    HWREG(GPIO_PORTF_BASE + GPIO_O_CR)  |= GPIO_PIN_0;
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = 0;

    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, GPIO_PIN_0 | GPIO_PIN_4);
    GPIOPadConfigSet(GPIO_PORTF_BASE, GPIO_PIN_0 | GPIO_PIN_4,
                     GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);
#else
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOC);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOC)) {}

    GPIOPinTypeGPIOInput(GPIO_PORTC_BASE,
                         GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7);
    GPIOPadConfigSet(GPIO_PORTC_BASE,
                     GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7,
                     GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);
#endif
}

btn_event_t buttons_poll(uint32_t now_ms)
{
    uint32_t i;
    bool raw_pressed;

    for (i = 0; i < NUM_BUTTONS; i++) {
        /* Active-low buttons (pulled up internally) */
        raw_pressed = (GPIOPinRead(g_btns[i].port_base, g_btns[i].pin_mask) == 0);

        if (raw_pressed != g_btns[i].last_raw) {
            g_btns[i].last_raw       = raw_pressed;
            g_btns[i].last_change_ms = now_ms;
        }

        if ((now_ms - g_btns[i].last_change_ms) >= BTN_DEBOUNCE_MS) {
            if (raw_pressed && !g_btns[i].stable_pressed) {
                /* Press edge */
                g_btns[i].stable_pressed = true;
                g_btns[i].long_fired     = false;
                g_btns[i].press_start_ms = now_ms;
            }
            else if (raw_pressed && g_btns[i].stable_pressed) {
                /* Held down: check for long press */
                if (!g_btns[i].long_fired &&
                    (now_ms - g_btns[i].press_start_ms) >= BTN_LONG_PRESS_MS) {
                    g_btns[i].long_fired = true;
#if (USE_EXTERNAL_BUTTONS == 0)
                    if (i == 0) return BTN_EVT_BACK;        /* Long SW1 -> Back */
                    if (i == 1) return BTN_EVT_LONG_SELECT; /* Long SW2 -> Lock */
#else
                    if (i == 2) return BTN_EVT_LONG_SELECT; /* Long SELECT -> Lock */
#endif
                }
            }
            else if (!raw_pressed && g_btns[i].stable_pressed) {
                /* Release edge: fire short press only if long press didn't fire */
                g_btns[i].stable_pressed = false;
                if (!g_btns[i].long_fired) {
#if (USE_EXTERNAL_BUTTONS == 0)
                    if (i == 0) return BTN_EVT_UP;          /* Short SW1 -> UP / Digit+ */
                    if (i == 1) return BTN_EVT_SELECT;      /* Short SW2 -> Next / OK   */
#else
                    if (i == 0) return BTN_EVT_UP;
                    if (i == 1) return BTN_EVT_DOWN;
                    if (i == 2) return BTN_EVT_SELECT;
                    if (i == 3) return BTN_EVT_BACK;
#endif
                }
            }
        }
    }

    return BTN_EVT_NONE;
}
