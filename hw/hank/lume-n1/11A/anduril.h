// Hank-Lume-N1 (11A) ramp table overrides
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

// highest power: linear 452/2500 (18.08%) (100% = 60.8 A?)
#define LED_FUSION_LEVEL_MIN      136

// levels 51 to 135:
//   ./bin/dac-scale.py -g 1 -d 1023 -m 1023 $( ./bin/level_calc.py 9 1 85 7135 26 30 1700 --pwm 2500 | grep PWM1 | cut -d : -f 2- )
#define PWM1_LEVELS_HIGH \
          25,  28,  31,  34,  37,  41,  44,  48,  52,  57,  61,  66,  71,  76,  81,  87,  93,  99, 106, 113, 120, 127, 135, 144, 152, 161, 171, 181, 192, 203, 214, 226, 239, 252, 265, 280, 295, 310, 327, 344, 362, 380, 400, 420, 441, 463, 486, 510, 534, 560, 587, 615, 645, 675, 707, 740, 774, 809, 846, 885, 925, 966,1010, \
         431, 450, 470, 491, 512, 534, 557, 581, 606, 631, 658, 686, 714, 744, 775, 806, 839, 874, 909, 946, 983,1023
#define PWM2_LEVELS_HIGH \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25

// levels 136 to 150:
//   ./bin/level_calc.py 7 1 15 7135 270 1700 3168 --pwm 452
#define PWM1_LEVELS_TURBO \
         270, 280, 291, 301, 313, 324, 336, 349, 362, 376, 390, 405, 420, 436, 452
#define PWM2_LEVELS_TURBO \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10

