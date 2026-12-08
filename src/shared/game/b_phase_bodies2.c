/* GAME.BIN: the first phase bodies of the phase dispatchers (second pass) */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern u8 D_0023BF7C;
extern f32 D_006FC1EC[];

void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679370(Thing *t, s32 motion, s8 mode);
void func_006CCC10(Thing *t, s32 a, s32 b);
void activate_actor_animation_track_banks(Thing *t);
void func_006BBF30(Thing *t, s32 motion);
u16 func_001ADEF0(s32 n);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 a);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);

/* Moves to the next phase. */
void func_006BB330(Thing *t) {
    t->act[2]++;
}

/* Hides the actor and clears its target. */
void func_006BBAC0(Thing *t) {
    t->visible = 0;
    t->unk32 = 0xFF;
}

/* Hides the actor and sets the flags that keep it out of play. */
void func_006CCBE0(Thing *t) {
    t->visible = 0;
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 9;
}

/* Counts the actor's timer down and, when it runs out, enters its next state. */
void func_006CC9E0(Thing *t) {
    if (--t->unkE <= 0) {
        func_006CCC10(t, 2, 0);
    }
}

/* Moves to the next phase, starts a motion and clears the actor's stop bit. */
void func_0066D550(Thing *t) {
    t->act[2]++;
    func_00679370(t, VER(0x73, 0x1B), 0);
    t->parts[33] &= 0xFE;
}

/* Moves to the next phase, starts a motion, activates the track banks and sets a state byte. */
void func_00666B20(Thing *t) {
    t->act[2]++;
    func_00678E60(t, VER(0x46, 0x22), 0);
    activate_actor_animation_track_banks(t);
    t->unkBA3 = 1;
}

/* Moves to the next phase, sets a state byte and starts motion 0x33 (0x13 in File 2). */
void func_00669DD0(Thing *t) {
    t->act[2]++;
    t->unkBA3 = 1;
    func_00678E60(t, VER(0x33, 0x13), 0);
    activate_actor_animation_track_banks(t);
}

/* Moves to the next phase, starts a motion and keeps chasing the target. */
void func_00669710(Thing *t) {
    t->act[2]++;
    func_00678E60(t, VER(0x46, 0x22), 0);
    activate_actor_animation_track_banks(t);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
}

/* Moves to the next phase, sets a speed of 3 and a three-step countdown and starts a motion. */
void func_006665D0(Thing *t) {
    t->act[2]++;
    FIELD(t, f32, VER(0xC40, 0xC5C)) = 3.0f;
    t->unkE = 3;
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
}

/* Moves to the next phase, heads for the current route goal and starts a motion. */
void func_00669170(Thing *t) {
    t->act[2]++;
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 0, FIELD(t, s8, VER(0xB9D, 0xBB5)));
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
}

/* Moves to the next phase, keeps chasing the target, starts a motion and clears a state byte. */
void func_00669EE0(Thing *t) {
    t->act[2]++;
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Moves to the next phase, sets a countdown scaled by the frame rate and starts motion 0. */
void func_00674D70(Thing *t) {
    t->act[2]++;
    t->unkE = 0x78 / D_0023BF7C;
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Moves to the next phase, starts a motion and clears the flags that kept the actor idle. */
void func_0066C1B0(Thing *t) {
    t->act[2]++;
    t->unkBA3 = 1;
    func_00678E60(t, VER(0x47, 0x23), 0);
    t->unkB1E = 0;
    t->parts[33] &= 0xFE;
    t->unkC94 &= ~0x20;
}

/* Moves to the next phase, sets a 30-frame wait and starts a randomly chosen response. */
void func_006BB1C0(Thing *t) {
    t->act[2]++;
    FIELD(t, s16, 0x10) = 0x1E;
    func_006BBF30(t, func_001ADEF0(1) % 3);
    activate_actor_animation_track_banks(t);
}

/* Hides the actor and starts motion 0, then puts it in action 1. */
void func_006BBAF0(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        func_006BBF30(t, 0);
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    }
}

/* Shows the actor in white high above its spot and puts it in action 1, substate 0xD. */
void func_00697380(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    t->visible = 1;
    t->unkBA3 = 3;
    t->color[1] = 0xFF;
    t->color[2] = 0xFF;
    t->color[0] = 0xFF;
    t->color[3] = 0xFF;
    t->pos[1] = 400.0f + D_006FC1EC[0];
    t->act[0] = 1;
    t->act[1] = 0xD;
    t->act[2] = 0;
    t->act[3] = 0;
}
