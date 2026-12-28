/* FILE 2 ONLY | include > char_faces_f2.h */
#ifndef CHAR_FACES_F2_H
#define CHAR_FACES_F2_H

#include "common.h"
#include "player_3_decls.h"

/* A key of a face: the frame and the weight. */
typedef struct {
    s32 frame;
    f32 value;
} FaceKey;

/* A face that moves. */
typedef struct {
    u8 used;            /* 0x00 */
    u8 unk1;
    u8 file;            /* 0x02 */
    u8 unk3;
    DrawObjFull *who;   /* 0x04 */
    FaceKey *key[5];    /* 0x08 */
    s32 time;           /* 0x1C */
} FaceTask;

/* A bone of a face. */
typedef struct {
    u8 unk0[0x40];
    Mat44 mtx;          /* 0x40 */
    u8 unk80[0x46];
    u16 kind;           /* 0xC6 */
} FaceNode;

/* A model, as far as its bones. */
typedef struct {
    FaceNode **nodes;   /* 0x00 */
    u8 unk4[0x812];
    u16 count;          /* 0x816 */
} FaceModel;

extern u8 *D_00313824[];

void flmatInit(void *);
void flmatCopy(void *, void *);
void plmatMakeLookDir();

void FaceBone_BlendSix(void *out, f32 *w, f32 (*m)[8][4][4], s32 n);
void Char_StepFaceMotions(void);

#endif
