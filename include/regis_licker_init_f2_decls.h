/* FILE 2 ONLY | include > regis_licker_init_f2_decls.h */
#ifndef REGIS_LICKER_INIT_F2_DECLS_H
#define REGIS_LICKER_INIT_F2_DECLS_H

#include "common.h"
#include "thing.h"

extern s32 D_00249C10[];        /* the blob shadow's first value */
extern s32 D_00249C14[];
extern Vec4 *D_00249C18[];
extern u8 gEnemySetsStartDelay[];
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void RegisLicker_StartFirstMotion(Thing *t);
#endif
