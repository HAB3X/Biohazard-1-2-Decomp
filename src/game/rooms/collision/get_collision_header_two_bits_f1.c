/* FILE 1 ONLY | game > rooms > collision > get_collision_header_two_bits_f1.c */
/* GAME.BIN, File 1: the lock state of a door a wall triangle belongs to (File 2's copy is in collision_f2.c).

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "game_rooms_collision_f1_decls.h"

/* The lock state (0 to 3) of the door a wall triangle belongs to; enemies use it when they run into a
   door. In: header, the triangle's info word. Out: the state, two bits per door in D_00470928, when flag
   0x4000 marks the triangle as a door's and the current room has a door with the number in bits 24 to 27; else 0.
   Name: from a community label (not checked against the game).
   Games: File 1 only.
   Versions: Japanese. */
s32 get_collision_header_two_bits(u32 header) {
    /* a door's triangle: its door number */
    if (header & 0x4000) {
        header = ((header >> 16) & 0xF00) >> 8;
        if (D_00472FB0[gOptions.room][header] > 0) {
            return (D_00470928[0] >> (header * 2)) & 3;
        }
    }
    return 0;
}
