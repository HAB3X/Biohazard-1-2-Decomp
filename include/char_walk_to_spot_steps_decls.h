/* BOTH GAMES | include > char_walk_to_spot_steps_decls.h */
#ifndef CHAR_WALK_TO_SPOT_STEPS_DECLS_H
#define CHAR_WALK_TO_SPOT_STEPS_DECLS_H

#include "common.h"
#include "thing.h"
#include "game_not_sorted_yet_types.h"
#include "game_types.h"
#include "effect_parts.h"
#include "struck_f2.h"


typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x1 */
    s16 unk2;           /* 0x2: its model */
    u32 unk4;           /* 0x4: flags */
    Obj250L *owner;     /* 0x8 */
} ContactPart;

typedef struct {
    u8 unk0[4];
    u8 unk4;            /* 0x4: model */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6: id */
    u8 unk7;
} ContactPartDef;

typedef struct {
    u8 unk0[0xC];
    u16 nparts;         /* 0xC */
    u8 unkE[4];
    s16 unk12;          /* 0x12: its time */
} ContactDef;


s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void or_primary_motion_track_flags_82(DrawObjFull *o);
s32 flCalcTransVelocity(f32 t0, f32 t1, f32 *out, FlBone *b);
extern f32 kGpTwoPi;
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 elapsed, f32 total);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
extern u32 D_006DC3E0[4];
s32 Motion_PassesFrame(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
extern u32 D_006DC3F0[4];
extern Thing gEnemyPool[50];
extern u32 D_006DC400[4];
extern SetSlotByte D_0071A031[];
s32 Player_SetHealthClass(DrawObjFull *obj);
extern u8 D_006DC1B8[];
extern u8 D_006FBAD0[];
extern u8 D_006FBAD8[];
extern u8 D_006FBAE0[];
void PoseJob_FinishForPlayer(DrawObjFull *o);
void Scenario_RunSpecialStep(void *a);
#endif
