// Wurkkos TS10v3 config options for Anduril
// Copyright (C) 2026 Selene ToyKeeper
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#define HWDEF_H  wurkkos/ts10v3/hwdef.h
#include "wurkkos/anduril.h"

#define RAMP_SIZE 150

// 7135 at 90/150
// level_calc.py 5.7895 2 150 7135 0 0.1 125.25 FET 1 10 1200 --pwm dyn:61:4096:255:2.5 --clock 5:11:2.0
// (with heavy manual tweaks up to ~15/150)
#define PWM1_LEVELS  \
    4,5,5,5,6,6,7,9,9,10,11,12,13,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,30,31,32,33,34,35,37,38,38,39,40,41,42,44,45,46,47,48,48,49,50,51,51,52,53,53,53,53,53,53,53,53,52,52,51,50,49,47,46,44,41,39,36,33,30,27,28,29,30,31,32,33,34,35,37,38,39,40,42,43,45,46,48,49,51,52,54,56,58,59,61,63,65,67,70,72,74,76,79,81,84,86,89,91,94,97,100,103,106,109,112,116,119,123,126,130,134,137,141,145,149,154,158,162,167,171,176,181,186,191,196,202,207,213,218,224,230,236,242,249,255
#define PWM_TOPS  \
    4095,2941,3765,2556,3480,2623,3210,3517,2950,3192,3334,3414,3453,3088,3125,3137,3130,3110,3080,3042,2998,2948,2896,2840,2783,2723,2663,2603,2542,2584,2518,2453,2388,2325,2263,2273,2210,2148,2088,2030,1973,1918,1912,1858,1805,1754,1704,1619,1575,1531,1489,1418,1380,1343,1280,1222,1166,1114,1064,1017,973,912,872,818,767,719,658,617,563,500,455,399,348,300,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255
#define MAX_1x7135          75
#define MIN_THERM_STEPDOWN  60
#define HALFSPEED_LEVEL     20
#define QUARTERSPEED_LEVEL  5
#define DEFAULT_LEVEL       50

#define RAMP_SMOOTH_FLOOR    1
#define RAMP_SMOOTH_CEIL     130
// 20 38 56 [75] 93 111 130
// 10 30 50 70 [90] 110 130
#define RAMP_DISCRETE_FLOOR  10
#define RAMP_DISCRETE_CEIL   130
#define RAMP_DISCRETE_STEPS  7

// at Wurkkos's request, reduce the Simple UI ceiling a little bit
// (i.e. not 150; original config had it at 144/150, or DD FET 204/255)
// 20 47 [75] 102 130
// 10 30 50 70 [90] 110 130
#define SIMPLE_UI_FLOOR  10
#define SIMPLE_UI_CEIL   130
#define SIMPLE_UI_STEPS  7

// stop panicking at ~50% power
#define THERM_FASTER_LEVEL 120  // throttle back faster when high


// AUX + channel modes

#define USE_AUX_THRESHOLD_CONFIG
#define DEFAULT_AUX_WHILE_ON  0b00  // off unless user enables it

// show each channel while it scroll by in the menu
#define USE_CONFIG_COLORS

// blink numbers on the main LEDs by default
//#define DEFAULT_BLINK_CHANNEL  CM_MAIN
// blink numbers on the aux LEDs by default
#define DEFAULT_BLINK_CHANNEL  CM_AUXWHT

// use aux red + aux blue for police strobe
#define USE_POLICE_COLOR_STROBE_MODE
#define POLICE_STROBE_USES_AUX
#define POLICE_COLOR_STROBE_CH1        CM_AUXRED
#define POLICE_COLOR_STROBE_CH2        CM_AUXBLU

// the aux LEDs are pretty bright; set the high-mode threshold a bit higher
// (default is 15)
#define POST_OFF_VOLTAGE_BRIGHTNESS 25

// Misc

// the default of 26 looks a bit rough, so increase it to make it smoother
#define CANDLE_AMPLITUDE 42

// don't blink mid-ramp
#ifdef BLINK_AT_RAMP_MIDDLE
#undef BLINK_AT_RAMP_MIDDLE
#endif

// keep the regulator chip on between pulses
// FIXME: except no, don't, because that SUCKS on this light
//#define STROBE_OFF_LEVEL 1
// slow down party strobe; this driver can't pulse very fast
#define PARTY_STROBE_ONTIME  1
#define BIKE_STROBE_ONTIME  2

// the LEDs are suuuuper slow on this thing
#define BLINK_BRIGHTNESS  30
#define BLINK_ONCE_TIME  48
#define BLIP_LEVEL  10
#define BUZZ_SPEED  36

// enable factory reset on 13H without loosening tailcap (required)
#define USE_SOFT_FACTORY_RESET

