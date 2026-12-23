/* FILE 1 ONLY | game > player > motion events > motion_event_sets_f1.c */
/* GAME.BIN (File 1): the motion events of motion sets 5, 6 and 8 (motion_events.c picks the set; File 2's are in
   game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c). */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "vu0.h"
#include "game_not_sorted_yet_types.h"

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x8 - 0x0];
    u8 unk8;                    /* 0x8 */
    u8 unk9;                    /* 0x9 */
    u8 unkA;                    /* 0xA */
    u8 padB[0x1E4 - 0xB];
    ThingLayer layers[4];       /* 0x1E4 */
    u8 pad264[0xBCD - 0x264];
    u8 unkBCD;                  /* 0xBCD */
    u8 padBCE[0xCE2 - 0xBCE];
    u8 unkCE2;                  /* 0xCE2 */
    u8 padCE3[0xF78 - 0xCE3];
    s32 unkF78;                 /* 0xF78 */
    u8 padF7C[0xF80 - 0xF7C];
    s32 unkF80;                 /* 0xF80 */
} MotionActor;

void MotEvent_Attack(s32 frame, MotionActor *t, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, MotionActor *t, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep(s32 frame, MotionActor *t, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, MotionActor *t, s32 n, s32 base, f32 speed);
void request_sound_on_frame_crossing(s32 frame, MotionActor *t, s32 unused, s32 se, f32 speed);

/* Plays the footsteps, sounds, effects and attack events of the motions in motion set 6 as their listed frames
   pass.
   File 1 only. */
void MotionEvents_Set6(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].motion) {
    case 0x65:
        MotEvent_Footstep(0x2E, t, 0, speed);
        MotEvent_Footstep(0x66, t, 0, speed);
        MotEvent_Effect(0x2E, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x66, t, 6, 0x82, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1C, t, 0, speed);
        MotEvent_Footstep(0x46, t, 0, speed);
        MotEvent_Footstep(0x72, t, 0, speed);
        MotEvent_Footstep(0xA0, t, 0, speed);
        MotEvent_Effect(0x1C, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x46, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x72, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA0, t, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x14, t, 1, speed);
        MotEvent_Footstep(0x2A, t, 1, speed);
        MotEvent_Sound(0x2E, t, 2, 8, speed);
        MotEvent_Effect(0x14, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x2A, t, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, t, 0, speed);
        MotEvent_Footstep(0x18, t, 0, speed);
        break;
    case 0x172:
        MotEvent_Footstep(0x14, t, 0, speed);
        break;
    case 0x174:
        MotEvent_Footstep(0x10, t, 0, speed);
        break;
    case 0x12C:
        MotEvent_Footstep(0xE, t, 0, speed);
        MotEvent_Sound(0x10, t, 2, 3, speed);
        break;
    case 0x12D:
        request_sound_on_frame_crossing(0xE, t, 0, 1, speed);
        MotEvent_Sound(0xE, t, 2, 3, speed);
        MotEvent_Attack(0xA, t, 2, 0, speed);
        MotEvent_Attack(0x12, t, 3, 0, speed);
        break;
    case 0x12E:
        request_sound_on_frame_crossing(0x12, t, 0, 1, speed);
        MotEvent_Sound(0x12, t, 2, 3, speed);
        MotEvent_Attack(0xE, t, 2, 0, speed);
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    case 0x12F:
        request_sound_on_frame_crossing(0xA, t, 0, 1, speed);
        MotEvent_Sound(0xA, t, 2, 3, speed);
        MotEvent_Attack(6, t, 2, 0, speed);
        MotEvent_Attack(0xE, t, 3, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x173:
    case 0x175:
    case 0x176:
    case 0x177:
    case 0x178:
    case 0x179:
        break;
    }
    switch ((u16)t->layers[0].motion) {
    case 0x17A:
        MotEvent_Footstep(4, t, 0, speed);
        MotEvent_Footstep(0x1A, t, 0, speed);
        break;
    case 0x17B:
        MotEvent_Footstep(0x14, t, 0, speed);
        MotEvent_Footstep(0x24, t, 0, speed);
        break;
    }
}

/* Plays the footsteps, sounds and effects of the motions in motion set 8 as their listed frames pass.
   File 1 only. */
void MotionEvents_Set8(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].motion) {
    case 0x65:
        MotEvent_Footstep(0x24, t, 0, speed);
        MotEvent_Footstep(0x4C, t, 0, speed);
        MotEvent_Effect(0x24, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x4C, t, 6, 0x82, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x16, t, 0, speed);
        MotEvent_Footstep(0x4E, t, 0, speed);
        MotEvent_Footstep(0x84, t, 0, speed);
        MotEvent_Footstep(0xB4, t, 0, speed);
        MotEvent_Effect(0x16, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x4E, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x84, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xB4, t, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1A, t, 1, speed);
        MotEvent_Footstep(0x32, t, 1, speed);
        MotEvent_Footstep(0x4A, t, 1, speed);
        MotEvent_Sound(0x34, t, 2, 8, speed);
        MotEvent_Effect(0x1A, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x32, t, 6, 0x82, 0, speed);
        MotEvent_Effect(0x4A, t, 6, 0x81, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, t, 0, speed);
        MotEvent_Footstep(0x18, t, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x125:
    case 0x173:
    case 0x177:
    case 0x179:
        break;
    case 0x12C:
        MotEvent_Sound(0xA, t, 0, 0x10, speed);
        MotEvent_Footstep(0xE, t, 0, speed);
        MotEvent_Footstep(0x10, t, 0, speed);
        MotEvent_Footstep(0x20, t, 4, speed);
        break;
    case 0x12D:
        MotEvent_Footstep(4, t, 4, speed);
        MotEvent_Footstep(8, t, 4, speed);
        MotEvent_Footstep(0x16, t, 4, speed);
        MotEvent_Footstep(0x24, t, 4, speed);
        MotEvent_Footstep(0x30, t, 4, speed);
        MotEvent_Footstep(0x3E, t, 4, speed);
        break;
    case 0x12E:
        MotEvent_Footstep(0xC, t, 0, speed);
        MotEvent_Footstep(0x1E, t, 0, speed);
        MotEvent_Footstep(0x2A, t, 0, speed);
        break;
    }
}

/* Plays the footsteps, sounds, effects and attack events of the motions in motion set 5 as their listed frames
   pass.
   File 1 only. */
void MotionEvents_Set5(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].motion) {
    case 0x65:
        MotEvent_Footstep(0x18, t, 0, speed);
        MotEvent_Footstep(0x46, t, 0, speed);
        MotEvent_Footstep(0x74, t, 0, speed);
        MotEvent_Effect(0x18, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x46, t, 6, 0x82, 0, speed);
        MotEvent_Effect(0x74, t, 6, 0x81, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1C, t, 0, speed);
        MotEvent_Footstep(0x46, t, 0, speed);
        MotEvent_Footstep(0x72, t, 0, speed);
        MotEvent_Footstep(0xA0, t, 0, speed);
        MotEvent_Effect(0x1C, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x46, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x72, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA0, t, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1E, t, 1, speed);
        MotEvent_Footstep(0x36, t, 1, speed);
        MotEvent_Sound(0x2A, t, 2, 8, speed);
        MotEvent_Effect(0x1E, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x36, t, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, t, 0, speed);
        MotEvent_Footstep(0x18, t, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x125:
    case 0x126:
        break;
    case 0x12D:
        MotEvent_Footstep(0x18, t, 0, speed);
        MotEvent_Footstep(0x2A, t, 0, speed);
        MotEvent_Footstep(0x4E, t, 0, speed);
        MotEvent_Sound(0xE, t, 2, 3, speed);
        if (t->unk9 == 0xF) {
            MotEvent_Attack(0xA, t, 0, 0x79, speed);
        } else {
            MotEvent_Attack(0xA, t, 0, 0x7D, speed);
        }
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    }
}
