/* FILE 1 ONLY | include > leechman_change_room_f1_decls.h */
#ifndef LEECHMAN_CHANGE_ROOM_F1_DECLS_H
#define LEECHMAN_CHANGE_ROOM_F1_DECLS_H

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "player_4_decls.h"
#include "world_state.h"

/* A length of wait and how likely it is. */
typedef struct {
    s8 mult;            /* 0x00: seconds */
    s8 weight;          /* 0x01: out of 100 */
} RelocWaitRow;

/* What a room must have on each try (ROOM_HAS_ bits). */
typedef struct {
    u8 m[5];
} RelocMasks;

extern RelocMasks gLeechmanRoomWants;
extern u8 gOptionsHalfRate[];
extern s8 D_006FD0A0[];         /* the rooms a leechman may move to; ends with 0xFF */
extern s32 gCharacterCount;
extern RelocWaitRow D_0023B0D0[4];
s32 Room_RemoveLeechmanItem(void *room);
void *memset(void *p, s32 c, u32 n);
s32 Leechman_IsRoomClosed(u8 flag, s32 room);
s8 ItemSlot_FindUnownedFlagged(u8 group, s32 content);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
u16 random_number(s32 n);
u8 Leechman_PickSpawnPoint(s32 room, s8 mode);
s8 Leechman_GetSpawnPoint(f32 *out, u8 room, s8 index);
void EnemySet_MoveToRoomAndTell(EnemySet *rec, s32 room, f32 *pos, s32 value);

s32 func_0069C4C0(void *set, Mark *m);

#endif
