/* FILE 2 ONLY | game > rooms > objects > grid_occupants_f2.c */
/* GAME.BIN (File 2 only): room objects players push or climb (boxes, cabinets): who may start a push, who stands on
   an object, which object covers a grid square, and putting objects back at rest.

   File 2 keeps in each object's own record (gRoomObjects, 16 of them, 0x40 bytes each) what File 1 reads from the
   object's kind: byte 5 is its push sound, byte 0x24 the most players who may stand on it (grid_placements_f2.c has
   the other limits). Byte 0x19 has one bit for each player standing on it, byte 0x27 one for each player pushing it.
   These functions read the record through RoomObjRec (actor_f2.h), whose members still have offset names.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"
#include "actor_f2.h"
#include "enemy.h"
#include "job.h"
#include "object.h"
#include "roomslot.h"
#include "game_rooms_objects_decls.h"
#include "alpha_hunter_actions.h"
#include "tentacle_tip.h"
#include "game_rooms_objects_f2_decls.h"
#include "player_start_action_steps_decls.h"



RoomExtraSlot *Grid_FindById(s8 id);
void Grid_MakeActor(RoomExtraSlot *o);
extern u32 gCharacterCount;
extern u8 gPlayers[];
extern RoomObjRec gRoomObjects[];
#define D_0039721C (*(s16 *)0x39721C) /* the room grid's width, in squares */
#define D_0039721E (*(s16 *)0x39721E) /* the room grid's depth, in squares */
/* The bit of grid square z in its 32-bit word of a grid row.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 CellBit(s32 z) {
    return 1 << (z & 0x1F);
}

/* Forgets who stands on each of the 16 room objects (byte 0x19, one bit per player).
   Games: File 2 only.
   Versions: Japanese. */
static inline void Rooms_ClearOccupants(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (gRoomObjects[i].used != 0) {
            gRoomObjects[i].unk19 = 0;
        }
    }
}

/* What Grid_ReleasePusher reads from the player who lets go: byte 3, the player's bit number. */
typedef struct {
    u8 pad0[3];
    u8 bit; /* 0x03 */
} BitMsg;
void func_00688950(RoomObjRec *r); /* moves an object's model to where it stands (File 1's Grid_UpdatePos) */

#ifdef NON_MATCHING
extern f32 D_006E5820[8];
extern f32 D_006E5840[4];
extern f32 D_006E5850[4];


/* The two side areas of room object obj, four corners (x, z) each, into quadA and quadB: its corners, sized by its
   width and depth (squares of 50 game units), turned the way it faces and moved to its middle, then pushed out 10
   game units on one side. A player inside one can push the object from that side.
   NOT MATCHING (the original assembly builds): 74 words off (144 vs 136), confidence medium. The original uses the
   PS2's multiply-add instruction for the ten-times terms; the C gives the same value with other rounding.
   Name: from a community label (not checked against the game).
   Games: File 2 only.
   Versions: Japanese. */
void Grid_GetSideAreaQuads(RoomExtraSlot *obj, s32 (*quadA)[2], s32 (*quadB)[2]) {
    f32 corner[8];
    f32 tableC[4];
    f32 tableB[4];
    f32 pos[3];
    f32 offset[3];
    f32 mat[16];
    f32 scaleX;
    f32 scaleZ;
    s32 i;

    for (i = 0; i < 8; i++) {
        corner[i] = D_006E5820[i];
    }
    for (i = 0; i < 4; i++) {
        tableC[i] = D_006E5840[i];
        tableB[i] = D_006E5850[i];
    }
    if (obj == NULL) {
        return;
    }
    if (obj->used == 0) {
        return;
    }
    scaleX = 50.0f * (f32)obj->w;
    scaleZ = 50.0f * (f32)obj->h;
    Grid_GetPos(pos, obj);
    for (i = 0; i < 4; i++) {
        Mtx_SetAngles(0, obj->dir << 14, 0, (Mat44 *)mat); /* its quarter turns; << 14 makes 0x4000 each */
        offset[0] = scaleX * corner[i * 2];
        offset[1] = 0.0f;
        offset[2] = scaleZ * corner[i * 2 + 1];
        flvecApplyMat33_2(offset, mat);
        quadA[i][0] = pos[0] + offset[0] + 10.0f * corner[i * 2];
        quadA[i][1] = pos[2] + offset[2] + tableC[i];
        quadB[i][0] = pos[0] + offset[0] + tableB[i];
        quadB[i][1] = pos[2] + offset[2] + 10.0f * corner[i * 2 + 1];
    }
}
#endif

/* Puts room object id back in the room (as File 1's): marks it placed (flag 1); when it is in the player's room and
   has no model yet, makes one; then rebuilds the room's walls. A room script runs it (scripts_11_f2.c).
   Name: from a community label (not checked against the game).
   Games: File 2 only.
   Versions: Japanese. */
void Grid_EnableById(s8 id) {
    RoomExtraSlot *o;

    o = Grid_FindById(id);
    if (o == NULL || o->used == 0) {
        return;
    }
    o->flags |= 1;
    if (o->room == gOptionsRoom[0] && o->obj == NULL) {
        Grid_MakeActor(o);
    }
    Grid_AddAllCollision();
}

/* May player slot, standing at pos, start pushing room object id? Runs when a player walks into an object's push
   area (push_zone.c). Out: 1 yes; 0 when the object is not in use, is already moving (flag 2) or is held still (flag
   0x40), when more players stand on it than byte 0x24 allows, or when the player's grid square is blocked.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Grid_CanStartPush(s32 id, f32 *pos, s32 slot) {
    s32 cell[2];
    s32 x;
    s32 z;
    RoomObjRec *r;

    r = &gRoomObjects[(u8)id & 0x1F];
    if (r->used == 0) {
        return 0;
    }
    if (r->flags & 2) {
        return 0;
    }
    if ((s8)Grid_CountStandingPlayers(r, slot) > r->unk24) { /* byte 0x24: the most players on it */
        return 0;
    }
    if (r->flags & 0x40) {
        return 0;
    }
    if (world_position_to_grid_cell(cell, pos) != 0) {
        z = cell[1];
        x = cell[0];
        if (gRoomGridMask[x][z >> 5] & CellBit(z)) { /* the square the player stands on is blocked */
            return 0;
        }
    }
    return 1;
}

/* How far player a climbs down from the room object it stands on (its number is at the player's 0xCC0): half the
   object's height (byte 0x1E, in steps of 50 game units). 0 when the player is on none, or no one stands on it (byte
   0x19). File 2's twin of File 1's Grid_ExitHalfHeight; runs when a player asks to climb down (action_checks.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 Grid_GetStandHeight(ActorF2 *a) {
    s32 id = ((ActorAltF2 *)a)->unkCC0;
    RoomObjRec *r;

    if (id < 0) {
        return 0;
    }
    r = &gRoomObjects[id & 0x1F];
    if (r->used == 0 || r->unk19 == 0) {
        return 0;
    }
    return r->value / 2;
}

/* Which room object covers grid square (x, y) in the player's room: its number, or -1 when none does or the square
   is off the grid. Only placed objects (flag 1) count; each covers w x h squares from its corner (bytes 0x16, 0x17).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 Grid_FindOccupant(s8 x, s8 y) {
    s32 i;
    RoomObjRec *r;
    s8 x0;
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: a wide local, extended
       again where it is compared. */
    s32 y0;
    s8 x1;
    s8 y1;

    if (x < 0 || x >= D_0039721C || y < 0 || y >= D_0039721E) {
        return -1;
    }
    r = gRoomObjects;
    for (i = 0; i < 16; i++, r++) {
        if (r->used != 0 && (r->flags & 1) && r->room == gOptionsRoom[0]) {
            /* the squares it covers, x0 to x1 and y0 to y1 */
            x0 = r->unk16;
            x1 = x0 + r->unk1D - 1;
            y0 = r->unk17;
            y1 = y0 + r->unk1F - 1;
            if (x >= x0 && x <= x1 && y >= (s8)y0 && y <= y1) {
                return i;
            }
        }
    }
    return -1;
}

/* Player msg lets go of room object id: its bit in the pushers (byte 0x27) is cleared. When no one is left pushing,
   or the object has finished a move (flag 2), the push is over and the object's model is put where it stands. Runs as
   a push ends (door_entry_and_revive.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Grid_ReleasePusher(u8 id, BitMsg *msg) {
    RoomObjRec *r = &gRoomObjects[id & 0x1F];

    if (r == NULL || r->used == 0) {
        return;
    }
    r->unk27 &= ~(1 << msg->bit);
    if ((r->flags & 2) || r->unk27 == 0) {
        r->flags &= ~2;
        func_00688950(r);
    }
}

/* The sound number room object i's push plays: byte 5 of its record (0 when it is not in use). File 2's twin of File
   1's Grid_GetPushSound, which reads it from the object's kind; the push steps pass it to the sound call.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 Grid_GetPushSoundF2(u8 i) {
    RoomObjRec *r = &gRoomObjects[i];

    if (r->used == 0) {
        return 0;
    }
    return r->pad4[1];
}

/* Ends any push on room object i: clears flags 0x80 and 2 (moving) and its push bytes (0x1B, 0x1C, 0x27, 0x28),
   puts its model where it stands when it is in the player's room, and rebuilds the room's walls.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Grid_ResetPush(u8 i) {
    RoomObjRec *r = &gRoomObjects[i];

    if (r->used != 0) {
        r->flags &= ~0x82;
        r->unk1B = 0;
        r->unk1C = 0;
        r->unk27 = 0;
        r->unk28 = 0;
        if ((r->flags & 1) && r->room == gOptions.room) {
            func_00688950(r);
        }
        Grid_AddAllCollision();
    }
}

/* Works out who stands on each room object: clears every object's standers (byte 0x19), then gives each player in
   play with flag 0x01000000 (standing on an object) its bit in the object whose number is at the player's 0xCC0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomObjects_UpdateStanders(void) {
    RoomObjRec *r;
    u8 *p = gPlayers;
    s32 n;
    u32 count;
    u32 j;

    Rooms_ClearOccupants();
    count = gCharacterCount;
    for (j = 0; j < count; j++, p += 0x1100) { /* each player's record is 0x1100 bytes */
        if (((ActorF2 *)p)->active != 0 && (((ActorF2 *)p)->unkBB8 & 0x01000000)) {
            n = ((ActorAltF2 *)p)->unkCC0;
            if (n > 0) {
                r = &gRoomObjects[n & 0x1F];
                r->unk19 |= 1 << j;
            }
        }
    }
}

/* Ends the pushes on every room object in a room no player is in (as Grid_ResetPush, without moving the model).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomObjects_ResetUnwatched(void) {
    s32 i;
    u32 j;
    RoomObjRec *r = gRoomObjects;

    for (i = 0; i < 16; i++, r++) {
        if (r->used != 0) {
            for (j = 0; j < gCharacterCount; j++) {
                if (r->room == ((ActorF2 *)(gPlayers + j * 0x1100))->room) {
                    break;
                }
            }
            if (j == gCharacterCount) {
                r->flags &= ~0x82;
                r->unk1B = 0;
                r->unk1C = 0;
                r->unk27 = 0;
                r->unk28 = 0;
            }
        }
    }
}

/* Is the grid square next to pos, in push direction dir (1 +z, 2 +x, 4 -z, 8 -x), free? Out: 1 when the room does
   not block it and no room object covers it, else 0. Runs while a player pushes (push_zone.c). The blocked-square
   grid (gRoomGridMask) has a border of one square, so its squares are one more than the room's.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Grid_CanPushFromCell(f32 *pos, s32 dir) {
    s32 cell[2];
    s8 x;
    s8 z;
    s32 ok;

    if ((s8)world_position_to_grid_cell(cell, pos) != 0) {
        x = cell[0] + 1;
        z = cell[1] + 1;
        switch ((u8)dir) {
        case 2:
            x++;
            break;
        case 1:
            z++;
            break;
        case 8:
            x--;
            break;
        case 4:
            z--;
            break;
        }
        if (gRoomGridMask[x][z >> 5] & CellBit(z)) {
            ok = 0;
        } else {
            ok = Grid_FindOccupant(x - 1, z - 1) < 0;
        }
    } else {
        ok = 0;
    }
    return ok;
}
