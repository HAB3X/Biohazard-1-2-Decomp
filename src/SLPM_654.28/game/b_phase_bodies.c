/* GAME.BIN (File 1 only): the first-phase bodies and motion starts that the phase dispatchers jump to */

#include "common.h"
#include "thing.h"

void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void save_actor_6d_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);

typedef struct {
    u8 unk0[6];
    s16 unk6;
    s16 unk8;
} Rec0A;

extern Rec0A *D_0023AD68[2];

void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);

/* Moves to the next phase, starts motion 0xB and clears a state byte. */
void func_00665D90(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0xB, 0);
    activate_actor_animation_track_banks(t);
    FIELD(t, s8, 0xC37) = 0;
}

/* Moves to the next phase, starts motion 0xD and clears a state byte. */
void func_00665F70(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0xD, 0);
    activate_actor_animation_track_banks(t);
    FIELD(t, s8, 0xC37) = 0;
}

/* Moves to the next phase, starts motion 4 and sets a state byte. */
void func_006748D0(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 4, 0);
    activate_actor_animation_track_banks(t);
    FIELD(t, s8, 0xC37) = 1;
}

/* Saves the target facing and starts motion 0x71 for a large turn or 0x6D for a small one. */
void func_0066D150(Thing *t) {
    s16 yaw;

    FIELD(t, s16, 0x10) = t->unkBD8 + t->rot[1];
    yaw = t->unkBD8;
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++;
        func_00678E60(t, 0x71, 0);
    } else {
        t->act[2] += 3;
        func_00678E60(t, 0x6D, 0);
    }
    t->parts[33] &= 0xFE;
    t->unkC94 &= ~0x20;
}

/* Saves the target facing and starts motion 0x71 for a large turn or 0x73 for a small one. */
void func_0066D610(Thing *t) {
    s16 yaw;

    FIELD(t, s16, 0x10) = t->unkBD8 + t->rot[1];
    yaw = t->unkBD8;
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++;
        func_00678E60(t, 0x71, 0);
    } else {
        t->act[2] += 3;
        func_00678E60(t, 0x73, 0);
    }
    t->parts[33] &= 0xFE;
    t->unkC94 &= ~0x20;
}

/* Loads the actor's timers from its record in the table; hands the actor on when it has no record. */
void func_00668E60(Thing *t) {
    Rec0A *r;
    s8 slot;

    t->act[2]++;
    slot = FIELD(t, s8, 0xD58);
    if (slot < 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    r = D_0023AD68[slot];
    FIELD(t, s16, 0x10) = r[FIELD(t, u8, 0xBAF)].unk6;
    t->unkE = r[FIELD(t, u8, 0xBAF)].unk8;
    func_00678E60(t, 5, 0);
    activate_actor_animation_track_banks(t);
}

/* Starts motion 0xF, then moves the actor to action 4 by its health when the animation ends. */
void func_0069EA80(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0xF, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 1);
            } else {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 2);
            }
        }
        break;
    }
}

extern void (*const jtbl_006FD130[6])(Thing *t);

/* Clears the sub-step flag on the first tick, then dispatches on the step to its body. */
void dispatch_actor_6d_primary_four_and_descriptor_fifteen_response_candidate(Thing *t) {
    if (t->act[2] == 0) {
        t->unkBA3 = 0;
    }
    jtbl_006FD130[t->act[1]](t);
}
