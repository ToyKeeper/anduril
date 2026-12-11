// FW3A with the FET disabled
// Copyright (C) 2018-2023 Selene ToyKeeper
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "lumintop/fw3a/anduril.h"

// don't use channel 3 (FET)
#define NO_CH3
#undef GEAR3_LEVELS
#undef GEAR3_TOP

// reconfigure the ramp
// copied from Emisar D4, mostly
#undef  GEAR2_LEVELS
#define GEAR2_LEVELS  1,  2,  3,  4,  5,  7,  8,  9, 11, 12, 14, 15, 17, 19, 20, 22, 24, 25, 27, 29, 31, 33, 35, 37, 39, 41, 43, 45, 48, 50, 52, 55, 57, 59, 62, 64, 67, 70, 72, 75, 78, 81, 84, 87, 90, 93, 96, 99,102,105,109,112,115,119,122,126,129,133,137,141,144,148,152,156,160,165,169,173,177,182,186,191,195,200,205,209,214,219,224,229,234,239,244,250,255

#undef  PWM1_LEVELS
#define PWM1_LEVELS  \
    GEAR1_LEVELS,  \
    GEAR2_LEVELS

#undef  GEAR2_TOP
#define GEAR2_TOP  RAMP_SIZE
#undef TURBO_IS_FET_ONLY

#undef RAMP_SMOOTH_FLOOR
#undef RAMP_SMOOTH_CEIL
#undef RAMP_DISCRETE_FLOOR
#undef RAMP_DISCRETE_CEIL
#undef RAMP_DISCRETE_STEPS

#define RAMP_SMOOTH_FLOOR 1
#define RAMP_SMOOTH_CEIL  150
// 10, 33, 56, 80, 103, 126, 150
#define RAMP_DISCRETE_FLOOR 10
#define RAMP_DISCRETE_CEIL  RAMP_SMOOTH_CEIL
#define RAMP_DISCRETE_STEPS 7

// safe limit ~25% power
// 10 37 65 92 120
#undef  SIMPLE_UI_CEIL
#define SIMPLE_UI_CEIL 120

#undef  THERM_FASTER_LEVEL
#define THERM_FASTER_LEVEL 130

