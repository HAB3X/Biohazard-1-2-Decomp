/* BOTH GAMES | include > game_enemies_common_file_types.h */
#ifndef GAME_ENEMIES_COMMON_FILE_TYPES_H
#define GAME_ENEMIES_COMMON_FILE_TYPES_H

#include "common.h"

typedef struct {
    f32 dist;           /* 0x0 */
    u16 angle;          /* 0x4 */
    s8 hidden;          /* 0x6 */
    s8 unk7;            /* 0x7 */
} CommonRelation;

#endif
