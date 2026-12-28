/* FILE 2 ONLY | include > push_players_behind_wall_f2.h */
#ifndef PUSH_PLAYERS_BEHIND_WALL_F2_H
#define PUSH_PLAYERS_BEHIND_WALL_F2_H

#include "common.h"
#include "vu0.h"

/* A player, as far as where it stands. */
typedef struct {
    u8 unk0[0x38];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x1E2-0x44];
    u16 room;           /* 0x1E2 */
    u8 unk1E4[0x10D1-0x1E4];
    u8 pushed;          /* 0x10D1 */
    u8 unk10D2[0x1100-0x10D2];
} PushedPlayer;

/* The wall that pushes. */
typedef struct {
    s32 unk0;
    PushedPlayer *obj;
} PushingWall;

extern PushedPlayer gPlayers[];
extern u16 D_003137BC[];
extern u32 D_0024AFCC;
extern u8 D_004912BD[];

s32 is_session_offline();

void push_players_behind_wall(PushingWall *wall);

#endif
