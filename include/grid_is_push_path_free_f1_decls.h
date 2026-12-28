/* BOTH GAMES | include > grid_is_push_path_free_f1_decls.h */
#ifndef GRID_IS_PUSH_PATH_FREE_F1_DECLS_H
#define GRID_IS_PUSH_PATH_FREE_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "game_rooms_objects_types.h"


typedef struct {
    s8 active;
    u8 unk1[3];
    u16 type;
    u8 unk6[0x12];
    s8 x;
    s8 y;
    u8 dirMask;
    s8 count;
    s8 request;
    u8 direction;
    u8 unk1E;
    s8 w;
    s8 d;
    s8 h;
    u8 unk22;
    s32 flags;
    u8 unk28[0x14];
} GridObject;

extern GridObject gRoomObjects[32];
extern GridDef gRoomGrid;
s8 Grid_AtCell(s8 x, s8 y);
#endif
