#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"

u16 func_001ADEF0(s32 n);
s32 is_idle(void);
extern void (*D_0074FDB0[])(DrawObjFull *o);
extern void (*D_00750B30[])(DrawObjFull *o);
extern void (*D_007510B0[])(DrawObjFull *o);
extern void (*D_0074FDA0[])(DrawObjFull *o);
extern void (*D_00750AF0[])(DrawObjFull *o);
extern void (*D_00751090[])(DrawObjFull *o);
void func_006FD2F0(DrawObjFull *o);
void func_00710E20(DrawObjFull *o);
void func_00714760(DrawObjFull *o);
void randomize_actor_6d_phase_b_for_state_one_two_candidate_0069F560(DrawObjFull *o);

void func_006FD2F0(DrawObjFull *o) {
    if (is_idle() == 1 && FIELD(o, u8, 0x100) != 0) {
        D_0074FDB0[o->type](o);
    } else {
        D_0074FDA0[o->type](o);
    }
}

void func_00710E20(DrawObjFull *o) {
    if (is_idle() == 1 && FIELD(o, u8, 0x100) != 0) {
        D_00750B30[o->type](o);
    } else {
        D_00750AF0[o->type](o);
    }
}

void func_00714760(DrawObjFull *o) {
    if (is_idle() == 1 && FIELD(o, u8, 0x100) != 0) {
        D_007510B0[o->type](o);
    } else {
        D_00751090[o->type](o);
    }
}

void randomize_actor_6d_phase_b_for_state_one_two_candidate_0069F560(DrawObjFull *o) {
    if (o->act[0] == 1) {
        /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
        switch (o->act[1]) {
        case 2:
            o->act[3] = (u16)func_001ADEF0(1) & 1;
            break;
        }
    }
}
