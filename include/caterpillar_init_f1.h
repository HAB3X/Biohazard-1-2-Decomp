/* FILE 1 ONLY | include > caterpillar_init_f1.h */
#ifndef CATERPILLAR_INIT_F1_H
#define CATERPILLAR_INIT_F1_H

#include "caterpillar.h"

extern s16 gCaterpillarLoop;
extern DrawObjFull gPlayers[];
extern Vec4f **gCaterpillarSpheres[];

f32 Coll_GetFloorHeight(const f32 *pos, u8 *kind, s32 want);
u8 Enemy_FindFirstPlayerInPlay(Thing *t);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Caterpillar_ChooseMoveStep(Thing *t);

#endif
