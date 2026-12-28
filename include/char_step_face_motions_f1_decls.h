/* BOTH GAMES | include > char_step_face_motions_f1_decls.h */
#ifndef CHAR_STEP_FACE_MOTIONS_F1_DECLS_H
#define CHAR_STEP_FACE_MOTIONS_F1_DECLS_H

#include "common.h"
#include "object.h"
#include "actor_step.h"

/* A bone of a model. */
typedef struct {
    u8 unk0[0x40];
    Mat44 mtx;          /* 0x40 */
    u8 unk80[0x46];
    u16 kind;           /* 0xC6: 4 a bone of the face */
} FaceNode;

/* A model, as far as its bones. */
typedef struct {
    FaceNode **nodes;   /* 0x00 */
    u8 unk4[0x812];
    u16 count;          /* 0x816 */
} FaceModel;

/* A set of loaded faces: six faces, a matrix for each of eight bones. */
#define FACE_SET_SIZE (6 * 8 * sizeof(Mat44))

extern FaceMotionSlot D_0070F7B0[];
extern u8 *D_00306604[];    /* the sets of faces Char_LoadFaceMotion loaded */

#endif
