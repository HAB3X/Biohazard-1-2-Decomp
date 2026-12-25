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

/* A kind of room object (one row of gRoomObjTypes, 8 bytes). Only the bytes this file reads have names (worked out
   from the push steps that use them). */
typedef struct {
    s8 b0;
    s8 mostStanding;    /* 0x1: how many players may stand on it at once (Grid_EntryHalfHeight) */
    s8 fewestPushers;   /* 0x2: the push stops when fewer players than this push together */
    s8 b3;
    s8 mostPushers;     /* 0x4: the push stops when more players than this push together */
    u8 pushSound;       /* 0x5: the sound number the push plays */
    u8 pad[2];
} GridType;

extern RoomExtraSlot gRoomObjects[32];
extern GridType gRoomObjTypes[];

/* The fewest players who must push room object id together for it to move. An id of 0x20 or more is no object of the
   table: then the kind in D_00395E68 is used. Runs while players push; the push stops when too few push.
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

/* The most players who may push room object id together (the same id rule as above); the push stops when more push.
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

/* The sound number room object id's push plays (the same id rule as above); the push steps pass it to the sound call.
   Name: worked out from what it does (the push steps pass it to the sound call).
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
   side o is facing, centred on that side. Runs when a player starts a push; the player then walks to that spot.
   In: o, the player; id, the object (only its low 5 bits count). Out: o->standPos (x or z) and o->standHeading.
   Name: from a community label (not checked against the game).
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
