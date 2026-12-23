/* BOTH GAMES | include > game_enemies_giant_bee_decls.h */
#ifndef GAME_ENEMIES_GIANT_BEE_DECLS_H
#define GAME_ENEMIES_GIANT_BEE_DECLS_H

#include "common.h"
#include "thing.h"

extern s16 D_0023B080[4];
extern f32 D_0023B088[2];
extern Vec3 D_006FC1F8;
extern Vec3 D_006FC240;
extern f32 D_2492F8;

extern f32 D_006FC1E8[]; /* the point the bees with unk4 at 1 stay near */
void GiantBee_StartApproach(Thing *t);
extern void (*D_0023B050[2])(Thing *t);
extern void (*D_0023B068[2])(Thing *t);
extern void (*D_006FC180[])(Thing *);
extern void (*jtbl_006FC1B0[])(Thing *);
extern void (*D_0023B070[2])(Thing *);
extern Vec3 D_006FC280;
extern Vec3 D_006FC290;
extern void (*D_0023B078[2])(Thing *t); /* by unk4: how it picks an action toward its target */
void GiantBee_ReadStepOnly(Thing *t);
extern void (*D_006FC130[])(Thing *); /* the steps of action 1 */
extern void (*D_006FC1C0[])(Thing *); /* the steps of action 5 */
extern void (*D_0073CC90[])(Thing *t); /* the steps of action 5 */
extern void (*D_0073CC00[])(Thing *t); /* the steps of action 1 */
void GiantBee_NoteWaterBelow(Thing *t);
void GiantBee_PlaySplashSound(Thing *t);

#endif
