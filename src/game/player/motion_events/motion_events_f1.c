/* FILE 1 ONLY | game > player > motion events > motion_events_f1.c */
/* File 1's motion-event list of other-character kind 1 (Char_RunMotionEvents, motion_events.c).

   The lists follow motion_events.c's file top (an animation is a "motion"; an event fires on the game frame the
   animation passes its animation frame; the comment over each case counts what fires).

   Games: File 1 only.
   Versions: Japanese. */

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
    u8 pad550[CHR(0xCA8) - CHR(0x550)];
    u16 unkCA8;                 /* 0xCA8: the weapon in hand */
} MotionActor;

void MotEvent_Attack(s32 frame, MotionActor *t, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, MotionActor *t, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep(s32 frame, MotionActor *t, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, MotionActor *t, s32 n, s32 base, f32 speed);

/* File 1's motion events of kind 1 (a zombie: a character paired with or hit by a zombie plays animations from the
   zombie's set; see Char_RunMotionEvents): footsteps, sounds, attack events and effects of eighteen animations (4 to
   0x20) and their twins 0x32 higher.
   When the game runs it: once a frame for a character playing that kind's animations (Char_RunMotionEvents).
   In: t, the character; speed. Out: nothing. File 2's copy is MotionEvents_005764C0 (motion_events_f2.c).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void MotEvent_RunEighteenPairedMotions(MotionActor *t, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch ((u16)t->layers[1].motion) {
    /* 1 sound, 1 attack event. */
    case 4:
    case 0x36:
        MotEvent_Sound(0, t, 2, 3, speed);
        MotEvent_Attack(0xA, t, 0, 0x7A, speed);
        break;
    /* 1 effect, 1 attack event. */
    case 5:
    case 0x37:
        MotEvent_Effect(0x8E, t, 1, 0, 0, speed);
        MotEvent_Attack(0x90, t, 0, 0x7A, speed);
        break;
    /* 1 footstep. */
    case 6:
    case 0x38:
        MotEvent_Footstep(0x4C, t, 2, speed);
        break;
    /* 1 sound, 1 attack event. */
    case 7:
    case 0x39:
        MotEvent_Sound(0x3C, t, 2, 3, speed);
        MotEvent_Attack(0x50, t, 0, 0x7C, speed);
        break;
    /* 1 effect, 1 attack event. */
    case 8:
    case 0x3A:
        MotEvent_Effect(0x64, t, 1, 0, 0, speed);
        MotEvent_Attack(0x66, t, 0, 0x7C, speed);
        break;
    /* 1 effect. */
    case 9:
    case 0x3B:
        MotEvent_Effect(0x42, t, 0, 0x11, 3, speed);
        break;
    /* 1 sound, 1 attack event. */
    case 0xB:
    case 0x3D:
        MotEvent_Sound(0x2E, t, 2, 3, speed);
        MotEvent_Attack(0x28, t, 0, 0x7B, speed);
        break;
    /* 1 effect, 1 attack event. */
    case 0xC:
    case 0x3E:
        MotEvent_Effect(0x6E, t, 1, 0, 0, speed);
        MotEvent_Attack(0x70, t, 0, 0x7B, speed);
        break;
    /* 1 footstep. */
    case 0xD:
    case 0x3F:
        MotEvent_Footstep(0x90, t, 2, speed);
        break;
    /* 1 sound. */
    case 0x10:
    case 0x42:
        MotEvent_Sound(0x3C, t, 2, 3, speed);
        break;
    /* 1 sound. */
    case 0x11:
    case 0x43:
        MotEvent_Sound(0x46, t, 2, 3, speed);
        break;
    /* 1 effect. */
    case 0x12:
    case 0x44:
        MotEvent_Effect(0x1A, t, 0, 0xC, 1, speed);
        break;
    /* 1 effect. */
    case 0x13:
    case 0x45:
        MotEvent_Effect(0x1A, t, 0, 0x10, 1, speed);
        break;
    /* 1 effect. */
    case 0x14:
    case 0x46:
        MotEvent_Effect(0x26, t, 0, 0xC, 2, speed);
        break;
    /* 1 effect. */
    case 0x15:
    case 0x47:
        MotEvent_Effect(0x26, t, 0, 0x10, 2, speed);
        break;
    /* 4 effects. */
    case 0x1A:
    case 0x4C:
        MotEvent_Effect(0x15, t, 0, 5, 4, speed);
        MotEvent_Effect(0x25, t, 0, 5, 4, speed);
        MotEvent_Effect(0x34, t, 0, 5, 4, speed);
        MotEvent_Effect(0x45, t, 0, 5, 4, speed);
        break;
    /* Same events as motion 0x14. */
    case 0x1E:
    case 0x50:
        MotEvent_Effect(0x26, t, 0, 0xC, 2, speed);
        break;
    /* Same events as motion 0x12. */
    case 0x20:
    case 0x52:
        MotEvent_Effect(0x1A, t, 0, 0xC, 1, speed);
        break;
    }
}
