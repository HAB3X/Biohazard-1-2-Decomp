/* BOTH GAMES | include > item_use_and_interaction_jobs_decls.h */
#ifndef ITEM_USE_AND_INTERACTION_JOBS_DECLS_H
#define ITEM_USE_AND_INTERACTION_JOBS_DECLS_H

#include "common.h"
#include "effect_data.h"
#include "character.h"
#include "effect.h"
#include "job.h"
#include "game_not_sorted_yet_types.h"
#include "room.h"

extern u32 D_0048ADDC[];
extern f32 D_00239DAC;
extern u8 D_0048C027[];
extern u8 D_00341EB0[];
extern u32 D_006D67A0[];
extern u8 D_004747C2[];
s32 is_session_offline(void);
s32 Job_IsOtherPlayerInStepC5OrC8(Job *j, DrawObjFull *self);
void func_005426E0(Obj250L *e);
void GiantSpider_AlignAndMove(Thing *a);
void align_actor_up_and_build_matrix(Thing *a);
void Scissortail_AlignToSurfaceAndMove(Thing *a);
void func_005B9E50(void);
s32 Task_Free(void *p);
s32 Char_CheckReload(DrawObjFull *o);
void Char_RunAction(DrawObjFull *o);
extern u16 gOptionsScenario[];
extern void *D_006DA3A0[];
extern void *D_006D4F20[];
extern void *D_006FD7C0[];
extern void *D_006FD720[];
extern void *D_00707F30[];
extern s16 D_0023A7C0[4];
extern u16 D_0038E77C[];
extern f32 D_006D5E00[][3];
extern s16 D_006D5E40[];
extern s32 D_006D5E50[];
extern u16 D_006DC3CE[];
extern u16 D_006DC3D6[];
extern u8 D_006DC3C8[];
extern u8 D_006DC3D0[];
s32 Char_MayBreakOffAction(DrawObjFull *o);
s32 Char_StepAimCheck(DrawObjFull *o);
s32 Npc_BreakOffAction4(DrawObjFull *o);
s32 Char_ItemStep8ZoneCheck(DrawObjFull *o);
s32 Char_StartAction2Step1OnControl(DrawObjFull *o);
s32 Char_ItemStep12ZoneCheck(DrawObjFull *o);
s32 Char_PickFollowUpOrInterrupt(DrawObjFull *o);
s32 Char_CanBreakOffAction(DrawObjFull *o);
s32 check_player_zones_and_idle_005F7EC0(DrawObjFull *o);
s32 steer_actor_yaw(DrawObjFull *o);
s32 check_player_zones_and_idle_005F81F0(DrawObjFull *o);
s32 check_player_zones_and_idle_005F8230(DrawObjFull *o);
s32 check_player_zones_and_idle_005F82E0(DrawObjFull *o);
s32 Char_HasItem198(DrawObjFull *o);
extern s16 gFreeShotCount;
extern Vec3 gPoseShotPosition;
extern Vec3 D_006D66D0;
void spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(Character *o, f32 *m,
Vec3 *pos, s32 a);
extern u8 D_0071A005[];
extern u8 D_0071A001[];
extern u8 D_0071A003[];
extern u8 D_0071A004[];
void func_006C5950(Thing *t, void *rec, s32 kind);
void Zone_PlaceActorAtSide();

void Effect_UpdateSimple(Obj250L *p);

void Effect_UpdateWithRandomScale(Obj250L *p);

void Effect_UpdateDelayed(Obj250L *e);

/* What the falling pieces below use of an effect: its speed and what it gains a frame. */
typedef struct {
    u8 pad0[0xC0];
    f32 vel[3];         /* 0xC0 */
    f32 acc[3];         /* 0xCC */
} PieceView;

void Effect_UpdateTumblingFragment(Obj250L *e);



extern f32 D_00239E40;

extern f32 D_00239D20;

extern Vec3 D_006D7DE0;

void Eff_StepFacingParts(Obj250L *e);

extern ItemActorRef D_003967EC[];

Obj250L *Effect_AllocForId(s16 id);

void create_delayed_sample_effect(Mat44 *basis, f32 *pos, u8 variant);

void Effect_SpawnBurst72To75();

void spawn_category_selected_effect8f_and_seeded90_cloud_candidate();

#endif
