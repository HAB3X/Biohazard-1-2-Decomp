/* GAME.BIN: small functions of several systems, not grouped yet. */

#include "common.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0[9];
    u8 unk9;
    u8 unkA[2];
    s16 unkC;
    u8 unkE[0xC0 - 0xE];
    s32 unkC0;
    u8 unkC4[8];
    s32 unkCC;
    u8 unkD0[8];
    s32 unkD8;
    u8 unkDC[0x14];
    s32 unkF0;
} Unk575440;

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk5C7F90a;
typedef struct {
    u8 unk0[0x54F];
    u8 unk54F;
} Unk5C7F90b;
typedef struct {
    u8 unk0[0x51C];
    s32 unk51C;
} Unk55CB70;

extern void func_0055CB90(Unk55CB70 *p, s32 a, s32 b, s32 c, s32 d);
void flmatRotZXY33(f32 *m, f32 rx, f32 ry, f32 rz);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
u32 flConvertRtoS(f32 rad);
u8 Char_FindItemSlot(void *o, s32 id);      /* inventory.c takes a u16; this caller passes id on as it is */

// src: MH1 0x001207D0
void SetVector(Vec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_00575440(Unk575440 *p) {
    p->unk9 = 1;
    p->unkC0 = 0;
    p->unkCC = 0;
    p->unkF0 = 0;
    p->unkD8 = 0;
    p->unkC = 0;
}

s32 func_005C7F90(Unk5C7F90a *a, Unk5C7F90b *b) {
    return a->unk4 == b->unk54F;
}

void func_0055CB70(Unk55CB70 *p, s32 a, s32 b, s32 c) {
    func_0055CB90(p, p->unk51C, a, b, c);
}

/* The rotation matrix for three angles (0x10000 a turn). */
void func_005B48F0(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = func_00191950((u16)rx);
    f32 y = func_00191950((u16)ry);
    f32 z = func_00191950((u16)rz);

    flmatRotZXY33(m, x, y, z);
}

/* The heading (0x10000 a turn) that matrix m turns the y axis to, seen from above. */
u16 func_0055EA60(f32 *m) {
    f32 v[3];
    f32 out[3];

    v[1] = 1.0f;
    v[0] = 0.0f;
    v[2] = 0.0f;
    flvecApplyMat33(out, v, m);
    return flConvertRtoS(func_00191B50(out[2], out[0]));
}

/* Whether o's unkCC2 is 1 or 5. */
s32 func_005A3890(void *o) {
    if (FIELD(o, u8, 0xCC2) == 1) {
        return 1;
    }
    return FIELD(o, u8, 0xCC2) == 5;
}

/* Whether o holds item id (Char_FindItemSlot finds a slot). */
s32 func_005889D0(void *o, s32 id) {
    return Char_FindItemSlot(o, id) != 0;
}
