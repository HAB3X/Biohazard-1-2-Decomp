/* BOTH GAMES | include > game_enemies_licker_file_types.h */
#ifndef GAME_ENEMIES_LICKER_FILE_TYPES_H
#define GAME_ENEMIES_LICKER_FILE_TYPES_H

#include "common.h"

/* An enemy's animation speeds by its unkBA1 (a row). */
typedef struct {
    f32 col0;
    f32 col1;
    f32 unk8;
} LickerSpeedRow;

typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} WalkRouteSpeedRow;

#endif
