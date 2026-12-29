/* FILE 1 ONLY | include > online_disc_check_f1_decls.h */
#ifndef ONLINE_DISC_CHECK_F1_DECLS_H
#define ONLINE_DISC_CHECK_F1_DECLS_H

#include "common.h"

extern u8 D_0023B8F0[8];
extern s8 D_0023C0B8;
extern s32 D_0023C238; /* calls spent in the current step */
extern s32 D_0023C240; /* the DNS client was set up here */
extern s32 D_0023C244; /* last error */
extern u8 D_00764CE0[];
extern char D_0080C730[]; /* proxy "host:port" */
extern u8 D_0080C830[]; /* the last status seen */
extern u8 D_0080C840[]; /* the copy of D_00764CE0 DNAS is given */
extern char D_0068B858[];
extern char D_0068B967[];
extern s32 D_0023C23C;
s32 func_00734698(void *arg0, void *arg1, s32 *size);
s32 func_00734FD8(s32 arg0, s32 size);
s32 func_0073A738(void *arg0, void *arg1, s32 *size);
s32 func_0073A788(void *arg0, s32 size);

#endif
