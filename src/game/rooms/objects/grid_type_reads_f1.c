/* FILE 1 ONLY | game > rooms > objects > grid_type_reads_f1.c */
/* GAME.BIN (File 1 only): four small questions about a room object that players push (a box, a cabinet).

   Three read the object's kind (its row of gRoomObjTypes): the fewest and the most players who may push it together,
   and the sound its push makes. The fourth works out where a player must stand to push it.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "game_rooms_objects_f1_decls.h"

extern RoomExtraSlot gRoomObjects[32];

/* The fewest players who must push room object id together for it to move. An id of 0x20 or more is no object of the
   table: then the kind in D_00395E68 is used (a kind kept apart from the table, for such ids; what object it is, is
   not worked out yet).
   When the game runs it: when a push request is answered (route_grid_slot_request_by_answer); the push stops when too
   few push.
   Name: worked out from what it does (the push steps compare it with the number of players pushing).
   Games: File 1 only.
   Versions: Japanese. */
s8 Grid_GetFewestPushers(u8 id) {
    u16 type;

    if (id < 0x20) {
        type = gRoomObjects[id].kind;
    } else {
        type = D_00395E68[0];
    }
    return gRoomObjTypes[type].fewestPushers;
}

/* The most players who may push room object id together (the same id rule as above: an id of 0x20 or more takes the
   kind in D_00395E68); the push stops when more push.
   When the game runs it: when a push request is answered (route_grid_slot_request_by_answer).
   Name: worked out from what it does (the push steps compare it with the number of players pushing).
   Games: File 1 only.
   Versions: Japanese. */
s8 Grid_GetMostPushers(u8 id) {
    u16 type;

    if (id < 0x20) {
        type = gRoomObjects[id].kind;
    } else {
        type = D_00395E68[0];
    }
    return gRoomObjTypes[type].mostPushers;
}

/* The push-sound value of room object id's kind (the same id rule as above: an id of 0x20 or more takes the kind in
   D_00395E68).
   What the player sees: each kind of box scrapes with its own sound.
   When the game runs it: as a character shoves the object (Char_PushBoxWithSound, Char_PushTogether), which hand it to
   the sound call.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
u8 Grid_GetPushSound(u8 id) {
    u16 type;

    if (id < 0x20) {
        type = gRoomObjects[id].kind;
    } else {
        type = D_00395E68[0];
    }
    return gRoomObjTypes[type].pushSound;
}

/* Where player o must stand to push room object id, and which way to face: one square (50 game units) out from the
   side o is facing, centred on that side.
   What the player sees: the character walks to the middle of the side and faces it.
   When the game runs it: as a player gets onto a lift online (Player_LiftBoardOnline); the player then walks to that
   spot.
   In: o, the player; id, the object (only its low 5 bits count). Out: o->standPos (x or z) and o->standHeading.
   Name: worked out from what it does (first given by a fan's label list; the "grid slot" is the room object).
   Games: File 1 only.
   Versions: Japanese. */
void set_stand_position_beside_grid_slot(DrawObjFull *o, u8 id) {
    RoomExtraSlot *g = &gRoomObjects[id & 0x1F];
    f32 hw, hd;

    if (g == NULL || g->used == 0) {
        return;
    }
    /* half the object's width and depth (its size is in squares of 50 game units) */
    hw = 0.5f * (50.0f * g->w);
    hd = 0.5f * (50.0f * g->h);
    /* The player's facing, rounded to the nearest quarter turn (0x4000; 0x10000 is a full turn), picks one of four
       sides as one bit. Each side sets the spot's x or z and the facing (in the same angle units). */
    switch ((1 << ((((u16)o->rot[1] + 0x2000) / 0x4000) & 3)) & 0xFF) {
    case 2: /* a quarter turn */
        o->standPos[0] = g->pos[0] - (50.0f + hw);
        o->standHeading = 0x4000;
        break;
    case 8: /* three quarter turns */
        o->standPos[0] = g->pos[0] + (50.0f + hw);
        o->standHeading = 0xC000;
        break;
    case 1: /* no turn */
        o->standPos[2] = g->pos[2] - (50.0f + hd);
        o->standHeading = 0;
        break;
    case 4: /* a half turn */
        o->standPos[2] = g->pos[2] + (50.0f + hd);
        o->standHeading = 0x8000;
        break;
    }
}
