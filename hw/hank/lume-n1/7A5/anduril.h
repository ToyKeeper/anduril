// Hank-Lume-N1 (7.5A) ramp table overrides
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

// highest power: linear 308/2500 (12.32%) (100% = 60.8 A?)
#define LED_FUSION_LEVEL_MIN      146

// levels 51 to 145:
//   ./bin/dac-scale.py -g 1 -d 1023 -m 1023 $( ./bin/level_calc.py 9 1 95 7135 26 30 1700 --pwm 2500 | grep PWM1 | cut -d : -f 2- )
#define PWM1_LEVELS_HIGH \
          25,  28,  30,  33,  36,  39,  42,  45,  49,  53,  56,  60,  64,  69,  73,  78,  83,  88,  93,  99, 105, 111, 117, 124, 131, 138, 146, 153, 162, 170, 179, 188, 198, 208, 219, 229, 241, 253, 265, 278, 291, 305, 319, 334, 349, 366, 382, 400, 418, 436, 456, 476, 497, 518, 541, 564, 588, 614, 639, 666, 694, 723, 753, 784, 816, 850, 884, 920, 957, 995, \
         423, 440, 457, 475, 493, 513, 532, 553, 574, 596, 618, 642, 666, 690, 716, 743, 770, 798, 827, 857, 888, 920, 953, 987,1023
#define PWM2_LEVELS_HIGH \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25

// levels 146 to 150:
//   ./bin/level_calc.py 7 1 5 7135 270 1700 2160 --pwm 308
#define PWM1_LEVELS_TURBO \
         270, 279, 288, 298, 308
#define PWM2_LEVELS_TURBO \
         V10, V10, V10, V10, V10

