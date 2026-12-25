/* BOTH GAMES | include > roomslot.h */
#ifndef ROOMSLOT_H
#define ROOMSLOT_H

#include "common.h"
#include "item.h"

/* The things placed on a room's grid (GAME.BIN: the code in game/rooms/objects). */

typedef struct {
    s8 rect[4][4];      /* per turn: x0, y0, x1, y1 */
    s8 width;
    s8 height;          /* 0x11: in cells (50 units) */
    s8 depth;
    u8 pad13;
} PlaceShape;           /* 0x14 */

/* Something placed in a room that takes up cells of its grid. */
typedef struct {
    s8 used;
    u8 room;            /* 0x01 */
    union {
        u8 unk2[0x2];
        struct {
            u8 unk_2;                /* 0x2 / 0x2 */
            u8 unk3[1];
        };
    };
    u16 kind;           /* 0x04: gRoomObjTypes entry */
    u8 unk6[2];
    f32 pos[3];         /* 0x08 */
    u16 dir;            /* 0x14: its turn (& 3) */
#ifndef VERSION_F2       /* File 2 has x to h two bytes earlier */
    u8 unk16[2];
#endif
    s8 x;               /* 0x18 / 0x16 */
    s8 y;               /* 0x19 / 0x17 */
    u8 sides;           /* 0x1A / 0x18: which sides it is reached from (by turn) */
    s8 standing;        /* 0x1B / 0x19: File 1: how many players stand on it (Grid_EntryHalfHeight); File 2: one bit
                           for each; while not 0 it cannot be moved */
    s8 push;            /* 0x1C: how long it has been pushed */
    u8 move;            /* 0x1D: the way it is pushed (1 +y, 2 +x, 4 -y, 8 -x) */
    u8 helperSide;      /* 0x1E / 0x1C: the side a second player claims to help push (Grid_ClaimSecondaryDirection) */
    s8 w;               /* 0x1F / 0x1D */
    s8 d;               /* 0x20 / 0x1E: (own size) its height, in steps of 50 game units */
    s8 h;               /* 0x21 / 0x1F */
#ifdef VERSION_F2
    s32 flags;          /* 0x20 */
    u8 pad24[4];
    u8 unk28;           /* 0x28: cleared with helperSide by Grid_ClearPushes */
    u8 pad29[3];
    ItemObj *obj;       /* 0x2C */
    s32 area;           /* 0x30 */
    s32 sideAreaA;      /* 0x34 */
    s32 sideAreaB;      /* 0x38 */
    s32 topArea;        /* 0x3C */
#else
    u8 unk22[2];
    s32 flags;          /* 0x24: 1 placed, 4 own size (w, h) */
    ItemObj *obj;       /* 0x28: its thing */
    /* Its areas (zones: the places a player can reach it from; Grid_MakeAreas makes them, Zone_Free frees them).
       Names worked out from Grid_MakeAreas. */
    s32 area;           /* 0x2C: the area of its own footprint */
    s32 sideAreaA;      /* 0x30: the first of its two side areas (Grid_GetSideAreaQuads) */
    s32 sideAreaB;      /* 0x34: the second */
    s32 topArea;        /* 0x38: the area on top of it, 50 game units high */
#endif
} RoomExtraSlot;        /* 0x3C / 0x40 */

/* The four corners' directions, as (x, z). */
typedef struct {
    f32 v[4][2];
} SlotDirs;

#ifdef VERSION_F2
s32 world_position_to_grid_cell(s32 *out, f32 *pos);
s8 Grid_FindOccupant(s8 x, s8 y);
#endif

extern SlotDirs D_006E5800;

void Grid_GetPos(f32 *out, RoomExtraSlot *s);

#endif
