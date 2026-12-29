/* FILE 1 ONLY | include > char_update_hanging_bones_f1_decls.h */
#ifndef CHAR_UPDATE_HANGING_BONES_F1_DECLS_H
#define CHAR_UPDATE_HANGING_BONES_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    f32 p0[3];
    f32 p1[3];
    f32 r;
    f32 dir[3];
    f32 mid[3];
    f32 bound;
} CapsuleInfo;

typedef struct {
    f32 p0[3];
    f32 p1[3];
    f32 r;
} Capsule;

extern s8 D_0023ABE8[8];
extern s8 D_0023ABF0[8];
extern f32 D_006DB8A0[2][3];
extern f32 D_00239E98;
extern f32 D_00239E9C;
void hit_cap_pk(Capsule *c, CapsuleInfo *out);
s32 Coll_SphereCapsule(f32 *p, CapsuleInfo *c, f32 *out, f32 r);
#endif
