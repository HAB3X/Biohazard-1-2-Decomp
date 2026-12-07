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

s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
extern u8 D_0023BF7C;
u16 func_001ADEF0(s32 n);
extern u8 func_00341EB0[];
extern u8 D_0036397C[];
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
void initialize_fixed_room_work_positions_then_scroll_z_and_periodically_wrap(Obj250L *e);
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 p);
void randomize_actor_family_secondary_variant_for_selected_states_candidate(Thing *t);
s32 actor_action_one_primary_state1a_phase_gated_transition(DrawObjFull *o);
void allocate_eight_moving_work_variants_only_in_scenario1_room17(u8 variant);
void func_0057D780(Thing *t);

s32 actor_action_one_primary_state1a_phase_gated_transition(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0x15:
        if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
            return 1;
        }
    case 0x20:
    case 0x21:
        if (FIELD(o, u32, 0xF88) & 0x20) {
            o->act[0] = 1;
            o->act[1] = 0x1B;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    default:
        return 0;
    }
}

void allocate_eight_moving_work_variants_only_in_scenario1_room17(u8 variant) {
    s32 i;
    Obj250L *e;

    if (D_00306590.unk1A == 1 && D_00306590.unk1C == 0x17 && D_0023BDC0 >= 8) {
        for (i = 0; i < 8; i++) {
            e = func_00620280(NULL, 1, 0);
            if (e == NULL) {
                break;
            }
            e->unk0 = 1;
            e->unk4 = i;
            e->unk30 = i;
            FIELD(e, u8, 0x1FE) = variant;
            e->update = initialize_fixed_room_work_positions_then_scroll_z_and_periodically_wrap;
            e->draw = func_00341EB0;
            e->unk1F4 = D_0036397C;
        }
    }
}

void func_0057D780(Thing *t) {
    t->unkE = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = (func_001ADEF0(1) & 1) + 1;
            break;
        case 1:
            t->unkE = (func_001ADEF0(1) % 0x12C + 0x12C) / D_0023BF7C;
            break;
        case 4:
            t->unkE = (func_001ADEF0(1) % 0xB4 + 0x78) / D_0023BF7C;
            break;
        case 2:
        case 5:
            t->unkE = (func_001ADEF0(1) % 0x78 + 0x3C) / D_0023BF7C;
            break;
        }
        break;
    case 4:
        if (t->act[1] == 0 || t->act[1] == 3 || t->act[1] == 6) {
            if (FIELD(t, s16, 0x540) > 0) {
                t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, FIELD(t, u8, 0xC47));
            } else {
                t->unkE = -1;
            }
        }
        break;
    }
    randomize_actor_family_secondary_variant_for_selected_states_candidate(t);
}
