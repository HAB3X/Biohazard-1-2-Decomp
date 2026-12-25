/* FILE 1 ONLY | game > rooms > objects > grid_reset_request_f1.c */
/* GAME.BIN (File 1 only): Grid_ResetRequest, which ends a push on a room object (a box, a cabinet).

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "game_rooms_objects_f1_decls.h"

extern RoomExtraSlot gRoomObjects[32];

void Grid_UpdatePos(RoomExtraSlot *s);

/* Ends any push on room object id: it forgets the push and its direction, moves its model to where it now stands
   when it is in the player's room, and rebuilds the room's walls so characters bump into it there. Runs when the
   player pushing it is taken out of play (Player_BecomeZombie).
   Name: from a community label (not checked against the game).
   Games: File 1 only.
   Versions: Japanese. */
void Grid_ResetRequest(u8 id) {
    RoomExtraSlot *g = &gRoomObjects[id];

    if (g->used != 0) {
        /* forget the push: flag 2 (being moved), its length in frames and both directions */
        g->flags &= ~2;
        g->push = 0;
        g->move = 0;
        g->helperSide = 0;
        /* flag 1: placed; only an object in the player's room has a model to move */
        if ((g->flags & 1) && g->room == gOptions.room) {
            Grid_UpdatePos(g);
        }
        Grid_AddAllCollision();
    }
}
