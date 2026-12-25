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
   door. In: flags, the triangle's info word. Out: the state, two bits per door in D_00475078, when flag
   0x4000 marks the triangle as a door's and the current room has a door with the number in bits 24 to 27; else 0.
   Name: from a community label (not checked against the game).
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
