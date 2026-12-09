#ifndef EBIKE_CONFIG_H_
#define EBIKE_CONFIG_H_

#include <stdint.h>
#include <stdbool.h>

/* ============================================================================
 * NAVATOR E-Bike HMI - Phase 1 Configuration
 * Target: TI EK-TM4C123GXL + BOOSTXL-K350QVG-S1 (320x240 SSD2119 SPI)
 * ============================================================================ */

#define EBIKE_BRAND_NAME        "NAVATOR"
#define EBIKE_FW_PHASE          "PHASE 1"

/* Screen dimensions (Landscape) */
#define SCREEN_W                320
#define SCREEN_H                240

/* Phase 1 temporary static OTP (replaced by RFC 6238 TOTP in Phase 2) */
#define PHASE1_TEST_OTP         "123456"
#define OTP_LENGTH              6

/* ============================================================================
 * Button Input Mode Selection
 *   0 = Onboard LaunchPad buttons only (SW1=PF4, SW2=PF0) -> Zero extra wiring
 *   1 = 4 External Handlebar buttons (PC4=UP, PC5=DOWN, PC6=SELECT, PC7=BACK)
 *       (Connect each button between GPIO pin and GND; internal pull-ups used)
 * ============================================================================ */
#define USE_EXTERNAL_BUTTONS    0

/* Timing parameters (milliseconds) */
#define BTN_DEBOUNCE_MS         30
#define BTN_LONG_PRESS_MS       800
#define UI_REFRESH_MS           150   /* ~6.6 Hz partial redraw */
#define SIM_TICK_MS             250   /* Phase 1 mock telemetry update */

/* Color Palette (24-bit RGB for TI grlib) */
#define COL_BG                  0x0010141A  /* Deep slate background */
#define COL_CARD                0x001B232E  /* Elevated panel fill */
#define COL_BORDER              0x002E3B4E  /* Subtle panel border */
#define COL_ACCENT              0x0000D4FF  /* Cyan accent */
#define COL_OK                  0x0022C55E  /* Green (good battery / unlocked) */
#define COL_WARN                0x00F59E0B  /* Amber (medium battery / PAS) */
#define COL_ERR                 0x00EF4444  /* Red (low battery / error) */
#define COL_TEXT                0x00F8FAFC  /* Bright white text */
#define COL_MUTED               0x0094A3B8  /* Muted label text */

#endif /* EBIKE_CONFIG_H_ */
