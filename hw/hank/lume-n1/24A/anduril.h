// Hank Emisar/Noctigon Lume-N1 config options for Anduril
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

// 150 levels Lume N1 24A:
#define PWM1_LEVELS 1, 5, 24, 76, 185, 384, 711, 497, 796, 12, 18, 25, 35, 47, 62, 80, 102, 128, 158, 195, 237, 285, 340, 403, 475, 556, 646, 748, 860, 985, 460, 522, 591, 666, 748, 837, 934, 20, 23, 25, 28, 31, 34, 37, 41, 45, 49, 53, 58, 63, 68, 74, 80, 87, 93, 101, 108, 116, 125, 134, 144, 154, 164, 176, 187, 200, 213, 226, 241, 256, 271, 288, 305, 323, 342, 361, 382, 403, 425, 448, 472, 497, 523, 551, 579, 608, 639, 670, 703, 737, 773, 809, 847, 886, 927, 969, 1013, 433, 453, 472, 493, 514, 536, 558, 581, 605, 630, 656, 682, 709, 737, 766, 796, 826, 858, 890, 924, 958, 993, 1020, 260, 275, 290, 306, 322, 339, 357, 375, 394, 414, 434, 455, 477, 500, 524, 548, 573, 599, 626, 654, 683, 712, 743, 775, 807, 841, 876, 912, 948, 986
// 150 levels Lume N1 24A:
#define PWM2_LEVELS V10, V10, V10, V10, V10, V10, V10, V25, V25, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V25, V25, V25, V25, V25, V25, V25, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10

// RGB aux ramp
// ./bin/level_calc.py 1.6 1 150 7135 2 0.01 60 --pwm 255
#define PWM3_LEVELS \
        2,2,3,3,3,4,4,5,5,6,6,7,7,8,9,9,10,11,12,12,13,14,15,16,17,18,19,19,20,21,22,24,25,26,27,28,29,30,31,33,34,35,36,38,39,40,42,43,44,46,47,48,50,51,53,54,56,57,59,60,62,63,65,67,68,70,72,73,75,77,78,80,82,84,85,87,89,91,93,94,96,98,100,102,104,106,108,110,112,114,116,118,120,122,124,126,128,130,132,134,136,138,140,143,145,147,149,151,154,156,158,160,163,165,167,170,172,174,177,179,181,184,186,188,191,193,196,198,201,203,206,208,211,213,216,218,221,223,226,228,231,234,236,239,242,244,247,250,252,255

#define LED_PATH1_PIN_LEVEL_MIN   1
#define LED_PATH2_PIN_LEVEL_MIN   10
#define LED_PATH3_PIN_LEVEL_MIN   38
#define LED_FUSION_LEVEL_MIN      121

#define HALFSPEED_LEVEL     20
#define QUARTERSPEED_LEVEL  10

#define DEFAULT_LEVEL  59  // about same as 1 AMC7135 ~1W
#define MAX_1x7135     59  // about same as 1 AMC7135

#define RAMP_SMOOTH_FLOOR  7    // ~70uA 0.025lm, lvl 8 = ~120uA 0.045 lumens
#define RAMP_SMOOTH_CEIL   120  // 6.0A output or about 18W

#define RAMP_DISCRETE_FLOOR  10
#define RAMP_DISCRETE_CEIL   120
#define RAMP_DISCRETE_STEPS  7

#define SIMPLE_UI_FLOOR      12   // about 0.6mA - 0.22 lumens
#define SIMPLE_UI_CEIL       109  // 4.0A output or about ~12W
#define SIMPLE_UI_STEPS      5

// don't blink mid-ramp
#undef BLINK_AT_RAMP_MIDDLE

//***************************************
//**       THERMAL SETTINGS            **
//***************************************

// stop panicking at ~10W (not sure of this numbers yet since it depends on the host..)
#define THERM_FASTER_LEVEL  99  // about 10W for D4SV2 // 91
#define MIN_THERM_STEPDOWN  73  // about 2.5W // 59

//***************************************
//**       AUX LEDs and MISC           **
//***************************************

#define BLINK_BRIGHTNESS (MAX_LEVEL/5)  // increase blink brightness from max/6
//#define BLINK_ONCE_TIME 32              // increase from 10 to make brighter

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

// has a powerbank host function
#define USE_POWERBANK_HOST_MODE

