/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/game/objmot.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "common.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "vu0.h"
#define R(o) ((f32 *)(o)->unk4E4)

void func_00547B20(DrawObjFull *o);

/* Marks every motion layer of o (both copies, 0x1F0 and 0x370) to start over. */
void func_00547B20(DrawObjFull *o) {
    u32 i;

    for (i = 0; i < (u8)o->unk524; i++) {
        ((u8 *)o)[0x1F0 + i * 0x20] = 1;
        ((u8 *)o)[0x370 + i * 0x20] = 1;
    }
}

/* A character's motion layer (0x20 bytes from 0x1E4). */
typedef struct {
    f32 start;          /* 0x00: the frame it started on */
    f32 unk4;           /* 0x04: the motion's length */
    f32 unk8;           /* 0x08 */
    s8 unkC;            /* 0x0C */
    s8 flags;           /* 0x0D: 0x8 blending in, 0x10 (the blend time was negative) */
    s16 motion;         /* 0x0E */
    f32 blendStep;      /* 0x10 */
    f32 blendPos;       /* 0x14: 0 to 1 */
    u16 blendFrames;    /* 0x18 */
    u8 unk1A[6];
} ObjLayer;

typedef struct {
    f32 x, y, z;
} Vec3f;

/* The model's root bone: 0x70 its motion this frame. */
typedef struct {
    u8 unk0[0x70];
    Vec3f delta;        /* 0x70 */
} AnimRoot;

/* What a character's model animates with: the animation and its root bone. */
typedef struct {
    void *anim;
    AnimRoot *root;     /* 0x4 */
} ObjAnim;

/* As GAME's func_0055BC80: moves a motion layer on by speed frames. */
s8 func_00547300(ObjLayer *l, f32 speed) {
    f32 over;

    l->flags &= ~0x60;
    if (l->flags & 0x10) {
        return 0;
    }
    if (l->unk4 == 0.0f) {
        l->flags |= 0x40;
        if (l->unkC) {
            l->flags |= 0x20;
        }
        return 3;
    }
    if (!(speed < 0.0f)) {
        l->start += speed;
        over = l->start - l->unk4;
        if (!(over <= 0.0f)) {
            if (l->unkC) {
                l->start = l->unk8 + over;
                if (!(l->start <= l->unk4)) {
                    l->start = l->unk4;
                }
                l->flags |= 0x20;
                return 2;
            }
            l->start = l->unk4;
            l->flags |= 0x40;
            return 1;
        }
        if (over == 0.0f) {
            l->flags |= 0x40;
            return 1;
        }
        if (l->start + speed > l->unk4) {
            l->flags |= 0x40;
            return 1;
        }
    } else {
        l->start += speed;
        if (l->start == 0.0f) {
            l->start = l->unk4;
            l->flags |= 0x40;
            if (l->unkC) {
                l->flags |= 0x20;
            }
            return 1;
        }
        if (l->start < 0.0f) {
            over = l->start;
            l->start = l->unk4 + over;
            l->flags |= 0x40;
            if (l->unkC) {
                l->flags |= 0x20;
            }
            return 2;
        }
    }
    return 0;
}

/* As GAME's func_0055C3D0: the root bone's motion since last frame into R(o)[0-2]. */
void func_00547AA0(DrawObjFull *o, ObjAnim *a) {
    R(o)[0] = a->root->delta.x - R(o)[9];
    R(o)[1] = a->root->delta.y - R(o)[10];
    R(o)[2] = a->root->delta.z - R(o)[11];
    *(Vec3f *)&R(o)[9] = a->root->delta;
    a->root->delta.x = 0.0f;
    a->root->delta.y = 0.0f;
    a->root->delta.z = 0.0f;
}

/* As GAME's func_005A3A70: copies the layer's bones from the second set to the first. */
#pragma push
#pragma optimization_level 4
void func_00547B60(DrawObjFull *o, u16 layer) {
    u8 i;
    Slot1468 *m;
    FlBone **src;
    FlBone **dst;

    m = (Slot1468 *)o->model;
    dst = (FlBone **)m->unk4;
    src = (FlBone **)m->unk0;
    if (*dst == NULL) {
        return;
    }
    for (i = 0; i < m->nblocks; i++) {
        if (layer == src[i]->layer) {
            flmatCopy(dst[i]->local[0], src[i]->local[0]);
            dst[i]->cur[0][0] = src[i]->cur[0][0];
            dst[i]->cur[0][1] = src[i]->cur[0][1];
            dst[i]->cur[0][2] = src[i]->cur[0][2];
        }
    }
}
#pragma pop
