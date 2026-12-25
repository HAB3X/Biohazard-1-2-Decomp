// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > rooms > objects > clear_room_grid_and_counters.c */
/* GAME.BIN: empties the room object grid when a game starts.

   Room objects are things in a room that sit on a grid of 50-unit squares and can be pushed from square to square
   (the rest of this folder).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
extern u8 gRoomGrid[0x930];
extern s8 gRoomObjectsActive;

/* Empties the room object grid and sets its two counters to 0: no grid is active, no object is placed. The game
   setup runs it before a scenario starts.
   Games: Both games.
   Versions: Japanese. */
void clear_room_grid_and_counters(void) {
    memset(gRoomGrid, 0, sizeof(gRoomGrid));
    gRoomObjectsActive = 0;
    gRoomObjectsPlaced = 0;
}
