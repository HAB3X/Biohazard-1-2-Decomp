// cc: mwcps2-3.0.3-020716 -O3 -sdatathreshold 0
/* FILE 2 ONLY | engine > sound > delay_thread_f2.c */
/* The sound driver (Sdr): making a thread wait. SdrDelayThread sets an alarm and sleeps; wake_thread_on_alarm, the
   alarm handler (sdr.c), wakes the thread again.
   From Marvel vs. Capcom 2's decomp (g-guthrie/mvc2-ps2-decomp, used with the author's permission):
   src/register_packet_wait_00422C20.c.
   Games: File 2 only.
   Versions: Japanese. */

#include "engine_sound_f2_decls.h"
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

s32 SetAlarm(u16 time, void (*callback)(s32, u16, void *), void *common);

/* SdrDelayThread: makes the sound code wait for a short time without holding the rest of the game up (Sdr: sound
   driver).

   The game runs several jobs side by side ("threads"). This puts the calling job to sleep and sets an alarm that
   wakes it again (wake_thread_on_alarm, in sdr.c). In: time, how long, counted in the lines the TV draws (the alarm
   counts the TV's line signals; a Japanese (NTSC) TV draws about 15,700 a second). Out: -2 when no alarm could be
   set; otherwise the answer of the sleep call. Runs while the sound driver connects at power-on (sdr_initDev waits
   one line between tries).
   Name: from the game's own text ("SDR: SdrDelayThread: Error: SetAlarm").

   Games: File 2 only.
   Versions: Japanese. */
// src: MVC2 src/register_packet_wait_00422C20.c func_00422C20
s32 SdrDelayThread(s32 time) {
    s32 threadId;
    s32 result;

    threadId = GetThreadId();
    result = SetAlarm((u16)time, wake_thread_on_alarm, (void *)(u32)threadId);
    if (result < 0) {
        return -2;
    }
    return SleepThread();
}
