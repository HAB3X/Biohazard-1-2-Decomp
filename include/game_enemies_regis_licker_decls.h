/* BOTH GAMES | include > game_enemies_regis_licker_decls.h */
#ifndef GAME_ENEMIES_REGIS_LICKER_DECLS_H
#define GAME_ENEMIES_REGIS_LICKER_DECLS_H

#include "common.h"
#include "game_enemies_regis_licker_types.h"
#include "object.h"
#include "thing.h"

extern void (*D_006D6490[])(Thing *t);

void RegisLicker_StartMotion(Thing *t, s32 motion, f32 start);
extern void (*jtbl_006D64A8[])(Thing *t);
extern void (*jtbl_006D64C0[])(Thing *t);
extern void (*jtbl_006D64D0[])(Thing *t);
u8 RegisLicker_TickBlendedMotion(DrawObjFull *o, f32 speed);
extern void (*jtbl_23A850)(Thing *t);
extern void (*jtbl_249788[2])(Thing *t); /* File 2: RegisLicker_RunDownAction's steps, in main's small data */
extern s32 D_0023AC20[];        /* the blob shadow's first value */
extern s32 D_0023AC24[];
extern Vec4 *D_0023AC28[];

#endif
