// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/timeralarm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/sony/libkernl.h"

typedef unsigned long u_long;

#define TIMER_ALARMS 64

#define KE_ILLEGAL_ID 0x80008002
#define KE_NO_ALARM 0x80008005
#define KE_ILLEGAL_HANDLER 0x80000016

typedef struct Alarm {
    struct Alarm *next;
    volatile int counter;
    AlarmCallback callback;
    void *arg;
} Alarm;

#define ALARM_OF(id) ((Alarm *)(((unsigned int)(id) >> 8) << 4))
#define ALARM_ID(a, counter) (((int)(a) << 4) | ((counter) & 0xfe) | 1)

int SetTimerHandler(int id, u_long schedule, int (*handler)(int, int, int, Alarm *), Alarm *arg);
int iSetTimerHandler(int id, u_long schedule, int (*handler)(int, int, int, Alarm *), Alarm *arg);

extern Alarm timerAlarms[TIMER_ALARMS];
extern Alarm *freeAlarms;

int _sceTimerAlarmInit(void);

int AlarmHandler(int counter, int schedule, int actual, Alarm *alarm);


// src: DW4 src/sony/libkernl/timeralarm.c SetTimerAlarm
int SetTimerAlarm(u_long clocks, AlarmCallback callback, void *arg) {
    Alarm *alarm;
    Alarm *head;
    int counter;
    int intr;
    if (callback == 0) return KE_ILLEGAL_HANDLER;
    intr = DIntr();
    head = freeAlarms;
    if (head) freeAlarms = head->next;
    alarm = head;
    if (alarm == 0) {
        if (intr) EIntr();
        return KE_NO_ALARM;
    }
    counter = AllocTimerCounter();
    if (counter < 0) {
        alarm->next = freeAlarms;
        freeAlarms = alarm;
        alarm->counter = 0;
        if (intr) EIntr();
        return counter;
    }
    alarm->callback = callback;
    alarm->arg = arg;
    alarm->counter = counter;
    SetTimerHandler(counter, clocks, AlarmHandler, alarm);
    StartTimerCounter(counter);
    if (intr) EIntr();
    return ALARM_ID(alarm, counter);
}

int iSetTimerAlarm(u_long clocks, AlarmCallback callback, void *arg);

int ReleaseTimerAlarm(int id);

int iReleaseTimerAlarm(int id);
