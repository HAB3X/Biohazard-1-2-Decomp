/* FILE 1 ONLY | include > thanatos_scripted_jump_at_target_f1_decls.h */
#ifndef THANATOS_SCRIPTED_JUMP_AT_TARGET_F1_DECLS_H
#define THANATOS_SCRIPTED_JUMP_AT_TARGET_F1_DECLS_H

#include "ver.h"
#include "common.h"
#include "thing.h"

typedef struct {
    u8 pad0[0xCC];
    f32 accel[3];           /* 0xCC */
    u8 padD8[ENM_VER(0xC44, 0xC60) - 0xD8];
    Vec3 goal;              /* 0xC44 / 0xC60 */
    u8 padC50[VER(0xD58, 0xD74) - VER(0xC50, 0xC6C)];
    f32 vel[3];             /* 0xD58 / 0xD74 */
} JumpAtView;

extern u8 gFrameStep;
extern s16 D_0070951C[];
extern s16 D_0070956A[];
extern f32 D_0023C020;
extern f32 D_0023C01C;
extern f32 D_0023C018;
extern Thing *gScriptedThanatosTarget;
extern s16 D_00709522[];
void Enemy_StartMotionForSet(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Mtx_SetAngles(s32 x, s32 y, s32 z, Mat44 *m);
void flvecApplyMat33(void *out, const void *in, const void *m);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
s32 Enemy_PlayVariedSoundAtFrame(s32 frame, void *t, s32 sound, s32 vary, f32 speed);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
void Actor_ClearTrackRestartMarks(Actor *o);
asm void flmatInit(void *lpmat);
void *Effect_SpawnWithCounter(s32 id, Mat44 *m, f32 *ofs, s32 counter);
void Camera_ShakeByKeys(s16 a, u8 b, f32 d, s16 c, s32 mode);
void Camera_AskForKind5View(f32 a, s32 b, s32 c, s16 d);
void Enemy_RecoverFromHit(Thing *t);
#endif
