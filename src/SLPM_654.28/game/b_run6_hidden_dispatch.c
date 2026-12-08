/* GAME.BIN (File 1 only): table dispatchers and the phase bodies glued behind them */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[0xB98 - 0xB];
    u8 slot;
} SlotStepView;

extern u8 D_0071A075[];
extern void (*jtbl_006E4A10[])(Thing *);
extern void (*jtbl_006E51E8[])(Thing *);
extern void (*jtbl_006E5600[])(Thing *);
extern void (*jtbl_006E5620[])(Thing *);
extern void (*D_0023AD60[2])(Thing *);

void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679370(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void func_006050D0(Thing *t);
s8 func_00679430(Thing *t);

/* Runs the handler for the actor's current substate. */
void func_00664D70(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
}

/* Runs a handler picked by a byte of the actor and then the handler for its current substate. */
void func_00664D90(Thing *t) {
    D_0023AD60[FIELD(t, s8, 0xD58)](t);
    jtbl_006E4A10[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_00665810(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_00665830(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_00665850(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
}

/* Runs the handler for the actor's current phase. */
void func_00665870(Thing *t) {
    jtbl_006E51E8[t->act[2]](t);
}

/* Moves to the next phase, picks a motion unless the actor is in its resting state, and starts it. */
void func_00665890(Thing *t) {
    t->act[2]++;
    if (FIELD(t, u8, 0xBE8) != 1 || (FIELD(t, u8, 0xBE9) != 0 && FIELD(t, u8, 0xBE9) != 6)) {
        FIELD(t, s8, 0xC38) = func_00679430(t);
    }
    func_00678E60(t, FIELD(t, u8, 0xC38), 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Sets the actor's flags, clears its slot's bit and runs the handler for its current step. */
void func_0066F170(Thing *t) {
    SlotStepView *v = (SlotStepView *)t;

    FIELD(t, s16, 0x54A) = 4;
    t->unkC94 |= 0x201;
    t->unk32 = 0xFF;
    t->unkC94 |= 8;
    D_0071A075[v->slot * 0x60] &= 0xF7;
    jtbl_006E5600[v->step](t);
}

/* Moves to the next phase, sets a countdown and starts motion 0x32. */
void func_0066F1E0(Thing *t) {
    t->act[2]++;
    t->unkE = 0x14;
    func_006050D0(t);
    if (t->act[3] != 0) {
        func_00678E60(t, 0x32, 0);
    } else {
        func_00679370(t, 0x32, 0);
    }
}

/* Sets the actor's flags, clears its slot's bit and runs the handler for its current step. */
void dispatch_motion_33_hidden_relocation(Thing *t) {
    SlotStepView *v = (SlotStepView *)t;

    FIELD(t, s16, 0x54A) = 4;
    t->unkC94 |= 0x201;
    t->unk32 = 0xFF;
    t->unkC94 |= 8;
    D_0071A075[v->slot * 0x60] &= 0xF7;
    jtbl_006E5620[v->step](t);
}

/* Moves to the next phase, sets a countdown and starts motion 0x33. */
void func_0066F4A0(Thing *t) {
    t->act[2]++;
    t->unkE = 0x14;
    func_006050D0(t);
    if (t->act[3] != 0) {
        func_00678E60(t, 0x33, 0);
    } else {
        func_00679370(t, 0x33, 0);
    }
}
