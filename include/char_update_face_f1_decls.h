/* FILE 1 ONLY | include > char_update_face_f1_decls.h */
#ifndef CHAR_UPDATE_FACE_F1_DECLS_H
#define CHAR_UPDATE_FACE_F1_DECLS_H

#include "common.h"
#include "thing.h"

/* Which list of faces a character's face comes from (Char_FaceForm). */
enum FaceList {
    FACES_OWN = 0,          /* D_0023ABA0, by character */
    FACES_NPC_MODEL = 1,    /* D_006DB500, by the NPC model */
    FACES_OWN_ZOMBIE = 3,   /* D_0023ABA8, by character */
    FACES_NPC_ZOMBIE = 4    /* D_006DB5E0, by the NPC model */
};

extern u8 D_0023ABA0[8];    /* per character: its face, 0xFF none (only Cindy has one) */
extern u8 D_006DB500[];     /* per NPC model: its face, 0xFF none */
extern u8 D_0023ABA8[8];    /* per character, in its zombie form */
extern u8 D_006DB5E0[];     /* per NPC model, in its zombie form */
extern void *D_006DB890[];  /* per face: how its bones are joined */
void Char_UpdateHangingBones(DrawObjFull *o);
void Face_UpdateEyes(DrawObjFull *o, u8 n);
void Face_LinkBones(void *, void *, u8);
extern s8 D_0048BF88[];
#endif
