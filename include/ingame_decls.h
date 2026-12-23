/* BOTH GAMES | include > ingame_decls.h */
#ifndef INGAME_DECLS_H
#define INGAME_DECLS_H

#include "common.h"
#include "model.h"
#include "system.h"

extern f32 D_00239D9C; /* 0.001 */
extern f32 D_00239DA0; /* 4 / 3 */
extern u8 gPlayers[8][0x10E0];
extern u8 *D_00360104[]; /* [0]: 16 objects of 0x11A0 bytes */
s32 Render_GetState(u8 cmd);
void RoomItems_DrawAll(void);
void Shot_DrawAll(void);
void Actor_DrawSecondaryList(void);
void DrawCb_RunFrame(void);
void Brightness_DrawTint(void);
void Backdrop_DrawBarsAndFade(void);
extern MotionEntry D_00355A40[];
extern MotionEntry *D_00356850[];
extern MotionEntry *D_0034F680[];
extern u8 D_005E4800[]; /* (GAME.BIN) */
extern u8 D_005A04C0[]; /* (GAME.BIN) */
void draw_actor_node_axes(DrawObjFull *obj);
extern RoomObjModel D_0039A3D0;
extern u8 gMaterials[][0x4C];
s32 flExecuteClay(u32 n, s32 unused);
void reset_texture_matrix(void);
void flSetMatrixList();
s32 DrawCb_AddByCameraDistance(void *fn, void *arg, f32 *pos);
s32 flExecuteClay(u32 n, s32 unused);
s32 flPS2DmaAddQueue(u32 entry, DmaQueue *q);
s32 flPS2SendRenderState_ALPHA(u32 state, u32 context);
extern Slot1468 D_00389750; /* the shadow model */
extern s16 D_0038A774[][16]; /* (0x20 bytes each) [0]: the model part */
s16 Effect_FindModelIndex(s16 id);
extern f32 D_00470910[4]; /* the room's offset */
extern f32 gCameraPos[3]; /* the camera */
void add_matrix_translation_xyz(Mat44 *m, f32 x, f32 y, f32 z);
void flmatScaleVector33(f32 *m, const f32 *scale);
u16 get_yaw_between_points(const f32 *a, const f32 *b);
u16 get_pitch_between_points(const f32 *a, const f32 *b);
u16 get_matrix_yaw(const f32 *m);
f32 flFraction(f32 x);
extern f32 gCameraTarget[3]; /* the camera's target */
s32 DrawCb_AddByCameraDistance(void *fn, void *arg, f32 *pos);

f32 truncate_float(f32 x);     /* (engine maths) */

#endif
