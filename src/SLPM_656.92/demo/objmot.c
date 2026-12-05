/* File 2's own demo copies of character code (GAME.BIN's objmot.c and charmove.c, SUBMAIN.BIN's ingame.c
   and skel.c): functions with no File 1 twin, written from those and pointed at File 2's own callees and data. */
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

typedef struct {
    u8 unk0[0x1E4];
    ObjLayer l[4];
} ObjLayers;

/* File 2's demo work block, as far as this file reads it. */
typedef struct {
    u8 unk0[0xD5];
    u8 unkD5;
    u8 unkD6[0x20BC - 0xD6];
    u8 unk20BC;         /* the glow pass */
} DemoWorkView;

extern DemoWorkView *D_0024B074;
void func_00192BD0(void *anim, u16 layer, f32 frame);
void flCalcTransVelocity(f32 from, f32 to, f32 *out, AnimRoot *root);
void func_00547860(DrawObjFull *o, u16 layer);
void func_00547AA0(DrawObjFull *o, ObjAnim *a);

/* match: x itself. Reading a value through it makes MW load that operand first (the original's order). */
static inline f32 Value(f32 x) {
    return x;
}

/* As GAME's func_0055BE60; in File 2's demo, a motion running past its end while the demo work's
   0xD5 is set also puts the character back at its starting place. */
s32 func_005474E0(DrawObjFull *o, u16 layer, f32 speed) {
    f32 end;
    ObjAnim **m;
    ObjLayer *l;
    f32 prev;
    Vec3f tmp;
    s32 r;

    l = &((ObjLayers *)o)->l[layer];
    m = (ObjAnim **)o->model;

    if (D_00306590.unkC) {
        speed *= 2.0f;
    }
    end = l->start + speed;
    if (end >= l->unk4 && layer == 0 && D_0024B074->unkD5 != 0 && end > l->unk4) {
        o->unk38[2] = 0.0f;
        o->unk38[0] = 0.0f;
        o->unk38[1] = -110.0f;
        R(o)[0] = 0.0f;
        R(o)[1] = 0.0f;
        R(o)[2] = 0.0f;
    }
    prev = l->start;
    r = func_00547300(l, speed);
    if (r >= 2 && layer == 0) {
        if (l->start != 0.0f) {
            func_00192BD0((*m)->anim, layer, l->start);
            flCalcTransVelocity(prev, l->unk4, &tmp.x, (*m)->root);
            flCalcTransVelocity(l->unk8, l->start, R(o), (*m)->root);
            R(o)[0] += tmp.x;
            R(o)[1] += Value(tmp.y);
            R(o)[2] += Value(tmp.z);
            *(Vec3f *)&R(o)[9] = (*m)->root->delta;
            (*m)->root->delta.x = 0.0f;
            (*m)->root->delta.y = 0.0f;
            (*m)->root->delta.z = 0.0f;
            func_00547860(o, layer);
            return r;
        }
        R(o)[9] = 0.0f;
        R(o)[10] = 0.0f;
        R(o)[11] = 0.0f;
    }
    func_00192BD0((*m)->anim, layer, l->start);
    if (layer == 0) {
        func_00547AA0(o, *m);
    }
    func_00547860(o, layer);
    return r;
}

/* As GAME's func_0055C030, without its first call: advances o's motion layers by speed (layer 0 last). */
s8 func_00547710(DrawObjFull *o, f32 speed) {
    s8 i;
    s8 r;

    for (i = 1; i < (u8)o->unk524; i++) {
        if (!(((u8 *)o)[0x1FE + i * 0x20] & 1)) {
            func_005474E0(o, i, speed);
        }
    }
    if (((u8 *)o)[0x1FE] & 1) {
        r = -1;
    } else {
        r = func_005474E0(o, 0, speed);
    }
    if (o->type == 0) {
        if (o->unkCE3 != 0) {
            o->unkCE2 = (FIELD(o, f32, 0x1E4) >= (f32)(u32)o->unkCE3) ? 0x80 : 0;
            if (o->kind == D_0048BF60.unk1D) {
                o->unkCE2 |= (u8)((o->ctrl.cur & 0xF3F) ? 0x40 : 0);
            }
        } else {
            o->unkCE2 = 0;
        }
    }
    return r;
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

extern s32 D_003137FC[];        /* File 2's D_00306590 (Options) at 0x5C; include/options.h lacks File 2's layout */
void func_005490B0(DrawObjFull *o);
void func_00346B30(void *o);

/* As SUBMAIN's func_00344AB0, with the current pass in the demo work. */
s32 func_00548FF0(u8 n) {
    n = n == 0xFF ? D_0024B074->unk20BC : n;
    if (n >= 8) {
        return 0;
    }
    return D_003137FC[0] + 0x2BF000 + (n << 13);
}

/* As SUBMAIN's func_00346AD0, also keeping the position at 0x80. */
void func_00549040(DrawObjFull *o) {
    if (o->active != 0) {
        o->unk80[0] = o->unk38[0];
        o->unk80[1] = o->unk38[1];
        o->unk80[2] = o->unk38[2];
        flmatMakeScale(o->unkB4[0], o->unkB4[1], o->unkB4[2], (f32 *)(*(u8 **)((u8 *)o->model + 0x820) + 0x40));
        func_005490B0(o);
        func_00346B30(o);
    }
}

void func_00340210(s32 rx, s32 ry, s32 rz, f32 *m);
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);

/* As GAME's func_0062CB30, without its pose call: the character's world matrix (at 0x50) from its angles
   and position, with the frame's pushes applied. */
void func_00549180(DrawObjFull *o) {
    f32 d[4];
    f32 z[4];
    f32 r[16];
    f32 *m = (f32 *)((u8 *)o + 0x50);

    flmatInit(m);
    flmatInit(r);
    func_00340310(0, o->unk92, 0, (Mat44 *)r);
    z[2] = 1.0f;
    z[0] = 0.0f;
    z[1] = 0.0f;
    flvecApplyMat33((f32 *)&o->unkA8, z, r);
    func_00340210(o->unk90, o->unk92, o->unk94, m);
    flvecApplyMat33(d, o->unkD8, m);
    o->unk38[0] += d[0] + o->unkE4[0];
    o->unk38[1] += d[1] + o->unkE4[1];
    o->unk38[2] += d[2] + o->unkE4[2];
    o->unkD8[2] = 0.0f;
    o->unkD8[1] = 0.0f;
    o->unkD8[0] = 0.0f;
    o->unkE4[2] = 0.0f;
    o->unkE4[1] = 0.0f;
    o->unkE4[0] = 0.0f;
    m[12] = o->unk38[0];
    m[13] = o->unk38[1];
    m[14] = o->unk38[2];
}

/* As SUBMAIN's skeleton scaling, when the model has its first block. */
void func_00549610(DrawObjFull *o) {
    u8 *block = ((Slot1468 *)o->model)->unk820;

    if (block != NULL) {
        flmatMakeScale(o->unkB4[0], o->unkB4[1], o->unkB4[2], (f32 *)(*(u8 **)block + 0x40));
    }
}

void func_00546DB0(DrawObjFull *o, void *set, s32 motion, u16 layer, f32 start, f32 blend);

/* Starts motion on o's layers from its first motion set (both for kinds 3 and 4: 2). */
void func_00547230(DrawObjFull *o, s32 motion, f32 start, f32 blend) {
    u32 i;
    u32 n;

    switch (FIELD(o, s32, 0xFBC)) {
    case 3:
    case 4:
        n = 2;
        break;
    default:
        n = ((u8 *)o->motions[0])[1];             /* anims per motion (MotionSet) */
        break;
    }
    for (i = 0; i < n; i++) {
        func_00546DB0(o, o->motions[0], motion, i, start, blend);
        *(s16 *)((u8 *)o + 0x1F2 + i * 0x20) = motion;
    }
}
