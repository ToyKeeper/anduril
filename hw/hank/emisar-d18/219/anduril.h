// Emisar D18 (FET+13+1) reduced-FET config options for Anduril
// Copyright (C) 2019-2026 Selene ToyKeeper
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "hank/emisar-d18/anduril.h"

// 85% FET power
#undef  GEAR3_LEVELS
#define GEAR3_LEVELS  5,  6,  8, 10, 12, 13, 16, 17, 20, 22, 24, 27, 29, 32, 34, 38, 40, 44, 46, 50, 53, 57, 60, 64, 68, 72, 76, 80, 85, 89, 94, 98,103,108,114,119,125,131,137,143,150,156,163,170,177,185,193,200,209,217

// don't turn off first channels at turbo level
#undef TURBO_IS_FET_ONLY

