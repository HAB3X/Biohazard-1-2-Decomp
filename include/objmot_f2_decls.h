/* BOTH GAMES | include > objmot_f2_decls.h */
#ifndef OBJMOT_F2_DECLS_H
#define OBJMOT_F2_DECLS_H

#include "common.h"
#include "model.h"

f32 plFCVFcurveInterpolateHermite(f32 t, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
extern u8 gMaterials[][0x4C];
extern f32 gCameraTarget[];
void flSetSkinTrans();
void flSetMatrixList();
s32 flExecuteClay(u32 n, s32 unused);
extern u8 gPlayers[]; /* eight viewer characters */
s32 gfx_decode_image_dispatch(char *name, void *buf, s32 flags, s32 unused);
void Actor_PoseSkeleton(void *o);
s32 find_and_clear_animation_track_links(FlBone *anim, u16 layer);
f32 flGetMotionSetTime(s32 id);
s8 flGetMotionSetLoopInfo(s32 id, f32 *start);
void Viewer_SetUpLights(void);

#endif
