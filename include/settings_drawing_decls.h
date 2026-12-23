/* BOTH GAMES | include > settings_drawing_decls.h */
#ifndef SETTINGS_DRAWING_DECLS_H
#define SETTINGS_DRAWING_DECLS_H

#include "common.h"
#include "sdk/game_2.h"

extern char *D_005EBD18[]; /* the devices: the PlayStation BB Unit and the two memory card slots */
int printf();
extern s8 D_0023C0B8; /* BsProxyUseFlag: 1 use the proxy, 2 and the secure one */
void func_001A83F0(void);
s32 flPS2DmaWait(void);
int sceGsSyncPath(s32 mode, u16 timeout);
void sceSifExitCmd(void);
void LoadExecPS2(char *path, s32 argc, char **argv);

#endif
