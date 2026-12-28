/* BOTH GAMES | include > light_key_interpolate_f1_decls.h */
#ifndef LIGHT_KEY_INTERPOLATE_F1_DECLS_H
#define LIGHT_KEY_INTERPOLATE_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 pad0[1];
    s8 unk1;                /* 0x01 */
    u16 time;               /* 0x02 */
    s16 flags;              /* 0x04 */
    s16 list;               /* 0x06 */
    Vec3 pos;               /* 0x08 */
    Vec3 unk14;             /* 0x14 */
    f32 unk20;              /* 0x20 */
    u8 colorA[3];           /* 0x24 */
    u8 pad27[1];
    u8 colorB[3];           /* 0x28 */
    u8 pad2B[1];
    f32 unk2C;              /* 0x2C */
} LightKey;

typedef struct {
    f32 colorA[4];
    f32 colorB[4];
    f32 pos[3];
    f32 unk2C;
    f32 unk20;
} LightStart;

extern LightKey *D_0035FE60[][2];
extern u8 *D_007122A0[32];
extern u8 *D_0023BF58;
void bezier_point_xyz(f32 t, const f32 *a, const f32 *b, const f32 *c, f32 *out);
void *memcpy(void *dst, const void *src, u32 n);
#endif
