/* BOTH GAMES | include > engine_sound_f2_decls.h */
#ifndef ENGINE_SOUND_F2_DECLS_H
#define ENGINE_SOUND_F2_DECLS_H

#include "common.h"

s32 GetThreadId(void);
s32 SleepThread(void);
void wake_thread_on_alarm(s32 alarmId, u16 time, void *common);

#endif
