// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > rooms > objects > grid_setup_and_placement.c */
/* GAME.BIN: the room objects players can push or climb (boxes, cabinets, shelves) and the grid of squares they stand
   on. Each square of the grid is 50 game units wide.

   - When a scenario starts, RoomObjects_InitScenario empties the objects, then loads the scenario's object kinds
     (obj%03d.dat) and their placements (r%03d.sto). Grid_SetUpRoom then makes the objects in the room you enter.
   - Grid_MoveChar, Grid_FindUnder and Grid_GetLift let characters stand on top of an object.
   - Grid_ProbeGrid and Grid_ProbeGridFor tell the walking code whether a point is free, blocked or over a drop.
   - Grid_GetSideAreaQuads works out the strips beside an object that a player stands in to push it.

   How the games differ: most functions here are File 1 only; File 2 has its own copies in grid_placements_f2.c.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "item.h"
#include "gamedecl.h"
#include "scene.h"
#include "object.h"
#include "model.h"
#include "enemy.h"
#include "camera.h"
#include "game.h"
#include "vu0.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "game_items_decls.h"
#include "crow_actions.h"
#include "game_enemies_type_58_decls.h"
#include "grid_setup_and_placement_decls.h"

/* One room object (a row of gRoomObjects, 0x3C bytes), as File 1 lays it out. RoomExtraSlot (roomslot.h) describes
   the same record, but with unsigned members where this file needs signed ones, so this file keeps its own view.
   Member names are worked out from how this file and objects.c use them. */
typedef struct {
    s8 active;          /* 0x00: 1 while the row is in use */
    s8 room;            /* 0x01: the room it stands in */
    s8 id;              /* 0x02: the number room scripts know it by */
    u8 index;           /* 0x03: its own row number in gRoomObjects */
    s16 type;           /* 0x04: its kind, a row of gRoomObjTypes */
    u8 pad6[0x14 - 6];  /* 0x06: two spare bytes, then its position (Grid_UpdatePos writes it) */
    s16 dir;            /* 0x14: the way it faces, 0 to 3 (a quarter turn each) */
    s8 startX;          /* 0x16: the square it was placed on (column) */
    s8 startY;          /* 0x17: (row) */
    s8 x;               /* 0x18: the square it is on now (column) */
    s8 y;               /* 0x19: (row) */
    s8 sides;           /* 0x1A: which of its sides a player can push from (one bit each) */
    s8 standing;        /* 0x1B: how many characters stand on top of it */
    s8 push;            /* 0x1C: how many shoves it has had (one per push stroke, Grid_CountPush) */
    s8 move;            /* 0x1D: the way it is being pushed */
    s8 helperSide;      /* 0x1E: the side a second player claims to help push */
    s8 size[3];         /* 0x1F: width, height and depth, in squares (50 game units each); height 7 when its kind
                           lets no one stand on it */
    u8 mostPushers;     /* 0x22: the most players who may push it together (copied from its kind) */
    u8 pad23;
    s32 flags;          /* 0x24: 1 placed, 2 cleared when the room starts, 4 its own size (no model), 8 its model is one
                           of the room's own models, tied to this object */
    s32 obj;            /* 0x28: its thing in the room (the model you see), kept as a number */
    s32 area;           /* 0x2C: the area of its own footprint */
    s32 sideAreaA;      /* 0x30: its first side area (Grid_GetSideAreaQuads) */
    s32 sideAreaB;      /* 0x34: its second side area */
    s32 topArea;        /* 0x38: the area on top of it */
} RoomGrid;

/* One kind of room object (a row of gRoomObjTypes, 8 bytes, loaded from obj%03d.dat). roomslot.h's RoomObjKind
   reads the same rows with signed bytes, so this file keeps its own view. */
typedef struct {
    s8 shape;           /* 0x00: its shape, a row of D_006EF480 */
    s8 mostStanding;    /* 0x01: how many characters may stand on it at once (0: none) */
    u8 fewestPushers;   /* 0x02: the fewest players who must push it together (also the shoves that move it) */
    u8 update;          /* 0x03: which of the four update steps in D_006E57F0 runs it each frame */
    u8 mostPushers;     /* 0x04: the most players who may push it together */
    u8 pushSound;       /* 0x05: the sound its push plays */
    u16 flags;          /* 0x06: added to each object's flags */
} RoomGridType;

/* One object shape (a row of D_006EF480, 0x14 bytes; PlaceShape in roomslot.h is the same row). Only its size is
   read here. */
typedef struct {
    u8 unk0[0x10];
    s8 size[3];         /* 0x10: width, height and depth, in squares */
    u8 unk13;
} ActorModelInfo;

/* One placement in a room's r%03d.sto file (16 bytes): where one object stands when the scenario starts. */
typedef struct {
    u8 room;            /* 0x00: the room it stands in */
    u8 id;              /* 0x01: the number room scripts know it by */
    s8 type;            /* 0x02: its kind */
    s8 x;               /* 0x03: its square (column) */
    s8 y;               /* 0x04: (row) */
    u8 dir;             /* 0x05: the way it faces (low two bits) */
    u8 sides;           /* 0x06: the sides it can be pushed from (low four bits) */
    s8 size[3];         /* 0x07: its own width, height and depth, used with flag 4 */
    u8 pad[2];
    s32 flags;          /* 0x0C: 4: it has its own size and no model (kind 0x1F) */
} RoomGridSpot;

/* The room objects' grid (gRoomGrid): its corner (x, z) and floor height y, in game units. */
typedef struct {
    f32 x;              /* 0x0 */
    f32 y;              /* 0x4 */
    f32 z;              /* 0x8 */
    u8 unkC[0x930 - 0xC];
} ObjGridAll;

/* The four update steps a room object can run each frame, picked by its kind's update byte. */
typedef struct {
    void *fn[4];
} RoomGridFns;

/* A square of the objects' grid: column x, row z. */
typedef struct {
    s32 x;
    s32 z;
} GridXY;

extern RoomGrid gRoomObjects[0x20];
extern ObjGridAll gRoomGrid;
extern RoomGridType gRoomObjTypes[0x20];
extern s8 gRoomObjectsActive;   /* 1 while the room objects are switched on */
extern s8 D_0023BF44;
extern ActorModelInfo D_006EF480[];
extern RoomGridFns D_006E57F0;
extern u8 D_00711080[4][0x480]; /* per floor level: the grid's taken squares, 96 x 96 bits (1: taken) */
extern s8 D_0023AE60[4];        /* the grid's floor levels, in steps of 50 game units */

RoomGrid *Grid_New();
RoomGrid *Grid_Place(RoomGridSpot *s);
ItemObj *Grid_MakeActor(RoomGrid *o);
void Grid_AddCollision(RoomGrid *o);
void bind_model_slot_to_pose(u8 k, Mat44 *m);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Grid_UpdatePos(RoomGrid *o);
void Grid_MakeAreas(RoomGrid *o);
s32 Grid_GetCell(s32 *xy, f32 *pos);
s8 Grid_ProbeGrid(GridXY *out, f32 *pos);

/* Four corners (x, z) of a footprint one square wide, measured from its middle (D_006E5820: plus or minus a half). */
typedef struct {
    f32 v[4][2];
} Quad8;

/* One offset per corner, in game units (D_006E5840, D_006E5850: plus or minus 15). */
typedef struct {
    f32 v[4];
} Quad4;

extern Quad8 D_006E5820;
extern Quad4 D_006E5840;
extern Quad4 D_006E5850;
void Grid_GetPos(f32 *out, RoomGrid *o);

void Grid_GetSideAreaQuads(RoomGrid *o, s32 (*quadA)[2], s32 (*quadB)[2]);
void Grid_ClearAll(void);
void Grid_LoadTypes(u16 scenario);

/* Clears every room object, their types, the grid and the counts, as a scenario's room objects are set up
   (RoomObjects_InitScenario).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Grid_ClearAll(void) {
    memset(gRoomObjects, 0, sizeof(gRoomObjects));
    memset(&gRoomGrid, 0, sizeof(gRoomGrid));
    /* no rows in use */
    D_0023BF54 = 0;
    memset(gRoomObjTypes, 0, sizeof(gRoomObjTypes));
    /* no model for any kind (-1) */
    memset(D_00715FC0, -1, sizeof(D_00715FC0));
    D_0023BF68 = 0; /* no kinds loaded */
    gRoomObjectsActive = 0;
    gRoomObjectsPlaced = 0;
    D_0023BF44 = 0; /* no object has started moving */
}

/* Takes the first free row of gRoomObjects (rows 1 to 31; row 0 is never used) for an object of kind type, standing in
   room with script number id. Runs once for each placement while a scenario loads.
   Returns the row, or NULL when 31 objects are already in use.
   The parameters are written in the old C way (their types listed after the brackets), as the original code was;
   it takes room, id and type all the same.
   @bug: when the count says there is room but every row is taken, it falls off the end and gives back no answer (the
   caller then reads whatever value was left over).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
RoomGrid *Grid_New(room, id, type)
s8 room;
s8 id;
s16 type;
{
    s32 i;
    RoomGrid *o;

    /* D_0023BF54 counts the rows in use; 31 is the most */
    if (D_0023BF54 >= 0x1F) {
        return NULL;
    }
    for (i = 1; i < 32; i++) {
        o = &gRoomObjects[i];
        if (o->active == 0) {
            memset(o, 0, sizeof(RoomGrid));
            o->active = 1;
            o->room = room;
            o->id = id;
            o->index = i;
            o->type = type;
            /* one more row in use */
            D_0023BF54++;
            return o;
        }
    }
    /* no return value here in the original */
}

#pragma push

#pragma optimization_level 4

/* Makes the room object of placement s as a scenario starts (Grid_LoadPlacements): its cell, which quarter turn it
   faces, its size (its type's, or with flag 4 its own, as type 0x1F) and flags. Returns the object, or NULL when
   none is free.
   A grid cell is 50 game units across; heights count in steps of 50 too.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
RoomGrid *Grid_Place(RoomGridSpot *s) {
    u16 type;
    RoomGrid *o;

    /* flag 4: an object with its own size and no model uses kind 0x1F */
    if (s->flags & 4) {
        type = 0x1F;
    } else {
        type = s->type;
    }
    o = Grid_New(s->room, s->id, type);
    if (o == NULL) {
        return NULL;
    }
    /* it starts on the square the placement gives */
    o->startX = o->x = s->x;
    o->startY = o->y = s->y;
    o->dir = s->dir & 3;
    o->sides = s->sides & 0xF;
    /* flag 1: placed */
    o->flags = s->flags | 1;
    if (s->flags & 4) {
        memcpy(o->size, s->size, 3);
    } else {
        memcpy(o->size, D_006EF480[gRoomObjTypes[type].shape].size, 3);
    }
    /* a kind no one may stand on is made too tall to climb (7 squares) */
    if (gRoomObjTypes[type].mostStanding == 0) {
        o->size[1] = 7;
    }
    /* the kind adds its own flags and its push limit */
    o->flags |= gRoomObjTypes[type].flags;
    o->mostPushers = gRoomObjTypes[type].mostPushers;
    return o;
}

#pragma pop

/* Puts this room's objects (things characters can stand on) into the room as it finishes loading
   (Room_FinishLoading): each one placed in this room gets its model and its collision.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Grid_SetUpRoom(void) {
    s32 i;
    RoomGrid *o;

    /* empty the list of the room objects' wall triangles */
    func_005E8600();
    for (i = 0, o = gRoomObjects; i < 32; i++, o++) {
        if (o->active == 0) {
            continue;
        }
        /* no model and no areas yet */
        o->obj = 0;
        o->area = 0;
        o->sideAreaA = 0;
        o->sideAreaB = 0;
        o->topArea = 0;
        o->flags &= ~2; /* not moving */
        /* nobody is pushing it */
        o->push = 0;
        o->move = 0;
        o->helperSide = 0;
        /* an object placed in the room you enter gets its model and walls, and counts as placed */
        if (gRoomObjectsActive != 0 && (o->flags & 1) && (u8)o->room == gOptions.room) {
            Grid_MakeActor(o);
            Grid_AddCollision(o);
            gRoomObjectsPlaced++;
        }
    }
}

/* Gets a scenario's room objects ready as the scenario's resources load (Scenario_LoadAllResources): clears them,
   loads their types (objSSS.dat) and their placements (rSSS.sto).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void RoomObjects_InitScenario(void) {
    Grid_ClearAll();
    Grid_LoadTypes(gOptions.scenario);
    /* kind 31, the last row of gRoomObjTypes (8 bytes a row at 0x716000), set by hand: up to 4 may stand on it
       (byte 1, mostStanding), it cannot be pushed (byte 2, fewestPushers 0) and no one may push it (byte 4,
       mostPushers 0); which object kind 31 is in the game is not worked out yet */
    D_007160FA[0] = 0;
    D_007160F9[0] = 4;
    D_007160FC[0] = 0;
    Grid_LoadPlacements();
}

/* Loads the scenario's room object placements from rSSS.sto (from single files or the room archive) and makes an
   object for each. The file is a version word (2), a count n, then n placements of 16 bytes.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Grid_LoadPlacements(void) {
    char name[64];
    s32 *buf = (s32 *)gOptions.workMemory;
    s32 size;
    s32 n;
    s32 i;
    RoomGridSpot *spot;

    /* the loose file data/rom/scene/obj_set/r%03d.sto, or the same name from the archives */
    if (gOptions.useArchives == 0) {
        sprintf(name, D_0070BE60, D_0070BE70, gOptions.scenario);
        if ((size = flFileLength(name)) == 0) {
            return;
        }
        if (flFileRead(name, buf, size) == 0) {
            return;
        }
    } else {
        sprintf(name, D_0070BE88, gOptions.scenario);
        if (read_room_file(name, buf) == 0) {
            return;
        }
    }
    /* the placements start after the format number and the count */
    n = buf[1];
    spot = (RoomGridSpot *)(buf + 2);
    if (buf[0] != 2 || n == 0) {
        return;
    }
    /* one object for each placement */
    for (i = 0; i < n; i++, spot++) {
        Grid_Place(spot);
    }
}

/* Loads the scenario's object kinds file, obj%03d.dat (the number is the scenario passed in), into gRoomObjTypes. The
   file holds a word not read here, the count n, the place of n kinds (8 bytes each) and the place of n model numbers
   (2 bytes each, into D_00715FC0). Places are counted in bytes from the start of the file; 0 is none. Nothing
   happens when the file is missing or empty.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Grid_LoadTypes(u16 scenario) {
    char name[64];
    s32 size;
    s32 n;
    s32 *p = (s32 *)gOptions.workMemory;
    s32 off;
    s32 *buf;

    /* the loose file data/rom/scene/obj_set/obj%03d.dat, or obj%03d.dat from the archives */
    if (gOptions.useArchives == 0) {
        sprintf(name, D_0070BEA0, scenario);
        if ((size = flFileLength(name)) == 0) {
            return;
        }
        if (flFileRead(name, p, size) == 0) {
            return;
        }
    } else {
        sprintf(name, D_0070BEC8, scenario);
        if (read_room_file(name, p) == 0) {
            return;
        }
    }
    buf = p;
    n = p[1];
    /* D_0023BF68: how many kinds this scenario has */
    D_0023BF68 = n;
    p += 2;
    /* copy the kinds, then the model numbers, when the file has them */
    if ((off = *p++) != 0) {
        memcpy(gRoomObjTypes, (u8 *)buf + off, n * 8);
    }
    if ((off = *p++) != 0) {
        memcpy(D_00715FC0, (u8 *)buf + off, n * 2);
    }
}

/* Makes a new thing (a drawn, updated object) for a room object of this type: its update by the type's kind, the
   room object draw function and the type's model, at the origin, not turned, full size. Grid_MakeActor calls it;
   none (NULL) when no thing is free. D_006E57F0 is the list of the four update steps, D_00341EB0 the things' draw
   function.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
ItemObj *Grid_NewActor(u16 type) {
    RoomGridFns fns = D_006E57F0;
    ItemObj *o;

    if ((o = ItemActor_Alloc(1)) == NULL) {
        return NULL;
    }
    o->active = 1;
    o->modelLoaded = 0;
    o->unk2 = 8; /* byte 2: 8 for a room object (what it marks is not worked out yet) */
    o->id = type;
    o->unk4 = 2; /* byte 4: 2 (not worked out yet) */
    /* the kind picks its update step; every room object draws the same way */
    o->update = fns.fn[gRoomObjTypes[type].update];
    o->draw = D_00341EB0;
    o->model = (u8)D_00715FC0[type];
    /* at the middle of the world, not turned, at full size, until Grid_MakeActor places it */
    o->flags = 0;
    o->pos[2] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[0] = 0.0f;
    o->rot[2] = 0;
    o->rot[1] = 0;
    o->rot[0] = 0;
    o->scale[2] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[0] = 1.0f;
    flmatInit(o->mat);
    return o;
}

/* NOT USED BY FILE 2: its own is in game/rooms/objects/grid_placements_f2.c. */
/* Makes room object r's thing as its room loads (Grid_SetUpRoom) or when a script turns the object on
   (Grid_EnableById): turned by its quarter turns (0x4000 each, 0x10000 a full turn), its model bound when flag 8 is
   set, then placed and given its areas. Returns the thing, or none (NULL) for an object with its own size (flag 4: it
   has no model) or when no thing is free.
   Name: worked out from what it does.
   How the games differ: File 2 uses its own copy in grid_placements_f2.c.
   Games: File 1 only.
   Versions: Japanese. */
ItemObj *Grid_MakeActor(RoomGrid *r) {
    ItemObj *o;
    u8 k;

    if (r->flags & 4) {
        return NULL;
    }
    o = Grid_NewActor(r->type);
    if (o == NULL) {
        return NULL;
    }
    /* the object keeps its thing; the thing faces the object's way (0x4000 a quarter turn) and copies its flags */
    r->obj = (s32)o;
    o->rot[1] = (u16)r->dir << 14;
    o->flags = r->flags;
    o->index = r->index;
    /* flag 8: the model is one of the room's own models; tie it to this thing so it moves with it */
    if (o->flags & 8) {
        o->modelLoaded = 0;
        k = resolve_resource_byte_id_table32(o->model); /* the model's slot (a raw label: a lookup in a table of 32) */
        gRoomModelFlags[k] = 1;
        if (k != 0xFF) {
            bind_model_slot_to_pose(k, (Mat44 *)o->mat);
        }
    }
    /* turn the model, put it on its square and make its areas */
    Mtx_SetAngles(0, o->rot[1], 0, (Mat44 *)o->mat);
    Grid_UpdatePos(r);
    Grid_MakeAreas(r);
    return o;
}

/* Works out two strips beside room object o, as four corners (x, z) each in whole game units. Strip A is the
   object's footprint made 5 game units longer past each of its two x sides (10 times the corner's half, D_006E5820:
   the corners of a square one unit wide round its middle, plus or minus a half) and 15 game units shorter at each z
   side (D_006E5840: plus or minus 15, always inwards); strip B the same the other way round (D_006E5850). A player who
   stands in one can climb the object. The object's size is turned the way it faces; the 5 and 15 are not.
   Called by objects.c and grid_occupants_f2.c when they make an object's side areas.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2's record keeps the width and depth two bytes earlier (at bytes 0x1D and 0x1F of the
   object's record, against 0x1F and 0x21 in File 1).
   Games: Both games.
   Versions: Japanese. */
void Grid_GetSideAreaQuads(RoomGrid *o, s32 (*quadA)[2], s32 (*quadB)[2]) {
    Vec3 off;
    Vec3 pos;
    f32 mat[16];
    Quad8 corner;
    Quad4 tableC;
    Quad4 tableB;
    f32 sx;
    f32 sz;
    s32 i;

    corner = D_006E5820;
    tableC = D_006E5840;
    tableB = D_006E5850;
    /* nothing for a free row */
    if (o == NULL || o->active == 0) {
        return;
    }
    /* the footprint's width and depth in game units (50 a square) */
#ifdef VERSION_F2 /* File 2's record keeps the footprint two bytes lower */
    sx = 50.0f * o->move;
    sz = 50.0f * o->size[0];
#else
    sx = 50.0f * o->size[0];
    sz = 50.0f * o->size[2];
#endif
    /* for each corner: the corner of the turned footprint, then each strip's corner moved from it */
    Grid_GetPos(&pos.x, o);
    for (i = 0; i < 4; i++) {
        Mtx_SetAngles(0, (u16)o->dir << 14, 0, (Mat44 *)mat);
        off.x = sx * corner.v[i][0];
        off.y = 0;
        off.z = sz * corner.v[i][1];
        flvecApplyMat33_2(&off.x, mat);
        quadA[i][0] = pos.x + off.x + 10.0f * corner.v[i][0];
        quadA[i][1] = pos.z + off.z + tableC.v[i];
        quadB[i][0] = pos.x + off.x + tableB.v[i];
        quadB[i][1] = pos.z + off.z + 10.0f * corner.v[i][1];
    }
}

/* Counts a character moving from room object prev onto room object now (-1: none): one more on now (up to the number
   its type allows) and one fewer on prev. Players_Update and Actors_UpdateInOurRoom call it once a frame for each
   character. When now is set but not in use, it stops there and prev keeps its count.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Grid_MoveChar(s8 now, s8 prev) {
    RoomGrid *o;

    /* no change when the character stays on the same object */
    if (now == prev) {
        return;
    }
    /* one more on the new object, up to its kind's limit */
    if (now >= 0) {
        o = &gRoomObjects[now & 0x1F];
        if (o == NULL || o->active == 0) {
            return;
        }
        if (o->standing < gRoomObjTypes[(u16)o->type].mostStanding) {
            o->standing++;
        }
    }
    /* one fewer on the old object */
    if (prev >= 0) {
        o = &gRoomObjects[prev & 0x1F];
        if (o == NULL || o->active == 0) {
            return;
        }
        if (o->standing > 0) {
            o->standing--;
        }
    }
}

/* Finds the room object a character stands on: when pos is at least 50 game units above the grid, gives the object
   at its cell in out. Returns 1 when there is one, else 0. The character updates call it once a frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Grid_FindUnder(s8 *out, f32 *pos) {
    s32 xy[2];
    s32 r = 0;
    s8 i;

    if (pos == NULL) {
        return 0;
    }
    /* lower than one square above the floor: on the floor, not on an object */
    if (pos[1] - gRoomGrid.y < 50.0f) {
        return 0;
    }
    /* on the grid: the object on that square, if any */
    if (Grid_GetCell(xy, pos) != 0) {
        i = Grid_AtCell(xy[0], xy[1]);
        *out = i;
        if (i >= 0) {
            r = 1;
        }
    }
    return r;
}

/* Gives how high room object i lifts a character standing on it, in game units: 50 for each step of its height, 0
   for a flag-4 object or one not in use. The character updates and the lift steps use it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
f32 Grid_GetLift(u8 i) {
    RoomGrid *o = &gRoomObjects[i & 0x1F];

    if (o->active == 0) {
        return 0.0f;
    }
    if (o->flags & 4) {
        return 0.0f;
    }
    return 50.0f * o->size[1];
}

#pragma push

#pragma optimization_level 4

/* Says where pos is on the room objects' grid, for a character's move (Grid_ConstrainMove): 0 outside the grid on
   the floor's own level, 1 on a free cell, 2 on a blocked cell (an object, or a taken cell of an upper floor's grid),
   3 outside the grid over a drop; -1 for no position. The cell goes to out.
   A grid cell is 50 game units across; heights count in steps of 50 too.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s8 Grid_ProbeGrid(GridXY *out, f32 *pos) {
    s8 r = 0;
    s8 k = -1;
    s8 lvl;
    s32 i;
    GridXY xy;
    u8 kind;

    if (pos == NULL) {
        return k;
    }
    /* Which level pos is on (50 game units each), and which of the up to four floors that is. */
    lvl = (s32)(1.0f + (pos[1] - gRoomGrid.y)) / 50;
    if (gGridHasFloors == 0) {
        k = 0;
        lvl = 0;
    } else {
        for (i = 0; i < 4; i++) {
            if (D_0023AE60[i] == lvl) {
                k = i;
                break;
            }
        }
    }
    /* On the grid: level 0 is blocked by an object; a higher floor by a set bit in its 96 x 96 grid of taken cells. */
    if (Grid_GetCell(&xy.x, pos)) {
        r = 1;
        if (lvl == 0) {
            if (Grid_AtCell(xy.x, xy.z) >= 0) {
                r = 2;
            }
        } else if (((u32 (*)[3])D_00711080[k])[xy.x][xy.z >> 5] & (r << (xy.z & 0x1F))) {
            r = 2;
        }
    /* Off the grid but up high: 0 when the floor below is at this level, else 3 (a drop). */
    } else if (lvl > 0) {
        if (lvl == (s8)((s32)(1.0f + (Coll_GetFloorHeight(pos, &kind, 0xFF) - gRoomGrid.y)) / 50)) {
            r = 0;
        } else {
            r = 3;
        }
    }
    if (out != NULL) {
        *out = xy;
    }
    return r;
}

#pragma pop

/* The same as Grid_ProbeGrid, but a cell taken by a room object other than skip that is full (as many characters on
   it as its type allows) counts as blocked (2). Grid_ConstrainMove uses it so characters do not crowd onto one
   object.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s8 Grid_ProbeGridFor(GridXY *out, f32 *pos, s8 skip) {
    s8 r = Grid_ProbeGrid(out, pos);
    s8 n;
    RoomGrid *o;

    /* a free square: blocked when its object is full and is not the one the walker stands on */
    if (r == 1) {
        n = Grid_AtCell(out->x, out->z);
        o = &gRoomObjects[n];
        if (skip != n) {
            if (gRoomObjTypes[(u16)o->type].mostStanding <= o->standing) {
                r = 2;
            }
        }
    }
    return r;
}

/* Texts this file uses.
   Games: File 1 only.
   Versions: Japanese. */
#ifndef VERSION_F2
char D_0070BE88[] = "r%03d.sto";
/* Games: File 1 only.
   Versions: Japanese. */
char D_0070BEC8[] = "obj%03d.dat";
#endif
