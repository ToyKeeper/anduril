// Hank Emisar/Noctigon Lume-N1 (24A) config options for Anduril
// Copyright (C) 2018-2026 Selene ToyKeeper
//               2021-2026 Loneoceans
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// For flashlights using the Loneoceans Lume-N1 Fusion driver (AVR32DD20)
// (24A maximum power)

#define HWDEF_H  hank/lume-n1/hwdef.h
#define USE_AW2016
#include "hank/anduril.h"


//***************************************
//**    RAMP TABLE AND OPERATIONS      **
//***************************************

#define RAMP_SIZE 150

// top level for each "gear": 3 5 / 38 50 / 51 N / N+1 150
// (N varies per driver flavor, different power levels)
// levels 1 to 50: copied from hank-lume-x1-c

// levels 1 to 5:
//   ./bin/level_calc.py 5.2 1 5 7135 100 0.01 0.1 --pwm 2500
//   (with the last 2 values divided to fit)
#define PWM1_LEVELS_LOW \
         100, 359, 790, 588,1023
#define PWM2_LEVELS_LOW \
         V10, V10, V10, V25, V25

// levels 6 to 50:
//   ./bin/dac-scale.py 716 1023 $( ./bin/level_calc.py 4.55 1 145 7135 25 0.2 3000 --pwm 260000 | grep PWM1 | cut -d : -f 2- )
#define PWM1_LEVELS_MED \
          17,  20,  24,  28,  33,  39,  46,  53,  62,  72,  83,  96, 110, 126, 144, 163, 185, 209, 235, 265, 296, 331, 369, 410, 455, 504, 556, 613, 674, 741, 812, 888, 970, \
         433, 471, 512, 556, 603, 652, 705, 762, 821, 884, 951,1023
#define PWM2_LEVELS_MED \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25

// levels 51 to 120:
//   ./bin/dac-scale.py -g 1 -d 1023 -m 1023 $( ./bin/level_calc.py 9 1 70 7135 26 30 1700 --pwm 2500 | grep PWM1 | cut -d : -f 2- )
#define PWM1_LEVELS_HIGH \
          25,  27,  30,  32,  35,  38,  42,  45,  49,  53,  58,  63,  68,  73,  79,  86,  92, 100, 108, 116, 125, 134, 144, 155, 166, 179, 191, 205, 220, 235, 252, 269, 288, 308, 329, 351, 374, 399, 425, 453, 482, 513, 546, 580, 617, 655, 696, 739, 784, 831, 882, 934, 990, \
         429, 454, 481, 508, 538, 568, 600, 634, 670, 707, 746, 787, 830, 875, 922, 971,1023
#define PWM2_LEVELS_HIGH \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25

// levels 121 to 150:
//   ./bin/level_calc.py 7 1 30 7135 270 1700 6912 --pwm 986
#define PWM1_LEVELS_TURBO \
         270, 284, 298, 313, 328, 344, 360, 378, 395, 414, 434, 454, 475, 497, 520, 543, 568, 593, 620, 647, 676, 706, 736, 768, 801, 836, 871, 908, 946, 986
#define PWM2_LEVELS_TURBO \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10

#define PWM1_LEVELS \
        PWM1_LEVELS_LOW, \
        PWM1_LEVELS_MED, \
        PWM1_LEVELS_HIGH, \
        PWM1_LEVELS_TURBO
#define PWM2_LEVELS \
        PWM2_LEVELS_LOW, \
        PWM2_LEVELS_MED, \
        PWM2_LEVELS_HIGH, \
        PWM2_LEVELS_TURBO

// RGB aux ramp
// ./bin/level_calc.py 1.6 1 150 7135 2 0.01 60 --pwm 255
#define PWM3_LEVELS \
        2,2,3,3,3,4,4,5,5,6,6,7,7,8,9,9,10,11,12,12,13,14,15,16,17,18,19,19,20,21,22,24,25,26,27,28,29,30,31,33,34,35,36,38,39,40,42,43,44,46,47,48,50,51,53,54,56,57,59,60,62,63,65,67,68,70,72,73,75,77,78,80,82,84,85,87,89,91,93,94,96,98,100,102,104,106,108,110,112,114,116,118,120,122,124,126,128,130,132,134,136,138,140,143,145,147,149,151,154,156,158,160,163,165,167,170,172,174,177,179,181,184,186,188,191,193,196,198,201,203,206,208,211,213,216,218,221,223,226,228,231,234,236,239,242,244,247,250,252,255

#define LED_PATH1_PIN_LEVEL_MIN   1
#define LED_PATH2_PIN_LEVEL_MIN   6
#define LED_PATH3_PIN_LEVEL_MIN  51
#define LED_FUSION_LEVEL_MIN    121

#define HALFSPEED_LEVEL     20
#define QUARTERSPEED_LEVEL  10

#define DEFAULT_LEVEL  50  // highest "medium gear" level
#define MAX_1x7135     50  // about 30 - 40 lm

#define RAMP_SMOOTH_FLOOR    4    // raised at Hank's request
#define RAMP_SMOOTH_CEIL     130  // power varies per driver flavor

// 10 30 [50] 70 90 110 130
#define RAMP_DISCRETE_FLOOR  10
#define RAMP_DISCRETE_CEIL   130
#define RAMP_DISCRETE_STEPS  7

// same "steps" as advanced mode, but without the top step
// 10 30 [50] 70 90 110
#define SIMPLE_UI_FLOOR      10
#define SIMPLE_UI_CEIL       110
#define SIMPLE_UI_STEPS      6

// don't blink mid-ramp
#undef BLINK_AT_RAMP_MIDDLE

//***************************************
//**       THERMAL SETTINGS            **
//***************************************

// stop panicking at highest buck regulated level
#define THERM_FASTER_LEVEL  (LED_FUSION_LEVEL_MIN-1)
#define MIN_THERM_STEPDOWN  50

//***************************************
//**       AUX LEDs and MISC           **
//***************************************

#define BLINK_BRIGHTNESS (MAX_LEVEL/5)  // increase blink brightness from max/6

// this light has three aux LED channels: R, G, B
// (and some builds tie these also to a RGB side button)
#define USE_AUX_THRESHOLD_CONFIG
#define USE_SMOOTH_POVD
#define USE_AUXRGB_LEDS_WHILE_ON  25
// don't light up front aux while on, by default
#define DEFAULT_AUX_WHILE_ON  0b01

// show each channel while it scroll by in the menu
#define USE_CONFIG_COLORS

// blink numbers on the main LEDs by default (but allow user to change it)
#define DEFAULT_BLINK_CHANNEL  CM_MAIN

// use aux red + aux blue for police strobe
#define USE_POLICE_COLOR_STROBE_MODE
#define POLICE_STROBE_USES_AUX
#define POLICE_COLOR_STROBE_CH1        CM_AUXRED
#define POLICE_COLOR_STROBE_CH2        CM_AUXBLU


// Misc

#define PARTY_STROBE_ONTIME 1  // slow down party strobe
#define STROBE_OFF_LEVEL 1  // keep regulator(s) on between pulses

// smoother candle mode with bigger oscillations
#define CANDLE_AMPLITUDE 30  // default 25

// avr32dd20 has enough space to smooth out voltage readings
#define USE_VOLTAGE_LOWPASS

// enable long-blink as negative sign
#define USE_LONG_BLINK_FOR_NEGATIVE_SIGN

// has a powerbank host function ... maybe
#define USE_POWERBANK_HOST_MODE

