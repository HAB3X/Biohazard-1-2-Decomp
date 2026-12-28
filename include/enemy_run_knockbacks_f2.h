/* FILE 2 ONLY | include > enemy_run_knockbacks_f2.h */
#ifndef ENEMY_RUN_KNOCKBACKS_F2_H
#define ENEMY_RUN_KNOCKBACKS_F2_H

#include "common.h"
#include "thing.h"
#include "enemy_knock.h"
#include "knockback.h"
#include "vu0.h"

/* What a knockback is doing (Knock.state). */
enum KnockState {
    KNOCK_OFF = 0,
    KNOCK_WAIT = 1,
    KNOCK_START = 2,
    KNOCK_EASE_BACK = 3
};

extern u8 gFrameStep;

f32 flAbs(f32);
void Model_SetPartRotation();

#endif
