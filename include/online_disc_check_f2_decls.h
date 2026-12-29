/* FILE 2 ONLY | include > online_disc_check_f2_decls.h */
#ifndef ONLINE_DISC_CHECK_F2_DECLS_H
#define ONLINE_DISC_CHECK_F2_DECLS_H

#include "common.h"

extern u8 D_24AB20[8];
extern s8 D_24B388;
extern u16 D_24B4E8; /* calls spent in the current step */
extern s32 D_24B4EC; /* the DNS client was set up here */
extern s32 D_24B4F0; /* last error */
extern u8 D_0071FF00[];
extern u8 D_00750080[]; /* the last status seen */
extern char D_672578[];
extern char D_672687[];
s32 sceCdStandby(void);
extern s32 D_0024B508;
extern s32 D_0024B50C;
s32 func_006C97E8(void *arg0, void *arg1, s32 *size);
s32 func_006CF888(void *arg0, void *arg1, s32 *size);
s32 func_006CF8D8(void *arg0, s32 size);
s32 func_006CA128(s32 arg0, s32 size);

#endif
