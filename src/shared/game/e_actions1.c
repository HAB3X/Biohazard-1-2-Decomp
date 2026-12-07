/* GAME.BIN: character action-state handlers. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "thing.h"
#include "doormot.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
f32 flAbs(f32 x);
void Char_KnockDown(DrawObjFull *o);
s16 func_346C50(f32 *from, f32 *to);
void *Char_Get(u8 type, u8 n);
void request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
extern u8 D_006D6E90[];
extern f32 D_00239DD8;
extern f32 D_00239CDC;

/* Character fields these handlers share, named by what they hold. */
typedef struct {
    u8 pad00[0x12];
    s16 alignFrames;     /* 0x12: frames left of an alignment */
    u8 pad14[0x11C - 0x14];
    s32 knockLatch;      /* 0x11C */
    u8 pad120[0x12C - 0x120];
    f32 knockDir[3];     /* 0x12C: direction of the knock */
    s32 knockDamage;     /* 0x138: health taken by the knock */
    u8 pad13C;
    u8 knockNextState;   /* 0x13D: state to enter afterwards */
    u8 knockKind;        /* 0x13E */
    u8 pad13F;
    u8 knockPower;       /* 0x140 */
    u8 pad141[0x148 - 0x141];
    u8 contact[4];       /* 0x148: kind and slot of the actor in contact, then two more ids */
    u8 facingFlags;      /* 0x14C: 0x80 set when facing away */
    u8 pad14D[0x1E8 - 0x14D];
    f32 motionLength;    /* 0x1E8: frames of the current motion */
    u8 pad1EC[0x1F1 - 0x1EC];
    s8 motionEvents;     /* 0x1F1: event bits of the motion (0x10 at the grab frame) */
} CharView;
#define V(o) ((CharView *)(o))
/* match: the character index is read as u8 though the member is s8; its offset differs in File 2. */
#define CHAR_KIND(o) (*(u8 *)((u8 *)(o) + VER(0xB99, 0xBB1)))

/* Turns to face the actor in contact, plays the shove reaction for its side, then knocks the character down. */
void Char_StepShoved(DrawObjFull *o) {
    s16 side;
    s16 yaw;
    u8 *t;
    s16 idx;

    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        t = Char_Get(V(o)->contact[0], V(o)->contact[1]);
        if (t == NULL) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        side = !(V(o)->facingFlags & 0x80);
        yaw = func_346C50(o->unk38, (f32 *)(t + 0x38));
        if (flAbs((f32)(s16)(yaw - o->unk92)) < 16384.0f) {
            side = !side;
            idx = (side & 1) + CHAR_KIND(o) * 2;
            o->unk92 = yaw;
        } else {
            side = side ? 1 : 0;
            idx = side + CHAR_KIND(o) * 2;
            o->unk92 = yaw + 0x8000;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D6E90 + idx * 8);
        request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(o);
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        o->act[3] = side;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        if (o->act[3] == 0) {
            o->unk92 += 0x4000;
            flmatRotY33(D_00239DD8, (f32 *)(*(u8 **)((u8 *)o->model + 0x824) + 0x40));
        } else {
            o->unk92 -= 0x4000;
            flmatRotY33(D_00239CDC, (f32 *)(*(u8 **)((u8 *)o->model + 0x824) + 0x40));
        }
        Char_KnockDown(o);
        break;
    }
}

extern u8 D_0030659C[];
void refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *o);

/* Plays the get-up motion after a fall and returns to the idle state. */
void Char_StepGetUp(DrawObjFull *o) {
    f32 d;

    o->unk54A |= 0x10;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    o->unkBA0 |= 0x2000000;
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1F;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, o->act[1] == 0x11 ? 0x103F : 0x1041, 0.0f, 10.0f);
        o->unk548 |= 1;
        o->unkB90 = 1.0f;
        if (D_0030659C[0] != 0) {
            d = V(o)->motionLength / 2.0f;
        } else {
            d = V(o)->motionLength;
        }
        o->unkB94 = -1.0f * (1.0f / d);
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
        o->unkB9C = o->unkB9B;
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8)) {
            o->act[2] = 0xFF;
        }
        switch (o->unkB9B) {
        case 2:
            if (o->act[1] == 0x11) {
                if (!(o->unk1E4 < (CHAR_KIND(o) != 0 ? 190.0f : 170.0f))) {
                    o->act[2] = 0xFF;
                }
            } else {
                if (!(o->unk1E4 < (CHAR_KIND(o) != 0 ? 190.0f : 170.0f))) {
                    o->act[2] = 0xFF;
                }
            }
            break;
        }
        break;
    case 0xFF:
    default:
        o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(DrawObjFull *o, u8 model);
void spawn_matrix_index_effect54_52_and_ten_randomized_53_parts_candidate(u8 model);
void construct_positioned_dual_pool_transient_light_using_actor_surface_candidate(Thing *t, f32 *pos);
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(DrawObjFull *o, s32 a);
s32 gate_actor_health_adjustment_and_refresh_remote_class_candidate(DrawObjFull *o, u16 dmg, s32 a);
extern u8 D_00470090[];
extern f32 D_00239DD4;
extern f32 D_00239D30;

/* Walks to the door spot, plays the door motion and applies the knock and damage on its hit frame. */
void Char_StepDoorHit(DrawObjFull *o) {
    s16 hp;

    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x38;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = o->unkAC8;
        Char_StepToDoorSpot(o, 1);
        break;
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 1;
            o->unk54F = 0xA;
        }
        break;
    case 1:
        o->act[2]++;
        o->unk54F = 0xA;
        *(Vec3 *)o->unk38 = *(Vec3 *)((u8 *)o + 0xC34);
        o->unk92 = o->unkC4C;
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x202D, 0.0f, -10.0f);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 2:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 0.0f, o->unkBA8)) {
            select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(o, o->unkABB);
        }
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 10.0f, o->unkBA8)) {
            spawn_matrix_index_effect54_52_and_ten_randomized_53_parts_candidate(o->unkABB);
            construct_positioned_dual_pool_transient_light_using_actor_surface_candidate(
                (Thing *)o, (f32 *)(D_00470090 + (u8)o->unkABB * 64 + 0xB50));
            V(o)->knockLatch = 0;
            V(o)->contact[0] = 0xFF;
            V(o)->contact[1] = 0xFF;
            V(o)->contact[2] = 0xFF;
            V(o)->contact[3] = 0xFF;
            /* match: the damage and the next state are written through integer addresses (a view member makes an address register). */
            *(s32 *)((s32)o + 0x138) = (s32)(D_00239DD4 * (f32)o->unk546);
            *(u8 *)((s32)o + 0x13D) = 0;
            V(o)->knockPower = 2;
            V(o)->knockKind = 0xB;
            /* match: written through the raw address; the view member makes the compiler load the maximum health early. */
            *(f32 *)((u8 *)o + 0x12C) = 0.0f;
            *(f32 *)((u8 *)o + 0x130) = 0.0f;
            *(f32 *)((u8 *)o + 0x134) = 1.0f;
            flvecRotY(V(o)->knockDir, D_00239D30 * (f32)(s32)(u16)(o->unk92 + 0x8000) / 65536.0f);
            hp = o->unk544;
            request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 3);
            if (gate_actor_health_adjustment_and_refresh_remote_class_candidate(o, *(u16 *)&V(o)->knockDamage, 0)) {
                o->unk544 = 0;
                if (hp > 1) {
                    o->unk544 = 1;
                }
            }
            o->act[0] = 3;
            o->act[1] = V(o)->knockNextState;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        break;
    }
}

u8 classify_rotated_side_offset_forward_probe_surface_bits_candidate(DrawObjFull *o, s16 angle);
void consume_motion_x_distance_budget_and_set_phase_when_nonpositive(Thing *t, s32 step);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
extern u8 D_006D57D0[];
extern f32 D_0023BE50;
extern f32 D_0023BE54;

/* Rolls sideways towards the side the probe finds free, then enters the matching follow-up state. */
void Char_StepSideRoll(DrawObjFull *o) {
    u8 side;

    o->unk54A |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xD0 ? 3 : 4) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        side =
            classify_rotated_side_offset_forward_probe_surface_bits_candidate(o, o->act[1] == 0xD0 ? 0xC000 : 0x4000);
        switch (side) {
        case 0:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            break;
        case 1:
            o->act[2] = 3;
            o->unkC40[0] = D_0023BE50;
            tick_actor_animation_tracks_candidate(o, 1.0f);
            consume_motion_x_distance_budget_and_set_phase_when_nonpositive((Thing *)o, 4);
            break;
        case 2:
            o->act[2] = 5;
            o->unkC40[0] = D_0023BE54;
            tick_actor_animation_tracks_candidate(o, 1.0f);
            consume_motion_x_distance_budget_and_set_phase_when_nonpositive((Thing *)o, 6);
            break;
        case 3:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        consume_motion_x_distance_budget_and_set_phase_when_nonpositive((Thing *)o, 4);
        break;
    case 4:
        o->act[0] = 1;
        o->act[1] = o->act[1] == 0xD0 ? 0xD2 : 0xD3;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 5:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        consume_motion_x_distance_budget_and_set_phase_when_nonpositive((Thing *)o, 6);
        break;
    case 6:
        o->act[0] = 1;
        o->act[1] = o->act[1] == 0xD0 ? 0xD4 : 0xD5;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

s32 Char_IsInFrontOf(DrawObjFull *o, DrawObjFull *p, s8 how);
extern u8 D_006D6E60[];

/* Turns to the linked actor, plays the side-selected drop motions and ends in state 0x4A. */
void Char_StepSideDrop(DrawObjFull *o) {
    DrawObjFull *t;
    f32 d;

    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        t = Char_Get(V(o)->contact[0], V(o)->contact[1]);
        if (t == NULL) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        or_primary_animation_track_flags_82(o);
        if (Char_IsInFrontOf(o, t, 0)) {
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006D6E60 + CHAR_KIND(o) * 0x18);
            o->unk92 = t->unk92;
        } else {
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006D6E60 + (CHAR_KIND(o) * 3 + 1) * 8);
            o->unk92 = t->unk92 + 0x8000;
        }
        request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(o);
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -30.0f, D_006D6E60 + (CHAR_KIND(o) * 3 + 2) * 8);
        break;
    case 3:
        if (V(o)->motionEvents & 0x10) {
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            d = D_0030659C[0] ? 15.0f : 30.0f;
            o->unkD8[1] = -52.0f / d;
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void request_class_zero_actor_sound_from_identity_bank_candidate(DrawObjFull *o, s32 a);
void request_room_owner_by_session_mode_candidate(u8 id);
void set_paired_model_node_y_and_actor_pose_flag_by_four_modes_candidate(DrawObjFull *o, s32 a);

/* Plays the fall at zero health and the terminal pose, and raises the sound event on the local machine. */
void tick_zero_health_fall_motion_then_terminal_orientation_and_authority_event_zero_candidate(DrawObjFull *o) {
    f32 d;

    o->unk54A |= 0x14;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->unk54F = 0xA0;
            o->unkBA0 |= VER(0x120, 0x140);
            o->unkD10[0] = 1;
            o->unk544 = 0;
            Char_SaveStart(o);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->type == 0) {
                request_room_owner_by_session_mode_candidate(o->kind);
            }
        case 1:
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            switch (o->unk520) {
            case 0x1043:
                o->act[3] = 0;
                Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                break;
            case 0x1044:
                o->act[3] = 1;
                Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                break;
            default:
                o->act[3] = 0;
                switch (o->unkB9B) {
                case 0:
                case 1:
                    Char_StartMotion(o, 0x1024, 0.0f, 10.0f);
                    break;
                case 2:
                    Char_StartMotion(o, 0x1025, 0.0f, 10.0f);
                    break;
                case 3:
                    Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                    break;
                }
                break;
            }
            o->unk548 |= 1;
            o->unkB90 = 0.0f;
            if (D_0030659C[0] != 0) {
                d = V(o)->motionLength / 2.0f;
            } else {
                d = V(o)->motionLength;
            }
            o->unkB94 = 1.0f / d;
            break;
        case 2:
            if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
                o->act[2]++;
            }
            break;
        case 3:
            o->act[2]++;
            set_paired_model_node_y_and_actor_pose_flag_by_four_modes_candidate(o, 0);
            or_primary_animation_track_flags_82(o);
            Char_StartMotion(o, o->act[3] ? 0x1044 : 0x1043, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            if (is_locally_controlled_actor_candidate(o) == 1) {
                D_0048BF60.unkA7 = 1;
                request_class_zero_actor_sound_from_identity_bank_candidate(o, 0);
            }
            break;
        case 4:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            break;
        }
    }
}

DrawObjFull *Char_GetLinked(DrawObjFull *o);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(s32 unused, u8 n);
extern u8 D_006DC2D8[];

/* Releases a paired actor: plays the release motion and clears the hold flag on both characters. */
void Char_StepReleasePair(DrawObjFull *o) {
    DrawObjFull *link;

    link = Char_GetLinked(o);
    o->unk54A |= 0x1C;
    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    o->unk54A |= 0x4000;
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x16;
        o->unkBA0 |= VER(0x80000, 0x8000000);
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        if (link != NULL && link->type == 1) {
            link->unkBA0 &= ~VER(0x80000, 0x8000000);
        }
        if (o->act[1] == 0xDD) {
            switch (o->unkAB9) {
            case 0x1A:
            case 0x1F:
            case 0x20:
            case 0x29:
            case 0x2F:
            case 0x30:
                choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate((s32)o, o->unkAD0);
                break;
            }
        }
    case 1:
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC2D8);
        o->unkBA0 |= VER(0x80000, 0x8000000);
        break;
    case 2:
        o->unkBA0 |= VER(0x80000, 0x8000000);
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            o->unkBA0 &= ~VER(0x80000, 0x8000000);
        }
        break;
    case 3:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 0xFF:
    case 0x46:
        o->act[2] = 0x47;
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC2D8);
        o->unkBA0 &= ~VER(0x80000, 0x8000000);
        if (link != NULL && link->type == 1) {
            link->unkBA0 &= ~VER(0x80000, 0x8000000);
        }
        break;
    case 0x47:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 0x48:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void func_00683D40(DrawObjFull *o, u8 model);

/* Walks to the door spot, then plays the door motion from the table with its scene events. */
void Char_StepDoorMotion(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x38;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = o->unkAC8;
        Char_StepToDoorSpot(o, 1);
        break;
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 2;
            switch (o->act[1]) {
            case 0x69:
            case 0x6A:
                o->unk54F = 0x39;
                break;
            case 0x28:
            case 0x29:
                o->unk54F = 0x3A;
                break;
            default:
                o->unk54F = 0xA;
                break;
            }
        }
        break;
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        switch (o->unk520) {
        case 0x201B:
        case 0x201C:
            Char_StartMotion(o, D_006E78F0[o->unkAB9].motion, 0.0f, -10.0f);
            break;
        default:
            Char_StartMotion(o, D_006E78F0[o->unkAB9].motion, 0.0f, 2.0f);
            break;
        }
        break;
    case 3:
        switch (o->act[1]) {
        case 0x26:
        case 0x27:
            if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F0[o->unkAB9].frame[CHAR_KIND(o)],
                                                                 o->unkBA8)) {
                func_00683D40(o, o->unkABB);
                o->act[2] = 4;
            }
            break;
        case 0x28:
        case 0x29:
            if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F0[o->unkAB9].frame[CHAR_KIND(o)],
                                                                 o->unkBA8)) {
                select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(o, o->unkABB);
                o->act[2] = 4;
            }
            break;
        }
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 4:
        o->unk31[1] = 0;
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    }
}
