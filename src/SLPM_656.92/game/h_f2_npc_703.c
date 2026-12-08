/* GAME.BIN (File 2 only): the states of another non-player character kind that clear the transition bytes. The
   clearing helper is local to this unit. */

#include "common.h"
#include "actorf2.h"

void func_00703A60(void);

extern s32 D_0048FE74[];

/* Clears the actor's transition bytes and counts one more transition. */
static void func_00703840(ActorF2 *a) {
    a->unkFEC = 0;
    a->unk1168++;
    a->unkFEE = 0;
    a->unkFEF = 0;
}

/* Raises flag 0x4000, resets the step and shows the actor when flag 0x8000000 is clear, and runs the two follow-up
   steps when bit 0x400 of the global flags is set. */
void func_00703860(ActorF2 *a) {
    a->unkBB8 |= 0x4000;
    ActorF2_EnterState(a, 0);
    if (D_0048FE74[0] & 0x400) {
        func_00703840(a);
        func_00703A60();
    }
}

/* Sets the actor up for the pose 0x65B in state 8 and runs the two follow-up steps. */
void func_007038F0(ActorF2 *a) {
    a->unkBB8 |= 0x4000;
    /* match: the member is read unsigned here */
    a->unk546 = (u16)a->unk546 & 0xFFFE;
    a->unkBB8 |= 0x10000000;
    a->unk32 = 0xFF;
    a->unkFF0 = 0x65B;
    a->unkFF2 = 0;
    a->unk1167 = 1;
    a->unkFE8 = 1;
    a->unkFD3 = 0xFF;
    ActorF2_EnterState(a, 8);
    a->unk540 = 2;
    func_00703840(a);
    func_00703A60();
}
