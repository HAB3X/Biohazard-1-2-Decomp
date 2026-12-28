// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > face_update_eyes.c */
/* The eyes of a character's face.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "face_update_eyes.h"

/* The second and third number of a vector. match: read through its address, as the original keeps it in a register. */
#define Y(v) (((f32 *)&(v))[1])
#define Z(v) (((f32 *)&(v))[2])

/* Turns the eyes of a character's face so they look ahead, moving a little with the head (up to four eyes or pairs,
   each a chain of bones). Each bone turns towards a point ahead of the head, pulled by the head's movement and a
   drift that fades frame by frame (kept in the character), and stays within its limits.
   When the game runs it: once a frame for each character with a face (Char_UpdateFace).
   In: o, the character; n, its face's eye list (a number into the game's table of eye lists). Out: nothing.
   What the player sees: the character's eyes follow where it looks.
   Name: worked out from what it does.
   match: the bones and the eyes' records are looked up again at each use, and the drift's place is worked out in two
   steps, as the compiler keeps the values so.

   Games: Both games.
   Versions: Japanese. */
void Face_UpdateEyes(DrawObjFull *o, u8 n) {
    Vec3 dir;       /* from the eye to what it looks at */
    Vec3 pos;
    Vec3 tgt;       /* what it looks at */
    Vec3 a;
    Vec3 d;
    Vec3 c;         /* the way the target is pushed */
    Vec3 out;
    Vec3 x;
    Vec3 y;
    Vec3 ahead;
    Vec3 v;
    Vec3 wpos;
    EyeDef *defs[4];
    Mat44 hm;
    Mat44 pm;
    Mat44 m;
    s16 j;
    FlBone **bones;
    u16 first;
    s32 count;
    EyeDrifts *eyes;
    s32 end;
#if !defined(VERSION_F1_PAL) && !defined(VERSION_F1_US)
    s16 k;
#endif
    f32 ry;
    s32 id;
    f32 *lim;
    f32 rx;
    s16 *l;
    s16 limit;
    s16 b;
    s16 i;
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    s16 k; /* match: the US and PAL File 1 discs keep k in memory and j in a register, the other way round */
#endif
    s16 cnt;

    /* the face's eyes, up to four (the list ends with -1) */
    l = D_006DB6C0[n];
    for (i = 0, cnt = 0; i < 4; i++) {
        if ((id = *l) == -1) {
            break;
        }
        defs[i] = &D_006DB6E0[(s16)id];
        cnt++;
        l++;
    }
    count = cnt;
    if (count == 0) {
        return;
    }
    bones = ACTOR_BONES(o);
    flmatCopy(&hm, ACTOR_BONES(o)[0x15]);
    /* each eye: the point ahead of the head it turns towards */
    for (k = 0; k < count; k++) {
        if (defs[k]->ofs != -1) {
            flvecCopy(&c, D_006DB740[defs[k]->ofs]);
            flvecApplyMat33_2(&c, ACTOR_BONES(o)[0xA]);
        }
        a.x = 0.0f;
        Y(a) = D_006DB780[defs[k]->aim];
        Z(a) = 0.0f;
        ahead.x = D_006DB790[defs[k]->pos][0];
        Y(ahead) = D_006DB790[defs[k]->pos][1];
        Z(ahead) = D_006DB790[defs[k]->pos][2];
        flvecApplyMat33_2(&ahead, &hm);
        Vec3_Add(&a.x, &a.x, &ahead.x);
        first = D_006DB730[defs[k]->bones][0];
        end = D_006DB730[defs[k]->bones][1];
        eyes = (EyeDrifts *)((EyeDriftPair *)o + k);
        /* each bone of its chain: aim it at the point */
        for (j = 0, b = first; b < end; b++, j++) {
            flmatGetTrans(&pos, bones[b]->world);
            flmatGetTrans(&v, bones[b]->local);
            if (j == 0) {
                flmatCopy(&pm, &hm);
            } else {
                flmatMul(&m, bones[b]->parent->local, &pm);
                flmatCopy(&pm, &m);
            }
            flvecApplyMat33_2(&v, &pm);
            Vec3_Add(&wpos.x, pm.m[3], &v.x);
            Y(v) = -10.0f;
            Z(v) = 0.0f;
            v.x = 0.0f;
            flvecApplyMat33(&dir, &v, bones[b]->world);
            PointToPoint(&d.x, &pos.x, &wpos.x);
            Vec3_Scale(&d.x, &d.x, D_006DB7C0[defs[k]->pull]);
            Vec3_Add(&dir.x, &dir.x, &d.x);
            flvecOuterProduct(&x, &dir, &a);
            flvecOuterProduct(&y, &x, &dir);
            flvecNormalize(&y);
            Vec3_Scale(&y.x, &y.x, flvecInnerProduct(&y, &a));
            Vec3_Add((f32 *)&eyes->drift[j], (f32 *)&eyes->drift[j], &y.x);
            Vec3_Add(&dir.x, &dir.x, (f32 *)&eyes->drift[j]);
            Vec3_Add(&tgt.x, &wpos.x, &dir.x);
            flmatInvert(&m, &pm);
            if (defs[k]->ofs == -1) {
                d.x = -dir.x;
                Y(d) = -Y(dir);
                Z(d) = -Z(dir);
                flvecApplyMat33_2(&d, &m);
                flvecNormalize(&d);
            } else {
                if (Vec3_PushPastSphere(D_006DB850[0][defs[k]->reach * 2 + j], &tgt.x, ACTOR_BONES(o)[0x15]->world[3],
                                        &c.x, &out.x)) {
                    Vec3_Add(&tgt.x, &tgt.x, &out.x);
                }
                PointToPoint(&d.x, &wpos.x, &tgt.x);
                flvecApplyMat33_2(&d, &m);
                flvecNormalize(&d);
            }
            /* keep the aim within the eye's limits */
            if ((j == 0 || (defs[k]->flags & 1)) && (limit = defs[k]->lim) != -1) {
                lim = D_006DB7D0[limit];
                if (d.x < lim[0]) {
                    d.x = lim[0];
                } else if (d.x > lim[1]) {
                    d.x = lim[1];
                }
                if (Y(d) < lim[2]) {
                    Y(d) = lim[2];
                } else if (Y(d) > lim[3]) {
                    Y(d) = lim[3];
                }
                if (Z(d) < lim[4]) {
                    Z(d) = lim[4];
                } else if (Z(d) > lim[5]) {
                    Z(d) = lim[5];
                }
            }
            ry = flArcTan2(Z(d), Y(d));
            rx = flArcTan2(-d.x, Math_SafeSqrt(Y(d) * Y(d) + Z(d) * Z(d)));
            flmatInit(&m);
            flmatRotZ33(&m, rx);
            flmatRotX33(&m, ry);
            flvecCopy(bones[b]->local[0], m.m[0]);
            flvecCopy(bones[b]->local[1], m.m[1]);
            flvecCopy(bones[b]->local[2], m.m[2]);
            /* the drift fades */
            Vec3_Scale((f32 *)&eyes->drift[j], (f32 *)&eyes->drift[j], D_0023ABB0[defs[k]->decay]);
        }
    }
    flCalcTransSI(bones[first], hm.m[0]);
}
