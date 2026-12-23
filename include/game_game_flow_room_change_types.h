/* BOTH GAMES | include > game_game_flow_room_change_types.h */
#ifndef GAME_GAME_FLOW_ROOM_CHANGE_TYPES_H
#define GAME_GAME_FLOW_ROOM_CHANGE_TYPES_H

#include "common.h"

typedef struct {
    u8 unk0[0x280];
    u8 players[4][3];   /* 0x280: (byte 1) the player's id */
} ScenePlayers;

#endif
