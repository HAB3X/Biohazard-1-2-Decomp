/* GAME.BIN: actor motion, parent-following and item-group routines shared by both games. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"

/* The members of the base actor's states that object.h does not name yet. */
typedef struct {
    u8 pad0[VER(0xC2B, 0xC48)];
    u8 unkC2B;
} BaseView;

/* The parent actor an effect follows: its anchor position at 0x1F0. */
typedef struct {
    u8 pad0[0x1F0];
    f32 anchor[3];
} AnchorView;

/* The members of a following effect that effect.h does not name yet. */
typedef struct {
    u8 pad0[0x28];
    AnchorView *parent;
} FollowView;

extern u8 D_0023BF7C;
extern u8 D_0071A000[][0x60];

s32 Thing_PickTarget(DrawObjFull *o, s32 range);
s32 func_00620530(Obj250L *p);
void func_006050D0(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *o, s32 a);
void EffectChild_Update(Obj250L *e, void *parent);
s32 regroup_active_auxiliary_resource_list_and_return_count_candidate(s8 index);
void release_render_work_child_matrix_records_candidate(Obj250L *e);
s8 remove_resource_id_and_regroup_auxiliary_list_candidate(s8 index, s8 id);
void select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(DrawObjFull *o);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(DrawObjFull *o);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(DrawObjFull *o, s32 motion);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* Plays motion 8 for 180 frames at the frame factor, then picks the next reaction. */
void tick_motion_08_short(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 8);
        activate_actor_animation_track_banks(o);
        o->unkE = 180 / D_0023BF7C;
        o->unk544 = o->unk546;
        func_006050D0(o);
        break;
    case 1:
        if (--o->unkE < 0) {
            if (Thing_PickTarget(o, 0xFA)) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
            } else {
                select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(o);
            }
            v->unkC2B = 0;
            D_0071A000[o->unkB98][0x5A] = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Follows the anchor point of the effect's parent actor; on its first run picks the sound class from the target's type, and releases the effect when the parent is gone. */
void follow_parent_anchor(Obj250L *e) {
    FollowView *v = (FollowView *)e;
    AnchorView *parent = v->parent;

    if (e->unk8[3] == 0) {
        if (parent != NULL) {
            e->unk8[3] = 1;
            if (((DrawObjFull *)e->target)->type == 0) {
                e->unk4 = 1;
                e->unk23C = 4;
            } else {
                e->unk4 = 3;
                e->unk23C = 7;
            }
            e->unk12 = 0x18;
            e->unkE -= 2;
            e->unk10 += 2;
        } else {
            release_render_work_child_matrix_records_candidate(e);
            func_00620530(e);
            return;
        }
    }
    *(Vec3 *)e->ofs = *(Vec3 *)parent->anchor;
    EffectChild_Update(e, parent);
}

/* Removes a resource id from the auxiliary list of its previous group and regroups that list. Mode 0 acts only for the player's own actor and mode 1 only for others; logs the change in the actor's item-action word. */
s32 remove_bank_item(DrawObjFull *o, s32 mode, s8 group, s8 id) {
    s32 result;
    s32 index;

    if (o->type != 0) {
        return -1;
    }
    switch ((u8)mode) {
    case 0:
        if (o->kind != D_0048BF60.unk1D) {
            return -1;
        }
        break;
    case 1:
        if (o->kind == D_0048BF60.unk1D) {
            return -1;
        }
        break;
    }
    index = (s8)group - 1;
    result = remove_resource_id_and_regroup_auxiliary_list_candidate(index, id);
    regroup_active_auxiliary_resource_list_and_return_count_candidate(index);
    if ((u8)mode == 1) {
        return result;
    }
    o->unkD92 |= 0x4000;
    o->unkDA2 = id;
    o->unkDA3 = group;
    return result;
}
