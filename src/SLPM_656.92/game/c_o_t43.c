#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

/* Returns v. */
static inline f32 F32Val(f32 v) {
    return v;
}
void func_00604750(Thing *t, s32 a, f32 x, f32 y, s32 b);
s32 Thing_PickTarget(Thing *t, s32 a);
extern void (*D_0071C400[])(Thing *);
extern u8 D_0071A052[];
extern void (*D_249738[2])(Thing *);
void func_00548E30(Thing *t, s32 a);
void func_00548D70(Thing *t, s32 a);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern void (*D_0071C590[])(Thing *);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
extern u8 D_00760669[];
extern void (*D_0071F680[])(Thing *);
extern void (*D_0071A2E0[])(Thing *);
s32 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(Thing *t);
f32 read_category_resource_float_at_bba_index(Thing *t);
extern void (*D_0071D880[])(Thing *);

/* Updates the actor's contact, looks for a target in some phases, shows it on its first frame, runs the handler
   for its current phase and hides it when its scenario changes. */
void func_005D4E30(Thing *t) {
    f32 x = t->unkBCC;
    s32 c = t->unkC8C;
    f32 y = t->unkBD0;

    func_00604750(t, c, F32Val(x), y, 0xE);
    if ((t->act[1] >= 3 && t->act[1] <= 7) || t->act[1] == 9 || t->act[1] == 0xB) {
        Thing_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[3] = 0xFF;
        t->parts[33] |= 1;
    }
    D_0071C400[t->act[1]](t);
    if (t->act[1] != 0xA && t->scenario != D_0071A052[t->set * 0x60]) {
        t->visible = 0;
        t->act[0] = 5;
        t->act[1] = 6;
        t->act[3] = 0;
        t->act[2] = 0;
    }
}

/* Tracks the actor's target and runs the handler for its current substate. */
void func_00569950(Thing *t) {
    f32 x = t->unkBCC;
    s32 c = t->unkC8C;
    f32 y = t->unkBD0;

    func_00604750(t, c, F32Val(x), y, 0x13);
    D_249738[t->act[1]](t);
}

/* Updates the actor's contact, plays one of two motions and counts down its wait, reacting to a target. */
void func_00548A30(Thing *t) {
    f32 x = t->unkBCC;
    s32 c = t->unkC8C;
    f32 y = t->unkBD0;
    s32 n;

    func_00604750(t, c, F32Val(x), y, 0xD);
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00548E30(t, (t->act[3] & 1) + 0x64);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = FIELD(t, s16, 0xC) - 1;
            FIELD(t, s16, 0xC) = n;
            if ((s16)n < 0) {
                t->act[2] = 0;
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            func_00548D70(t, 2);
        }
        break;
    }
}

/* Updates the actor's contact, looks for a target in phases 3 to 7, shows it on its first frame, runs the handler
   for its current phase and counts down its effect timer in phases 0 to 2. */
void func_005DAF80(Thing *t) {
    f32 x = t->unkBCC;
    s32 c = t->unkC8C;
    f32 y = t->unkBD0;

    func_00604750(t, c, F32Val(x), y, 0x11);
    if (t->act[1] >= 3 && t->act[1] <= 7) {
        Thing_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        FIELD(t, u32, 0x1A8) = (*(u32 *)0x249CB0);
    }
    D_0071C590[t->act[1]](t);
    if (t->act[1] >= 0 && t->act[1] < 3) {
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, (u8 *)t + 0xC55);
    }
}

/* Updates the actor's contact, looks for a target in phases 4 to 8, shows it on its first frame and runs the
   handler for its current phase. */
void func_0062A270(Thing *t) {
    f32 x = t->unkBCC;
    s32 c = t->unkC8C;
    f32 y = t->unkBD0;

    func_00604750(t, c, F32Val(x), y, 0x19);
    if (D_00760669[t->set * 0x60] == 0 && t->act[1] >= 4 && t->act[1] <= 8) {
        Thing_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_0071F680[t->act[1]](t);
}

/* Updates the actor's contact, looks for a target in phases 3 to 6, shows it in white at its resource scale on its
   first frame and runs the handler for its current phase. */
void func_005BA9B0(Thing *t) {
    f32 x = t->unkBCC;
    s32 c = t->unkC8C;
    f32 y = t->unkBD0;
    f32 f;

    func_00604750(t, c, F32Val(x), y, 4);
    if (t->act[1] >= 3 && t->act[1] <= 6) {
        refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(t);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        f = read_category_resource_float_at_bba_index(t);
        t->scale[0] = t->scale[1] = t->scale[2] = f;
    }
    D_0071A2E0[t->act[1]](t);
}

/* Updates the actor's contact, looks for a target in phases 4 to 11, shows it on its first frame, runs the handler
   for its current phase and counts down its effect timer in some phases. */
void func_005F8810(Thing *t) {
    f32 x;
    f32 y;
    s32 c;

    if (t->unkBA3 == 2) {
        y = 200.0f + FIELD(t, f32, 0xD40);
        c = 0xFFFF;
    } else {
        y = t->unkBD0;
        c = t->unkC8C;
    }
    x = t->unkBCC;
    func_00604750(t, c, x, y, 0x10);
    if (t->act[1] >= 4 && t->act[1] <= 0xB) {
        Thing_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        *(u8 *)(FIELD(t, u8, 0xBC4) + (s32)t + 0xF4) = 0;
    }
    D_0071D880[t->act[1]](t);
    if ((t->act[1] >= 0 && t->act[1] <= 2) || t->act[1] == 0xA) {
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, (u8 *)t + 0xC55);
    }
}
