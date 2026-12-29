/* FILE 1 ONLY | include > crow_init_f1_decls.h */
#ifndef CROW_INIT_F1_DECLS_H
#define CROW_INIT_F1_DECLS_H

#include "common.h"
#include "thing.h"

extern void *D_0023AC6C[];
extern Vec4f **D_006F4C94[];
void *memset(void *p, int c, int n);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
#endif
