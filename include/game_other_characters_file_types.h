/* BOTH GAMES | include > game_other_characters_file_types.h */
#ifndef GAME_OTHER_CHARACTERS_FILE_TYPES_H
#define GAME_OTHER_CHARACTERS_FILE_TYPES_H

#include "common.h"

/* A copy of the route's first six values. */
typedef struct {
    f32 v[6];
} RouteCopy;

/* The flag halfword (and File 2's byte 3) of a non-player character's entry in gNpcRecords. */
typedef struct {
    u8 pad0[3];
    u8 unk3;    /* 0x03: File 2: while it is set the NPC's record holds its scripted step */
    u8 pad4[0x22 - 0x4];
    u16 flags2; /* 0x22 */
    u8 pad24[0x78 - 0x24];
} SlotRecord;

s32 is_session_submode_1_or_2(void);

#endif
