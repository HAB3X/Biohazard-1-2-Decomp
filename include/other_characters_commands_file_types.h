/* BOTH GAMES | include > other_characters_commands_file_types.h */
#ifndef OTHER_CHARACTERS_COMMANDS_FILE_TYPES_H
#define OTHER_CHARACTERS_COMMANDS_FILE_TYPES_H

#include "common.h"

typedef struct {
    u8 unk0;
    s8 unk1;
    u8 pad2[6];
    Vec3 pos;
    s16 unk14;
    u8 pad16[0x28 - 0x16];
    s32 unk28;
    u8 pad2C[0x78 - 0x2C];
} NpcRec78;

/* The NPCs' records, gNpcRecords (0x78 bytes each); only the members read here are named. */
typedef struct {
    u8 unk0;
    s8 room;                /* 0x01 */
    u8 unk2[6];
    Vec3 pos;               /* 0x08 */
    s16 yaw;                /* 0x14 */
    u8 unk16[0x22 - 0x16];
    u16 flags;              /* 0x22 */
    u8 unk24[0x28 - 0x24];
    s32 phase;              /* 0x28: n->phase */
    u8 unk2C[0x78 - 0x2C];
} NpcNpcRecord;

#endif
