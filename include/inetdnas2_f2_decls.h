/* FILE 2 ONLY | include > inetdnas2_f2_decls.h */
#ifndef INETDNAS2_F2_DECLS_H
#define INETDNAS2_F2_DECLS_H

#include "common.h"
#include "pad.h"
#include "online_disc_check_types.h"
#include "pad.h"

extern s32 *CurDevice;
extern char D_0074FF80[]; /* proxy "host:port" */
void *strncpy(void *dst, const void *src, u32 n);
int atoi(const char *s);
s32 sceCdDiskReady(s32 mode);
s32 sceCdSync(s32 mode);
s32 CpInetInterfaceProblemEnable(s32 on);

#endif
