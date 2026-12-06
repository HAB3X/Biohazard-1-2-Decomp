/* GAME.BIN (File 1 only): small functions of the actors (sixth pass) */

#include "common.h"
#include "thing.h"
#include "object.h"

extern DrawObjFull D_00476DD0[];
extern void *D_0023BFAC;

s32 test_actor_action_code_byte54f_is_21_through_24(DrawObjFull *o);

s32 func_0069ABF0(Thing *t) {
    s16 i;
    DrawObjFull *o;

    for (i = 0; i < 4; i++) {
        o = &D_00476DD0[i];
        if (test_actor_action_code_byte54f_is_21_through_24(o) != 0) {
            FIELD(t, s8, 0xC26) = i;
            D_0023BFAC = o;
            FIELD(t, void *, 0x24) = o;
            return 1;
        }
    }
    return 0;
}
