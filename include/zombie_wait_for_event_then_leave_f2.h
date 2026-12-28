/* FILE 2 ONLY | include > zombie_wait_for_event_then_leave_f2.h */
#ifndef ZOMBIE_WAIT_FOR_EVENT_THEN_LEAVE_F2_H
#define ZOMBIE_WAIT_FOR_EVENT_THEN_LEAVE_F2_H

#include "object.h"
#include "thing.h"
#include "common.h"
#include "vu0.h"

/* A zombie, as far as its wait for an event. */
typedef struct {
    u8 unk0;
    u8 visible;         /* 0x01 */
    u8 unk2[6];
    u8 act[4];          /* 0x08 */
    u8 unkC[0x32 - 0xC];
    u8 unk32;
    u8 unk33[5];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x4E];
    s16 rotY;           /* 0x92 */
    u8 unk94[0xCC - 0x94];
    f32 rate;           /* 0xCC */
    f32 rateIn;         /* 0xD0 */
    u8 unkD4[0x546 - 0xD4];
    s16 unk546;
    u8 unk548[0xBBD - 0x548];
    u8 unkBBD;
    u8 unkBBE[0xBC9 - 0xBBE];
    u8 event;           /* 0xBC9 */
    u8 unkBCA;
    u8 speed;           /* 0xBCB */
    u8 unkBCC[0xC9E - 0xBCC];
    u8 unkC9E;
    u8 unkC9F[0xCB0 - 0xC9F];
    s32 flags;          /* 0xCB0 */
} EventZombie;

extern u32 gEventFlags[];
extern Vec3 D_006E5670;
extern f32 kTwoPi;

u16 random_number();
void Zombie_SetMotionFromFrame(Thing *, s32, s8, f32);
void Actor_SetTrackRestartMarks();
s8 Actor_AdvanceMotionTracks(DrawObjFull *, f32);
void Zombie_SetMotionBlend();

void Zombie_WaitForEventThenLeave(EventZombie *o);

#endif
