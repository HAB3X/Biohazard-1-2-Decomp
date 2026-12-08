// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* File 2 action states of the opponent characters (two-step states: step 0 starts the motion, step 1 waits for it). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"

/* The bytes of a character that its strike state reads: the sync flags, what hit it and the distance to its target. */
typedef struct {
    u8 pad0[0x1E4];
    f32 distance;       /* 0x1E4 */
    u8 pad1E8[0xC4C - 0x1E8];
    s16 unkC4C;         /* 0xC4C */
} FamilyView;

typedef struct {
    u8 pad0[0x1E2];
    u16 room;           /* 0x1E2 */
} RoomView;

typedef struct {
    u8 pad0[0x115];
    u8 syncFlags;       /* 0x115 */
    u8 pad116[0x11B - 0x116];
    u8 hitFlags;        /* 0x11B */
    u8 pad11C[0x1E4 - 0x11C];
    f32 distance;       /* 0x1E4 */
} ActionView;

extern u8 D_00386310[];
extern f32 D_006F4DC4[];
extern void *D_0071E3D0[];
extern u8 D_0071A075[];
extern u32 D_0048FFF4[];
void or_primary_animation_track_flags_82(Thing *t);
void request_spatial_actor_sound_in_bank_twelve_candidate(Thing *t, s32 a, s32 b);
s8 func_005D9EA0(Thing *t, f32 limit);
void PlayerFlag_Put(s32 id, s32 a, s32 b);
void EvFlag_PutAsOurs(s32 id, s32 on);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start);
void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(Thing *t);
void select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(Thing *t, s32 a);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 id, u8 flag);
void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(Thing *t, f32 start, s32 motion);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(Thing *t);
void func_0057E760(Thing *t, s32 a);
void func_005D8CF0(Thing *t);
void func_005D9860(Thing *t, s32 a, s32 b);
void func_005D9DB0(Thing *t, f32 start, s32 motion);
void func_005DDF60(Thing *t);
void func_005DE040(Thing *t);

/* Waits in place in a turn-in-place motion; when it ends the character counts down, then picks its next action (earlier when its target leaves the front arc). */
void Thing_RunIdleWait(Thing *t) {
    s16 facing;
    s32 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->kind == 0x41) {
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 2, 0.0f);
        } else {
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, (t->act[3] & 1) + 2, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            left = t->unkE - 1;
            t->unkE = left;
            if ((s16)left <= 0) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else {
                facing = t->unkBD8;
                if (facing >= 0x4001 || facing < -0x4000) {
                    choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
                }
            }
        }
        break;
    }
    select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(t, 1);
}

/* Strikes with the contact bodies attached for the length of the motion; when the hit lands (or the motion ends) it hands over to the next state. */
void Thing_RunStrike(Thing *t) {
    ActionView *view = (ActionView *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        view->syncFlags &= 0xFE;
        func_005D9DB0(t, 0.0f, 0xE);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x35, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x49, 1);
        view->hitFlags = 0;
        return;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            view->syncFlags |= 1;
            func_005D8CF0(t);
            return;
        }
        if (view->hitFlags & 1) {
            view->syncFlags |= 1;
            if (view->distance < 60.0f) {
                func_005D9860(t, 1, 0xF);
            } else {
                func_005D9860(t, 1, 0x10);
            }
        }
        break;
    }
}

/* Idles looking for a target: each frame it tries to pick one within 250 and starts the chase state when it finds one; counts the idle motion down otherwise. */
void Thing_RunSearchIdle(Thing *t) {
    s32 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, t->act[3], 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            left = t->unkE - 1;
            t->unkE = left;
            if ((s16)left <= 0) {
                func_005DDF60(t);
            }
        } else if (Thing_PickTarget(t, 0xFA) != 0) {
            func_005DE040(t);
        }
        break;
    case 10:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0xE, 0.0f);
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
    select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(t, 0);
}

/* Runs toward the exit: attaches its contact bodies, then each frame ends the dash (and sets the player flag 0x2C) when the character gets far enough or passes z = 4000. */
void Thing_RunDash(Thing *t) {
    u8 anim;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D9DB0(t, 0.0f, 0xA);
        activate_actor_animation_track_banks(t);
        ((ActionView *)t)->syncFlags &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x33, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x34, 1);
        request_spatial_actor_sound_in_bank_twelve_candidate(t, 0x33, 0);
        return;
    case 1:
        if (func_005D9EA0(t, 450.0f) != 0 || !(t->pos[2] <= 4000.0f)) {
            ((ActionView *)t)->syncFlags |= 1;
            PlayerFlag_Put(0x2C, 1, 0);
            func_005D9860(t, 1, 0xD);
        }
        anim = FIELD(t, u8, 0xBB9);
        tick_actor_animation_tracks_candidate(t, D_006F4DC4[anim * 3]);
        return;
    }
}

/* Collapses: on entering it clears the health, sets the room flag 0x34 (outside room 27) and the reaction settings, then waits out the motion. */
void Thing_RunCollapse(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        or_primary_animation_track_flags_82(t);
        func_005D9DB0(t, 0.0f, 0x17);
        activate_actor_animation_track_banks(t);
        if (((RoomView *)t)->room != 0x1B && !(D_0048FFF4[0] & 0x100000)) {
            EvFlag_PutAsOurs(0x34, 1);
        }
        t->unk1A8 = D_0071E3D0[0];
        t->unk199 = 0x64;
        D_0071A075[t->set * 0x60] = 1;
        return;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        return;
    case 5:
        t->act[2] = 1;
        func_005D9DB0(t, 0.0f, 0x17);
        activate_actor_animation_track_banks(t);
        t->unk1A8 = D_0071E3D0[0];
        t->unk199 = 0x64;
        return;
    }
}

/* Gets the character up: plays the get-up motion 0x31, refills its health when it is empty and reports that, then picks the next state when the motion ends or the target is more than 80 away. */
void Thing_RunRevive(Thing *t) {
    s32 next = 0;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0.0f, 0x31);
        if (t->hp <= 0) {
            t->hp = t->maxHp;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 8);
        }
        D_00386310[t->set] = 0xFF;
        ((FamilyView *)t)->unkC4C = 0;
        D_0071A075[t->set * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        } else if (!(((FamilyView *)t)->distance <= 80.0f)) {
            next = 2;
        }
        break;
    }
    func_0057E760(t, next);
}

/* Same as the get-up state, for the variant that first turns the character around when it came from motion 0x2C and plays motion 0x2E. */
void Thing_RunReviveTurn(Thing *t) {
    s32 next = 0;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unk520 == 0x2C) {
            t->rot[1] += -0x8000;
        }
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0.0f, 0x2E);
        if (t->hp <= 0) {
            t->hp = t->maxHp;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 8);
        }
        D_00386310[t->set] = 0xFF;
        ((FamilyView *)t)->unkC4C = 0;
        D_0071A075[t->set * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        } else if (!(((FamilyView *)t)->distance <= 80.0f)) {
            next = 2;
        }
        break;
    }
    func_0057E760(t, next);
}

/* The bytes that the wait-and-show state reads. */
typedef struct {
    u8 pad0[1];
    s8 visible;         /* 0x001 */
    u8 pad2[8];
    u8 step;            /* 0x00A */
    u8 padB[3];
    s16 timer;          /* 0x00E */
    u8 pad10[0x546 - 0x10];
    u16 flags;          /* 0x546 */
    u8 pad548[0xBB0 - 0x548];
    u8 slot;            /* 0xBB0 */
    u8 padBB1[0xBBB - 0xBB1];
    u8 statusHigh;      /* 0xBBB */
    u8 padBBC[1];
    u8 signal;          /* 0xBBD */
    u8 padBBE[0xBC9 - 0xBBE];
    u8 unkBC9;          /* 0xBC9 */
    u8 padBCA[0xC48 - 0xBCA];
    u8 unkC48;          /* 0xC48 */
} StateView;

extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0023BF7C;
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *o, s32 motion, f32 start);

/* Waits hidden until its slot's record flag is set, then shows the character and plays motion 6; a delay scaled from its
   unkBC9 byte follows, after which the record is marked with 6 (and sent) while the animation keeps ticking. Step 3 hides it. */
void tick_hidden_signal(StateView *a) {
    s32 left;

    a->flags |= 5;
    a->signal = 1;
    switch (a->step) {
    case 0:
        a->step++;
        a->visible = 0;
        a->statusHigh = 0;
        break;
    case 1:
        if (D_0071A05E[a->slot * 0x60] != 0) {
            a->step++;
            a->visible = 1;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40((Thing *)a, 6, 0.0f);
            activate_actor_animation_track_banks((Thing *)a);
            a->timer = a->unkBC9 * 60 / D_0023BF7C;
        }
        break;
    case 2:
        left = a->timer - 1;
        a->timer = left;
        if ((s16)left < 0) {
            a->step++;
            a->unkC48 = 6;
            D_0071A05A[a->slot * 0x60] = 6;
            conditionally_encode_actor_action_and_flush_changed_record_candidate((Thing *)a, 0x32);
        }
        tick_actor_animation_tracks_candidate((Thing *)a, 1.0f);
        break;
    case 3:
        a->visible = 0;
        break;
    }
}
