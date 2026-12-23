/* BOTH GAMES | include > game_enemies_gamma_hunter_types.h */
#ifndef GAME_ENEMIES_GAMMA_HUNTER_TYPES_H
#define GAME_ENEMIES_GAMMA_HUNTER_TYPES_H

#include "common.h"

typedef struct {
    u8 thing[0x188];
    u8 unk188;               /* 0x188: not 0: it moves in another way, with motions of its own */
} GammaHunter;

#endif
