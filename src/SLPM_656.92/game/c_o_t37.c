#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

extern u8 D_00476DD0[];

/* Resets the actor's action when its scenario differs from the one of its player and it is not flagged. */
s32 func_006F98C0(Thing *t) {
    u8 *o = D_00476DD0 + (FIELD(t, u8, 0x103E) - 1) * 0x1100;

    if (t->scenario != *(u16 *)(o + 0x1E2)) {
        if (!(FIELD(t, u32, 0xBB8) & 0x8000000)) {
            if (FIELD(t, u8, 0xFD3) != 0) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                FIELD(t, u8, 0xFD4) = 0;
            }
            (*(u8 *)((s32)t + 0xFD3)) = 0;
            t->visible = 1;
        }
        (*(u8 *)((s32)t + 0x103E)) = 0;
    }
    return 1;
}
