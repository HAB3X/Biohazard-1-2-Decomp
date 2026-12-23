/* BOTH GAMES | include > dnas_connect_f1_decls.h */
#ifndef DNAS_CONNECT_F1_DECLS_H
#define DNAS_CONNECT_F1_DECLS_H

#include "common.h"
#include "online_disc_check_types.h"

s32 sceCdStandby(void);
extern s32 *CurDevice;
extern NetInfo *gPadInputPorts;
void *strncpy(void *dst, const void *src, u32 n);
int atoi(const char *s);
s32 sceCdDiskReady(s32 mode);
s32 sceCdSync(s32 mode);
s32 CpInetInterfaceProblemEnable(s32 on);

#endif
