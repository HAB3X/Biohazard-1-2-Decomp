/* BOTH GAMES | include > effect_release_copies_f1_decls.h */
#ifndef EFFECT_RELEASE_COPIES_F1_DECLS_H
#define EFFECT_RELEASE_COPIES_F1_DECLS_H

#include "common.h"

typedef struct {
    u8 pad0[5];
    u8 phase;
    u8 pad6[0x18 - 6];
    s16 rot[3];
    u8 pad1E[2];
    f32 pos[3];
    u8 pad2C[4];
    f32 mtx[16];
    s32 **model[1];
    u8 pad74[0x1150 - 0x74];
    u8 track[0x2C];
    u32 motion;
    u8 pad1180[0x118C - 0x1180];
    u32 flags;
} TimelineActor;
void evaluate_timeline_pose_as_single_key_or_quadratic_position_and_degree_angles(TimelineActor *o);

#endif
