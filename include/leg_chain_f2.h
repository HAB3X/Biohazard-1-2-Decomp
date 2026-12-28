/* FILE 2 ONLY | include > leg_chain_f2.h */
#ifndef LEG_CHAIN_F2_H
#define LEG_CHAIN_F2_H

#include "common.h"
#include "vu0.h"

/* A place and a turn. */
typedef struct {
    f32 f[16];
} ChainMatrix;

/* A bone of a model. */
typedef struct {
    u8 unk0[0x40];
    ChainMatrix turn;             /* 0x40 */
    u8 unk80[0x48];
    struct Bone_ *childAt;/* 0xC8 */
    u8 unkCC[8];
    u8 unkD4[0x20];
    f32 place[4];       /* 0xF4 */
    f32 size[3];        /* 0x104 */
    u8 unk110[0x68];
    void *run;          /* 0x178 */
    void *chain;        /* 0x17C */
} ChainBone;

/* A chain of two bones and its target. */
typedef struct {
    ChainMatrix m0;               /* 0x00 */
    ChainMatrix m1;               /* 0x40 */
    u16 mode;           /* 0x80 */
    u16 on;             /* 0x82 */
    f32 angle;          /* 0x84 */
    f32 *b0;            /* 0x88 */
    f32 *b1;            /* 0x8C */
    f32 len0;           /* 0x90 */
    f32 len1;           /* 0x94 */
    u8 unk98[8];
    Vec3 up;            /* 0xA0 */
    Vec3 tgt;           /* 0xAC */
    u8 unkB8[4];
    f32 twist;          /* 0xBC */
} BoneChain;

extern const Vec3 D_006D7550;

void compose_model_node_matrix(u8 *, f32 *, f32 *, f32, f32, f32);
void IkMiddleBone_NoOp();
f32 Math_SafeSqrt(f32);

void solve_two_link_model_constraint(BoneChain *ik, ChainBone *bone, void *parent);
void construct_two_link_constraint_frames(BoneChain *ik, s32 mode, f32 angle, ChainBone *b0, ChainBone *b1,
                                          ChainBone *b2, f32 *scale, f32 x, f32 y, f32 z);

#endif
