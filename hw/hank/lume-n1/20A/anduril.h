// Hank-Lume-N1 (20A) ramp table overrides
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

// highest power: linear 822/2500 (32.88%) (100% = 60.8 A?)
#define LED_FUSION_LEVEL_MIN      126

// levels 51 to 125:
//   ./bin/dac-scale.py -g 1 -d 1023 -m 1023 $( ./bin/level_calc.py 9 1 75 7135 26 30 1700 --pwm 2500 | grep PWM1 | cut -d : -f 2- )
#define PWM1_LEVELS_HIGH \
          25,  28,  32,  35,  39,  43,  47,  52,  57,  62,  67,  73,  79,  85,  92,  99, 107, 115, 123, 132, 141, 151, 161, 172, 184, 196, 208, 222, 236, 251, 266, 283, 300, 318, 337, 357, 378, 400, 423, 447, 472, 498, 526, 555, 586, 618, 651, 686, 722, 761, 801, 842, 886, 931, 979, \
         421, 442, 464, 487, 511, 537, 563, 590, 619, 648, 680, 712, 745, 780, 817, 855, 894, 935, 978,1023
#define PWM2_LEVELS_HIGH \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25

// levels 126 to 150:
//   ./bin/level_calc.py 7 1 25 7135 270 1700 5760 --pwm 822
#define PWM1_LEVELS_TURBO \
         270, 283, 297, 312, 327, 343, 359, 377, 395, 414, 434, 454, 476, 499, 522, 547, 573, 599, 627, 657, 687, 719, 752, 786, 822
#define PWM2_LEVELS_TURBO \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10

