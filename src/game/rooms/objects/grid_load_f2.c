// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > rooms > objects > grid_load_f2.c */
/* GAME.BIN, File 2: loading a room's object grid, and giving its room objects their walls (File 1's copies are in
   objects.c). */
#include "common.h"
#include "options.h"
#include "item.h"
#include "object.h"
#include "gamedecl.h"
#include "collection_f2.h"
#include "game_rooms_objects_types.h"
#include "game_rooms_objects_f2_decls.h"
#include "room_objects.h"
extern u8 gRoomObjectsActive;
extern RoomExtra gRoomGrid;
void Grid_AddCollision(RoomExtraSlot *s);

/* Loads the room's object grid from room data d when the room is entered: its corner, size, the squares the room itself
   blocks, and its eight marked squares (each: on, its column and row from the data's bits 16 to 22 and 24 to 30, and
   the object standing there, -1 none yet). Only when one of the scenario's room objects is in this room; then it marks
   the grid active. When the scenario has any at all, it also brings who stands on what and the marked squares up to
   date.
   When the game runs it: as a room is entered and its data is read (the original's room loading code calls it). */
void Grid_LoadGrid(RoomExtraDef *d) {
    s32 i;
    RoomExtraSlot *s;
    s32 j;
    u16 room;

    if (gRoomObjectCount != 0) {
        room = gOptions.room;
        for (s = gRoomObjects, i = 0; i < 16; i++, s++) {
            if (s->used != 0 && s->room == room) {
                *(Vec3 *)gRoomGrid.pos = *(Vec3 *)d->pos;
                gRoomGrid.width = d->unkC;
                gRoomGrid.depth = d->unk10;
                memcpy(gRoomGrid.a, d->a, sizeof(d->a));
                memcpy(gRoomGrid.b, d->b, sizeof(d->b));
                for (j = 0; j < 8; j++) {
                    if (d->flags[j] & 1) {
                        gRoomGrid.e[j].on = 1;
                        gRoomGrid.e[j].x = (d->flags[j] >> 16) & 0x7F;
                        gRoomGrid.e[j].y = (d->flags[j] >> 24) & 0x7F;
                    }
                    gRoomGrid.e[j].object = -1;
                }
                gRoomObjectsActive = 1;
                break;
            }
        }
        Grid_BuildBlockedGrid();
    }
}

/* Gives every room object of the current room its walls (Grid_AddCollision), after func_005E8600 empties the old
   object walls. */
void Grid_AddAllCollision(void) {
    s32 i;
    RoomExtraSlot *s;

    func_005E8600();
    for (s = gRoomObjects, i = 0; i < 16; i++, s++) {
        if (s->used != 0 && (s->flags & 1) && s->room == gOptions.room) {
            Grid_AddCollision(s);
        }
    }
}
