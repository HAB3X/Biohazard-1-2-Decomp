#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
extern void (*D_00726A60[])(Thing *);
extern void (*D_00726AB0[])(Thing *);
extern void (*D_00726AF0[])(Thing *);

void func_00679440(Thing *t) {
    Thing *tg = (Thing *)t->target;

    FIELD(t, u16, 0x546) = 0x2C;
    FIELD(t, u32, 0xCB0) |= 0x2000;
    if (FIELD(tg, u8, 0x54B) != 0xB0 && t->act[2] > 1 && t->act[2] < 6) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        (*(u32 *)((s32)t + 0xCB0)) &= ~0x2000;
    } else {
        D_00726A60[t->act[2]](t);
    }
}

void func_00679D20(Thing *t) {
    Thing *tg = (Thing *)t->target;

    FIELD(t, u16, 0x546) = 0x2C;
    FIELD(t, u32, 0xCB0) |= 0x2000;
    if (FIELD(tg, u8, 0x54B) != 0xB0 && t->act[2] > 1 && t->act[2] < 6) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        (*(u32 *)((s32)t + 0xCB0)) &= ~0x2000;
    } else {
        D_00726AB0[t->act[2]](t);
    }
}

void func_0067A710(Thing *t) {
    Thing *tg = (Thing *)t->target;

    FIELD(t, u16, 0x546) = 0x2C;
    FIELD(t, u32, 0xCB0) |= 0x2000;
    if (FIELD(tg, u8, 0x54B) != 0xB0 && t->act[2] > 1 && t->act[2] < 5) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x1C);
        (*(u32 *)((s32)t + 0xCB0)) &= ~0x2000;
    } else {
        D_00726AF0[t->act[2]](t);
    }
}
