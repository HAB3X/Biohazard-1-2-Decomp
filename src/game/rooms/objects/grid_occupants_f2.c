/* FILE 2 ONLY | game > rooms > objects > grid_occupants_f2.c */
/* GAME.BIN (File 2 only): room objects players push or climb (boxes, cabinets): who may start a push, who stands on
   an object, which object covers a grid square, and putting objects back at rest.

   File 2 keeps in each object's own record (gRoomObjects, 16 of them, 0x40 bytes each) what File 1 reads from the
   object's kind: its push sound, the most players who may stand on it, how much pushing it needs and the most who may
   push it (grid_placements_f2.c). standing, pushers and helpers hold one on/off mark for each player (mark 1 << n for
   player n). RoomExtraSlot (roomslot.h) is the record. The grid of blocked squares (gRoomGridMask) is rows of 32-bit
   words: square z of a row is mark z % 32 (CellBit) of word z / 32 (">> 5"); it has a border of one square, so its
   squares are one more than the room's. */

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
#include "room_objects.h"
#include "game_rooms_objects_decls.h"
#include "alpha_hunter_actions.h"
#include "tentacle_tip.h"
#include "game_rooms_objects_f2_decls.h"
#include "player_start_action_steps_decls.h"
#include "grid_constrain_move_f1.h"



RoomExtraSlot *Grid_FindById(s8 id);
void Grid_MakeActor(RoomExtraSlot *o);
extern u32 gCharacterCount;
extern u8 gPlayers[];
/* The on/off mark of grid square z in its 32-bit word of a grid row: mark z % 32 (each word holds 32 squares; the
   caller picks the word, z / 32). Grid_CanClimbOnto and Grid_CanPushFromCell test a square with it. */
static inline s32 CellBit(s32 z) {
    return 1 << (z & 0x1F);
}

/* Forgets who stands on each of the 16 room objects (byte 0x19, one on/off mark per player), before
   RoomObjects_UpdateStanders counts them again. */
static inline void Rooms_ClearOccupants(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (gRoomObjects[i].used != 0) {
            gRoomObjects[i].standing = 0;
        }
    }
}

/* What Grid_ReleasePusher reads from the player who lets go: byte 3, the player's bit number. */
typedef struct {
    u8 pad0[3];
    u8 bit; /* 0x03 */
} BitMsg;
void func_00688950(RoomExtraSlot *r); /* moves an object's model to where it stands (File 1's Grid_UpdatePos) */

/* Puts room object id back in the room (as File 1's): marks it placed (flag 1); when it is in the player's room and
   has no model yet, makes one; then rebuilds the room's walls.
   What the player sees: a box or cabinet appears again in the room.
   When the game runs it: when a room script brings an object back (Scr_EnableGridPart, scripts_11_f2.c).
   Name: from a fan's label list. */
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

/* May player slot, standing at pos, climb onto room object id? Out: 1 yes; 0 when the object is not in
   use, is already moving (flag 2) or is held still (flag 0x40), when more players stand on it than mostStanding
   allows, or when the player's grid square is blocked.
   What the player sees: the climb onto a box is only offered when there is room on it (Zone_MarkTouchingCharacter). */
s32 Grid_CanClimbOnto(s32 id, f32 *pos, s32 slot) {
    s32 cell[2];
    s32 x;
    s32 z;
    RoomExtraSlot *r;

    r = &gRoomObjects[(u8)id & 0x1F];
    if (r->used == 0) {
        return 0;
    }
    if (r->flags & 2) {
        return 0;
    }
    if ((s8)Grid_CountStandingPlayers(r, slot) > r->mostStanding) {
        return 0;
    }
    if (r->flags & 0x40) {
        return 0;
    }
    if (world_position_to_grid_cell(cell, pos) != 0) {
        z = cell[1];
        x = cell[0];
        /* @bug: the grid of blocked squares has a border of one square, and Grid_CanPushFromCell adds 1 to both numbers
           for it. Nothing is added here, so it tests the square one back on both axes, not the one stood on. */
        if (gRoomGridMask[x][z >> 5] & CellBit(z)) {
            return 0;
        }
    }
    return 1;
}

/* How far player a climbs down from the room object it stands on: half the object's height (in
   steps of 50 game units). The object's number is the player's unkCC0 (4 bytes at 0xCC0 of a File 2 character:
   the room object it stands on or pushes). 0 when the player is on none, or no one stands on it (byte 0x19).
   File 2's twin of File 1's Grid_ExitHalfHeight; runs when a player asks to climb down (Char_CheckActionButton,
   action_checks.c). */
s8 Grid_GetStandHeight(ActorF2 *a) {
    s32 id = ((ActorAltF2 *)a)->unkCC0;
    RoomExtraSlot *r;

    if (id < 0) {
        return 0;
    }
    r = &gRoomObjects[id & 0x1F];
    if (r->used == 0 || r->standing == 0) {
        return 0;
    }
    return r->height / 2;
}

/* Which room object covers grid square (x, y) in the player's room: its number, or -1 when none does or the square
   is off the grid (its width and depth, gRoomGrid.w and gRoomGrid.d, in squares). Only placed objects (flag 1) count;
   each covers its width by its depth in squares (w and depth) from its corner (x, y: column and row).
   When the game runs it: when a player tests a push from a square (Grid_CanPushFromCell), stands at a push side
   (Grid_IsAtPushSide) or is placed on the grid (the code at 0x0063E290). */
s8 Grid_FindOccupant(s8 x, s8 y) {
    s32 i;
    RoomExtraSlot *r;
    s8 x0;
    /* match: (kept this way to rebuild the original exactly) y0 is a four-byte number, cut to one byte again where it
       is compared, as the original does. */
    s32 y0;
    s8 x1;
    s8 y1;

    if (x < 0 || x >= gRoomGrid.w || y < 0 || y >= gRoomGrid.d) {
        return -1;
    }
    r = gRoomObjects;
    for (i = 0; i < 16; i++, r++) {
        if (r->used != 0 && (r->flags & 1) && r->room == gOptionsRoom[0]) {
            /* the squares it covers, x0 to x1 and y0 to y1 */
            x0 = r->x;
            x1 = x0 + r->w - 1;
            y0 = r->y;
            y1 = y0 + r->depth - 1;
            if (x >= x0 && x <= x1 && y >= (s8)y0 && y <= y1) {
                return i;
            }
        }
    }
    return -1;
}

/* A player lets go of room object id: msg is the player who lets go (its byte 3 is the player's number, its mark in
   the pushers); that mark in the pushers is cleared. When no one is left pushing, or the object is
   moving (flag 2), the push is over and the object's model is put where it stands (func_00688950, File 1's
   Grid_UpdatePos).
   What the player sees: the box settles on its square when the last pusher lets go.
   When the game runs it: as a push ends (Char_SendPushRequestAndStandF2, Char_EndPushF2 in
   door_and_push_steps.c). */
void Grid_ReleasePusher(u8 id, BitMsg *msg) {
    RoomExtraSlot *r = &gRoomObjects[id & 0x1F];

    if (r == NULL || r->used == 0) {
        return;
    }
    r->pushers &= ~(1 << msg->bit);
    if ((r->flags & 2) || r->pushers == 0) {
        r->flags &= ~2;
        func_00688950(r);
    }
}

/* The push-sound value of room object i: byte 5 of its record (pad4[1]; 0 when it is not in use). File 2's twin of
   File 1's Grid_GetPushSound, which reads it from the object's kind.
   What the player sees: each box scrapes with its own sound.
   When the game runs it: as a character shoves the object (Char_PushBoxWithSoundF2), which hands it to the sound
   call. */
u8 Grid_GetPushSoundF2(u8 i) {
    RoomExtraSlot *r = &gRoomObjects[i];

    if (r->used == 0) {
        return 0;
    }
    return r->pushSound;
}

/* Ends any push on room object i: clears flags 0x80 (marked by a push message) and 2 (moving) and its push bytes (the
   way of the push, 0x1B; the helper's side, 0x1C; the pushers, 0x27; and the helpers, 0x28), puts its model where it
   stands when it is in the player's room (func_00688950, File 1's Grid_UpdatePos), and rebuilds the room's walls.
   What the player sees: the box stops and stays where it is.
   When the game runs it: no C code calls it; the original's own code does (where is not traced yet). */
void Grid_ResetPush(u8 i) {
    RoomExtraSlot *r = &gRoomObjects[i];

    if (r->used != 0) {
        r->flags &= ~0x82;
        r->move = 0;
        r->helperSide = 0;
        r->pushers = 0;
        r->helpers = 0;
        if ((r->flags & 1) && r->room == gOptions.room) {
            func_00688950(r);
        }
        Grid_AddAllCollision();
    }
}

/* Works out who stands on each room object: clears every object's standers (byte 0x19), then gives each player in play
   with mark 0x01000000 in its status (unkBB8: standing on an object) its mark in the object whose number is the
   player's unkCC0 (4 bytes at 0xCC0). When the game runs it: when it is due, from Grid_BuildBlockedGrid. */
void RoomObjects_UpdateStanders(void) {
    RoomExtraSlot *r;
    u8 *p = gPlayers;
    s32 n;
    u32 count;
    u32 j;

    Rooms_ClearOccupants();
    count = gCharacterCount;
    for (j = 0; j < count; j++, p += 0x1100) { /* each player's record is 0x1100 bytes (4352) */
        if (((ActorF2 *)p)->active != 0 && (((ActorF2 *)p)->unkBB8 & 0x01000000)) {
            n = ((ActorAltF2 *)p)->unkCC0;
            if (n > 0) {
                r = &gRoomObjects[n & 0x1F];
                r->standing |= 1 << j;
            }
        }
    }
}

/* Ends the pushes on every room object in a room no player is in (as Grid_ResetPush, without moving the model): it
   clears flags 0x80 and 2 and the push bytes (the way of the push, the helper's side, the pushers and the helpers).
   What the player sees: a box left half-pushed in an empty room is at rest when someone comes back.
   When the game runs it: from Grid_BuildBlockedGrid, after RoomObjects_UpdateStanders. */
void RoomObjects_ResetUnwatched(void) {
    s32 i;
    u32 j;
    RoomExtraSlot *r = gRoomObjects;

    for (i = 0; i < 16; i++, r++) {
        if (r->used != 0) {
            for (j = 0; j < gCharacterCount; j++) {
                if (r->room == ((ActorF2 *)(gPlayers + j * 0x1100))->room) {
                    break;
                }
            }
            if (j == gCharacterCount) {
                r->flags &= ~0x82;
                r->move = 0;
                r->helperSide = 0;
                r->pushers = 0;
                r->helpers = 0;
            }
        }
    }
}

/* Is the grid square next to pos, in push direction dir, free? dir is one of four marks: 1 towards +z (the room's
   front to back), 2 towards +x (across), 4 towards -z, 8 towards -x. Out: 1 when the room does not block it and no room
   object covers it, else 0. The blocked-square grid (gRoomGridMask) has a border of one square, so its squares are one
   more than the room's.
   What the player sees: a character on top of a box only climbs down a side with room below it.
   When the game runs it: when a character on top of an object faces a side to climb down (Char_TurnToGridExitSide,
   push_zone.c). */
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
        if (gRoomGridMask[x][z >> 5] & CellBit(z)) { /* the room blocks that square (word z / 32) */
            ok = 0;
        } else {
            ok = Grid_FindOccupant(x - 1, z - 1) < 0;
        }
    } else {
        ok = 0;
    }
    return ok;
}
