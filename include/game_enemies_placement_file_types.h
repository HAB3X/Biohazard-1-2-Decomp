/* BOTH GAMES | include > game_enemies_placement_file_types.h */
#ifndef GAME_ENEMIES_PLACEMENT_FILE_TYPES_H
#define GAME_ENEMIES_PLACEMENT_FILE_TYPES_H

#include "common.h"
#include "ver.h"

typedef struct {
    u8 unk0[ENEMY_SIZE];
} ActorD90;

/* A thing as the pool sees it: 0xDB0 bytes (0xD90 in File 1). */
typedef struct {
    u8 unk0[0xDB0];
} FramePoolEntry;

#endif
