/* GAME.BIN: the smallest functions of the first half: empty handlers, handlers that
   return 0 (nothing to do, not allowed, not found) and admission checks that return 1. */

#include "common.h"

static s32 optional_handler_zero_stub_a(void *a, void *b) {
    return 0;
}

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

void effect_family_noop(void) {
}

s32 func_0054E960(void) {
    return 0;
}

s32 func_0054E970(void) {
    return 0;
}

s32 func_0054E980(void) {
    return 0;
}

s32 actor_action_two_default_zero_stub(void) {
    return 0;
}

s32 func_00558920(void) {
    return 0;
}

s32 func_00558A40(void) {
    return 0;
}

s32 func_00558A50(void) {
    return 0;
}

s32 func_00558BE0(void) {
    return 0;
}

s32 func_00558BF0(void) {
    return 0;
}

s32 func_00558C00(void) {
    return 0;
}

s32 func_00558C10(void) {
    return 0;
}

s32 func_00558D00(void) {
    return 0;
}

s32 func_00558E50(void) {
    return 0;
}

s32 func_00558E60(void) {
    return 0;
}

s32 func_00559000(void) {
    return 0;
}

s32 func_00559010(void) {
    return 0;
}

s32 actor_action_three_state20_zero_stub(void) {
    return 0;
}

s32 func_00564DC0(void) {
    return 0;
}

void motion_event_callback_59fca0_no_op(void) {
}

void motion_event_callback_5a04e0_no_op(void) {
}

void motion_event_callback_5a0920_no_op(void) {
}

void motion_event_callback_5a0990_no_op(void) {
}

void motion_event_callback_5a09a0_no_op(void) {
}

void motion_event_callback_5a09b0_no_op(void) {
}

void motion_event_callback_5a09c0_no_op(void) {
}

void motion_event_callback_5a09d0_no_op(void) {
}

void motion_event_callback_5a09e0_no_op(void) {
}

void motion_event_callback_5a09f0_no_op(void) {
}

void motion_event_callback_5a0a00_no_op(void) {
}

void motion_event_callback_5a0a10_no_op(void) {
}

void motion_event_callback_5a0a20_no_op(void) {
}

void motion_event_callback_5a0b30_no_op(void) {
}

void motion_event_callback_5a0b40_no_op(void) {
}

void motion_event_callback_5a0b50_no_op(void) {
}

void motion_event_callback_5a0b60_no_op(void) {
}

void motion_event_callback_5a0b70_no_op(void) {
}

void motion_event_callback_5a0b80_no_op(void) {
}

void motion_event_callback_5a0b90_no_op(void) {
}

s32 resource_effect_mask40_returns_zero(void) {
    return 0;
}

s32 resource_use_flag4_admission_returns_one(void) {
    return 1;
}

s32 resource_use_flag1_admission_returns_one(void) {
    return 1;
}

s32 resource_use_flag40_admission_returns_one(void) {
    return 1;
}

void collision_proxy_type_ten_empty_original_callback_candidate(void) {
}

s32 func_005A1250(void) {
    return 0;
}

void func_005C0E10(void) {
}

s32 func_005C2370(void) {
    return 1;
}

void func_005CD880(void) {
}

void func_005D5A00(void) {
}

void func_005D5A10(void) {
}

void func_005E29D0(void) {
}

void func_005E47F0(void) {
}

s32 func_005F5520(void) {
    return 0;
}

s32 func_005F5530(void) {
    return 0;
}

s32 func_005F55C0(void) {
    return 0;
}

s32 func_005F55D0(void) {
    return 0;
}

s32 func_005F55E0(void) {
    return 0;
}

s32 func_005F55F0(void) {
    return 0;
}

s32 func_005F5600(void) {
    return 0;
}

s32 func_005F5CF0(void) {
    return 0;
}

s32 func_005F5D00(void) {
    return 0;
}

s32 func_005F5D10(void) {
    return 0;
}

s32 func_005F5D60(void) {
    return 0;
}

s32 func_005F5FE0(void) {
    return 0;
}

s32 func_005F6040(void) {
    return 0;
}

s32 func_005F60A0(void) {
    return 0;
}

s32 func_005F60B0(void) {
    return 0;
}

s32 func_005F60C0(void) {
    return 0;
}

s32 func_005F61B0(void) {
    return 0;
}

s32 func_005F7770(void) {
    return 0;
}

s32 func_005F7780(void) {
    return 0;
}

s32 func_005F7D60(void) {
    return 0;
}

void func_00603FF0(void) {
}

s32 func_0060F1C0(void) {
    return 0;
}

void func_0060F1D0(void) {
}

void actor_dispatch_noop(void) {
}

void actor_action_one_state0c_secondary_noop(void) {
}

void actor_action_one_state19_secondary_noop(void) {
}

void actor_action_one_state1f_secondary_noop(void) {
}

void actor_action_one_state32_noop(void) {
}
