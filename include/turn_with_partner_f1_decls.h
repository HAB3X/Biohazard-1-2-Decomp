/* FILE 1 ONLY | include > turn_with_partner_f1_decls.h */
#ifndef TURN_WITH_PARTNER_F1_DECLS_H
#define TURN_WITH_PARTNER_F1_DECLS_H

#include "common.h"

extern f32 D_00239DE4;
extern f32 D_00239DE8;
extern f32 D_00239DEC;
extern f32 D_00239DF0;
extern f32 D_00239DF4;
extern f32 D_00239DF8;

DrawObjFull *Char_GetLinked(DrawObjFull *o);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);

#endif
