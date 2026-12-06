#include "common.h"
#include "object.h"
#include "game.h"
#include "doormot.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void activate_actor_animation_track_banks(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
#define RETURN_TO_ACTION_ONE_IDLE(o, blend) \
    (o)->unk54F = 0; \
    (o)->unk548 &= ~1; \
    (o)->act[0] = 1; \
    (o)->act[1] = 0; \
    (o)->act[2] = 1; \
    (o)->act[3] = 0; \
    Char_SaveStart(o); \
    Char_StartMotion(o, 0x2050, 0.0f, blend); \
    activate_actor_animation_track_banks(o)
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(DrawObjFull *o, u8 model);

void actor_action_one_state18_align_and_timed_request_candidate(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unkBA4 |= 0x10000;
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
        FIELD(o, f32, 0xC44) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0xC4C) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, 0xC48) = o->unk38[1];
        FIELD(o, s16, 0xC5C) = FIELD(o, s32, 0xAC8);
        Char_StepToDoorSpot(o, 1);
        o->unkBA0 |= 0x2000000;
        break;
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 2;
            o->unk54F = 0xA;
        }
        break;
    case 2:
        o->act[2]++;
        o->unk54F = 0xA;
        *(Vec3 *)o->unk38 = *(Vec3 *)((u8 *)o + 0xC44);
        o->unk92 = FIELD(o, s16, 0xC5C);
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, D_006E78F0[o->unkAB9].motion, 0.0f, 4.0f);
        break;
    case 3:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F0[o->unkAB9].frame[(u8)o->unkB99], o->unkBA8)) {
            select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(o, o->unkABB);
        }
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unkBA0 &= ~0x2000000;
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}
