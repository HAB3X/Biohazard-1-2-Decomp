/* FILE 2 ONLY | include > char_falls_and_wall_steps_f2.h */
#ifndef CHAR_FALLS_AND_WALL_STEPS_F2_H
#define CHAR_FALLS_AND_WALL_STEPS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "item.h"
#include "motion_ref.h"
#include "row_views_f2.h"
#include "effect.h"

typedef struct {
    u8 unk0[0x204];
    f32 y;              /* 0x204 */
    u8 unk208[0x18];
    s16 unk220;
} ItemPlace;

/* The model of an item slot's row (0x3C bytes). */
typedef struct {
    ItemPlace *v;
    u8 unk4[0x38];
} ItemRowModel;

typedef struct {
    s32 a;              /* 0x00 */
    s32 b;              /* 0x04 */
    u8 unk8[0x20];
} ItemBox;

extern MotRef D_0071DD10[];
extern ItemRowShort D_003967F8[];
extern ItemRowModel D_003967EC[];
extern ItemBox D_006EF0A0[];    /* by item kind */
extern f32 D_00728E70[];    /* by height */
extern u8 gOptionsHalfRate[];
extern MotRef D_006DC270[];

s32 Char_TakeMotionChange();
void Char_SaveStart();
void Char_SendUpdate();
void or_primary_motion_track_flags_82();
void Char_StartMotionRef(DrawObjFull *o, f32 a, f32 b, MotRef *m);
u8 Char_FindSideOfRoomModel(DrawObjFull *o, s16 turn);
s32 Char_LookUpMotionVariantEntry();
s16 Geom_HeadingTo();
s32 Char_IsBusyForItem(DrawObjFull *o, u8 what);
s32 is_session_offline();
void Char_Heal();
s32 is_locally_controlled_actor();
void ItemMenu_CloseStatus();
s32 Player_SetHealthClass();
void Char_DropHeldAndSetFlag400();
s32 Char_DropHeldItems();
void Char_StartMotion(DrawObjFull *, s16, f32, f32);
void Char_PickEndAction();
s32 Char_StepToDoorSpot();

void Char_FallByHitSide(DrawObjFull *o, s32 now);
void Player_CollapseOfVirus(DrawObjFull *o, s32 how);
void Char_StepTurnAlongWall(DrawObjFull *o);
void Char_StepToSpotAndPlay(DrawObjFull *c);
s32 Char_StartPickUpItem(DrawObjFull *o, s32 item);

#endif
