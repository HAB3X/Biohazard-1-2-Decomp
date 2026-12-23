/* BOTH GAMES | include > ps2PAD_decls.h */
#ifndef PS2PAD_DECLS_H
#define PS2PAD_DECLS_H

#include "common.h"
#include "capcom/structs_3.h"

s32 PADRead_for_PS2(s32 i);
void update_pad_stick_dir(PAD_STICK* st, s16 depth);
void PADReadSub(s32 i);
s32 PADDeviceInit();
void ps2PADWorkClear();

#endif
