/* BOTH GAMES | game > player > turn_timer.c */
/* Time the turns of a walking actor. */

#include "common.h"
#include "enemy.h"
#include "ver.h"

typedef struct {
    u8 pad0[0xC];
    s16 duration;
    s16 turnTimer;
    s16 sharpTurn;
} TurnView;


