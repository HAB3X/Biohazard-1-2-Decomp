// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > player > char_step_face_motions_f1.c */
/* The moving faces of a message scene, in File 1. File 2's copy is char_faces_f2.c. */

#include "common.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "char_step_face_motions_f1_decls.h"

/* Moves the faces of a message scene for a frame, up to eight at once. A face is a mix of six loaded faces: five have
   a list of keys (how much of each shows, 0 to 100, at which frame), and the sixth gets what is left of 100. This works
   out the six shares, moves the slot on by 2 frames and its keys past those now behind it, and mixes the matrices of
   the six into each bone of the face of the character's model.
   When a list of keys ends, its slot is freed and the whole pass stops: the slots after it wait a frame.
   Name: worked out from what it does.
   Games: File 1 only.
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
