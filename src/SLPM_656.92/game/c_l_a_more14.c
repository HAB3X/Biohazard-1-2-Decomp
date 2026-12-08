#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"

static void func_005B9B60(Thing *t);
static void variant_e_transition_field_reads(Thing *t);
static void func_006F70A0(Thing *t);

/* Reads the actor's phase byte when it has a target and is in action 1 (no effect on the game). */
static void func_005B9B60(Thing *t) {
    if (FIELD(t, s32, 0x24) != 0) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}

/* Reads the actor's phase byte when it has a target and is in action 1 (no effect on the game). */
static void variant_e_transition_field_reads(Thing *t) {
    if (FIELD(t, s32, 0x24) != 0) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}

/* Reads the actor's phase byte when it has a target and is in action 1 (no effect on the game). */
static void func_006F70A0(Thing *t) {
    if (FIELD(t, s32, 0x24) != 0) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}

s16 func_00603480(s32 a, u8 b);

extern u8 D_0024B1D0;

/* Sets the actor's timer from its action: the preset wait in action 1 step 0, or a random two to ten seconds scaled by
   the frame rate in step 8. */
void func_005B9B90(Thing *t) {
    u8 phase;

    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        phase = t->act[1];
        switch (phase) {
        case 0:
            t->unkE = func_00603480(1, phase);
            break;
        case 8:
            t->unkE = ((func_001ADEF0(1) & 0xFFFF) % 9 + 2) * 0x3C / D_0024B1D0;
            break;
        }
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    }
    func_005B9B60(t);
}

/* The same timer set-up for the other actor kind. */
void func_006F70D0(Thing *t) {
    u8 phase;

    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        phase = t->act[1];
        switch (phase) {
        case 0:
            t->unkE = func_00603480(1, phase);
            break;
        case 8:
            t->unkE = ((func_001ADEF0(1) & 0xFFFF) % 9 + 2) * 0x3C / D_0024B1D0;
            break;
        }
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    }
    func_006F70A0(t);
}
