/* BOTH GAMES | include > not_sorted_yet_decls.h */
#ifndef NOT_SORTED_YET_DECLS_H
#define NOT_SORTED_YET_DECLS_H

#include "common.h"
#include "effect.h"

extern u32 D_00387F50[];
extern u8 D_006D54C0[];
extern Vec3 gSlidingModelHome;
extern s32 D_006D67C4[];
extern u16 D_0023A794[4];
extern u16 D_0023A798[4];
extern s32 D_003639A0[]; /* [0]: lights */
extern s32 D_0036399C[];
extern s32 D_003639A4[];
void Material_AnimateFrames(DrawObjFull *p);
void func_00547680(Obj250L *p);

extern u8 D_006D54C8[];

s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);

#endif
