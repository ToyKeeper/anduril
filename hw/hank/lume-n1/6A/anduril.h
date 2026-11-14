// Hank-Lume-N1 (6A) ramp table overrides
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

// highest power: regulated buck 100%
// (linear unused, but would be about 270/2500 (10.8%) (100% = 60.8 A?)
#define LED_FUSION_LEVEL_MIN      0
#undef THERM_FASTER_LEVEL
#define THERM_FASTER_LEVEL        140

// levels 51 to 150:
//   ./bin/dac-scale.py -g 1 -d 1023 -m 1023 $( ./bin/level_calc.py 9 1 100 7135 26 30 1700 --pwm 2500 | grep PWM1 | cut -d : -f 2- )
#define PWM1_LEVELS_HIGH \
          25,  28,  30,  33,  35,  38,  41,  44,  48,  51,  54,  58,  62,  66,  70,  74,  79,  84,  88,  94,  99, 104, 110, 116, 122, 129, 136, 143, 150, 158, 166, 174, 183, 192, 201, 210, 221, 231, 242, 253, 265, 277, 289, 302, 316, 330, 344, 359, 375, 391, 408, 425, 443, 462, 481, 502, 522, 544, 566, 589, 613, 637, 663, 689, 716, 745, 774, 804, 835, 867, 900, 935, 970,1007, \
         428, 443, 460, 477, 495, 513, 531, 551, 571, 592, 613, 635, 657, 680, 705, 730, 755, 781, 808, 836, 865, 895, 925, 957, 989,1023
#define PWM2_LEVELS_HIGH \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25

// linear turbo regulator: unused
#define PWM1_LEVELS_TURBO
#define PWM2_LEVELS_TURBO

