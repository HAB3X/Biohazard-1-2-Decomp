/* BOTH GAMES | include > struggle_first_two_grabs_decls.h */
#ifndef STRUGGLE_FIRST_TWO_GRABS_DECLS_H
#define STRUGGLE_FIRST_TWO_GRABS_DECLS_H

#include "common.h"
#include "thing.h"

extern s8 D_006E7840[];
s8 Player_ReduceMashCount(DrawObjFull *o);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void Char_SaveStart(DrawObjFull *o);
void Char_RunAction(DrawObjFull *o);
#endif
