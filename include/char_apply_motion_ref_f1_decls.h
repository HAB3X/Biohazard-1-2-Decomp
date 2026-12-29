/* FILE 1 ONLY | include > char_apply_motion_ref_f1_decls.h */
#ifndef CHAR_APPLY_MOTION_REF_F1_DECLS_H
#define CHAR_APPLY_MOTION_REF_F1_DECLS_H

#include "common.h"
#include "object.h"
#include "motion_ref.h"
#include "vu0.h"

/* A move: its distance and its length in frames. */
typedef struct {
    f32 v[4];
    s32 frames;         /* 0x10 */
} MotMove;

typedef struct {
    f32 x, y, z, w;
} MoveVec;

extern f32 D_0023A8E0;          /* how many frames longer a player's blend is after mark 0x20 */
extern s32 *D_006E7C30[];       /* per character */
extern MotMove **D_006E7C50[];  /* per character */

void Char_UnpackMotionRef(DrawObjFull *o, MotInfo *info, MotRef *m);
void Char_OrMotionTrackEvents(DrawObjFull *o, s8 bits);
void *Char_GetMotionSet(DrawObjFull *o, s8 set);
/* match: the track comes last here (it is fourth where the function is defined): the original works out the two times
   before it. */
s32 Actor_StartMotionTrack(DrawObjFull *o, void *ms, s32 motion, f32 start, f32 blend, s32 track);
void find_and_clear_animation_track_links(void *bone, s32 track);
void *memset(void *dst, s32 c, u32 n);

void Char_ApplyMotionRef(DrawObjFull *o, MotRef *m, f32 a, f32 b);

#endif
