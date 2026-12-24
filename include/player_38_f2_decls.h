/* BOTH GAMES | include > player_38_f2_decls.h */
#ifndef PLAYER_38_F2_DECLS_H
#define PLAYER_38_F2_DECLS_H

#include "common.h"
#include "enemy.h"
#include "item.h"
#include "actor_f2.h"

ItemInfo * ItemSlot_GetInfo(u8 i);
s32 single_actor_special_reason_or_slot_flag(DrawObjFull *o);
void Geom_PitchAndHeadingTo(s16 *angle, f32 *from, f32 *to);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
extern EnemySet gEnemySets[];
extern f32 gEnemySpeedsColumn1[];
extern void *D_0071E3D0[];
s8 Enemy32_CheckWallAhead(ActorF2 *, f32);
extern f32 D_00239DC8;
s32 actor_gauge_threshold(DrawObjFull *o, f32 pct);
f32 Player_GetVirusPercent(void);
extern f32 gCameraTarget[3];
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
Thing *Char_FindEnemyInView(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);
void dispatch_first_proxy_outside_polygon(f32 *p, void *o, u8 area);
void Char_MoveCollSphere(DrawObjFull *o);
u16 RoomSound_FindAtPoint(f32 *p);
void Pos_AdjustForFloorBand(f32 *pos, f32 *ref, f32 *out);
typedef struct {
    void (*fn[3])(ActorF2 *a, ActorF2 *target, u32 slot);
} CallTable;
extern CallTable D_00720248;

#endif
