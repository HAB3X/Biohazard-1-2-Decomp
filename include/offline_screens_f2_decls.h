/* FILE 2 ONLY | include > offline_screens_f2_decls.h */
#ifndef OFFLINE_SCREENS_F2_DECLS_H
#define OFFLINE_SCREENS_F2_DECLS_H

#include "common.h"

s32 Archive_ReadFile(char *name, void *buf, s32 flags, s32 unused);
s32 rescache_lookup_current(s32 id);
extern s32 D_00313814[];
extern s32 D_0031381C[];

#endif
