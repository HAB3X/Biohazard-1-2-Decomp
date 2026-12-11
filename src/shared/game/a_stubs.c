/* GAME.BIN: the smallest functions of the first half: empty handlers, handlers that
   return 0 (nothing to do, not allowed, not found) and admission checks that return 1. */

#include "common.h"

/* Returns 0. */
static s32 optional_handler_zero_stub_a(void *a, void *b) {
    return 0;
}

/* Returns 0. */
static s32 optional_handler_zero_stub_b(void *a, void *b) {
    return 0;
}

/* Runs the optional handler stub chosen by y (0: a, 1: b) when x is 0; both stubs do nothing and return 0.
   match: the stubs are static and take the two pointers, so the dispatcher keeps them live and masks y in its own register. */
s32 dispatch_optional_zero_stubs(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = optional_handler_zero_stub_a(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = optional_handler_zero_stub_b(a, b);
            break;
        }
    }
    return r;
}

/* Empty function. */
void effect_family_noop(void) {
}

/* Returns 0. */
s32 func_0054E960(void) {
    return 0;
}

/* Returns 0. */
s32 func_0054E970(void) {
    return 0;
}

/* Returns 0. */
s32 func_0054E980(void) {
    return 0;
}

/* Returns 0. */
s32 actor_action_two_default_zero_stub(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558920(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558A40(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558A50(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558BE0(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558BF0(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558C00(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558C10(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558D00(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558E50(void) {
    return 0;
}

/* Returns 0. */
s32 func_00558E60(void) {
    return 0;
}

/* Returns 0. */
s32 func_00559000(void) {
    return 0;
}

/* Returns 0. */
s32 func_00559010(void) {
    return 0;
}

/* Returns 0. */
s32 actor_action_three_state20_zero_stub(void) {
    return 0;
}

/* Returns 0. */
s32 func_00564DC0(void) {
    return 0;
}

/* Empty function. */
void motion_event_callback_59fca0_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a04e0_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a0920_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a0990_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a09a0_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a09b0_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a09c0_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a09d0_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a09e0_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a09f0_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a0a00_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a0a10_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a0a20_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a0b30_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a0b40_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a0b50_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a0b60_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a0b70_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a0b80_no_op(void) {
}

/* Empty function. */
void motion_event_callback_5a0b90_no_op(void) {
}

/* Returns 0. */
s32 resource_effect_mask40_returns_zero(void) {
    return 0;
}

/* Returns 1. */
s32 resource_use_flag4_admission_returns_one(void) {
    return 1;
}

/* Returns 1. */
s32 resource_use_flag1_admission_returns_one(void) {
    return 1;
}

/* Returns 1. */
s32 resource_use_flag40_admission_returns_one(void) {
    return 1;
}

/* Empty function. */
void collision_proxy_type_ten_empty_original(void) {
}

/* Returns 0. */
s32 func_005A1250(void) {
    return 0;
}

/* Empty function. */
void func_005C0E10(void) {
}

/* Returns 1. */
s32 func_005C2370(void) {
    return 1;
}

/* Empty function. */
void func_005CD880(void) {
}

/* Empty function. */
void func_005D5A00(void) {
}

/* Empty function. */
void func_005D5A10(void) {
}

/* Empty function. */
void func_005E29D0(void) {
}

/* Empty function. */
void func_005E47F0(void) {
}

/* Returns 0. */
s32 func_005F5520(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F5530(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F55C0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F55D0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F55E0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F55F0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F5600(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F5CF0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F5D00(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F5D10(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F5D60(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F5FE0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F6040(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F60A0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F60B0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F60C0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F61B0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F7770(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F7780(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F7D60(void) {
    return 0;
}

/* Empty function. */
void func_00603FF0(void) {
}

/* Returns 0. */
s32 func_0060F1C0(void) {
    return 0;
}

/* Empty function. */
void func_0060F1D0(void) {
}

/* Empty function. */
void actor_dispatch_noop(void) {
}

/* Empty function. */
void actor_action_one_state0c_secondary_noop(void) {
}

/* Empty function. */
void actor_action_one_state19_secondary_noop(void) {
}

/* Empty function. */
void actor_action_one_state1f_secondary_noop(void) {
}

/* Empty function. */
void actor_action_one_state32_noop(void) {
}

#include "ver.h"
#include "gamedecl.h"
#include "object.h"

extern f32 D_006D58F0[][6];
s32 Player_GetHealthLevel(u8 player);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);

/* In step 2 of its action, picks phase 3 or 4: by the chance table for its health level when the table is active,
   otherwise by the motion frame (below 120: 4, 120 to 130: 3) while the pressed bit 0x20 is set, and then sends its state.
   Returns 1 when it sent the state. */
s32 choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window(DrawObjFull *o);
#ifdef NON_MATCHING   /* 1 word more than the original (93 vs 94): the original keeps the return-0 value out of the branch delay slot (a nop there) and ends the table and frame-window branches in one shared return 0 */
s32 choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window(DrawObjFull *o) {
    s32 level;

    if (o->act[2] != 2) {
        return 0;
    }
    if (o->isNpc != 0) {
        if (o->unkBA0 & 1) {
            level = 4;
        } else if (o->unkBA0 & 2) {
            level = 5;
        } else {
            level = Player_GetHealthLevel(o->kind);
        }
        if ((f32)(func_001ADEF0(1) % 100) < D_006D58F0[(u8)o->unkB99][level]) {
            o->act[2] = 3;
        } else {
            o->act[2] = 4;
        }
    } else if (o->unk1E4 < 130.0f) {
        if (o->ctrl.pressed & 0x20) {
            if (o->unk1E4 >= 120.0f && o->unk1E4 < 130.0f) {
                o->act[2] = 3;
                serialize_actor_state_message_candidate(o, 1);
                return 1;
            }
            o->act[2] = 4;
            serialize_actor_state_message_candidate(o, 1);
            return 1;
        }
    }
    return 0;
}
#endif
