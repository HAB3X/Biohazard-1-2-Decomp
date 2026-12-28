/* BOTH GAMES | include > actor_start_track_of_bank_f1_decls.h */
#ifndef ACTOR_START_TRACK_OF_BANK_F1_DECLS_H
#define ACTOR_START_TRACK_OF_BANK_F1_DECLS_H

#include "common.h"
#include "object.h"

/* A set of motions: how many layers, and the motions' numbers. */
typedef struct {
    u8 first;           /* 0x00 */
    u8 count;           /* 0x01 */
    u8 kind;            /* 0x02 */
    u8 unk3;
    u16 id[2000];       /* 0x04 */
    u16 at[1];          /* 0xFA4 */
} MotionIdSet;

/* A motion set from one of its motions on, as far as the second list. */
typedef struct {
    u16 unk0[2000];
    u16 at;
} MotionIdSetTail;

f32 flGetMotionSetTime();
s8 flGetMotionSetLoopInfo(s32 m, f32 *restart);
/* match: flSetMotionEx and find_and_clear_animation_track_links have no prototype here, as their caller saw them */
s32 Anim_PoseLayer(f32 frame, FlBone *root, s32 id); /* match: the frame is worked out first */

#endif
