#include "common.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "gamedecl.h"
typedef struct {
    f32 start;          /* 0x00: the frame it started on */
    f32 unk4;           /* 0x04: the motion's length */
    f32 unk8;           /* 0x08 */
    s8 unkC;            /* 0x0C */
    s8 flags;           /* 0x0D: 0x8 blending in, 0x10 (the blend time was negative) */
    s16 motion;         /* 0x0E */
    f32 blendStep;      /* 0x10 */
    f32 blendPos;       /* 0x14: 0 to 1 */
    u16 blendFrames;    /* 0x18 */
    u8 unk1A[6];
} ObjLayer;
typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    u8 unk0[0x70];
    Vec3f delta;        /* 0x70 */
} AnimRoot;
typedef struct {
    void *anim;
    AnimRoot *root;     /* 0x4 */
} ObjAnim;
#define R(o) ((f32 *)(o)->unk4E4)
typedef struct {
    u32 flags;
    u8 unk4[0x40];
} MotWeapon;
extern MotWeapon D_006E5940[];
void flCalcTransVelocity(f32 from, f32 to, f32 *out, AnimRoot *root);
void func_00192BD0(void *anim, u16 layer, f32 frame);
void consume_model_root_translation_delta(DrawObjFull *o, ObjAnim *a);
u8 blend_actor_animation_track_and_root_motion_candidate_0055C190(DrawObjFull *o, u16 layer);
void flBlendMotionEx(void *anim, void *other, u16 layer, f32 w, f32 inv);
void dispatch_actor_two_motion_banks_audio_and_effect_frame_schedules_candidate(DrawObjFull *o, f32 speed);
void dispatch_alternate_actor_two_motion_bank_frame_schedules_candidate(DrawObjFull *o, f32 speed);
void emit_motion212_specific_frame_events_set_a_candidate(DrawObjFull *o, f32 speed);
void dispatch_ce_three_motion_indexed_surface_audio_and_effect_frame_events_candidate(DrawObjFull *o, f32 speed);
void dispatch_ce_four_motion_indexed_surface_audio_and_effect_frame_events_candidate(DrawObjFull *o, f32 speed);
void dispatch_ce_five_motion_events_with_action_byte_selected_effect_candidate(DrawObjFull *o, f32 speed);
void dispatch_ce_six_primary_and_secondary_motion_frame_events_candidate(DrawObjFull *o, f32 speed);
void emit_motion212_specific_frame_events_set_b_candidate(DrawObjFull *o, f32 speed);
void dispatch_ce_eight_motion_surface_and_kind_four_event_schedule_candidate(DrawObjFull *o, f32 speed);
void dispatch_ce_nine_motion_indexed_surface_and_resource_frame_events_candidate(DrawObjFull *o, f32 speed);
void dispatch_scenario_specific_motion_audio_callback_candidate(DrawObjFull *o, f32 speed);
void dispatch_extended_actor_ce_effect_sparse_types_to_fifteen_handlers(DrawObjFull *o, f32 speed);
void dispatch_twenty_three_active_entity_category_callbacks_candidate(DrawObjFull *o, f32 speed);
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void emit_actor_1b8c70_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 unused, s32 se, f32 speed);
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep0(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void create_actor_effect_callback_after_resource_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 unused, f32 speed);
void emit_model_node_audio_selector_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void emit_position_audio_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void dispatch_actor_6b4420_control_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, s32 unused, f32 speed);
void dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate(DrawObjFull *o, f32 speed);
u8 blend_actor_animation_track_and_root_motion_candidate_0055C190(DrawObjFull *o, u16 layer);
void consume_model_root_translation_delta(DrawObjFull *o, ObjAnim *a);
void dispatch_actor_ce_effect_by_normal_eleven_types_or_ff_extended_family(DrawObjFull *o, f32 speed);
void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
s8 advance_animation_track_frame_and_boundary_flags(ObjLayer *l, f32 speed);
static inline f32 Value(f32 x) {
    return x;
}
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed);
void dispatch_ce_three_motion_indexed_surface_audio_and_effect_frame_events_candidate(DrawObjFull *o, f32 speed);
void dispatch_ce_nine_motion_indexed_surface_and_resource_frame_events_candidate(DrawObjFull *o, f32 speed);
void dispatch_alternate_actor_two_motion_bank_frame_schedules_candidate(DrawObjFull *o, f32 speed);

s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed) {
    s8 i;
    s8 r;

    dispatch_actor_category_cleanup_candidate(o, speed);
    for (i = 1; i < (u8)o->unk524; i++) {
        if (!(((u8 *)o)[0x1FE + i * 0x20] & 1)) {
            advance_actor_animation_track_and_extract_motion_candidate(o, i, speed);
        }
    }
    if (((u8 *)o)[0x1FE] & 1) {
        r = -1;
    } else {
        r = advance_actor_animation_track_and_extract_motion_candidate(o, 0, speed);
    }
    if (o->type == 0) {
        if (o->unkCE3 != 0) {
            o->unkCE2 = (FIELD(o, f32, 0x1E4) >= (f32)(u32)o->unkCE3) ? 0x80 : 0;
            if (o->kind == D_0048BF60.unk1D) {
                o->unkCE2 |= (u8)((FIELD(o, s32, 0xF90) & 0xF3F) ? 0x40 : 0);
            }
        } else {
            o->unkCE2 = 0;
        }
    }
    return r;
}
