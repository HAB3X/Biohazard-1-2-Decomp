/* BOTH GAMES | include > lobby_values_for_other_parts_decls.h */
#ifndef LOBBY_VALUES_FOR_OTHER_PARTS_DECLS_H
#define LOBBY_VALUES_FOR_OTHER_PARTS_DECLS_H

#include "common.h"

void func_823FD0(void);
#ifdef VERSION_F2
void func_823FF0(s8, s8, s8, u8 *, u8 *);
#else
void func_823FF0(s8, u8, s8, u8 *, u8 *);
#endif
#ifdef VERSION_F2
extern s32 D_0062E348[];
#endif

#endif
