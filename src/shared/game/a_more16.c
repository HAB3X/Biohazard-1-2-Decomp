/* GAME.BIN: action-state functions with the motion-change prologue, and drafts finished by identity loads (run 12). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
DrawObjFull *Char_GetLinked(DrawObjFull *o);
s32 Char_DoZoneAction(DrawObjFull *o, u8 b);
extern u8 D_006DC2D8[];
extern u8 D_006DC328[];

void play_paired_related_actor_motion_then_consume_pending_interaction_on_self_completion(DrawObjFull *o) {
    DrawObjFull *r = Char_GetLinked(o);

    o->unk54A |= 0x18;
    o->unk54A |= 0x4000;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    o->unkBA0 |= VER(0x80000, 0x8000000);
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x16;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
        Char_SaveStart(o);
        o->act[2]++;
    case 1:
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC2D8);
        Char_StartMotionRef(r, 0.0f, 10.0f, D_006DC328);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(r, 1.0f);
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->unkBA0 &= ~VER(0x80000, 0x8000000);
            Char_DoZoneAction(o, 0);
        }
        break;
    }
}

extern u8 D_006DC4A0[];
extern s32 D_00389660[];
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);

void actor_action_two_state17_frame40_descriptor_branch_candidate(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x41;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        FIELD(o, s16, 0xBC8) = 0;
        if (is_locally_controlled_actor_candidate(o) == 1) {
            D_00389660[0]++;
        }
    case 1:
        o->act[2]++;
        FIELD(o, u8, 0x32) = 0xFF;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4A0);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        FIELD(o, u8, 0x32) = 0xFF;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (!(o->unk1E4 < 40.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 4:
        o->act[0] = 2;
        o->act[1] = 0x10;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    case 5:
        FIELD(o, u8, 0x32) = 0xFF;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (!(o->unk1E4 < 40.0f)) {
            o->act[0] = 2;
            o->act[1] = 0xF;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}

void request_class_zero_actor_sound_from_identity_bank_candidate(DrawObjFull *o, s32 a);
void func_00596850(void *o);

void delegate_terminal_actor_motion_to_directional_response_with_reverse_yaw_vector_candidate(DrawObjFull *o) {
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            o->unk54F = 0xA0;
            o->unkBA0 |= 0x120;
            FIELD(o, u8, 0xD10) = 1;
            Char_SaveStart(o);
            FIELD(o, u32, 0x4E4) = 0;
            FIELD(o, u32, 0x4E8) = 0;
            FIELD(o, u32, 0x4EC) = 0;
            if (o->type == 0) {
                request_room_owner_by_session_mode_candidate(o->kind);
            }
            if (is_locally_controlled_actor_candidate(o) == 1) {
                D_0048BF60.unkA7 = 1;
                request_class_zero_actor_sound_from_identity_bank_candidate(o, 0);
            }
            FIELD(o, u8, 0x148) = 0xFF;
            FIELD(o, u8, 0x149) = 0xFF;
            FIELD(o, u8, 0x14A) = 0xFF;
            FIELD(o, u8, 0x14B) = 0xFF;
            FIELD(o, u8, 0x140) = 2;
            FIELD(o, u8, 0x13E) = 0xB;
            FIELD(o, f32, 0x12C) = 0.0f;
            FIELD(o, f32, 0x130) = 0.0f;
            FIELD(o, f32, 0x134) = 1.0f;
            flvecRotY((f32 *)((s32)o + 0x12C), D_00239D30 * (f32)(s32)(u16)(o->unk92 + 0x8000) / 65536.0f);
            break;
        case 0xFF:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            break;
        }
        if (o->act[2] != 0xFF) {
            func_00596850(o);
        }
        o->unk54F = 0xA0;
        o->unkBA0 |= 0x120;
    }
}

void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
extern u8 D_006D57D0[];

void play_d4_d5_two_stage_motion_then_restore_idle_flags_and_default_motion(DrawObjFull *o) {
    FIELD(o, u16, 0x54A) |= 0x1F;
    o->unkBA0 |= 0x800000;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xD4 ? 3 : 4) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, FIELD(o, f32, 0xBA8)) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, FIELD(o, f32, 0xBA8)) == 1) {
            o->act[2]++;
        }
        break;
    case 4:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xD4 ? 7 : 8) * 8);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        or_primary_animation_track_flags_82(o);
        o->unk54F = 0;
        FIELD(o, s16, 0x548) &= ~1;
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

extern u8 D_0030659C[];
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void set_actor_flag_10000_and_local_status_byte_on_authority_candidate(DrawObjFull *o);
void execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(DrawObjFull *o);
void Char_StartColorFade(DrawObjFull *o, s32 a, s32 b);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);

void func_0063F5D0(DrawObjFull *o) {
    FIELD(o, u16, 0x54A) |= 0x1F;
    o->unkBA4 |= 0x10000;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xB;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        if (FIELD(o, u8, 0xABA) != 0 && o->type == 0) {
            request_room_owner_by_session_mode_candidate(o->kind);
        }
        o->unkBA0 |= 0x10000;
        FIELD(o, f32, 0xC34) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0xC3C) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, 0xC38) = FIELD(o, f32, 0x3C);
        FIELD(o, s16, 0xC4C) = FIELD(o, s32, 0xAC8);
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 2;
        }
        break;
    case 2:
        o->act[2]++;
        o->unk54F = 0xB;
        o->unkBA8 = 1.0f;
        Char_StartMotion(o, 0x2053, 0.0f, 0.0f);
        break;
    case 3:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 500.0f, o->unkBA8) && o->type == 0) {
            set_actor_flag_10000_and_local_status_byte_on_authority_candidate(o);
        }
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2]++;
            Char_StartColorFade(o, 0xFF, D_0030659C[0] ? 0xF : 0x1E);
        }
        break;
    case 4:
        if (o->type == 1) {
            o->unk54F = 0;
            FIELD(o, s16, 0x548) &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else if (FIELD(o, u32, 0xCF0) == 0) {
            execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(o);
        }
        break;
    }
}

void align_scripted_target_wait_then_move_until_signed_root_distance_consumed_candidate(DrawObjFull *o) {
    FIELD(o, u16, 0x54A) |= 0xD;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[3]++;
        o->unk54F = 0x38;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        FIELD(o, f32, 0xC34) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0xC3C) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, 0xC38) = FIELD(o, f32, 0x3C);
        FIELD(o, s16, 0xC4C) = FIELD(o, s32, 0xAC8);
        o->act[2] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    case 1:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[3] = 2;
            o->unk54F = 0x40;
        }
        break;
    case 2:
        o->unk54F = 0x40;
        *(Vec3 *)o->unk38 = *(Vec3 *)&FIELD(o, f32, 0xC34);
        o->unk92 = FIELD(o, s16, 0xC4C);
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        o->act[2] = 0;
        FIELD(o, f32, 0xC48) = FIELD(o, f32, 0xACC);
        o->unkC = FIELD(o, s16, 0xAEA);
        if (o->unkC == 0) {
            o->act[3] = 4;
            break;
        }
        o->act[3]++;
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        if (o->unkC == 0) {
            o->act[3]++;
        } else {
            o->unkC--;
        }
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        break;
    case 4:
        Char_StepWalk(o);
        FIELD(o, f32, 0xC48) -= FIELD(o, f32, 0x4EC);
        if (FIELD(o, f32, 0xC48) <= 0.0f) {
            o->unk54F = 0;
            FIELD(o, s16, 0x548) &= ~1;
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

extern f32 D_006E78FC[];

void func_0063FC40(DrawObjFull *o) {
    FIELD(o, u16, 0x54A) |= 0x1F;
    o->unkBA4 |= 0x10000;
    FIELD(o, u8, 0x32) = 0xFF;
    FIELD(o, u8, 0x553) = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1A;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        if (FIELD(o, u8, 0xABA) != 0 && o->type == 0) {
            request_room_owner_by_session_mode_candidate(o->kind);
        }
        o->unkBA0 |= 0x10000;
    case 1:
        o->act[2]++;
        o->unkC = D_006E78FC[FIELD(o, u8, 0xAB9) * 4];
        o->unkC = o->unkC / (s16)(D_0030659C[0] ? 2 : 1);
        or_primary_animation_track_flags_82(o);
        if (o->act[1] == 0x44) {
            if (o->unk520 != 0x205D) {
                Char_StartMotion(o, 0x205D, 0.0f, 6.0f);
            }
        } else if (o->unk520 != 0x205E) {
            Char_StartMotion(o, 0x205E, 0.0f, 6.0f);
        }
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        if (o->unkC != 0) {
            if (--o->unkC == 0) {
                if (o->type == 0) {
                    set_actor_flag_10000_and_local_status_byte_on_authority_candidate(o);
                }
                o->act[2]++;
                Char_StartColorFade(o, 0xFF, D_0030659C[0] ? 0xF : 0x1E);
            }
        }
        break;
    case 3:
        if (o->type == 1) {
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else if (FIELD(o, u32, 0xCF0) == 0) {
            execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(o);
        }
        break;
    }
}

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
DrawObjFull *Char_GetLinked(DrawObjFull *o);
s32 Char_DoZoneAction(DrawObjFull *o, u8 b);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
/* match: the identity inline reads the motion id before the float arguments are set, as the original does. */


static inline s32 S32Val(s32 v) { return v; }
extern s16 D_006E77E0[];
typedef struct EventBank {
    struct {
        f32 frame;
        f32 unk4[5];
    } e[4];
} EventBank;
extern EventBank D_006E76F0[];
void or_primary_animation_track_flags_82(DrawObjFull *o);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void request_bank_one_sound_with_optional_position_and_zero_owner_candidate(f32 *pos, s32 id);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);

void play_visual3f_motion2034_and_emit_sound_at_class_frame_candidate(DrawObjFull *o) {
    FIELD(o, u16, 0x54A) |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x3F;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, S32Val(D_006E77E0[0]), 0.0f, 10.0f);
        break;
    case 2:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E76F0[FIELD(o, u8, 0xB99)].e[o->unkB9B].frame, 1.0f)) {
            request_bank_one_sound_with_optional_position_and_zero_owner_candidate(o->unk38, 0x28);
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->unk54F = 0;
        FIELD(o, s16, 0x548) &= ~1;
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

void align_actor_to_saved_goal_then_play_ce_cf_quarter_turn_motion_sequence(DrawObjFull *o) {
    FIELD(o, u16, 0x54A) |= 0x1F;
    o->unkBA0 |= 0x800000;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        FIELD(o, f32, 0xC34) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0xC3C) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, 0xC38) = FIELD(o, f32, 0x3C);
        FIELD(o, s16, 0xC4C) = FIELD(o, s32, 0xAC8);
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->unk54F = 0x27;
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xCE ? 1 : 2) * 8);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8)) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        o->unk92 += (s16)(o->act[1] == 0xCE ? 0x4000 : 0xC000);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006D57D0 + (o->act[1] == 0xCE ? 3 : 4) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) == 1) {
            o->act[2]++;
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) == 1) {
            o->act[2] = 0xFF;
            or_primary_animation_track_flags_82(o);
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

extern u8 D_006DC270[];
void emit_model_node_audio_selected_by_kind_and_surface_table_candidate(DrawObjFull *o, s32 a);
void func_0034B7D0(s32 a, s32 b, s32 c);

void play_visual33_exit_descriptors_for_states92_through95_candidate(DrawObjFull *o) {
    u16 v;

    FIELD(o, u16, 0x54A) |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        FIELD(o, s16, 0x548) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x33;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        switch (o->act[1]) {
        case 0x92:
            v = 2;
            emit_model_node_audio_selected_by_kind_and_surface_table_candidate(o, 0);
            if (is_locally_controlled_actor_candidate(o) == 1 && FIELD(o, u8, 0xAB9) != 0x2C) {
                func_0034B7D0(0x12, 0, 0);
            }
            break;
        case 0x93:
            v = 7;
            emit_model_node_audio_selected_by_kind_and_surface_table_candidate(o, 0);
            if (is_locally_controlled_actor_candidate(o) == 1 && FIELD(o, u8, 0xAB9) != 0x2C) {
                func_0034B7D0(0x12, 0, 0);
            }
            break;
        case 0x94:
            v = 2;
            break;
        case 0x95:
            v = 7;
            break;
        }
        v += o->unkB9B == 2 ? 2 : 0;
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC270 + v * 8);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk54F = 0;
        FIELD(o, s16, 0x548) &= ~1;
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

extern u8 D_006E5945[];
extern s16 D_006F17CE[][16];
void consume_current_actor_resource_with_cross_room_and_parameterized_instance_paths_candidate(DrawObjFull *o, s32 a);

void actor_action_two_state4_resource_motion_frame_request_candidate(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        FIELD(o, s16, 0x548) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (!(o->unkBA0 & 0x80000000)) {
        switch (o->act[2]) {
        case 0:
            o->act[2] = 0x14;
            o->unk54F = 0x80;
            FIELD(o, u8, 0xD10) = 1;
            Char_SaveStart(o);
            o->unkBA8 = 1.0f;
            FIELD(o, u8, 0xBCD) = 1;
        case 0x14:
            o->unkBA8 = 1.0f;
            Char_StartMotion(o, D_006F17CE[D_006E5945[FIELD(o, u16, 0xCA8) * 0x44]][0], 0.0f, 6.0f);
            o->act[3] = 0;
            o->unkC = 0;
            o->act[2]++;
            break;
        case 0x15:
            switch (D_006E5945[FIELD(o, u16, 0xCA8) * 0x44]) {
            case 1:
            case 4:
            case 5:
            case 0:
                if (animation_event_crosses_frame_candidate_00543460(o, 0, FIELD(o, u8, 0xB99) == 0 ? 32.0f : 36.0f, o->unkBA8)) {
                    consume_current_actor_resource_with_cross_room_and_parameterized_instance_paths_candidate(o, 0);
                }
            }
            if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
                o->act[2] = 0x17;
            }
            break;
        case 0x16:
            if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
                o->act[2]++;
            }
            break;
        case 0x17:
            o->unk54F = 0;
            FIELD(o, s16, 0x548) &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 16.0f);
            activate_actor_animation_track_banks(o);
            break;
        }
    }
}
