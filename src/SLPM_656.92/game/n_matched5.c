// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* File 2 game overlay: the motion events of the kind 0x2C character and two helpers (these functions come from a part of the game built with the older compiler). */
#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "thing.h"
#include "motionm.h"

/* One phase of an effect (its mode, step, sub-step and timer). */
typedef struct Phase {
    u8 pad0[8];
    u8 mode;   /* 0x08 */
    u8 step;   /* 0x09 */
    u8 sub;    /* 0x0A */
    u8 padB[3];
    s16 timer; /* 0x0E */
} Phase;

/* An actor as the kind 0x2C character's motion events read it: its motion layers and its health bar values. */
typedef struct {
    u8 pad0[0x1E4];
    ThingLayer layers[6]; /* 0x1E4 */
    u8 pad2A4[0x540 - 0x2A4];
    s16 unk540; /* 0x540 */
    s16 unk542; /* 0x542 */
    u8 pad544[0xD38 - 0x544];
    struct Phase *phaseA; /* 0xD38 */
    struct Phase *phaseB; /* 0xD3C */
} CharActor;

typedef struct Pair {
    f32 f[2];
} Pair;

extern Pair D_0024A610;
extern u8 D_24B1D0;

void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 key, void *t, s32 a, s32 b, f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, void *t, s8 mode, s32 sound, f32 speed);
s32 animation_event_crosses_frame_candidate_00543460(void *o, s32 layer, f32 frame, f32 speed);
void request_spatial_actor_sound_bank12(void *o, s32 a, s32 b);
void func_00595390(s32 a, s32 b, s32 c, s32 d, f32 e);
void func_00710D60(s32 frame, void *t, s32 a, s32 idx, f32 speed);
void func_00710C10(s32 frame, void *o, s32 idx, f32 speed);
void func_00710C80(s32 frame, CharActor *o, s32 kind, s32 second, f32 speed);

/* Spawns the effect at point idx of a small table when the actor's animation event crosses the frame. */
void func_00710C10(s32 frame, void *o, s32 idx, f32 speed) {
    Pair p;

    if (animation_event_crosses_frame_candidate_00543460(o, 0, frame, speed)) {
        p = D_0024A610;
        func_00595390(0, 0, 6, 0, p.f[idx]);
    }
}


/* Moves the first or second phase of the effect holder into its next mode when the actor's animation event crosses the frame:
   kinds 0 and 1 start mode 2 (when it was in mode 1), kind 2 starts mode 4. */
void func_00710C80(s32 frame, CharActor *o, s32 kind, s32 second, f32 speed) {
    Phase *p;

    if (animation_event_crosses_frame_candidate_00543460(o, 0, frame, speed)) {
        if (second == 0) {
            p = o->phaseA;
        } else {
            p = o->phaseB;
        }
        if (p != NULL) {
            if (kind == 0 || kind == 1) {
                if (p->mode == 1) {
                    p->mode = 2;
                    p->step = 0;
                    p->sub = kind;
                    p->timer = 0x78 / D_24B1D0;
                }
            } else if (kind == 2) {
                p->mode = 4;
                p->step = 0;
                p->sub = 0;
            }
        }
    }
}


/* Requests the sounds, collision updates and effects of the kind 0x2C character's motions as their listed frames pass, then checks the
   health-bar loops of its three extra motion layers. */
void MotionEvents_007102B0(CharActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x65:
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC8, t, 0x35, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x186, t, 0x35, 2, speed);
        break;
    case 0x66:
        if (t->unk540 > t->unk542 / 2) {
            func_00710C80(0x8C, t, 0, 0, speed);
            func_00710C80(0x8E, t, 0, 1, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x9E, t, 0, 0xCC, speed);
        } else {
            func_00710C80(0x8C, t, 1, 0, speed);
            func_00710C80(0x8E, t, 1, 1, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x9E, t, 0, 0x1F, speed);
        }
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 0x35, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9E, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD2, t, 0x35, 2, speed);
        func_00710C10(0x9E, t, 0, speed);
        func_00710D60(0x9E, t, 0xC2, 0xC, speed);
        break;
    case 0x67:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 0x35, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA6, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD2, t, 0x35, 2, speed);
        func_00710C10(0xA6, t, 0, speed);
        func_00710D60(0xA6, t, 0x92, 6, speed);
        break;
    case 0x68:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 2, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 2, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, t, 1, 0, speed);
        func_00710C10(0x54, t, 0, speed);
        func_00710C10(0x40, t, 0, speed);
        func_00710D60(0x30, t, 0x92, 0x26, speed);
        func_00710D60(0x40, t, 0x92, 6, speed);
        func_00710D60(0x4A, t, 0x92, 0x26, speed);
        func_00710D60(0x54, t, 0x92, 0x22, speed);
        func_00710D60(0x54, t, 0xC2, 0xC, speed);
        break;
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 2, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 2, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, t, 0, 0, speed);
        func_00710C10(0x40, t, 0, speed);
        func_00710C10(0x54, t, 0, speed);
        func_00710D60(0x30, t, 0x92, 0x26, speed);
        func_00710D60(0x40, t, 0x92, 0x26, speed);
        func_00710D60(0x4A, t, 0x92, 0x22, speed);
        func_00710D60(0x4A, t, 0xC2, 0xC, speed);
        func_00710D60(0x54, t, 0x92, 6, speed);
        break;
    case 0x6B:
    case 0x6A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0x12, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 0x12, 0, speed);
        func_00710D60(0x14, t, 0xC2, 0, speed);
        break;
    case 0x6D:
    case 0x6C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0x14, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x72, t, 0x14, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC8, t, 0x35, 2, speed);
        func_00710D60(0x34, t, 0xC2, 0, speed);
        break;
    case 0x6E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0x35, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x70, t, 0, 0, speed);
        func_00710C10(0x70, t, 0, speed);
        func_00710D60(0x70, t, 0x92, 6, speed);
        break;
    case 0x6F:
        func_00710C80(0, t, 2, 0, speed);
        func_00710C80(0, t, 2, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x68, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7C, t, 4, 0, speed);
        func_00710C10(0x68, t, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x92, t, 0x11, 0, speed);
        break;
    case 0x71:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 0x35, 2, speed);
        func_00710C10(0x24, t, 0, speed);
        func_00710D60(0x24, t, 0xC2, 0xC, speed);
        break;
    case 0x79:
    case 0x78:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0x33, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 9, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC8, t, 8, 0, speed);
        break;
    case 0x7B:
    case 0x7A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0x33, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9C, t, 0x17, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAE, t, 0xB, 0, speed);
        func_00710C10(0xAE, t, 1, speed);
        func_00710D60(0xAE, t, 0x81, 0x1E, speed);
        func_00710D60(0xAE, t, 0x81, 0x22, speed);
        break;
    case 0x7D:
    case 0x7C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0x16, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 0x35, 2, speed);
        break;
    case 0x7F:
    case 0x7E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0x12, 0, speed);
        break;
    case 0x81:
    case 0x80:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0x37, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0x11, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0x11, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0x11, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 0x11, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x82, t, 0x11, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x92, t, 0x11, 0, speed);
        break;
    case 0x83:
    case 0x82:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0x35, 2, speed);
        break;
    }

    if (t->unk540 > 0) {
        if ((u16)t->layers[3].frame == 0x12D) {
            if (animation_event_crosses_frame_candidate_00543460(t, 3, 34.0f, speed)) {
                request_spatial_actor_sound_bank12(t, 0x13, 0);
            }
        }
        if ((u16)t->layers[4].frame == 0x192) {
            if (animation_event_crosses_frame_candidate_00543460(t, 4, 12.0f, speed)) {
                request_spatial_actor_sound_bank12(t, 0x17, 0);
            } else if (animation_event_crosses_frame_candidate_00543460(t, 4, 26.0f, speed)) {
                request_spatial_actor_sound_bank12(t, 0x17, 0);
            }
        }
        if ((u16)t->layers[5].frame == 0x192) {
            if (animation_event_crosses_frame_candidate_00543460(t, 5, 12.0f, speed)) {
                request_spatial_actor_sound_bank12(t, 0x17, 0);
            } else if (animation_event_crosses_frame_candidate_00543460(t, 5, 26.0f, speed)) {
                request_spatial_actor_sound_bank12(t, 0x17, 0);
            }
        }
    }
}
