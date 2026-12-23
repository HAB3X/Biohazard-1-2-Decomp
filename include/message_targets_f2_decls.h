/* BOTH GAMES | include > message_targets_f2_decls.h */
#ifndef MESSAGE_TARGETS_F2_DECLS_H
#define MESSAGE_TARGETS_F2_DECLS_H

#include "common.h"
#include "netwk_f2.h"

extern NetF2Friend tmp_friend_data[];
int strcmp(const char *, const char *);
void *strncpy(void *dst, const void *src, u32 n);
s32 input_pressed(s32);
s32 input_confirm_pressed(void);
s32 input_cancel_pressed(void);
extern u8 gNetUsbKey[], gNetUsbMods[];
typedef struct { u8 unk0[8]; u8 on; u8 unk9; s16 frames; } F2Timer;
extern F2Timer f2_D_006AE420[];

#endif
