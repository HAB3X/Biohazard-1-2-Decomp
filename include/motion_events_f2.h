/* FILE 2 ONLY | include > motion_events_f2.h */
#ifndef MOTION_EVENTS_F2_H
#define MOTION_EVENTS_F2_H

#include "common.h"
#include "thing.h"

/* A tentacle tip, as far as its motion. */
typedef struct {
    u8 unk0[0x188];
    s8 inWater;         /* 0x188 */
    u8 unk189[0x69];
    u16 motion;         /* 0x1F2 */
} TipMotionView;

/* A sound of the tentacle tip: on land and in water. */
typedef struct {
    s32 sound[2];
} TipSounds;

extern TipSounds D_00249BF8;
extern TipSounds D_00249C00;
extern TipSounds D_00249C08;

void Enemy_PlaySoundAtFrame(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);

void TentacleTip_PlayMotionEvents(Thing *t, f32 speed);

#endif
