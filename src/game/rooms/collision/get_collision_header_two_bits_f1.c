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
   door. In: header, the triangle's info word (its packed description: the kind in the lowest bits, the
   flags above). Out: the state, from D_00470928 (the doors' lock states: two bits, a number 0 to 3, for each door),
   when flag 0x4000 marks the triangle as a door's and the current room has that door (D_00472FB0, the room's lock
   groups by door, above 0); the door's number is in bits 24 to 27 of the info word (the top byte's low four bits); else
   0.
   When the game runs it: when an enemy chasing a character works out where to head (Enemy_UpdateChaseGoal) and its
   way meets a wall, to tell a locked door from a plain one.
   Name: worked out from what it does (first given by a fan's label list; "header" is the triangle's info word).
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
