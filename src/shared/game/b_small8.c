/* GAME.BIN: small actor, job and script functions (eighth pass) */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "job.h"

typedef struct {
    s8 hit;
    u8 id;
} HpStep;

typedef struct {
    u8 pad[VER(0xD52, 0xD6A)];
    s16 timer;
} TimerView;

typedef struct {
    u8 pad[VER(0xB1F, 0xB37)];
    u8 b1F;
    u8 padB20[VER(0xD27, 0xD3F) - VER(0xB20, 0xB38)];
    u8 step;
    u8 padD28[VER(0xD2C, 0xD44) - VER(0xD28, 0xD40)];
    u8 pending;
} StepView;

extern Thing *D_0023C028;
extern HpStep D_0023AD10[4];
extern s16 D_0023BF30;
extern u8 D_0023BF7C;
extern u8 D_0023ACD8[8];
extern u8 D_0023ACE0[8];
extern f32 D_006F4DC8[][3];

s32 test_primary_motion_matches_two_owned(Thing *t);
void func_00659BF0(Thing *t);
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);

/* Tells whether the target is close enough: within 200 units in some cases, otherwise within 150. */
s32 func_006D2C20(Thing *t) {
    if ((((u32)(FIELD(D_0023C028, u8, VER(0xB9B, 0xBB2)) - 2) <= 1U) || FIELD(t, u8, VER(0xD6B, 0xD87)) != 0) && t->unkBD4 <= 200.0f) {
        return 1;
    }
    if (t->unkBD4 <= 150.0f) {
        return 1;
    }
    return 0;
}

/* Returns the id of the damage stage the actor is in, from its health percentage. */
u8 func_00659F10(Thing *t) {
    s8 left;

    left = (u32)(t->hp * 100) / (u32)t->maxHp;
    D_0023BF30 = 0;
    while (D_0023BF30 < 3) {
        left -= D_0023AD10[D_0023BF30].hit;
        if (left <= 0) {
            return D_0023AD10[D_0023BF30].id;
        }
        D_0023BF30++;
    }
    return D_0023AD10[D_0023BF30].id;
}

/* Counts down a timer and, when it ends, resets four part flags (clearing the last one on certain game flags). */
void func_006C4B00(Thing *t) {
    TimerView *v = (TimerView *)t;
    s16 i;

    if (--v->timer <= 0) {
        v->timer = 0x12C / D_0023BF7C;
        for (i = 0; i < 4; i++) {
            t->parts[i] = 1;
        }
        if (*(u32 *)VER(0x48AD9C, 0x48FFFC) & 0x800000) {
            t->parts[3] = 0;
        }
        if (*(u32 *)VER(0x48AD9C, 0x48FFFC) & 0x1000000) {
            t->parts[3] = 0;
        }
    }
}

/* When a move is pending and the actor's motion matches, steps through an eight-entry motion table and starts the
   next motion. */
void func_00659410(Thing *t) {
    StepView *v = (StepView *)t;

    if (v->pending != 0 && test_primary_motion_matches_two_owned(t) != 0) {
        func_00659BF0(t);
        v->step++;
        v->step &= 7;
        if (v->b1F == 1) {
            func_00658760(t, D_0023ACD8[v->step], 1, 0.0f, 0.0f);
        } else {
            func_00658760(t, D_0023ACE0[v->step], 1, 0.0f, 0.0f);
        }
    }
    v->pending = 0;
}

/* Steps the animation at a rate set by the actor's profile and, at its end, selects the next action. */
void tick_profile_third_rate_motion(Thing *t) {
    u8 profile = t->unkBA1;

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[profile][0]) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}
