// Hank-Lume-N1 (9A) ramp table overrides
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

// highest power: linear 370/2500 (14.8%) (100% = 60.8 A?)
#define LED_FUSION_LEVEL_MIN      141

// levels 51 to 140:
//   ./bin/dac-scale.py -g 1 -d 1023 -m 1023 $( ./bin/level_calc.py 9 1 90 7135 26 30 1700 --pwm 2500 | grep PWM1 | cut -d : -f 2- )
#define PWM1_LEVELS_HIGH \
          25,  28,  31,  33,  37,  40,  43,  47,  51,  54,  58,  63,  67,  72,  77,  82,  87,  93,  99, 105, 112, 118, 125, 133, 141, 149, 157, 166, 175, 185, 195, 205, 216, 228, 240, 252, 265, 279, 293, 307, 323, 339, 355, 372, 390, 409, 428, 449, 470, 492, 514, 538, 562, 588, 614, 642, 670, 700, 731, 763, 796, 830, 866, 903, 941, 981,1023, \
         436, 454, 473, 492, 512, 533, 555, 577, 601, 624, 649, 675, 702, 729, 757, 787, 817, 849, 881, 915, 950, 985,1023
#define PWM2_LEVELS_HIGH \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25

// levels 141 to 150:
//   ./bin/level_calc.py 7 1 10 7135 270 1700 2592 --pwm 370
#define PWM1_LEVELS_TURBO \
         270, 280, 289, 300, 310, 321, 333, 345, 357, 370
#define PWM2_LEVELS_TURBO \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10

