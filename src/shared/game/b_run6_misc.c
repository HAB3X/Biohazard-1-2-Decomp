/* GAME.BIN: small room and roster tests */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern s16 D_0070951C[];
extern s16 D_0070958E[];

/* 2 when the thing stands in the second room and its distance (0x1E4) is between 110 and 240, 1 elsewhere in the
   first room or beyond those bounds in the second, else 0. */
s32 func_006D4410(Thing *t) {
    u16 room = FIELD(t, u16, 0x1F2);
    f32 x;

    if (D_0070951C[0] == room) {
        return 1;
    }
    if (D_0070958E[0] == room) {
        x = FIELD(t, f32, 0x1E4);
        if (x >= 110.0f && x <= 240.0f) {
            return 2;
        }
        return 1;
    }
    return 0;
}
