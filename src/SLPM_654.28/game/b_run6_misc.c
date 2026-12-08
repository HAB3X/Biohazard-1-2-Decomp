/* GAME.BIN: roster actor start step that publishes its target */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern void (*D_0023B288[2])(Thing *);
extern Thing *D_0023BFF4;
void func_006C4410(void);
void PlayerFlag_Put(s32 id, s32 on, u8 player);

/* Copies the target's position into the actor and runs the handler for its substate; calls the exit step when it
   has no target. */
void func_006C1530(Thing *t) {
    if ((D_0023BFF4 = FIELD(t, Thing *, 0x24)) == NULL) {
        func_006C4410();
        return;
    }
    if (t->unkD68 == 0) {
        FIELD(t, Vec3, 0xC44) = FIELD(D_0023BFF4, Vec3, 0x38);
    }
    D_0023B288[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}
