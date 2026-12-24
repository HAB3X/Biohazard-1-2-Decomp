/* BOTH GAMES | include > friend_timers_f2_decls.h */
#ifndef FRIEND_TIMERS_F2_DECLS_H
#define FRIEND_TIMERS_F2_DECLS_H

#include "common.h"

extern s16 gFriendCheckSlot[];
void *memcpy(void *, const void *, unsigned int);
extern u8 tmp_friend_data[];
extern u8 gFriendCheckJob[];
typedef struct { u8 unk0[8]; s8 on; u8 unk9; s16 frames; } F2Timer;
extern F2Timer gFriendTimers[50];

#endif
