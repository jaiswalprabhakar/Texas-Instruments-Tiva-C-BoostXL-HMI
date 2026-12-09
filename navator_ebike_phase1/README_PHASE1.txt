NAVATOR E-BIKE HMI - PHASE 1 (TI EK-TM4C123GXL + BOOSTXL-K350QVG-S1)
====================================================================

FILES INCLUDED
--------------
1. ebike_config.h   - Pin mode selection, colors, timing, Phase 1 test OTP (123456)
2. ebike_state.h/.c - E-bike telemetry struct & Phase 1 speed/power simulator
3. buttons_input.h/.c - Debounced push-button driver (Onboard SW1/SW2 or 4 external)
4. ui_lock.h/.c     - 6-digit OTP lock screen (no touch required)
5. ui_dash.h/.c     - Main dashboard with zero-flicker partial redraws
6. main.c           - System init (80 MHz, SysTick, SSD2119 SPI) & main loop

HOW TO ADD TO YOUR WORKING CCS PROJECT
--------------------------------------
1. In Code Composer Studio, right-click your working `grlib_demo` project ->
   Copy -> Paste (name it `navator_ebike_phase1`).
2. Inside `navator_ebike_phase1`, delete or exclude from build:
   - grlib_demo.c
   - images.c
   - drivers/touch.c  (not needed since we use push buttons)
   KEEP:
   - drivers/Kentec320x240x16_SSD2119_SPI.c (and .h)
   - tm4c123gh6pm_startup_ccs.c
   - linker command file (.cmd)
3. Copy all `.c` and `.h` files from this ZIP into the root of `navator_ebike_phase1`.
4. Build and Flash!

CONTROLS (DEFAULT: ONBOARD LAUNCHPAD BUTTONS - ZERO EXTRA WIRING)
-----------------------------------------------------------------
On Lock Screen (Test OTP = 123456):
  - Short press SW1 (PF4): Increment active digit (0 -> 9)
  - Hold SW1 (>0.8s):      Move cursor back to previous digit
  - Short press SW2 (PF0): Move to next digit (submits OTP on 6th digit)

On Dashboard Screen:
  - Short press SW1 (PF4): Cycle PAS level (0 -> 5) and test live speed/power
  - Hold SW2 (>0.8s):      Lock bike and return to OTP screen

OPTIONAL: SWITCH TO 4 EXTERNAL HANDLEBAR BUTTONS
------------------------------------------------
In `ebike_config.h`, change:
  #define USE_EXTERNAL_BUTTONS 1
Wire 4 momentary push buttons between GND and:
  - PC4 (J4-37) = UP / PAS+
  - PC5 (J4-36) = DOWN / PAS-
  - PC6 (J4-35) = SELECT / NEXT / Hold to Lock
  - PC7 (J4-34) = BACK / PREV
