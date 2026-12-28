// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > player > char_update_hanging_bones_f1.c */
/* One function of File 1: Char_UpdateHangingBones. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "char_update_hanging_bones_f1_decls.h"
#include "enums/character.h"


/* Moves Cindy's hanging bones (character 7, first costume, her own model): two pairs of bones that hang between two
   other bones and move with them (which part of her model they are is not known yet; the player sees that part
   swing as she moves). Each hangs from two points
   on bones 0 and 2 towards the matching points on the other, and is kept out of the capsules (rods) between bones
   0 and 1 and between 2 and 3. Her zombie form uses its own bone list.
   When the game runs it: once a frame for each character with a face (Char_UpdateFace).
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_UpdateHangingBones(DrawObjFull *o) {
    f32 d[3];
    f32 v[3];
    FlBone *a[4];
    FlBone *b[4];
    f32 p[4][3];
    Capsule cap;
    CapsuleInfo m0;
    CapsuleInfo m1;
    s32 i;
    s32 j;
    s8 *ids;

    if (o->character == CHARACTER_CINDY && o->costume == 0 && o->npcModel == 0) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
        if (o->form == 1) {    /* SLES_515.89 chooses between the two, with no default first */
            ids = D_0023ABF0;
        } else {
            ids = D_0023ABE8;
        }
#else
        ids = D_0023ABE8;
        if (o->form == 1) {
            ids = D_0023ABF0;
        }
#endif
        for (i = 0; i < 4; i++) {
            a[i] = *(FlBone **)&((Slot1468 *)o->model)->blockTable[ids[i] * 4];
            b[i] = *(FlBone **)&((Slot1468 *)o->model)->blockTable[ids[i + 4] * 4];
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                flvecApplyMat33(p[j + i * 2], D_006DB8A0[j], a[i * 2]->world[0]);
                p[j + i * 2][0] += a[i * 2]->world[3][0];
                p[j + i * 2][1] += a[i * 2]->world[3][1];
                p[j + i * 2][2] += a[i * 2]->world[3][2];
            }
        }
        v[0] = 0.0f;
        cap.r = 10.5f;
        v[1] = -100.0f;
        v[2] = 0.0f;
        flvecCopy(cap.p0, a[0]->world[3]);
        flvecCopy(cap.p1, a[1]->world[3]);
        hit_cap_pk(&cap, &m0);
        flvecCopy(cap.p0, a[2]->world[3]);
        flvecCopy(cap.p1, a[3]->world[3]);
        hit_cap_pk(&cap, &m1);
        for (i = 0; i < 2; i++) {
            d[0] = p[i + 2][0] - p[i][0];
            d[1] = p[i + 2][1] - p[i][1];
            d[2] = p[i + 2][2] - p[i][2];
            flvecNormalize(d);
            v[0] = D_00239E98 * d[0];
            v[1] = D_00239E98 * d[1];
            v[2] = D_00239E98 * d[2];
            flmatCopy(b[i]->world[0], a[0]->world[0]);
            b[i]->world[3][0] = v[0] + p[i][0];
            b[i]->world[3][1] = v[1] + p[i][1];
            b[i]->world[3][2] = v[2] + p[i][2];
            if (Coll_SphereCapsule(b[i]->world[3], &m0, v, 1.0f)) {
                b[i]->world[3][0] = v[0];
                b[i]->world[3][1] = v[1];
                b[i]->world[3][2] = v[2];
            }
            v[0] = D_00239E9C * d[0];
            v[1] = D_00239E9C * d[1];
            v[2] = D_00239E9C * d[2];
            flmatCopy(b[i + 2]->world[0], a[2]->world[0]);
            b[i + 2]->world[3][0] = v[0] + p[i + 2][0];
            b[i + 2]->world[3][1] = v[1] + p[i + 2][1];
            b[i + 2]->world[3][2] = v[2] + p[i + 2][2];
            if (Coll_SphereCapsule(b[i + 2]->world[3], &m1, v, 1.0f)) {
                b[i + 2]->world[3][0] = v[0];
                b[i + 2]->world[3][1] = v[1];
                b[i + 2]->world[3][2] = v[2];
            }
        }
    }
}
