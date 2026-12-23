/* BOTH GAMES | include > player_decls.h */
#ifndef PLAYER_DECLS_H
#define PLAYER_DECLS_H

#include "common.h"
#include "model.h"
#include "npc.h"

extern Thing gEnemyPool[50];
extern f32 D_00239DC8; /* the % at which the virus is full */
extern Npc gNpcPool[];
extern f32 gCameraTarget[3]; /* what it looks at */
extern s16 gRoomItemCount[][0x1E]; /* per item: (+0) ... */
extern s8 D_00389694[];
extern s16 *D_006E72E0[]; /* by the action's kind: [condition * 5 + heavy] */
extern s16 *D_006E7690[]; /* (the same while 0xBA0 & 0x2000) */
Thing *Char_FindEnemyInView(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);
void flCalcTransSISub(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
s16 Angle_GetTurnStep();
void Char_MoveCollSphere(DrawObjFull *o);
u16 RoomSound_FindAtPoint(f32 *p);
s32 Char_PoisonGivesOffEffect(DrawObjFull *o);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
s32 Char_ItemActionBlocked(DrawObjFull *o, u8 what);
s32 Char_HandleJointRequest(DrawObjFull *o);
void Char_StepComputerRun(DrawObjFull *o);
void func_005C41A0(DrawObjFull *o);
s32 Grid_ShortenSegment(const f32 *from,
const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void dispatch_first_proxy_outside_polygon(f32 *pos, void *o, u8 a);
s32 ready_held_item_use(DrawObjFull *o);
void Npc_TakePartnerThroughDoor(DrawObjFull *o);
void set_head_node_height_by_mode(DrawObjFull *o, u8 mode);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Player_PutAwayHandItem(DrawObjFull *o);
s32 override_hit_reaction(DrawObjFull *o);
DrawObjFull *Npc_FindInUseByModel(s32 i);
u8 Char_ClassifyFloorSlope(DrawObjFull *o);
f32 Char_MapFrameToMotion(DrawObjFull *o, s32 id, u16 which);
f32 Char_GetStrideFrame(DrawObjFull *o, u16 motion);
void Char_TakeStepMove(DrawObjFull *o);
s32 flCalcTransVelocity(f32 t0, f32 t1, f32 *out, FlBone *b);
s32 Motion_PassesFrame(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
void start_motion_with_second_motion(DrawObjFull *o, s16 id, s16 id2,
f32 w);
s32 advance_four_tracks_then_blend(DrawObjFull *o,
f32 speed, f32 w);
s32 advance_track_and_extract_motion(DrawObjFull *o, u16 layer, f32 speed);
void Char_FindFloor(Actor *o, f32 *p, s32 want);
void Char_Breathe(DrawObjFull *o, f32 s);
#ifdef VERSION_F2
extern u32 D_00728520[];
extern f32 D_00728480[];
void func_00633540(DrawObjFull *o, s32 a);
void func_7DC7A0(DrawObjFull *o);
#endif
#ifdef VERSION_F2
extern u16 D_0038AE12[];
#endif
#ifdef VERSION_F2
Thing *func_006328D0(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);
#endif
typedef struct {
    u16 bones;
    u16 flags;
    s16 aim;
    s16 pos;
    s16 reach;
    s16 ofs;
    s16 lim;
    s16 decay;
    s16 pull;
} EyeDef;
typedef struct {
    u8 unk0[4];
    f32 crit;
    u8 unk8[0x44 - 8];
} WeaponDef;
typedef struct {
    s32 corner[4][2];
    s32 top;
    s32 bottom;
} PickShape;
typedef struct {
    u8 unk0;
    u8 thing;
    u8 unk2[0x60 - 0x2];
} SetThing;
typedef struct {
    u8 heavy;
    u8 unk1;
    u8 unk2[0x42];
} WeaponTurn;
typedef struct {
    s8 active;
    u8 unk1[7];
    u8 state;
    u8 unk9[3];
    s16 timer;
    u8 unkE[0x28 - 0xE];
    DrawObjFull *owner;
} HandTask;
extern EyeDef D_006DB6E0[];
extern WeaponDef D_006E5948[];
extern PickShape D_006EF080[];
extern SetThing gEnemySets[];
extern WeaponTurn D_006E5944[];
void Task_HideTakenItem(HandTask *t);

#ifdef VERSION_F2
/* File 2's own versions of three helpers Player_Step calls (two still assembly). */
void func_005C8A00(DrawObjFull *o);
s32 func_00638F60(DrawObjFull *o, u8 act, u8 step);
void Char_PeriodicSync(DrawObjFull *o);
#endif

#endif
