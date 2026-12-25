// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 ONLY | game > scripts > script_op_set_resource_flag10_f1.c */
/* GAME.BIN, File 1: the room script op that gives a room object flag 0x10.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "item.h"
#include "object.h"
#include "gamedecl.h"
#include "thing.h"
#include "roomslot.h"
#include "game_scripts_f1_decls.h"

/* Room script instruction 0xC5 (197): the room object the script names (its script number, 0 to 31) gets flag 0x10
   (what that flag does to the object is not known yet). Returns 0 (the script goes on). Runs from a room's script.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_set_resource_flag10(u8 *args) {
    u8 id = args[0];
    s16 i;
    RoomExtraSlot *s;

    if (id < 0 || id >= 0x20) {
        return 0;
    }
    for (i = 0, s = gRoomObjects; i < 32; i++, s++) {
        if (s->used != 0 && s->unk2[0] == id) {
            s->flags |= 0x10;
            break;
        }
    }
    return 0;
}
