/* FILE 2 ONLY | game > player > motion events > motion_events_paired_long_f2.c */
/* The footstep and node effect of the long paired motions 1 and 2, and 0x33 and 0x34 (File 2). */
#include "common.h"
#include "object.h"
#include "motion_events_paired_long_f2_decls.h"

void Actor_SoundAtFrame(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);

/* Plays the footstep and the node effect of motions 1 and 2 (frame 0x16) and 0x33 and 0x34 (frame 0x18).
   File 2 only. */
void func_005774F0(DrawObjFull *o, f32 speed) {
    switch (o->motionTracks[1].motion) {
    case 1:
    case 2:
        Actor_SoundAtFrame(0x16, o, 2, 0, speed);
        MotEvent_SpawnEffect41(0x16, o, 0, speed);
        break;
    case 0x33:
    case 0x34:
        Actor_SoundAtFrame(0x18, o, 2, 0, speed);
        MotEvent_SpawnEffect41(0x18, o, 0, speed);
        break;
    }
}

/* Plays the footstep and the node effect of motions 1 and 2 (frame 0x16) and 0x33 and 0x34 (frame 0x18).
   File 2 only. */
void func_00578840(DrawObjFull *o, f32 speed) {
    switch (o->motionTracks[1].motion) {
    case 1:
    case 2:
        Actor_SoundAtFrame(0x16, o, 2, 0, speed);
        MotEvent_SpawnEffect41(0x16, o, 0, speed);
        break;
    case 0x33:
    case 0x34:
        Actor_SoundAtFrame(0x18, o, 2, 0, speed);
        MotEvent_SpawnEffect41(0x18, o, 0, speed);
        break;
    }
}

/* Plays the footstep and the node effect of motions 1 and 2 (frame 0x16) and 0x33 and 0x34 (frame 0x18).
   File 2 only. */
void func_00578900(DrawObjFull *o, f32 speed) {
    switch (o->motionTracks[1].motion) {
    case 1:
    case 2:
        Actor_SoundAtFrame(0x16, o, 2, 0, speed);
        MotEvent_SpawnEffect41(0x16, o, 0, speed);
        break;
    case 0x33:
    case 0x34:
        Actor_SoundAtFrame(0x18, o, 2, 0, speed);
        MotEvent_SpawnEffect41(0x18, o, 0, speed);
        break;
    }
}
