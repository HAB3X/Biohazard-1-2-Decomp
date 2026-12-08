#include "common.h"
#include "thing.h"

typedef struct {
    u8 pad[0xBB0];
    u8 slot;            /* 0xBB0: the roster slot */
} SlotView;

extern void (*jtbl_249DE8[2])(Thing *t);
extern void (*jtbl_00726D30[])(Thing *t);
extern void (*jtbl_0074C8B8[])(Thing *t);
extern void (*jtbl_24A408[2])(Thing *t);
extern void (*jtbl_00726B58[])(Thing *t);
extern void (*jtbl_0073E0A0[])(Thing *t);
extern void (*jtbl_007502E0[])(Thing *t);
extern void (*jtbl_007501B0[])(Thing *t);
extern void (*jtbl_0073C660[])(Thing *t);
extern u8 D_0071A075[];

/* Sets the actor's control value to 15 and two flags, clears its target and runs the handler for its current
   phase. */
void func_00684350(Thing *t) {
    FIELD(t, s16, 0x546) = 0xF;
    t->unk32 = 0xFF;
    FIELD(t, u32, 0xCB0) |= 0x201;
    jtbl_249DE8[t->act[2]](t);
}

/* Sets the actor's control value to 15 and two flags, clears its target and runs the handler for its current
   phase. */
void func_00683840(Thing *t) {
    FIELD(t, s16, 0x546) = 0xF;
    t->unk32 = 0xFF;
    FIELD(t, u32, 0xCB0) |= 0x201;
    jtbl_00726D30[t->act[2]](t);
}

/* Sets the actor's control value to 15 and two flags, clears its target and runs the handler for its current
   substate. */
void func_006D3870(Thing *t) {
    FIELD(t, s16, 0x546) = 0xF;
    t->unk32 = 0xFF;
    FIELD(t, u32, 0xCB0) |= 0x201;
    jtbl_0074C8B8[t->act[1]](t);
}

/* Sets two actor flags, clears its target and runs the handler for its current substate. */
void func_006F6510(Thing *t) {
    t->unk54A |= 4;
    t->unk32 = 0xFF;
    FIELD(t, u32, 0xCB0) |= 0x201;
    jtbl_24A408[t->act[1]](t);
}

/* Sets the actor's control value to 13, clears a flag and runs the handler for its current phase. */
void func_0067B130(Thing *t) {
    FIELD(t, s16, 0x546) = 0xD;
    t->unkC82 = 1;
    FIELD(t, u32, 0xCB0) &= ~0x2000;
    jtbl_00726B58[t->act[2]](t);
}

/* Clears the actor's target when its health is gone and runs the handler for its current substate. */
void func_006AEBE0(Thing *t) {
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    if (t->act[2] == 0) {
        t->unkBA3 = 0;
    }
    jtbl_0073E0A0[t->act[1]](t);
}

/* Sets the actor's control value to 23 and its flags, clears its target and runs the handler for its current
   action. */
void func_00709610(Thing *t) {
    FIELD(t, s16, 0x546) = 0x17;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    FIELD(t, u32, 0xCB0) |= 0x309;
    jtbl_007502E0[t->act[0]](t);
}

/* Flags the actor's slot, clears a field and runs the handler for its current substate. */
void func_00707EC0(Thing *t) {
    SlotView *v = (SlotView *)t;

    D_0071A075[v->slot * 0x60] |= 0x10;
    t->unkC2C = 0;
    jtbl_007501B0[t->act[1]](t);
}
