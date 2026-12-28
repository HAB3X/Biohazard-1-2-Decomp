// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > leg_chain_f2.c */
/* How File 2 bends a leg so that the foot stays on the floor. */

#include "common.h"
#include "leg_chain_f2.h"

/* Fills a cell from its item: its words, what it can do, and whether it is marked; then `rest`. */
#define PLACE(b, out) \
    flvecApplyMat33(&p, (b)->place, &m); \
    add_to_place(&p, (Vec3 *)&m.f[12]); \
    flmatSetTrans(&m, p.x, ((f32 *)&p)[1], ((f32 *)&p)[2]); \
    flmatCopy(&out, &m);

/* Moves a place by a step.
   File 2 only. */
static inline void add_to_place(Vec3 *a, Vec3 *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

/* Bends a chain of two bones so that its end is at the target, or stretches it when that is too far.
   File 2 only. */
void solve_two_link_model_constraint(BoneChain *ik, ChainBone *bone, void *parent) {
    Vec3 u;
    Vec3 d;
    Vec3 sc;
    ChainMatrix bend;
    ChainMatrix m1F0;
    ChainMatrix m1B0;
    ChainMatrix m170;
    ChainMatrix m130;
    ChainMatrix mF0;
    ChainMatrix mB0;
    ChainMatrix m70;
    f32 c;
    f32 len0;
    f32 len1;
    f32 l2;
    f32 a2;
    f32 b2;
    f32 sn;
    f32 *size;
    f32 x;
    f32 y;
    f32 z;

    flmatInit(&m70);
    flmatRotX33(&m70, ik->twist);
    sc = D_006D7550;
    size = ((ChainBone *)bone->childAt)->size;
    compose_model_node_matrix((u8 *)bone, (f32 *)parent, (f32 *)&sc, size[0], size[1], size[2]);
    flmatCopy(&m1F0, bone);
    x = m1F0.f[12];
    d.x = ik->tgt.x - x;
    y = m1F0.f[13];
    ((f32 *)&d)[1] = ik->tgt.y - y;
    z = m1F0.f[14];
    ((f32 *)&d)[2] = ik->tgt.z - z;
    switch (ik->mode) {
    case 0:
        break;
    case 1:
        flvecApplyMat33(&u, &ik->up, parent);
        break;
    case 2:
        u.x = ik->up.x - x;
        u.y = ik->up.y - y;
        u.z = ik->up.z - z;
        break;
    }
    Mat_MakeBasisXAxisXY(&m1F0, &d, &u);
    flmatInit(&m1B0);
    flmatRotX33(&m1B0, ik->angle);
    flmatMul2(&m1B0, &m1F0);
    flmatCopy(&m1F0, &m1B0);
    len0 = ik->len0;
    len1 = ik->len1;
    l2 = d.x * d.x + ((f32 *)&d)[1] * ((f32 *)&d)[1] + ((f32 *)&d)[2] * ((f32 *)&d)[2];
    a2 = len0 * len0;
    b2 = len1 * len1;
    c = Math_SafeSqrt(l2);
    if (!(c < len0 + len1)) {
        flmatMul(&m1B0, &m70, &m1F0);
        flmatCopy(&m1F0, &m1B0);
        flmatMul(ik->b0, &ik->m0, &m1F0);
        flmatMul(ik->b1, &ik->m1, &m1F0);
        ik->b1[12] += m1F0.f[0] * len0;
        ik->b1[13] += m1F0.f[1] * len0;
        ik->b1[14] += m1F0.f[2] * len0;
    } else {
        flmatInit(&bend);
        c = (a2 + l2 - b2) / (2.0f * c * len0);
        if (c != 1.0f) {
            sn = Math_SafeSqrt(1.0f - c * c);
        } else {
            sn = 0.0f;
        }
        bend.f[0] = c;
        ((f32 *)&bend)[1] = sn;
        ((f32 *)&bend)[4] = -sn;
        ((f32 *)&bend)[5] = c;
        flmatMul(&m170, &bend, &m1F0);
        flmatMul(&mF0, &m70, &m170);
        flmatMul(ik->b0, &ik->m0, &mF0);
        c = (b2 + a2 - l2) / (2.0f * len0 * len1);
        if (c != 1.0f) {
            sn = Math_SafeSqrt(1.0f - c * c);
        } else {
            sn = 0.0f;
        }
        bend.f[0] = -c;
        ((f32 *)&bend)[1] = -sn;
        ((f32 *)&bend)[4] = sn;
        ((f32 *)&bend)[5] = -c;
        bend.f[12] = ik->len0;
        bend.f[13] = 0;
        bend.f[14] = 0;
        flmatMul(&m130, &bend, &m170);
        flmatMul(&mB0, &m70, &m130);
        flmatMul(ik->b1, &ik->m1, &mB0);
    }
}

/* Sets up such a chain from how the model stands now: how long the two bones are, how they lie, and which way the knee
   points.
   File 2 only. */
void construct_two_link_constraint_frames(BoneChain *ik, s32 mode, f32 angle, ChainBone *b0, ChainBone *b1,
                                          ChainBone *b2, f32 *scale, f32 x, f32 y, f32 z) {
    Vec3 sc;
    Vec3 up;
    Vec3 d;
    Vec3 p;
    Vec3 n;
    ChainMatrix w0;
    ChainMatrix w1;
    ChainMatrix w2;
    ChainMatrix t0;
    ChainMatrix inv0;
    ChainMatrix t1;
    ChainMatrix inv1;
    ChainMatrix m;
    ChainMatrix r;
    f32 len0;
    f32 len1;

    sc = *(Vec3 *)scale;
    up.x = x;
    up.y = y;
    up.z = z;
    flmatMakeScale(&m, sc.x, sc.y, sc.z);
    PLACE(b0, w0)
    PLACE(b1, w1)
    PLACE(b2, w2)
    d.x = w2.f[12] - w0.f[12];
    ((f32 *)&d)[1] = w2.f[13] - w0.f[13];
    ((f32 *)&d)[2] = w2.f[14] - w0.f[14];
    Mat_MakeBasisXAxisXY(&m, &d, &up);
    flmatInit(&r);
    flmatRotX33(&r, -angle);
    flmatMul(&m, &r, &m);
    n.x = m.f[8];
    n.y = m.f[9];
    n.z = m.f[10];
    d.x = w1.f[12] - w0.f[12];
    ((f32 *)&d)[1] = w1.f[13] - w0.f[13];
    ((f32 *)&d)[2] = w1.f[14] - w0.f[14];
    len0 = Math_SafeSqrt(d.x * d.x + ((f32 *)&d)[1] * ((f32 *)&d)[1] + ((f32 *)&d)[2] * ((f32 *)&d)[2]);
    flmatCopy(&t0, &w0);
    Mat_BuildBasisXZ(&t0, &d, &n);
    flmatInvert(&inv0, &t0);
    flmatMul(&ik->m0, &w0, &inv0);
    d.x = w2.f[12] - w1.f[12];
    ((f32 *)&d)[1] = w2.f[13] - w1.f[13];
    ((f32 *)&d)[2] = w2.f[14] - w1.f[14];
    len1 = Math_SafeSqrt(d.x * d.x + ((f32 *)&d)[1] * ((f32 *)&d)[1] + ((f32 *)&d)[2] * ((f32 *)&d)[2]);
    flmatCopy(&t1, &w1);
    Mat_BuildBasisXZ(&t1, &d, &n);
    flmatInvert(&inv1, &t1);
    flmatMul(&ik->m1, &w1, &inv1);
    ik->mode = mode;
    ik->on = 1;
    ik->up.x = x;
    ik->up.y = y;
    ik->up.z = z;
    ik->angle = angle;
    ik->b0 = (f32 *)b0;
    ik->b1 = (f32 *)b1;
    ik->len0 = len0;
    ik->len1 = len1;
    ik->twist = 0;
    b0->run = solve_two_link_model_constraint;
    b0->chain = ik;
    b1->run = IkMiddleBone_NoOp;
    b1->chain = ik;
    b2->run = compose_model_node_matrix;
    b2->chain = ik;
}
