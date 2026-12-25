// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > rooms > objects > grid_find_by_id_f2.c */
/* GAME.BIN, File 2: finding a room object by its number.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "actor_f2.h"

extern RoomObjRec gRoomObjects[16];

/* Finds the room object with number id among the 16; returns it, or NULL (none) when no object has that number or
   id is below 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
RoomObjRec *Grid_FindById(s8 id) {
    RoomObjRec *s;
    s32 i;

    if (id < 0) {
        return NULL;
    }
    for (s = gRoomObjects, i = 0; i < 16; i++, s++) {
        if (s->unk2 == id) {
            return s;
        }
    }
    return NULL;
}
