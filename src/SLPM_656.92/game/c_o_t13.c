#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

void func_005A36D0(Thing *t);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void func_005E9140(Thing *t);
s32 func_0065AC00(void);
extern u8 D_003614F0[][0x78];

/* Runs a step for the actor in action 1, substate 0xBA or action 4, substate 9. */
void func_005A39E0(Thing *t) {
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0xBA:
            func_005A36D0(t);
            break;
        }
        break;
    case 4:
        switch (t->act[1]) {
        case 9:
            func_005A36D0(t);
            break;
        }
        break;
    }
}

/* Saves the actor's action and moves it to action 1, substate 0 or 3, by whether its room owner is this player. */
void func_005E8E70(Thing *t) {
    FIELD(t, u8, 0xBFC) = t->act[0];
    FIELD(t, u8, 0xBFD) = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
        t->act[0] = 1;
        t->act[1] = 0;
        func_005E9140(t);
    } else {
        t->act[0] = 1;
        t->act[1] = 3;
        func_005E9140(t);
        FIELD(t, u8, 0xC54) = 1;
    }
}

/* Moves the actor to action 1, substate 0xD when it is far from a fixed x, otherwise to substate 0 when its check
   passes. */
void func_00658BA0(Thing *t) {
    if ((f32)0x2CE0 - t->pos[0] > 50.0f) {
        t->act[0] = 1;
        t->act[1] = 0xD;
    } else {
        if ((s8)func_0065AC00() == 0) {
            t->act[0] = 1;
            t->act[1] = 0;
        }
    }
}

/* Clears flag 1 on the persistent descriptor with the given ids; returns 1 if found. */
s32 func_00663960(s32 a, s32 b) {
    u8 i;

    for (i = 0; i < 0x40; i++) {
        if (a == *(u16 *)(D_003614F0[i] + 4) && b == D_003614F0[i][3]) {
            D_003614F0[i][7] &= 0xFE;
            return 1;
        }
    }
    return 0;
}
