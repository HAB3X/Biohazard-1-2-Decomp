// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 ONLY | game > scripts > script_op_set_resource_flag10_f1.c */
/* GAME.BIN, File 1: the room script op that gives a room object flag 0x10. */

#include "common.h"
#include "options.h"
#include "item.h"
#include "object.h"
#include "gamedecl.h"
#include "thing.h"
#include "room_objects.h"
#include "game_scripts_f1_decls.h"

/* Room script instruction 0xC5 (197): the room object the script names (its script number, 0 to 31) gets flag 0x10: no
   one can push it from then on (Grid_IsPushAllowed). Returns 0 (the script goes on). Runs from a room's script.
   Name: from a fan's label list. */
s32 script_op_set_resource_flag10(u8 *args) {
    u8 id = args[0];
    s16 i;
    RoomExtraSlot *s;

    if (id < 0 || id >= 0x20) {
        return 0;
    }
    for (i = 0, s = gRoomObjects; i < 32; i++, s++) {
        if (s->used != 0 && s->id == id) {
            s->flags |= 0x10;
            break;
        }
    }
    return 0;
}
