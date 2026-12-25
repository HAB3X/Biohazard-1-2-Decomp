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

/* Empties the room object grid (gRoomGrid: the room's grid of 50-unit squares the objects stand on, with the squares
   the room itself blocks) and sets its two counters to 0: no grid is active, no object is placed.
   What the player sees: nothing; the next room starts with no boxes left over.
   When the game runs it: when a game starts and every part is cleared (Game_ClearAllSubsystems), and as a room is
   left (Room_ClearForLeaving).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void clear_room_grid_and_counters(void) {
    memset(gRoomGrid, 0, sizeof(gRoomGrid));
    gRoomObjectsActive = 0;
    gRoomObjectsPlaced = 0;
}
