/* BOTH GAMES | include > motionbank.h */
#ifndef MOTIONBANK_H
#define MOTIONBANK_H
#include "common.h"
#include "thing.h"

/* An actor as the two-bank motion dispatcher reads it: its motion layers and the few members its conditions test. */
typedef struct {
    u8 pad0[0x2 - 0x0];
    u8 unk2;            /* 0x2 */
    u8 pad3[0x1E4 - 0x3];
    ThingLayer layers[4];   /* 0x1E4 */
    u8 pad264[0x54B - 0x264];
    u8 unk54B;            /* 0x54B */
    u8 pad54C[0xBBC - 0x54C];
    s32 unkBBC;           /* 0xBBC */
    u8 padBC0[0xCB8 - 0xBC0];
    u16 unkCB8;           /* 0xCB8 */
    u8 padCBA[0xCBD - 0xCBA];
    u8 unkCBD;            /* 0xCBD */
} BankMotionActor;

extern u32 gWeapons[][17];

void MotEvent_Attack(s32 frame, BankMotionActor *t, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, BankMotionActor *t, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Sound(s32 frame, BankMotionActor *t, s32 n, s32 base, f32 speed);
void MotionEvents_005755B0(BankMotionActor *t, f32 speed);
void MotEvent_SetHeldWeaponEffectTimer(s32 frame, BankMotionActor *t, s32 unused,
        f32 speed);
void MotEvent_SelectWeaponMotionSet(s32 frame, BankMotionActor *t, s32 what, s32 unused,
        f32 speed);
void request_sound_on_frame_crossing(s32 frame, BankMotionActor *t, s32 unused, s32 se, f32 speed);
void door_sound_on_frame_crossing(s32 frame, BankMotionActor *t, s32 a, f32 speed);
void request_bank2_sound_on_frame_crossing(s32 frame, BankMotionActor *t, s32 a, f32 speed);
void Actor_SoundAtFrame(s32 frame, BankMotionActor *t, s32 id, s32 arg, f32 speed);
void Actor_SoundAtMainFrame(s32 frame, BankMotionActor *t, s32 a, s32 b, f32 speed);
void Actor_RandomSoundAtFrame(s32 frame, BankMotionActor *t, s32 n, s32 base, f32 speed);

#endif
