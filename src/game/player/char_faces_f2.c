// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_faces_f2.c */
/* The moving faces of a message scene, in File 2. File 1's copies are char_step_face_motions_f1.c and
   face_bone_blend_six_f1.c. */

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

/* Moves the faces of a message scene for a frame, up to eight at once. A face is a mix of six loaded faces: five have
   a list of keys (how much of each shows, 0 to 100, at which frame), and the sixth gets what is left of 100. This works
   out the six shares, moves the slot on by 2 frames and its keys past those now behind it, and mixes the matrices of
   the six into each bone of the face of the character's model.
   When a list of keys ends, its slot is freed and the whole pass stops: the slots after it wait a frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StepFaceMotions(void) {
    f32 w[6];
    u8 *mats;
    FaceNode **node;
    FaceMotionSlot *s;
    FaceKey *k;
    s32 n;
    s32 i;
    s32 m;

    for (s = D_0070F7B0, n = 0; n < 8; n++, s++) {
        if (s->active == 0) {
            continue;
        }
        for (i = 0; i < 5; i++) {
            k = s->keys[i];
            w[i] = k[0].value +
                   (k[1].value - k[0].value) * (f32)(s->frame - (k[0].frame - 1)) / (f32)(k[1].frame - k[0].frame);
            if (w[i] < 0.0f) {
                w[i] = 0.0f;
            }
        }
        w[5] = 100.0f - w[0] - w[1] - w[2] - w[3] - w[4];
        if (w[5] < 0.0f) {
            w[5] = 0.0f;
        }
        s->frame += 2;
        for (i = 0; i < 5; i++) {
            while (s->frame > s->keys[i]->frame) {
                s->keys[i]++;
                if (s->keys[i]->frame < 0) {
                    s->active = 0;
                    s->owner = NULL;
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
        node = ((FaceModel *)((DrawObjFull *)s->owner)->model)->nodes;
        mats = D_00306604[0] + s->targetIdx * FACE_SET_SIZE;
        m = 0;
        for (i = 0; i < ((FaceModel *)((DrawObjFull *)s->owner)->model)->count; i++, node++) {
            if ((*node)->kind == 4) {
                FaceBone_BlendSix(&(*node)->mtx, w, (f32 (*)[8][4][4])mats, m);
                m++;
            }
        }
    }
}
