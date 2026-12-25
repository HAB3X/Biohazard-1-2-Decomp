/* FILE 2 ONLY | game > rooms > objects > grid_placements_f2.c */
/* GAME.BIN (File 2 only): setting up the room objects players push or climb (boxes, cabinets) from the scenario's
   placement file, making each one's model, and three counts of the players at an object.

   File 2 keeps in each object's record what File 1 reads from the object's kind: byte 0x24 the most players who may
   stand on it, 0x25 how much pushing it needs (Mark counts as two players), 0x26 the most players who may push it.
   Bytes 0x19 and 0x27 have one on/off mark for each player standing on it and pushing it (mark 1 << n for player
   n).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actord.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "options.h"
#include "ver.h"
#include "script.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "flight_decls.h"
#include "game_setup.h"
#include "game_rooms_objects_f2_decls.h"

extern s8 gRoomObjectsActive;
extern RoomObjRec gRoomObjects[0x10];
extern u8 gRoomGrid[0x930]; /* the room's grid of squares (File 2's layout, 0x930 bytes) */

/* One room object in the scenario's placement file (r%03d.sto, 20 bytes each). The bytes keep offset names where only
   the copy below shows where they go. */
typedef struct {
    u8 room;        /* 0x00 */
    u8 unk1;        /* 0x01 */
    u8 type;        /* 0x02: not read here */
    s8 unk3;        /* 0x03 */
    s8 unk4;        /* 0x04 */
    u8 unk5;        /* 0x05 */
    u8 unk6;        /* 0x06 */
    s8 size[3];     /* 0x07 */
    s8 unkA;        /* 0x0A */
    s8 unkB;        /* 0x0B */
    u8 unkC;        /* 0x0C */
    u8 unkD;        /* 0x0D */
    u8 unkE;        /* 0x0E */
    u8 unkF;        /* 0x0F */
    u32 flags;      /* 0x10 */
} StoSpotF2;

/* The room object record (RoomExtraSlot in File 2's layout) as Grid_LoadPlacementsF2 fills it in. */
typedef struct {
    u8 pad0[4];
    u8 unk4;        /* 0x04 */
    u8 unk5;        /* 0x05 */
    u8 unk6;        /* 0x06 */
    u8 pad7[0x14 - 7];
    s16 unk14;      /* 0x14 */
    s8 unk16;       /* 0x16 */
    s8 unk17;       /* 0x17 */
    u8 unk18;       /* 0x18 */
    u8 pad19[0x1D - 0x19];
    s8 size[3];     /* 0x1D */
    u32 flags;      /* 0x20 */
    s8 unk24;       /* 0x24 */
    s8 unk25;       /* 0x25 */
    u8 unk26;       /* 0x26 */
    u8 pad27[2];
    s8 unk29;       /* 0x29 */
    s8 unk2A;       /* 0x2A */
} RoomGridView;

char D_00753B68[] = "r%03d.sto"; /* the scenario's placement file: r and its 3-digit scenario number */
void RoomObjects_Reset(void);
RoomGridView *Grid_Alloc(u8 room, u8 unk2);

/* The room object record as Grid_MakeActor reads it. */
typedef struct RoomGridF2 {
    u8 pad00[3];
    u8 unk3; /* 0x03 */
    u8 type; /* 0x04 */
    u8 pad05;
    u8 index; /* 0x06 */
    u8 pad07[0x14 - 0x07];
    u16 unk14; /* 0x14 */
    u8 pad16[0x20 - 0x16];
    u32 flags; /* 0x20 */
    u8 pad24[0x2C - 0x24];
    void *thing; /* 0x2C */
} RoomGridF2;
void bind_model_slot_to_pose(u8 k, void *m);
void func_00688950(RoomGridF2 *r); /* moves an object's model to where it stands (File 1's Grid_UpdatePos) */

/* Empties every room object record (16) and the room's grid, and clears the five values that go with them: the count
   of records in use (D_0024B1AC), "objects active" and "objects placed", and two more (D_0024B1A0, not worked out yet;
   D_0024B19C, set to 1 once the room's objects are set up, func_00688AE0).
   When the game runs it: before a scenario's placements load (Grid_LoadPlacementsF2).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomObjects_Reset(void) {
    memset(gRoomObjects, 0, sizeof(gRoomObjects));
    memset(gRoomGrid, 0, sizeof(gRoomGrid));
    D_0024B1AC = 0;
    gRoomObjectsActive = 0;
    gRoomObjectsPlaced = 0;
    D_0024B1A0 = 0;
    D_0024B19C = 0;
}

/* Loads the scenario's room objects from its placement file and fills in one record for each, until the 16 records
   are used up.
   What the player sees: nothing at once; the scenario's boxes and cabinets come from this file.
   When the game runs it: when a scenario's resources load (Scenario_LoadAllResources).
   The file starts with the number 3 (its format), then n, then n placements of 20 bytes. It is read from a folder of
   loose files (the names D_00753B38 and D_00753B50 give: data/rom/scene/obj_set) or, when the game reads archives, as
   r%03d.sto (D_00753B68) from the scenario's archive.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Grid_LoadPlacementsF2(void) {
    char name[64];
    s32 *buf;
    RoomGridView *r;
    s32 i;
    s32 n;
    StoSpotF2 *spot;

    RoomObjects_Reset();
    /* Raw File 2 addresses (named in File 1 only): 0x3137FC is gOptionsWorkMemory (the load buffer), 0x3137B7
       gOptionsUseArchives, 0x3137BA gOptionsScenario. */
    buf = *(s32 **)0x3137FC;
    if (*(s8 *)0x3137B7 == 0) { /* loose files */
        sprintf(name, D_00753B38, D_00753B50, *(u16 *)0x3137BA);
        if (gfx_decode_image_dispatch(name, buf, 1, 0) <= 0) {
            return;
        }
    } else { /* from the archive */
        sprintf(name, D_00753B68, gOptionsScenario[0]);
        if (read_room_file(name, buf) == 0) {
            return;
        }
    }
    n = buf[1];
    spot = (StoSpotF2 *)(buf + 2);
    /* match: (kept this way to rebuild the original exactly) i is cleared between the two tests, as the original
       does. */
    if (buf[0] != 3 || (i = 0, n == 0)) { /* not format 3, or no objects */
        return;
    }
    for (i = 0; i < n; i++, spot++) {
        r = Grid_Alloc(spot->room, spot->unk1); /* a free record, for its room */
        if (r == NULL) {
            return;
        }
        /* copy the placement in: its kind bytes (4, 5: its push sound, 6: its model), its square twice (the start
           kept at 0x29), its quarter turns, the sides it is reached from, its flags (1: placed), the three player
           limits and its size */
        r->unk4 = spot->unkD;
        r->unk5 = spot->unkE;
        r->unk6 = spot->unkF;
        r->unk29 = r->unk16 = spot->unk3;
        r->unk2A = r->unk17 = spot->unk4;
        r->unk14 = spot->unk5 & 3;
        r->unk18 = spot->unk6 & 0xF;
        r->flags = spot->flags | 1;
        r->unk24 = spot->unkA;
        r->unk25 = spot->unkB;
        r->unk26 = spot->unkC;
        r->size[0] = spot->size[0];
        r->size[1] = spot->size[1];
        r->size[2] = spot->size[2];
        if (r->unk6 != 0xFF) {
            r->flags |= 8; /* it has a model of its own */
        }
    }
}

/* Makes room object r's model in the room, turned the way it faces, and puts it where it stands (func_00688950, File
   2's Grid_UpdatePos). Out: the model, or none (NULL) when the object has its own size (flag 4: no model) or none
   could be made.
   What the player sees: the box or cabinet appears where it stands.
   When the game runs it: as the room's objects are set up (func_00688AE0) and when a room script puts an object back
   (Grid_EnableById).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
ItemObj *Grid_MakeActor(RoomGridF2 *r) {
    ItemObj *o;
    u8 k;

    if (r->flags & 4) {
        return NULL;
    }
    o = Grid_CreateActor(0, r->type, r->index);
    if (o == NULL) {
        return NULL;
    }
    r->thing = o;
    o->rot[1] = r->unk14 << 14; /* its quarter turns; << 14 makes 0x4000 (a quarter of 0x10000) each */
    o->flags = r->flags;
    o->index = r->unk3;
    /* a model of its own: mark its model slot used and give the slot the object's pose */
    if ((o->flags & 8) && o->model != 0xFF) {
        o->modelLoaded = 0;
        k = resolve_resource_byte_id_table32(o->model); /* the model's slot (a raw label: a lookup in a table of 32) */
        D_475080[k] = 1; /* D_475080: one mark for each model slot, set while a room object uses it */
        if (k != 0xFF) {
            bind_model_slot_to_pose(k, o->mat);
        }
    }
    Mtx_SetAngles(0, o->rot[1], 0, (Mat44 *)o->mat);
    func_00688950(r);
    return o;
}

/* Is there enough pushing on room object rec when player slot joins in? The players pushing it (the marks of byte
   0x27, plus slot) are added up, Mark counting as two; out: 1 when that reaches the object's need (byte 0x25), else
   0.
   What the player sees: a heavy box moves only with enough hands on it; Mark counts double.
   When the game runs it: as a push is checked (Grid_GetPushStatus).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Grid_EnoughPushersWeighted(RoomObjRec *rec, s32 slot) {
    s32 i;
    s32 total = 0;
    u32 mask;

    if (rec == NULL || rec->used == 0) {
        return 0;
    }
    mask = rec->unk27 | (1 << (s8)slot);
    for (i = 0; i < (s32)gCharacterCount; i++) {
        if (mask & (1 << i)) {
            total += (gPlayers[i].character == 1) ? 2 : 1; /* character 1 is Mark */
        }
    }
    return total >= rec->unk25;
}

/* Is there room for player slot to help push room object rec? Out: 1 when the players pushing it (the marks of byte
   0x27, plus slot) are no more than byte 0x26 allows, else 0.
   What the player sees: a small box cannot take more pushers than it has room for.
   When the game runs it: as a push is checked (Grid_GetPushStatus).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Grid_PusherCountWithinMax(RoomObjRec *rec, s32 slot) {
    s32 i;
    s32 count = 0;
    u32 mask;

    if (rec == NULL || rec->used == 0) {
        return 0;
    }
    mask = rec->unk27 | (1 << (s8)slot);
    for (i = 0; i < (s32)gCharacterCount; i++) {
        if (mask & (1 << i)) {
            count++;
        }
    }
    return rec->unk26 >= count;
}

/* How many players stand on room object rec, counting player slot too (the marks of byte 0x19). Grid_CanStartPush,
   Grid_CanStepOn and Grid_GetHalfValue compare it with byte 0x24 (the most who may stand on it).
   When the game runs it: as a player starts a push or climbs onto the object.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Grid_CountStandingPlayers(RoomObjRec *rec, s32 slot) {
    s32 i;
    s32 count = 0;
    u32 mask;

    if (rec == NULL || rec->used == 0) {
        return 0;
    }
    mask = rec->unk19 | (1 << (u8)slot);
    for (i = 0; i < (s32)gCharacterCount; i++) {
        if (mask & (1 << i)) {
            count++;
        }
    }
    return (s8)count;
}
