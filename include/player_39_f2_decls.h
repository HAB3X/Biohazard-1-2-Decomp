/* FILE 2 ONLY | include > player_39_f2_decls.h */
#ifndef PLAYER_39_F2_DECLS_H
#define PLAYER_39_F2_DECLS_H

#include "common.h"
#include "world_state.h"
#include "motion.h"
#include "motion_ref.h"
#include "npc.h"

void interpolate_position_smooth(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void Angle_Ease(s16 *out, s16 *v, s16 *to, f32 a, f32 b);
extern u8 D_006D5970[];
extern f32 kWheelTwoPi;
extern u8 D_007530B2[];
void Actor_StartMotionOnAllTracks(DrawObjFull *o, MotionSet *ms, s32 motion, f32 start,
f32 blend);
void Msg_MarkPlayerAcknowledged(u8 slot, u16 *ack);
extern u8 D_24A414[2];
extern u8 D_24A418[2];
#ifdef NON_MATCHING
s8 Actor_AdvanceMotionTracks(DrawObjFull *a, f32 speed);
void Actor_SetTrackRestartMarks(DrawObjFull *a);
#endif
#ifdef NON_MATCHING
void Char_SaveStart(DrawObjFull *a);


s32 Char_TakeMotionChange(DrawObjFull *a);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_StartMotionRef(DrawObjFull *a, f32 start, f32 blend, MotRef *ref);
void or_primary_motion_track_flags_82(DrawObjFull *a);
void interpolate_position_smooth(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void Angle_Ease(s16 *out, s16 *v, s16 *to, f32 a, f32 b);
void InteractionJob_FinishForPlayerF2(Thing *a);
extern u8 D_006D5970[];
extern f32 kWheelTwoPi;
#endif

extern f32 D_006D58F0[][6];
s32 Player_GetHealthLevel(s32);
void Char_SendUpdate(DrawObjFull *o, u8 kind);

extern u8 D_003F3090[];
extern u8 D_0048D990[];
Npc *Npc_Alloc(s32 back);
u8 Npc_ClaimAttachmentSlot(void);
void reset_player_frame_and_step(DrawObjFull *a);
void Actor_DrawByKind(void *a);

#endif
