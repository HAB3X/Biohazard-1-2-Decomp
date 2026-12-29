/* FILE 1 ONLY | include > integrate_type7_local_displacement_apply_two_f1_decls.h */
#ifndef INTEGRATE_TYPE7_LOCAL_DISPLACEMENT_APPLY_TWO_F1_DECLS_H
#define INTEGRATE_TYPE7_LOCAL_DISPLACEMENT_APPLY_TWO_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 active;
    u8 visible;
    u8 unk2;
    u8 kind;
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 timer0;         /* 0x00C */
    s16 timer1;         /* 0x00E */
    u8 pad10[0x24 - 0x10];
    DrawObjFull *target;/* 0x024 */
    u8 pad28[0x33 - 0x28];
    u8 unk33;           /* 0x033 */
    u8 pad34[4];
    f32 pos[3];         /* 0x038 */
    f32 prevPos[3];     /* 0x044 */
    Mat44 mtxCopy;      /* 0x050 */
    s16 rot[3];         /* 0x090 */
    u8 pad96[0xB4 - 0x96];
    f32 scale[3];       /* 0x0B4 */
    f32 vel[3];         /* 0x0C0 */
    f32 acc[3];         /* 0x0CC */
    Vec3 off;           /* 0x0D8 */
    u8 padE4[0x1F4 - 0xE4];
    u8 *unk1F4;         /* 0x1F4 */
    s32 unk1F8;         /* 0x1F8 */
    u8 pad1FC[8];
    u16 id;             /* 0x204 */
    u8 pad206[2];
    f32 rgba[4];        /* 0x208 */
} FlightFx7;

extern f32 D_006D5AB0[][3];
s32 Grid_ShortenSegment(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 Grid_FirstTriangleHit(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 a, s32 b, u8 *kind);
f32 Angle_Sin16(s16 angle);
u16 random_number(s32 n);
void attenuate_spatial_sound_and_request(s32 a, s32 b, s32 c, f32 *pos, s32 e, s32 f, s32 g);
void request_class1_actor_sound_bank13(DrawObjFull *o, s32 se);
s32 Effect_Free(Obj250L *p);
#endif
