#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

extern u8 D_00750EE0[];
extern u8 D_00750F10[];
extern u8 D_00750F30[];
extern u8 D_00750F50[];
void func_005AAE20(u8 *p);
extern u8 D_24B1D0;
void func_00551560(Thing *t);
void func_005511F0(Thing *t);

/* By the room, sets up its light table and runs the actor's next step. */
void func_007136C0(Thing *t) {
    switch ((*(u16 *)0x3137BC)) {
    case 0x19:
        func_005AAE20(D_00750EE0);
        break;
    case 0x1D:
        func_005AAE20(D_00750F10);
        break;
    case 0x1F:
        func_005AAE20(D_00750F30);
        break;
    case 0x20:
        func_005AAE20(D_00750F50);
        break;
    }
    func_005436F0(t);
}

/* Hides or shows the actor by its health and runs its step; moves it to action 3 when its health is gone. */
void func_00551050(Thing *t) {
    if ((*(s16 *)((s32)t + 0x540)) <= 0) {
        t->unk32 = 0xFF;
    } else {
        t->unk32 = 0;
        func_00551560(t);
        if (t->parts[75]) {
            func_005511F0(t);
        }
        if (t->hp <= 0) {
            t->act[0] = 3;
            t->act[1] = 0;
            FIELD(t, s16, 0x10) = 0x2D / D_24B1D0;
            FIELD(t, u8, 0xC54) = 2;
        }
    }
}
