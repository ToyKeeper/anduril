// Hank-Lume-N1 (16A) ramp table overrides
// Copyright (C) 2026 Selene ToyKeeper
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "hank/lume-n1/24A/anduril.h"

// only gears 3 and 4 need to be changed, and the split point between
#undef PWM1_LEVELS_HIGH
#undef PWM2_LEVELS_HIGH
#undef PWM1_LEVELS_TURBO
#undef PWM2_LEVELS_TURBO
#undef LED_FUSION_LEVEL_MIN

// highest power: linear 658/2500 (26.32%) (100% = 60.8 A?)
#define LED_FUSION_LEVEL_MIN      131

// levels 51 to 130:
//   ./bin/dac-scale.py -g 1 -d 1023 -m 1023 $( ./bin/level_calc.py 9 1 80 7135 26 30 1700 --pwm 2500 | grep PWM1 | cut -d : -f 2- )
#define PWM1_LEVELS_HIGH \
          25,  28,  31,  35,  38,  42,  46,  50,  54,  59,  64,  69,  74,  80,  86,  93,  99, 106, 114, 121, 129, 138, 147, 156, 166, 177, 188, 199, 211, 224, 237, 251, 266, 281, 297, 314, 331, 350, 369, 389, 410, 432, 455, 479, 504, 531, 558, 587, 616, 648, 680, 714, 749, 786, 825, 865, 906, 950, 995, \
         426, 446, 468, 489, 512, 536, 560, 585, 612, 639, 668, 698, 729, 761, 794, 829, 865, 902, 941, 981,1023
#define PWM2_LEVELS_HIGH \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25

// levels 131 to 150:
//   ./bin/level_calc.py 7 1 20 7135 270 1700 4608 --pwm 658
#define PWM1_LEVELS_TURBO \
         270, 283, 297, 312, 327, 342, 359, 377, 395, 414, 434, 454, 476, 499, 523, 547, 573, 600, 629, 658
#define PWM2_LEVELS_TURBO \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10

