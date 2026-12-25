/* BOTH GAMES | include > collision_and_npc_movement_decls.h */
#ifndef COLLISION_AND_NPC_MOVEMENT_DECLS_H
#define COLLISION_AND_NPC_MOVEMENT_DECLS_H

#include "common.h"
#include "pose_anchor_tasks.h"
#include "zone.h"

/* The head every character and thing shares. */
typedef struct {
    s8 active;
    s8 visible;
    u8 type;            /* 0x2: 0 a player, 2 an enemy */
    u8 unk3[0x141 - 0x3];
    u8 unk141;          /* 0x141: (a state) */
    u8 unk142;
    u8 unk143;          /* 0x143: flags */
} HitHead;

s32 admit_collision_proxy_by_actor_class_policy_and_local_identity_candidate(Zone *z, DrawObjFull *o);
void Npc_WayRunTo(DrawObjFull *o);
void tick_FB7_three_explicit_yaw_alignment_and_control_request_completion_candidate(DrawObjFull *o);
void run_step_0f_until_within_50(DrawObjFull *o);
void run_step_10_until_within_50(DrawObjFull *o);
void Npc_WayUseZone(DrawObjFull *o);
void Npc_WayBackAwayTo(DrawObjFull *o);
void Npc_WayStep48Or49(DrawObjFull *o);
void Npc_WayStartAiming(DrawObjFull *o);
void Npc_WayAimAndFire(DrawObjFull *o);
void Npc_WayLowerGun(DrawObjFull *o);
void Npc_WayFireRepeatedly(DrawObjFull *o);
void Npc_WayTurnToFacing(DrawObjFull *o);
void Npc_WayTurnThenRun(DrawObjFull *o);
/* Char_MapFrameToMotion and Char_GetMotionEndFrame are declared as the game's code for Char_GetStrideFrame was built:
   the motion first as a u16, then an s32 (the definitions in player code take them the other way round). With the
   definitions' forms Char_GetStrideFrame is 205 instructions against 204. */
f32 Char_MapFrameToMotion(DrawObjFull *o, u16 id, s32 c);
f32 Char_GetMotionEndFrame(DrawObjFull *o, u16 id, s32 c);
void Hit_RollReactionFlag(HitHead *o, void *hit);
void Hit_ChangeReaction3To9(HitHead *o);

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);

void Vec3_Add(f32 *out, const f32 *a, const f32 *b);


extern Vec3 D_006D5490;

s32 Segment_IsNearPoint(f32 r, const f32 *a, const f32 *b, const f32 *p, f32 *unused);

#endif
