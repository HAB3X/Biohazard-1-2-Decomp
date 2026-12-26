// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_faces_f2.c */
/* How File 2's characters move their faces. */

#include "common.h"
#include "char_faces_f2.h"

/* Mixes six matrices of a face bone by their weights.
   File 2 only. */
void FaceBone_BlendSix(void *out, f32 *w, f32 (*m)[8][4][4], s32 n) {
    f32 b[4];
    f32 a[4];
    f32 mat[4][4];

    a[0] = (w[0] * m[0][n][0][0] + w[1] * m[1][n][0][0] + w[2] * m[2][n][0][0] + w[3] * m[3][n][0][0] +
            w[4] * m[4][n][0][0] + w[5] * m[5][n][0][0]);
    a[1] = (w[0] * m[0][n][0][1] + w[1] * m[1][n][0][1] + w[2] * m[2][n][0][1] + w[3] * m[3][n][0][1] +
            w[4] * m[4][n][0][1] + w[5] * m[5][n][0][1]);
    a[2] = (w[0] * m[0][n][0][2] + w[1] * m[1][n][0][2] + w[2] * m[2][n][0][2] + w[3] * m[3][n][0][2] +
            w[4] * m[4][n][0][2] + w[5] * m[5][n][0][2]);
    b[0] = (w[0] * m[0][n][1][0] + w[1] * m[1][n][1][0] + w[2] * m[2][n][1][0] + w[3] * m[3][n][1][0] +
            w[4] * m[4][n][1][0] + w[5] * m[5][n][1][0]);
    b[1] = (w[0] * m[0][n][1][1] + w[1] * m[1][n][1][1] + w[2] * m[2][n][1][1] + w[3] * m[3][n][1][1] +
            w[4] * m[4][n][1][1] + w[5] * m[5][n][1][1]);
    b[2] = (w[0] * m[0][n][1][2] + w[1] * m[1][n][1][2] + w[2] * m[2][n][1][2] + w[3] * m[3][n][1][2] +
            w[4] * m[4][n][1][2] + w[5] * m[5][n][1][2]);
    flmatInit(mat);
    mat[3][0] = (w[0] * m[0][n][3][0] + w[1] * m[1][n][3][0] + w[2] * m[2][n][3][0] + w[3] * m[3][n][3][0] +
                 w[4] * m[4][n][3][0] + w[5] * m[5][n][3][0]);
    mat[3][1] = (w[0] * m[0][n][3][1] + w[1] * m[1][n][3][1] + w[2] * m[2][n][3][1] + w[3] * m[3][n][3][1] +
                 w[4] * m[4][n][3][1] + w[5] * m[5][n][3][1]);
    mat[3][2] = (w[0] * m[0][n][3][2] + w[1] * m[1][n][3][2] + w[2] * m[2][n][3][2] + w[3] * m[3][n][3][2] +
                 w[4] * m[4][n][3][2] + w[5] * m[5][n][3][2]);
    plmatMakeLookDir(mat, a, b);
    flmatCopy(out, mat);
}

/* Runs the faces of up to eight characters for a frame: five weights along their keys, and the rest of a hundred for
   the sixth.
   File 2 only. */
void Char_StepFaceMotions(void) {
    f32 w[6];
    u8 *mats;
    FaceNode **node;
    FaceTask *t;
    FaceKey *k;
    s32 n;
    s32 i;
    s32 m;

    for (t = (FaceTask *)D_0070F7B0, n = 0; n < 8; n++, t++) {
        if (t->used == 0) {
            continue;
        }
        for (i = 0; i < 5; i++) {
            k = t->key[i];
            w[i] = k[0].value +
                   (k[1].value - k[0].value) * (f32)(t->time - (k[0].frame - 1)) / (f32)(k[1].frame - k[0].frame);
            if (w[i] < 0.0f) {
                w[i] = 0.0f;
            }
        }
        w[5] = 100.0f - w[0] - w[1] - w[2] - w[3] - w[4];
        if (w[5] < 0.0f) {
            w[5] = 0.0f;
        }
        t->time += 2;
        for (i = 0; i < 5; i++) {
            while (t->time > t->key[i]->frame) {
                t->key[i]++;
                if (t->key[i]->frame < 0) {
                    t->used = 0;
                    t->who = NULL;
                    return;
                }
            }
        }
        w[0] /= 100.0f;
        w[1] /= 100.0f;
        w[2] /= 100.0f;
        w[3] /= 100.0f;
        w[4] /= 100.0f;
        w[5] /= 100.0f;
        node = ((FaceModel *)t->who->model)->nodes;
        mats = D_00313824[0] + t->file * 0xC00;
        m = 0;
        for (i = 0; i < ((FaceModel *)t->who->model)->count; i++, node++) {
            if ((*node)->kind == 4) {
                FaceBone_BlendSix(&(*node)->mtx, w, (f32 (*)[8][4][4])mats, m);
                m++;
            }
        }
    }
}
