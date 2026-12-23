/* BOTH GAMES | include > game_enemies_thanatos_file_types.h */
#ifndef GAME_ENEMIES_THANATOS_FILE_TYPES_H
#define GAME_ENEMIES_THANATOS_FILE_TYPES_H

#include "common.h"

typedef struct {
    u8 v[0x60];
} Rec60;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 motion;
} ThanatosMotionRow;

#endif
