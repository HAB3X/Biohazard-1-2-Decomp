/* GAME.BIN: runs the effects step (func_00621540, effects.c) and then the pools step (func_00620530, pools.c) on one
   object. The shape is a matched decomp.me scratch (decomp.me/scratch/27Fn0); the argument's type is the one the two
   callees take. */

#include "common.h"

typedef struct Obj250L Obj250L;

void func_00621540(Obj250L *p);
s32 func_00620530(Obj250L *p);

// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void func_00554CF0(Obj250L *p) {
    func_00621540(p);
    func_00620530(p);
}
