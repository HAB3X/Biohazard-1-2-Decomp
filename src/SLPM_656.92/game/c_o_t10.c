#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

void initialize_related_actor_transition_counter_or_random_variant_candidate(Thing *t);
extern char D_00751F90[];
extern s8 D_00755BA0[];
s32 func_006B4BC0(u8 a, char *s);
s32 sprintf(char *buf, const char *fmt, ...);
extern void (*D_00720090[])(Thing *);
void func_00653E70(Thing *t);
void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(Thing *t, u8 a);
void func_005E94F0(Thing *t, s32 a, s32 b);
void activate_actor_animation_track_banks(Thing *t);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(Thing *t, u8 a);
void func_0056AB70(s32 id, Thing *t, s32 a, s32 b);
void route_resource_operation_state_message_candidate(u16 a, u8 b, u8 c);
void f2_func_0058A9A0(u8 slot);
extern u8 D_003967D6[];
void Char_SaveStart(Thing *t);
void Char_StartMotion(Thing *t, s32 id, f32 start, f32 blend);
void func_0057CC60(Thing *t, s32 m, f32 a, f32 b);

/* Saves the actor's action, then moves it to action 2 or to action 1 by its timer and starts its counters. */
void func_00585050(Thing *t) {
    FIELD(t, u8, 0xBFC) = t->act[0];
    FIELD(t, u8, 0xBFD) = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (FIELD(t, s16, 0xC) != 0) {
        t->act[0] = 2;
        t->act[1] = 3;
    } else {
        t->act[0] = 1;
        t->act[1] = 0;
        initialize_related_actor_transition_counter_or_random_variant_candidate(t);
    }
    FIELD(t, u8, 0xC54) = 1;
}

/* When the game is not idle, looks up a name made from three bytes and stores the result of the lookup. */
void func_005C5600(void) {
    char buf[0x80];
    s32 n;

    if (is_idle() == 0) {
        sprintf(buf, D_00751F90, (*(u8 *)0x361810), (*(u8 *)0x361811));
        n = func_006B4BC0((*(u8 *)0x36180F), buf);
        if (n >= 0) {
            (*(s8 *)0x4912DE) = D_00755BA0[n];
        }
    }
}

/* Sets the actor's flags, runs the handler for its action, and then its next step when its flag byte is clear. */
void func_00653730(Thing *t) {
    t->unk54A = 0x17;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC82 = 0;
    D_00720090[t->act[0]](t);
    if ((*(u8 *)((s32)t + 0xC9E)) == 0) {
        func_00653E70(t);
    }
}

/* Picks a random variant, puts the actor in action 1 with its saved substate and publishes the change. */
void func_00684DF0(Thing *t) {
    if (func_001ADEF0(1) & 1) {
        t->unkBA0 = 0;
    } else {
        t->unkBA0 = 1;
    }
    t->act[0] = 1;
    t->act[1] = (*(u8 *)((s32)t + 0xBB8));
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

/* Sets the actor's flags and a 30-frame wait, starts its scene program and motion. */
void func_005E7D40(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    FIELD(t, u32, 0xCB0) |= 0x201;
    t->act[2]++;
    t->unkE = 0x1E;
    select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(t, FIELD(t, u8, 0xABB));
    func_005E94F0(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Sets the actor's flags and a 90-frame wait, starts its motion and picks its scene program. */
void func_005E7B10(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    FIELD(t, u32, 0xCB0) |= 0x201;
    t->act[2]++;
    t->unkE = 0x5A;
    func_005E94F0(t, 1, 0);
    activate_actor_animation_track_banks(t);
    choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, FIELD(t, u8, 0xAD0));
}

/* For four motions, starts the matching effect on the actor. */
void func_005772D0(Thing *t) {
    switch (FIELD(t, u16, 0x212)) {
    case 1:
    case 0x33:
        func_0056AB70(0x24, t, 2, 0);
        break;
    case 2:
    case 0x34:
        func_0056AB70(0x28, t, 2, 0);
        break;
    }
}

/* When the slot's entry is in use and holds item 0xA1, sends it a state message and runs its follow-up step. */
void func_0058A920(u32 slot) {
    u32 off = (u8)slot * 60;

    if (*(s8 *)((u8 *)D_003967D0 + off) != 0 && *(u16 *)((u8 *)D_003967D6 + off) == 0xA1) {
        route_resource_operation_state_message_candidate((u8)slot, 0, 6);
        f2_func_0058A9A0(slot);
    }
}

/* Puts the actor in action 1, substate 0 and starts motion 0x2050. */
void func_0059E430(Thing *t) {
    t->unk32 = 0xFF;
    FIELD(t, u8, 0x54B) = 0;
    FIELD(t, s16, 0x544) &= ~1;
    t->act[0] = 1;
    t->act[1] = 0;
    t->act[2] = 1;
    t->act[3] = 0;
    Char_SaveStart(t);
    Char_StartMotion(t, 0x2050, 0.0f, 10.0f);
    activate_actor_animation_track_banks(t);
}

/* Starts the actor's motion: motion 0x16 from frame 350 in action 4, substate 4, otherwise motion 0. */
void func_00659FD0(Thing *t) {
    if (t->act[0] == 4 && t->act[1] == 4) {
        func_0057CC60(t, 0x16, 350.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    } else {
        func_0057CC60(t, 0, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}
