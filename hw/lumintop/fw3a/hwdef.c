// BLF/TLF FW3A PWM helper functions
// Copyright (C) 2019-2023 Selene ToyKeeper
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

void set_level_zero();

void set_level_main(uint8_t level);
bool gradual_tick_main(uint8_t gt);


Channel channels[] = {
    { // main LEDs
        .set_level    = set_level_main,
        .gradual_tick = gradual_tick_main
    },
};


void set_level_zero() {
    CH1_PWM = 0;
    CH2_PWM = 0;
    #ifdef CH3_PIN
        CH3_PWM = 0;
    #endif
}

// convert ramp level to 2 or 3 hardware control (PWM or DAC) values
// using a single merged table and some GEARx_TOP defines
// (1 table + more code is smaller than 2 or 3 tables + less code)
void get_merged_ramp_values(uint8_t level,
        PWM_DATATYPE *gear1,
        PWM_DATATYPE *gear2
        #ifdef CH3_PIN
            , PWM_DATATYPE *gear3
        #endif
) {
    PWM_DATATYPE pwm = PWM_GET(pwm1_levels, level);

    #ifdef TURBO_IS_FET_ONLY
        if (level >= (RAMP_SIZE-1)) {
            #ifdef CH3_PIN
                *gear1 = 0;
                *gear2 = 0;
                *gear3 = pwm;
            #else
                *gear1 = 0;
                *gear2 = pwm;
            #endif
        } else
    #endif
    #ifdef CH3_PIN
        if (level >= GEAR2_TOP) {
            *gear1 = PWM_TOP_INIT;
            *gear2 = PWM_TOP_INIT;
            *gear3 = pwm;
        } else
    #endif
    if (level >= GEAR1_TOP) {
        *gear1 = PWM_TOP_INIT;
        *gear2 = pwm;
        #ifdef CH3_PIN
            *gear3 = 0;
        #endif
    } else {
        *gear1 = pwm;
        *gear2 = 0;
        #ifdef CH3_PIN
            *gear3 = 0;
        #endif
    }
}

// TODO: implement delta-sigma modulation for better low modes

// single set of LEDs with 3 stacked power channels, FET+N+1
// (or just use N+1 on the no-FET model or FET+1 model)
void set_level_main(uint8_t level) {
    PWM_DATATYPE pwm1;
    PWM_DATATYPE pwm2;
    #ifdef CH3_PIN
        PWM_DATATYPE pwm3;
        get_merged_ramp_values(level, &pwm1, &pwm2, &pwm3);
    #else
        get_merged_ramp_values(level, &pwm1, &pwm2);
    #endif

    CH1_PWM = pwm1;
    CH2_PWM = pwm2;
    #ifdef CH3_PIN
        CH3_PWM = pwm3;
    #endif
}

bool gradual_tick_main(uint8_t gt) {
    PWM_DATATYPE pwm1;
    PWM_DATATYPE pwm2;
    #ifdef CH3_PIN
        PWM_DATATYPE pwm3;
        get_merged_ramp_values(gt, &pwm1, &pwm2, &pwm3);
    #else
        get_merged_ramp_values(gt, &pwm1, &pwm2);
    #endif

    GRADUAL_ADJUST_STACKED(pwm1, CH1_PWM, PWM_TOP_INIT);
    #ifdef CH3_PIN
        GRADUAL_ADJUST_STACKED(pwm2, CH2_PWM, PWM_TOP_INIT);
        GRADUAL_ADJUST_SIMPLE (pwm3, CH3_PWM);
    #else
        GRADUAL_ADJUST_SIMPLE (pwm2, CH2_PWM);
    #endif

    if (   (pwm1 == CH1_PWM)
        && (pwm2 == CH2_PWM)
        #ifdef CH3_PIN
            && (pwm3 == CH3_PWM)
        #endif
       ) {
        return true;  // done
    }
    return false;  // not done yet
}

