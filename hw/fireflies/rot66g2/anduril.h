// Fireflies ROT66 G2 config options for Anduril
// Copyright (C) 2019-2026 Selene ToyKeeper
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "fireflies/rot66/anduril.h"

// ramp shape is different than original ROT66
// 1x7135: 150 lm
// Nx7135: 1200 lm
// FET: 4500 lm
// ../../../bin/level_calc.py 7.0 3 150 7135 1 4 180.16 7135 8 1 1374.48 FET 1 10 4000
// (plus some manual tweaks)
#undef  GEAR2_LEVELS
#define GEAR2_LEVELS   9, 11, 13, 14, 16, 18, 20, 22, 24, 26, 28, 30, 33, 35, 38, 41, 43, 46, 49, 52, 55, 59, 62, 66, 69, 73, 77, 81, 85, 89, 94, 98,103,108,113,118,124,129,135,141,147,153,160,166,173,180,188,195,203,211,219,228,237,246,255
#undef  GEAR3_LEVELS
#define GEAR3_LEVELS   6, 11, 17, 23, 29, 36, 42, 49, 56, 63, 71, 78, 86, 94,102,111,119,128,137,147,156,166,176,187,197,208,219,231,243,255

#undef  GEAR2_TOP
#define GEAR2_TOP 120

// higher floor than default, and stop at highest regulated level
#define RAMP_SMOOTH_FLOOR  1   // ~0.3 lm
#define RAMP_SMOOTH_CEIL   MAX_Nx7135  // ~1200 lm
// 10, 28, 46, [65], 83, 101, [120]
#undef  RAMP_DISCRETE_FLOOR
#define RAMP_DISCRETE_FLOOR  10
#undef  RAMP_DISCRETE_CEIL
#define RAMP_DISCRETE_CEIL   MAX_Nx7135
#undef  RAMP_DISCRETE_STEPS
#define RAMP_DISCRETE_STEPS  7

// safe limit max regulated power
// 10 37 65 92 [120]
#define SIMPLE_UI_FLOOR  RAMP_DISCRETE_FLOOR
#define SIMPLE_UI_CEIL   MAX_Nx7135
#define SIMPLE_UI_STEPS  5

// if the "low" mode was disabled, turn it back on
#ifdef INDICATOR_LED_SKIP_LOW
#undef INDICATOR_LED_SKIP_LOW
#endif

// lockout: blinking (3), off: low (1)
#ifdef AUX1_DEFAULT_MODE
#undef AUX1_DEFAULT_MODE
#endif
#define AUX1_DEFAULT_MODE  aux1_cfg_byte(aux_low_e, aux_blinking_e)

// front aux shouldn't be on while main LEDs are on
#undef USE_AUX1_LED_WHILE_RAMPING

