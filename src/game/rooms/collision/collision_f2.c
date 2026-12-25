/* FILE 2 ONLY | game > rooms > collision > collision_f2.c */
/* GAME.BIN, File 2: the lock state of a door a wall triangle belongs to (File 1's copy is in
   get_collision_header_two_bits_f1.c).

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamecond.h"
#include "gamedecl.h"
#include "options.h"
#include "game_rooms_collision_f2_decls.h"

/* The lock state (0 to 3) of the door a wall triangle belongs to; enemies use it when they run into a
   door. In: flags, the triangle's info word (its packed description: the kind in the lowest bits, the
   flags above). Out: the state, from D_00475078 (the doors' lock states: two bits, a number 0 to 3, for each door),
   when flag 0x4000 marks the triangle as a door's and the current room has that door (D_477700, the room's lock groups
   by door, above 0); the door's number is in bits 24 to 27 of the info word (the top byte's low four bits); else 0.
   When the game runs it: when an enemy chasing a character works out where to head (Enemy_UpdateChaseGoal) and its
   way meets a wall, to tell a locked door from a plain one.
   Name: worked out from what it does (first given by a fan's label list; "header" is the triangle's info word).
   Games: File 2 only.
   Versions: Japanese. */
s32 get_collision_header_two_bits(u32 flags) {
    /* a door's triangle: its door number */
    if (flags & 0x4000) {
        u32 n = ((flags >> 16) & 0xF00) >> 8;

        if (D_477700[gOptions.room][n] > 0) {
            return (D_00475078[0] >> (n * 2)) & 3;
        }
    }
    return 0;
}
