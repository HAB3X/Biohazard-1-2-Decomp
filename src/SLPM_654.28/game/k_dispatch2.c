/* GAME.BIN (File 1): more motion crossing dispatchers: each requests the sounds, effects and collision events of the
   motion an actor plays as the motion's listed frames pass. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x2 - 0x0];
    u8 unk2;                    /* 0x2 */
    u8 pad3[0x8 - 0x3];
    u8 unk8;                    /* 0x8 */
    u8 pad9[0x92 - 0x9];
    s16 unk92;                  /* 0x92 */
    u8 pad94[0x148 - 0x94];
    u8 unk148;                  /* 0x148 */
    u8 pad149[0x1E4 - 0x149];
    ThingLayer layers[4];       /* 0x1E4 */
    u8 pad264[0x520 - 0x264];
    s16 unk520;                 /* 0x520 */
    u8 pad522[0x54F - 0x522];
    u8 unk54F;                  /* 0x54F */
    u8 pad550[0xCA8 - 0x550];
    u16 unkCA8;                 /* 0xCA8: the weapon in hand */
} MotionActor;

/* A weapon kind's record (0x44 bytes): its flags. */
typedef struct {
    u32 flags;
    u8 pad4[0x44 - 4];
} WeaponRecord;

extern WeaponRecord D_006E5940[];

void MotEvent_Attack(s32 frame, MotionActor *t, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, MotionActor *t, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep(s32 frame, MotionActor *t, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, MotionActor *t, s32 n, s32 base, f32 speed);
void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, MotionActor *t, s32 sound, s32 range, f32 speed);
void MotEvent_Footstep0(s32 frame, MotionActor *t, s32 se, f32 speed);
void create_actor_effect_callback_after_resource_frame_crossing_candidate(s32 frame, MotionActor *t, s32 unused, f32 speed);
void dispatch_actor_6b4420_control_on_frame_crossing_candidate(s32 frame, MotionActor *t, s32 what, s32 unused, f32 speed);
void dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate(MotionActor *t, f32 speed);
void emit_actor_1b8c70_event_on_frame_crossing_candidate(s32 frame, MotionActor *t, s32 unused, s32 se, f32 speed);
void emit_alternate_actor_audio_range_on_frame_crossing_candidate(s32 frame, MotionActor *t, s32 n, s32 base, f32 speed);
void emit_model_node_audio_selector_on_frame_crossing_candidate(s32 frame, MotionActor *t, s32 a, f32 speed);

/* Runs the sound and effect events of eighteen paired motions as their listed frames pass. */
void dispatch_eighteen_paired_motion_audio_node_effect_schedules_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].frame) {
    case 4:
    case 0x36:
        MotEvent_Sound(0, t, 2, 3, speed);
        MotEvent_Attack(0xA, t, 0, 0x7A, speed);
        break;
    case 5:
    case 0x37:
        MotEvent_Effect(0x8E, t, 1, 0, 0, speed);
        MotEvent_Attack(0x90, t, 0, 0x7A, speed);
        break;
    case 6:
    case 0x38:
        MotEvent_Footstep(0x4C, t, 2, speed);
        break;
    case 7:
    case 0x39:
        MotEvent_Sound(0x3C, t, 2, 3, speed);
        MotEvent_Attack(0x50, t, 0, 0x7C, speed);
        break;
    case 8:
    case 0x3A:
        MotEvent_Effect(0x64, t, 1, 0, 0, speed);
        MotEvent_Attack(0x66, t, 0, 0x7C, speed);
        break;
    case 9:
    case 0x3B:
        MotEvent_Effect(0x42, t, 0, 0x11, 3, speed);
        break;
    case 0xB:
    case 0x3D:
        MotEvent_Sound(0x2E, t, 2, 3, speed);
        MotEvent_Attack(0x28, t, 0, 0x7B, speed);
        break;
    case 0xC:
    case 0x3E:
        MotEvent_Effect(0x6E, t, 1, 0, 0, speed);
        MotEvent_Attack(0x70, t, 0, 0x7B, speed);
        break;
    case 0xD:
    case 0x3F:
        MotEvent_Footstep(0x90, t, 2, speed);
        break;
    case 0x10:
    case 0x42:
        MotEvent_Sound(0x3C, t, 2, 3, speed);
        break;
    case 0x11:
    case 0x43:
        MotEvent_Sound(0x46, t, 2, 3, speed);
        break;
    case 0x12:
    case 0x44:
        MotEvent_Effect(0x1A, t, 0, 0xC, 1, speed);
        break;
    case 0x13:
    case 0x45:
        MotEvent_Effect(0x1A, t, 0, 0x10, 1, speed);
        break;
    case 0x14:
    case 0x46:
        MotEvent_Effect(0x26, t, 0, 0xC, 2, speed);
        break;
    case 0x15:
    case 0x47:
        MotEvent_Effect(0x26, t, 0, 0x10, 2, speed);
        break;
    case 0x1A:
    case 0x4C:
        MotEvent_Effect(0x15, t, 0, 5, 4, speed);
        MotEvent_Effect(0x25, t, 0, 5, 4, speed);
        MotEvent_Effect(0x34, t, 0, 5, 4, speed);
        MotEvent_Effect(0x45, t, 0, 5, 4, speed);
        break;
    case 0x1E:
    case 0x50:
        MotEvent_Effect(0x26, t, 0, 0xC, 2, speed);
        break;
    case 0x20:
    case 0x52:
        MotEvent_Effect(0x1A, t, 0, 0xC, 1, speed);
        break;
    }
}


/* Plays the sounds of the primary motions of the 67d440 actor family as their listed frames pass. */
void request_sound_crossings_for_primary_clip67d440_family_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x68:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 8, 2, speed);
        break;
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 8, 2, speed);
        break;
    case 0x96:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        break;
    case 0x97:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x50, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5C, t, 0, 2, speed);
        break;
    case 0x98:
    case 0x99:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0, 2, speed);
        break;
    case 0x9A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 2, speed);
        break;
    case 0x9B:
    case 0x9C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        break;
    case 0x9E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 2, 0, speed);
        break;
    case 0x9D:
    case 0x9F:
    case 0xA0:
    case 0xA1:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 3, 0, speed);
        break;
    case 0xA2:
    case 0xA5:
    case 0xA7:
    case 0xA9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0xE, 0, speed);
        break;
    case 0xA4:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 2, 0, speed);
        break;
    case 0xAB:
    case 0xAC:
    case 0xAD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 2, 0, speed);
        break;
    case 0xAE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x42, t, 0, 2, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        break;
    case 0xFA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0xA, 0, speed);
        break;
    case 0xFC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 2, 0, speed);
        break;
    case 0xFD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0xC, 0, speed);
        break;
    case 0x136:
    case 0x141:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 4, 0, speed);
        break;
    case 0x137:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 2, 0, speed);
        break;
    case 0x138:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 4, 0, speed);
        break;
    case 0x139:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 2, 0, speed);
        break;
    case 0x13B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 7, 0, speed);
        break;
    case 0x13C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 7, 0, speed);
        break;
    case 0x192:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0xC, 0, speed);
        break;
    case 0x196:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0xA, 0, speed);
        break;
    case 0x1F6:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0xC, 0, speed);
        break;
    case 0x1FE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0xA, 0, speed);
        break;
    }
}




/* Where an actor's pending-interaction marker sits, one position per kind. */
typedef struct {
    Vec3 pos[2];
} InteractionMarkers;

/* The member of an actor that says whether its marker was published, and the kind that picks the marker. */
typedef struct {
    u8 pad0[0x5];
    s8 published;               /* 0x5 */
    u8 pad6[0x60 - 0x6];
    s32 kind;                   /* 0x60 */
} MarkerOwner;

/* The actor that receives the marker. */
typedef struct {
    u8 pad0[0xABC];
    Vec3 markerPos;         /* 0xABC */
    s32 markerValue;            /* 0xAC8 */
} MarkerTarget;

extern InteractionMarkers D_006D5DD0;
extern f32 D_0023A814;
extern f32 D_0023A818;
void publish_actor_pending_interaction_code_candidate(void *o, u8 code, void *markers, s64 extra);

/* Once per actor, copies the marker for its kind into the target and publishes its interaction code. */
void func_00571900(MarkerOwner *t, MarkerTarget *target);
#ifdef NON_MATCHING   /* the same 43 instructions in a different order: the original keeps the 8 bytes it copied from D_006D5DD0 in a3 and passes them straight on as the fourth argument, then sets up the two gp-loaded words through pointers; mine reloads them from the stack copy */
void func_00571900(MarkerOwner *t, MarkerTarget *target) {
    InteractionMarkers m;
    s16 value[2];
    u8 code[2][2];
    s32 k;

    m = D_006D5DD0;
    *(f32 *)value = D_0023A814;
    *(f32 *)code = D_0023A818;
    if (t->published == 0) {
        t->published = 1;
        k = (t->kind != 0xA);
        target->markerPos = m.pos[k];
        target->markerValue = value[k];
        publish_actor_pending_interaction_code_candidate(target, code[k][0], value, *(s64 *)&m.pos[1].y);
    }
}
#endif
