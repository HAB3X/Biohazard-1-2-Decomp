/* BOTH GAMES | include > roomslot.h */
#ifndef ROOMSLOT_H
#define ROOMSLOT_H

#include "common.h"
#include "item.h"

/* The things placed on a room's grid (GAME.BIN: the code in game/rooms/objects). */

/* The width of a grid square, in game units. */
#define GRID_SQUARE_SIZE 50.0f

/* RoomExtraSlot.flags: its size is its own w, h and d, not its shape's. */
#define ROOM_OBJECT_OWN_SIZE 4

/* The squares a shape covers for one turn, counted from the object's own square: the first column and row, and the
   column and row just past the last. */
typedef struct {
    s8 x0;
    s8 y0;
    s8 x1;
    s8 y1;
} PlaceCells;

typedef struct {
    PlaceCells rect[4]; /* per turn */
    s8 width;
    s8 height;          /* 0x11: in cells (50 units) */
    s8 depth;
    u8 pad13;
} PlaceShape;           /* 0x14 */

/* One kind of room object: a row of gRoomObjTypes (8 bytes, loaded from obj%03d.dat). grid_setup_and_placement.c
   reads the same rows through its own view (RoomGridType), whose bytes 2 and 4 are unsigned. Member names worked out
   from the code that reads them. */
typedef struct {
    s8 shape;           /* 0x0: its shape, a row of D_006EF480 (PlaceShape) */
    s8 mostStanding;    /* 0x1: how many players may stand on it at once; above 0 it also gets two side areas */
    s8 fewestPushers;   /* 0x2: the fewest players who must push it together; also how many shoves
                           (RoomExtraSlot.push) move it one square. 0: it cannot be pushed */
    u8 update;          /* 0x3: which of the four update steps runs it each frame */
    s8 mostPushers;     /* 0x4: the most players who may push it together */
    u8 pushSound;       /* 0x5: the sound its push plays */
    u8 flags[2];        /* 0x6: added to each object's flags */
} RoomObjKind;

extern RoomObjKind gRoomObjTypes[];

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
    s8 push;            /* 0x1C: how many push strokes it has had (Grid_CountPush adds one a stroke) */
    u8 move;            /* 0x1D: the way it is pushed (1 +y, 2 +x, 4 -y, 8 -x) */
    u8 helperSide;      /* 0x1E / 0x1C: the side a second player claims to help push (Grid_ClaimSecondaryDirection) */
    s8 w;               /* 0x1F / 0x1D */
    s8 d;               /* 0x20 / 0x1E: (own size) its height, in steps of 50 game units */
    s8 h;               /* 0x21 / 0x1F */
#ifdef VERSION_F2
    s32 flags;          /* 0x20 */
    u8 pad24[4];
    u8 unk28;           /* 0x28: cleared with helperSide by Grid_ClearPushes */
    u8 pad29[2];
    u8 blockedSides;    /* 0x2B: the sides with a wall next to them (1 +y, 2 +x, 4 -y, 8 -x), set by
                           Grid_AddCollision */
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
