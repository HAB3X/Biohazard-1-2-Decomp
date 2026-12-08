#include "common.h"
#include "thing.h"
#include "object.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_005D9DB0(Thing *t, s32 motion, f32 start);
void func_005D8CF0(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void func_005628D0(Thing *t, s32 motion);
void func_005625B0(Thing *t, s32 a, s32 b);
void func_0057A6E0(Thing *t, s32 motion);
void f2_func_0057A480(Thing *t, s32 a, s32 b);
extern u8 D_0071A075[];

void func_005D7900(Thing *t);
void func_0067CD10(Thing *t);
void func_00562250(Thing *t);
void func_0057A140(Thing *t);

/* Starts motion 0x14, then runs the actor's next step when the animation ends. */
void func_005D7900(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        func_005D9DB0(t, 0x14, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            func_005D8CF0(t);
        }
        break;
    }
}

/* Starts motion 0x3F, then routes the actor to its authority handler when the animation ends. */
void func_0067CD10(Thing *t) {
    FIELD(t, s16, 0x546) = 0xD;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] |= 1;
        func_00678E60(t, 0x3F, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
        break;
    }
}

/* Starts motion 0x132 and clears the actor's counters, then returns it to action 1 when the animation ends. */
void func_00562250(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005628D0(t, 0x132);
        t->unkC2E = 0;
        D_0071A075[t->set * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005625B0(t, 1, 0);
        }
        break;
    }
}

/* Starts motion 0x12D and clears the actor's counters, then returns it to action 1 when the animation ends. */
void func_0057A140(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0057A6E0(t, 0x12D);
        t->unkC2E = 0;
        D_0071A075[t->set * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            f2_func_0057A480(t, 1, 0);
        }
        break;
    }
}

void func_005E94F0(Thing *t, s32 motion, s32 mode);
void func_005E90D0(Thing *t, s32 a, s32 b);
void func_00659EA0(Thing *t, s32 motion, f32 start);
void hand_actor_over_to_target(Thing *t);
void func_006590A0(Thing *t, s32 a, s32 b);
void func_005E6280(Thing *t);
void func_006575E0(Thing *t);
void f2_func_00561F90(Thing *t);
void func_00562040(Thing *t);

/* Starts motion 7 with the actor hidden, then shows it and moves it to action 1, substate 2 when the animation
   ends. */
void func_005E6280(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        func_005E94F0(t, 7, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            func_005E90D0(t, 1, 2);
        }
        break;
    }
}

/* Starts motion 0x10, then runs the actor's next step or moves it to action 4, substate 4 by its health when the
   animation ends. */
void func_006575E0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00659EA0(t, 0x10, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                hand_actor_over_to_target(t);
            } else {
                func_006590A0(t, 4, 4);
            }
        }
        break;
    }
}

/* Starts motion 0x12F, then returns the actor to action 1 or moves it to action 4, substate 2 by its health when
   the animation ends. */
void f2_func_00561F90(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005628D0(t, 0x12F);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                func_005625B0(t, 1, 0);
            } else {
                func_005625B0(t, 4, 2);
            }
        }
        break;
    }
}

/* Starts motion 0x130, then returns the actor to action 1 or moves it to action 4, substate 2 by its health when
   the animation ends. */
void func_00562040(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005628D0(t, 0x130);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                func_005625B0(t, 1, 0);
            } else {
                func_005625B0(t, 4, 2);
            }
        }
        break;
    }
}
