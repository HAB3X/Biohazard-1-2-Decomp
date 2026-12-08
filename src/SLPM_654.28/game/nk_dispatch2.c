/* GAME.BIN (File 1): motion crossing dispatchers. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x1E4 - 0x0];
    ThingLayer layers[4];       /* 0x1E4 */
    u8 pad264[0x54F - 0x264];
    u8 unk54F;                  /* 0x54F */
    u8 pad550[0xCA8 - 0x550];
    u16 unkCA8;                 /* 0xCA8 */
} MotionActor;

/* A weapon kind's record (0x44 bytes): its flags. */
typedef struct {
    s32 flags;           /* 0x0 */
    u8 pad4[0x44 - 0x4];
} WeaponRecord;

extern WeaponRecord D_006E5940[];

void MotEvent_Attack(s32 frame, MotionActor *t, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, MotionActor *t, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep(s32 frame, MotionActor *t, s32 se, f32 speed);
void MotEvent_Footstep0(s32 frame, MotionActor *t, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, MotionActor *t, s32 n, s32 base, f32 speed);
void create_actor_effect_callback_after_resource_frame_crossing_candidate(s32 frame, MotionActor *t, s32 unused3, f32 speed);
void dispatch_actor_6b4420_control_on_frame_crossing_candidate(s32 frame, MotionActor *t, s32 what, s32 unused4, f32 speed);
void dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate(MotionActor *t, f32 speed);
void emit_actor_1b8c70_event_on_frame_crossing_candidate(s32 frame, MotionActor *t, s32 unused, s32 se, f32 speed);
void emit_model_node_audio_selector_on_frame_crossing_candidate(s32 frame, MotionActor *t, s32 a, f32 speed);
void emit_position_audio_event_on_frame_crossing_candidate(s32 frame, MotionActor *t, s32 a, f32 speed);

