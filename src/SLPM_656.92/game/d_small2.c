/* GAME.BIN, File 2: small actor step handlers and table searches between 0x5C0000 and 0x640000. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"

extern ActorD D_00476DD0[];
extern s32 D_24AFCC;
extern u8 D_0071CD50[];
extern f32 D_24925C;
extern u32 D_006E6C70[];

void func_0057CB50(ActorD *a, s16 motion, f32 start, f32 blend);
s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
s32 animation_event_crosses_frame_candidate_00543460(ActorD *a, u8 layer, f32 frame, f32 speed);
void func_00595390(s32 a, s32 b, s32 c, s32 d, f32 e);
void func_005B0640(ActorD *a, s32 x, f32 v);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(ActorD *a, u8 what);
void Char_SaveStart(ActorD *a);
void move_actor_by_rotated_offset(ActorD *a, f32 x, f32 *pos, void *table);
u16 func_001ADEF0(s32 n);
void activate_actor_animation_track_banks(ActorD *a);
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(ActorD *a, s32 motion, f32 start, f32 blend);
void func_0057CC60(ActorD *a, s16 motion, f32 start, f32 blend);

/* Starts motion `motion` with a 10 frame blend (none when going from action 5 step 5 to motion 4) unless it is already
   the actor's motion, in which case it only advances the animation tracks. */
void func_005F0D60(ActorD *a, s32 motion, f32 start) {
    f32 blend = 10.0f;

    if (a->unk520 != motion) {
        if (a->act[0] == 5 && a->act[1] == 5 && motion == 4) {
            blend = 0.0f;
        }
        func_0057CB50(a, motion, start, blend);
        return;
    }
    tick_actor_animation_tracks_candidate(a, 1.0f);
}

/* Sets two actor flags and advances the animation tracks, moving to step 9 once they report progress, then runs
   move_actor_by_rotated_offset with 5.0. */
void func_005E7FA0(ActorD *a) {
    a->unk546 = 5;
    a->unkC9E = 1;
    a->unkCB0 |= 0x201;
    if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        a->act[2] = 9;
    }
    move_actor_by_rotated_offset(a, 5.0f, a->unkABC, D_0071CD50);
}

/* Returns the id of the first of the actor's four linked ids that names an active actor without flag 0x40 or 0x100;
   0 when there is none. */
u8 func_00615170(ActorD *a) {
    s16 i;

    for (i = 0; i < 4; i++) {
        u8 id = a->unkBCE[i];

        if (D_00476DD0[id].active != 0 && !(D_00476DD0[id].unkBB8.word & 0x140)) {
            return id;
        }
    }
    return 0;
}

/* Runs func_00595390 with 2 to the power `bit` once the actor's animation event crosses `frame`. */
void func_00617370(s32 frame, ActorD *a, s32 bit, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(a, 0, (f32)frame, speed)) {
        func_00595390(0, 0, 6, 0, (f32)(1 << bit));
    }
}

/* Finds the actor in the table with flag 0x20000000 whose byte at 0xCC0 equals the given actor's; NULL when none. */
ActorD *func_0060F750(ActorD *a) {
    u32 i;
    ActorD *e;

    for (i = 0; i < D_24AFCC; i++) {
        e = &D_00476DD0[i];
        if ((e->unkBB8.word & 0x20000000) && a->unkCC0 == e->unkCC0) {
            return e;
        }
    }
    return NULL;
}

/* Starts action 1, step 0xB8 unless the blocking test 7 says no; returns 1 when blocked, 0 when started. */
s32 func_0063D680(ActorD *a) {
    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(a, 7)) {
        return 1;
    }
    a->unk54B = 0x3F;
    a->act[0] = 1;
    a->act[1] = 0xB8;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    return 0;
}

/* Chooses the actor's random variant byte in step 0: 0 or 1 in action 1, 0 to 2 in action 3. */
void func_005DE670(ActorD *a) {
    if (a->act[0] == 1 && a->act[1] == 0) {
        a->act[3] = func_001ADEF0(1) & 1;
    } else if (a->act[0] == 3 && a->act[1] == 0) {
        a->act[3] = func_001ADEF0(1) % 3;
    }
}

/* Sets the actor up on its first step (hidden bits cleared, motion 0x64 selected on every track bank) and advances the
   animation tracks on the following ones. */
void func_0060FFA0(ActorD *a) {
    a->unk546 = 0x17;
    a->unk32 = 0xFF;
    a->unkBBC.byte[1] = 0;
    a->unkCB0 |= 0x301;
    switch (a->act[0]) {
    case 0:
        a->act[0]++;
        a->visible = 1;
        a->unk54F = 0;
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(a, 0x64, 0.0f, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    default:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Returns how far to turn from `cur` toward `target` this step: the wrapped 16-bit difference limited to `step`, or 1
   once the remaining angle is below it. */
s16 func_00611600(s16 cur, u16 target, s16 step) {
    u16 d = target - cur;

    if (d == 0) {
        return 0;
    }
    if (d >= 0x8000) {
        if (step < d) {
            return -step;
        }
        return -1;
    }
    if (step < d) {
        return step;
    }
    step = 1;
    return step;
}

/* Starts the motion for the actor's step: 0x27 in action 4, 0 in action 5, otherwise the one named by its fourth
   action byte, then activates the track banks. */
void func_00630BD0(ActorD *a) {
    s32 motion;

    if (a->act[0] == 4) {
        func_0057CC60(a, 0x27, 0.0f, 0.0f);
    } else if (a->act[0] == 5) {
        func_0057CC60(a, 0, 0.0f, 0.0f);
    } else {
        motion = a->act[3];
        func_0057CC60(a, (s16)motion, 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks(a);
}

/* Returns what percentage of the table's total the actor's counter at 0xBC4 holds. */
f32 func_0063BCD0(ActorD *a) {
    u32 total = D_006E6C70[a->unkBB0];
    u32 have = a->unkBC4.word;

    return 100.0f * ((f32)have / (f32)total);
}

/* Runs func_005B0640 with 5 and the constant at gp-0x7E94 once the actor's animation event crosses `frame`. */
void func_005F6260(s32 frame, ActorD *a, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(a, 0, (f32)frame, speed)) {
        func_005B0640(a, 5, D_24925C);
    }
}
