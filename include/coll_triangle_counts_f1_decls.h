/* FILE 1 ONLY | include > coll_triangle_counts_f1_decls.h */
#ifndef COLL_TRIANGLE_COUNTS_F1_DECLS_H
#define COLL_TRIANGLE_COUNTS_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u32 unk0;           /* cell width */
    u32 unk4;           /* cell depth */
    u32 cellsX;         /* 0x08: cells along x */
    u32 cellsZ;         /* 0x0C: cells along z */
    u32 unk10;          /* origin x */
    u32 unk14;          /* origin z */
    s32 **cells;        /* 0x18 */
    u8 *list;           /* 0x1C */
} CollGrid;

typedef struct {
    CollGrid g[2];
    s32 unk40[2];
} CollGrids;

typedef struct {
    u32 info;
    f32 v[3][3];        /* 0x04 */
    f32 n[3];           /* 0x28 */
    f32 d;              /* 0x34 */
} CollTri;

extern CollGrids gCollGrids;
extern u8 D_004747C0[0x10][0x60];
#endif
