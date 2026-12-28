/* BOTH GAMES | include > scissortail_leap_and_grab_decls.h */
#ifndef SCISSORTAIL_LEAP_AND_GRAB_DECLS_H
#define SCISSORTAIL_LEAP_AND_GRAB_DECLS_H

#include "common.h"
#include "thing.h"
#include "scissortail.h"
typedef struct SndOwner SndOwner;

typedef struct {
    u8 pad0[0xD0];
    f32 fallAccel;      /* 0xD0 */
    u8 padD4[0x1EC - 0xD4];
    f32 endFrame;       /* 0x1EC */
    u8 pad1F0[VER(0xD00, 0xD18) - 0x1F0];
    f32 normal[3];      /* 0xD00 / 0xD18 */
    u8 padD0C[0xD18 - 0xD0C];
    f32 tilt[4];        /* 0xD18 */
} WallLeapView;

typedef struct {
    u8 pad0[0xA8];
    f32 leap[3];        /* 0xA8: how far it moves each frame */
    u8 padB4[0x115 - 0xB4];
    u8 bits;            /* 0x115: bit 0 */
    u8 pad116[VER(0xB1E, 0xB36) - 0x116];
    u8 canGrab;         /* 0xB1E / 0xB36 */
    u8 inFront;         /* 0xB1F / 0xB37 */
    u8 padB20[VER(0xD28, 0xD40) - VER(0xB20, 0xB38)];
    f32 landY;          /* 0xD28 / 0xD40 */
} ScissortailLeapView;

#ifndef VERSION_F2
/* Two leap lengths as one value. */
typedef struct {
    f32 v[2];
} RangePair __attribute__((aligned(8)));

/* The leap's reach for act[3] 0 and 1 (300 and 700 game units).
   match: read as one 8-byte pair, as the original copies it. */
extern RangePair D_0023ACB8;
#endif

extern u8 gFrameStep;
extern f32 kTwoPi;
extern Vec3 D_006DE6F0;
extern f32 D_00239D7C;
extern f32 D_00239E20;
void Scissortail_StartMotion(Thing *t, s32 id);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
extern f32 D_00239D30;
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void Quat_AlignToAxis(f32 *q, f32 *v, s8 mode);
s16 S16_ClampAbs(s16 v, s16 limit);
void Sound_StartFromBank(SndOwner *owner, s32 id, u8 table);
s32 Enemy_TakeTouchedAsTarget(Thing *t);
s32 Char_IsInFrontOf(DrawObjFull *o, DrawObjFull *p, s8 how);
void Scissortail_SetAction(Thing *t, s32 act, s32 step);
void Scissortail_ReactToTarget(Thing *t);
extern Vec3 D_006DE700;
s8 Enemy_BothOnUnmarkedFloor(Thing *t);
#endif
