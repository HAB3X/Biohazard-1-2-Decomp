/* BOTH GAMES | include > game_other_characters_file_types.h */
#ifndef GAME_OTHER_CHARACTERS_FILE_TYPES_H
#define GAME_OTHER_CHARACTERS_FILE_TYPES_H

#include "common.h"

/* A copy of the route's first six values. */
typedef struct {
    f32 v[6];
} RouteCopy;

/* The flag halfword of a non-player character's entry in gNpcRecords. */
typedef struct {
    u8 pad0[0x22];
    u16 flags2; /* 0x22 */
    u8 pad24[0x78 - 0x24];
} SlotRecord;

#endif
