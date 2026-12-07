/* GAME.BIN (File 1 only): the player search of a script actor (run 11) */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

extern DrawObjFull D_00476DD0[];
extern DrawObjFull *D_0023BFAC;
extern u32 D_00306500[];

s32 test_actor_action_code_byte54f_is_21_through_24(DrawObjFull *o);

/* Looks for a player that is not in action 21 to 24 and stands in the box x 1000 to 1200, z 5700 to 7800; binds the first one
   found as the actor's target and returns 1, else returns whether bit 5 of D_00306500 is set. */
s32 func_0069A7B0(Thing *t) {
    s16 i;
    DrawObjFull *o;

    for (i = 0; i < 4; i++) {
        o = &D_00476DD0[i];
        if (test_actor_action_code_byte54f_is_21_through_24(o) == 0 && !(FIELD(o, f32, 0x40) < (f32)0x1644) && FIELD(o, f32, 0x40) <= (f32)0x1E78 &&
            !(FIELD(o, f32, 0x38) <= 1000.0f) && FIELD(o, f32, 0x38) < 1200.0f) {
            FIELD(t, s8, 0xC26) = i;
            D_0023BFAC = o;
            FIELD(t, DrawObjFull *, 0x24) = o;
            return 1;
        }
    }
    return (D_00306500[0] & 0x20) != 0;
}
