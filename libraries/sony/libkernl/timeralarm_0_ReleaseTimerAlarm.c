// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > timeralarm_0_ReleaseTimerAlarm.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/timeralarm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"
#define KE_ILLEGAL_ID 0x80008002

typedef struct Alarm {
    struct Alarm *next;
    volatile int counter;
    AlarmCallback callback;
    void *arg;
} Alarm;

#define ALARM_OF(id) ((Alarm *)(((unsigned int)(id) >> 8) << 4))

extern Alarm *freeAlarms;

/* Cancels an alarm before it rings. Example: the web library cancels its time limit when the server answers in time.
   In: `id`, the alarm's ticket from SetTimerAlarm. Out: 0 when cancelled, KE_ILLEGAL_ID for a ticket that is not
   current.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timeralarm.c ReleaseTimerAlarm
int ReleaseTimerAlarm(int id)  {
    Alarm *alarm;
    int intr;
    /* Find the alarm's record from the ticket. */
    alarm = ALARM_OF(id);
    /* Step 1. Hold off interruptions. */
    intr = DIntr();
    /* Step 2. Check the ticket against the record. No match: allow interruptions again and refuse. */
    if (id < 0 || ((id ^ alarm->counter) & 0xff) != 0) {
        if (intr) EIntr();
        return KE_ILLEGAL_ID;
    }
    /* Step 3. Hand back the alarm's stopwatch and put its record on the free list. */
    FreeTimerCounter(alarm->counter);
    alarm->next = freeAlarms;
    freeAlarms = alarm;
    alarm->counter = 0;
    /* Step 4. Allow interruptions again. */
    if (intr) EIntr();
    return 0;
}
