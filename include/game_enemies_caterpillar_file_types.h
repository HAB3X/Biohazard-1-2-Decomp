/* BOTH GAMES | include > game_enemies_caterpillar_file_types.h */
#ifndef GAME_ENEMIES_CATERPILLAR_FILE_TYPES_H
#define GAME_ENEMIES_CATERPILLAR_FILE_TYPES_H

#include "common.h"

typedef struct {
    s16 hp;
    u8 pad2[0x60 - 2];
} CatSetHealth;

#endif
