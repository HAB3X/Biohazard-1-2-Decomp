#include "common.h"
#include "options.h"
#include "object.h"
#include "enemy.h"

/* SUBMAIN.BIN: each character's 0x1324-byte data block (D_0023BCD0: players 0-3, NPCs 4, enemy
   types from 5), loaded from the files D_00358310 names and pointed to by the character's model. */

/* File 2's options have 0x10 bytes more before 0x4C (its code reads File 1's 0x4C at 0x5C and 0xB0 at
   0xC0), so File 2 reaches them by those offsets. */
#ifdef VERSION_F2
#define OPT_WORK D_00306590.rdtSize
#define OPT_CHARDATA ((&D_00306590.charData)[4])
#else
#define OPT_WORK D_00306590.unk4C
#define OPT_CHARDATA D_00306590.charData
#endif

extern u8 *D_0023BCD0;
extern char **D_00358310[];
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
void flMemcpy(void *dst, const void *src, s32 n);

/* The enemy's variant (File 1's unkBBA). object.h's File 2 layout puts unkBBA at 0xBCE, but File 2's
   code reads the variant two u16 further on, at 0xBD2. */
#ifdef VERSION_F2
#define OBJ_VARIANT(o) ((&(o)->unkBBA)[2])
#else
#define OBJ_VARIANT(o) ((o)->unkBBA)
#endif

typedef struct {
    u8 unk0[0x1460];
    u8 *data;           /* 0x1460 */
    u8 *data74;         /* 0x1464: data + 0x74 */
} ModelData;

void flvecRotY(Vec3 *v, f32 radians);
extern Vec3 D_00358BB8;
extern f32 D_00239E18;          /* pi * 2 (gp) */

/* Moves pos by dist along angle (0x10000 per turn) around y, from the direction D_00358BB8. */
void func_00347240(f32 *pos, s32 angle, f32 dist) {
    Vec3 v = D_00358BB8;

    flvecRotY(&v, D_00239E18 * (s32)(u16)angle / 65536.0f);
    v.x *= dist;
    v.y *= dist;
    v.z *= dist;
    pos[0] += v.x;
    pos[1] += v.y;
    pos[2] += v.z;
}

/* The block's address, kept in D_0023BCD0. Static: func_00347340 relies on it leaving a1 alone. */
static u8 *func_00347320(void) {
    D_0023BCD0 = OPT_CHARDATA;
    return D_0023BCD0;
}

void func_00347590(DrawObjFull *o, s32 i);

/* Loads o's data block (players by character, NPCs, enemies whose type has one); other types:
   just file D_00358310[table][index]. Returns the size read. */
s32 func_00347340(DrawObjFull *o, s8 table, s32 index) {
    ThingDef *def;

    if (D_0023BCD0 == NULL && func_00347320() == NULL) {
        return 0;
    }
    switch (o->type) {
    case 0: {
        s32 n;

        index = o->kind;
        ((ModelData *)o->model)->data = NULL;
        ((ModelData *)o->model)->data74 = NULL;
        n = gfx_decode_image_dispatch(D_00358310[0][o->unkB98], (void *)OPT_WORK, 1, 0);
        if (n > 0) {
            flMemcpy(D_0023BCD0 + index * 0x1324, (void *)OPT_WORK, 0x1324);
            func_00347590(o, index);
        }
        return n;
    }
    case 1: {
        s32 n;

        ((ModelData *)o->model)->data = NULL;
        ((ModelData *)o->model)->data74 = NULL;
        n = gfx_decode_image_dispatch(D_00358310[0][0], (void *)OPT_WORK, 1, 0);
        if (n > 0) {
            flMemcpy(D_0023BCD0 + 0x4C90, (void *)OPT_WORK, 0x1324);
            func_00347590(o, 4);
        }
        return n;
    }
    case 2: {
        s32 n;

        ((ModelData *)o->model)->data = NULL;
        ((ModelData *)o->model)->data74 = NULL;
        /* match: the offset added before the table's base (the plain index form adds them the other way round). */
        def = (ThingDef *)(OBJ_VARIANT(o) * (s32)sizeof(ThingDef) + (s32)D_00357500[o->kind].defs);
        if (def->hasData == 0) {
            return 0;
        }
        index = def->data;
        n = gfx_decode_image_dispatch(D_00358310[0][index], (void *)OPT_WORK, 1, 0);
        if (n > 0) {
            flMemcpy(D_0023BCD0 + (index + 5) * 0x1324, (void *)OPT_WORK, 0x1324);
            func_00347590(o, index + 5);
        }
        return n;
    }
    default:
        return gfx_decode_image_dispatch(D_00358310[table][index], (void *)OPT_WORK, 1, 0);
    }
}

void func_00347580(void) {
}

void func_00347590(DrawObjFull *o, s32 i) {
    ((ModelData *)o->model)->data = D_0023BCD0 + i * 0x1324;
    ((ModelData *)o->model)->data74 = D_0023BCD0 + i * 0x1324 + 0x74;
}

/* How far v sits off the camera's view, as two shares (sideways and up) of a turn, each
   scaled by x / y, fractional part kept. */
extern f32 D_00306338[3];       /* the camera */
extern f32 D_00306344[3];       /* what it looks at */
f32 func_00191BD0(f32 x);
u32 func_00340140(const f32 *a, const f32 *b);
u32 func_00340190(const f32 *a, const f32 *b);

void func_00347040(f32 x, f32 y, f32 *v, f32 *outA, f32 *outB) {
    f32 b;
    f32 a;
    f32 c;
    f32 d;

    a = (f32)(func_00340140(D_00306344, D_00306338) & 0xFFFF) / 65536.0f;
    b = (f32)(func_00340190(D_00306344, D_00306338) & 0xFFFF) / 65536.0f;
    c = (f32)((0x10000 - func_00340140(v, D_00306338)) & 0xFFFF) / 65536.0f;
    d = (f32)(func_00340190(v, D_00306338) & 0xFFFF) / 65536.0f;
    *outA = func_00191BD0(x * (a + c));
    *outB = func_00191BD0(y * (b + d));
}
