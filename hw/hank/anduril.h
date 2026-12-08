// Intl-Outdoor (Hank)'s config options for Anduril
// Copyright (C) 2021-2026 Selene ToyKeeper
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// config preferences for Hank Wang of Intl-Outdoor (Emisar, Noctigon)

// RGB aux LEDs should use rainbow cycling mode to impress new customers
// Hank likes rainbow mode by default
// (people usually change it to voltage mode later though)
#ifdef RGB_LED_OFF_DEFAULT
#undef RGB_LED_OFF_DEFAULT
#endif
#ifdef RGB_LED_LOCKOUT_DEFAULT
#undef RGB_LED_LOCKOUT_DEFAULT
#endif
#ifdef USE_AW2016
    // animated RGB aux LEDs
    #define RGB_LED_OFF_DEFAULT \
        auxrgb_cfg_byte(aux_aw2016_breathing_e, aux_rgb_rainbow_e)
    #define RGB_LED_LOCKOUT_DEFAULT \
        auxrgb_cfg_byte(aux_aw2016_breathing_fast_e, aux_rgb_voltage_e)
#else
    // passive RGB aux LEDs
    #define RGB_LED_OFF_DEFAULT \
        auxrgb_cfg_byte(aux_low_e, aux_rgb_rainbow_e)
    #define RGB_LED_LOCKOUT_DEFAULT \
        auxrgb_cfg_byte(aux_blinking_e, aux_rgb_voltage_e)
#endif
// half a second per color in rainbow mode
//#define RGB_RAINBOW_SPEED 0x03

// assume RGB aux is front-facing by default,
// and don't light up RGB while main LEDs are on
#define DEFAULT_AUX_WHILE_ON  0b01

// Allow 3C (or 6C) in Simple UI (toggle smooth or stepped ramping)
#define USE_SIMPLE_UI_RAMPING_TOGGLE

// allow Aux Config and Strobe Modes in Simple UI
#define USE_EXTENDED_SIMPLE_UI

// double click while on goes to full-power turbo, not ramp ceiling
#define DEFAULT_2C_STYLE 1

// for consistency with KR4 (not otherwise necessary though)
#define USE_SOFT_FACTORY_RESET

