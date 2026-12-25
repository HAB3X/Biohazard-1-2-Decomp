/* BOTH GAMES | include > door_entry_and_revive_decls.h */
#ifndef DOOR_ENTRY_AND_REVIVE_DECLS_H
#define DOOR_ENTRY_AND_REVIVE_DECLS_H

#include "common.h"
#include "thing.h"
#include "push_and_scripted_decls.h"
#include "struck_f2.h"
#include "room_model_turn.h"


extern u8 D_006DC220[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 start, f32 blend);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void or_primary_motion_track_flags_82(DrawObjFull *o);
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 elapsed, f32 total);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
extern u8 D_0071DC90[];
void Player_StartZModelTask(DrawObjFull *o, u8 a, s32 b);
extern u8 D_0071DD10[];
u8 Char_FindSideOfRoomModel(DrawObjFull *o, s16 angle);
s32 Char_LookUpMotionVariantEntry(DrawObjFull *o, s32 id);
extern u8 D_006DC270[];
extern RoomGridObject gRoomObjects[];
extern u8 D_0071DE98[];
u8 Grid_GetPushSoundF2(u8 id);
extern char D_00752E00[];
extern u8 D_0071DEA0[];
extern s32 gGamePlayFrames[];
extern char D_00752B48[];
extern char D_00752B58[];
extern char D_00752E40[];
extern char D_00752E80[];
extern u8 D_0071DEA8[];
extern char D_00752F60[];
extern u8 D_0071DEB0[];
#define PAIR_TIMER(o) ((o)->timer0)
#endif
