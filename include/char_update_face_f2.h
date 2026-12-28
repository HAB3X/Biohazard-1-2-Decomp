/* FILE 2 ONLY | include > char_update_face_f2.h */
#ifndef CHAR_UPDATE_FACE_F2_H
#define CHAR_UPDATE_FACE_F2_H

#include "common.h"
#include "object.h"
#include "game.h"
#include "char_place_hanging_ends_f2.h"
#include "row_views_f2.h"

extern s16 D_0024ADA8;
extern u8 D_0023ABA0[8];
extern u8 D_0023ABA8[8];
extern u8 D_006DB500[];
extern u8 D_006DB5E0[];
extern void *D_0071D5E0[];

void Face_UpdateEyes(DrawObjFull *o, u8 n);
void Face_LinkBones(void *, void *, u8);

void Char_UpdateFace(Character *o);

#endif
