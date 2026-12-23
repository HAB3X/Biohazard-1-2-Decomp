/* BOTH GAMES | include > game_enemies_tentacle_tip_decls.h */
#ifndef GAME_ENEMIES_TENTACLE_TIP_DECLS_H
#define GAME_ENEMIES_TENTACLE_TIP_DECLS_H

#include "common.h"
#include "thing.h"

extern f32 D_3967D8[][15];              /* where the room's items lie (pos of gRoomItems) */
extern void (*D_006D80E0[])(Thing *t);  /* its actions */
f32 Enemy_MeasureTargetDistance();
void TentacleTip_HideInScenario1C(Thing *t);

u8 TentacleTip_PickTarget(Thing *t);
extern void (*D_0023A938[2])(Thing *t);
extern void (*D_006D8130[])(Thing *t);
extern void (*D_006D8150[])(Thing *t);
extern void (*D_006D8100[])(Thing *t);
void TentacleTip_LookForItem(Thing *t);
u8 TentacleTip_PickNearestPlayer(Thing *t);

#endif
