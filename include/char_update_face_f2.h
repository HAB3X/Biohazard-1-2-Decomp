/* FILE 2 ONLY | include > char_update_face_f2.h */
#ifndef CHAR_UPDATE_FACE_F2_H
#define CHAR_UPDATE_FACE_F2_H

#include "common.h"
#include "object.h"

/* A character, as far as its face. */
typedef struct {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 faceType;        /* 0x02 */
    u8 unk3[0x34-3];
    u8 *model;          /* 0x34 */
    u8 unk38[0x546-0x38];
    u16 moveFlags;      /* 0x546 */
    u8 unk548;
    u8 form;            /* 0x549 */
    u8 unk54A[0xBB0-0x54A];
    u8 character;       /* 0xBB0 */
    u8 unkBB1[0xBC8-0xBB1];
    u16 npcModel;       /* 0xBC8 */
    u8 unkBCA[6];
    u8 costume;         /* 0xBD0 */
    u8 unkBD1[0xFBC-0xBD1];
    s32 state;          /* 0xFBC */
} FaceOwner;

extern s16 D_0024ADA8;
extern u8 D_004912C0[];
extern u8 D_0023ABA0[8];
extern u8 D_0023ABA8[8];
extern u8 D_006DB500[];
extern u8 D_006DB5E0[];
extern void *D_0071D5E0[];

void func_005F7600(FaceOwner *);
void Face_UpdateEyes(DrawObjFull*, u8);
void Face_LinkBones(void *, void *, u8);

void Char_UpdateFace(FaceOwner *o);

#endif
