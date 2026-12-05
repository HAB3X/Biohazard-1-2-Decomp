// cc: mwcps2-3.0.3-020716 -O3 -sdatathreshold 0
/* From Marvel vs. Capcom 2's decomp (g-guthrie/mvc2-ps2-decomp, used with the author's permission): src/register_packet_wait_00422C20.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define func_00103B60 SetAlarm
#define func_00103CD0 GetThreadId
#define func_00103D00 SleepThread
#define func_00422BF0 wait_alarm
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

extern s32 func_00103CD0(void);
extern s32 func_00103B60(u16 time, void (*callback)(s32, u16, void *), void *common);
extern s32 func_00103D00(void);
extern void func_00422BF0(s32 alarmId, u16 time, void *common);


// src: MVC2 src/register_packet_wait_00422C20.c func_00422C20
s32 SdrDelayThread(s32 mode) {
    s32 threadId;
    s32 result;

    threadId = func_00103CD0();
    result = func_00103B60((u16)mode, func_00422BF0, (void *)(u32)threadId);
    if (result < 0)
        return -2;
    return func_00103D00();
}
