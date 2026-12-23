/* BOTH GAMES | include > game_enemies_thanatos_types.h */
#ifndef GAME_ENEMIES_THANATOS_TYPES_H
#define GAME_ENEMIES_THANATOS_TYPES_H

#include "common.h"

typedef struct {
    u8 pad0[0xC];
    s16 crossTimer;     /* 0xC: door crossing countdown */
} ThanatosCrossTimerView;

#endif
