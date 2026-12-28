/* FILE 2 ONLY | include > char_faces_f2.h */
#ifndef CHAR_FACES_F2_H
#define CHAR_FACES_F2_H

#include "common.h"
#include "player_3_decls.h"
#include "char_step_face_motions_f1_decls.h"

void flmatInit(void *);
void flmatCopy(void *, void *);
void plmatMakeLookDir();

void FaceBone_BlendSix(void *out, f32 *w, f32 (*m)[8][4][4], s32 n);
void Char_StepFaceMotions(void);

#endif
