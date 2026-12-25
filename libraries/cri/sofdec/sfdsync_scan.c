// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdsync_scan.c */
/* CRI Sofdec joined files (SFCON): the time in the file now playing.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdsync.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

/* Gives the playing time counted from the start of the file now playing, when several files are played end to end, and
   which file in the run that is (`pos`). Out: 0, or an error. An invalid decoder record is reported as CRI's error
   0xFF000162.
   Step 1: read the whole playing time. With no files joined yet, or a time unit of 1 (no real time yet), that is the
   answer. Step 2: under the library's lock (see libraries/README.md), so the totals do not change meanwhile, look back
   through the last 32 files' end times for the file the time falls in, and take that file's start off the time.
   Nothing in either game calls it; it came with CRI's library.
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdsync.c SFD_GetTimePerFile
int SFD_GetTimePerFile(SfdPly *hn, int *time, int *unit, int *pos) {
    char guard[16];
    int rate;
    int ret;
    int elapsed;
    int i;
    int n;
    SfdTim *tim;

    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000162);
    }
    /* Step 1. The whole playing time; the answer as it is with no joins or no real time yet. */
    rate = hn->tim.vofst.unit;
    tim = &hn->tim;
    *pos = 0;
    ret = SFTIM_GetTimeSub(hn, time, unit);
    elapsed = 0;
    if (tim->tally.total == 0) {
        return ret;
    }
    if (*unit == 1) {
        return ret;
    }
    /* Step 2. Under the lock: find the file the time falls in among the last 32. */
    sfd_Lock(guard);
    n = tim->tally.count;
    for (i = 0; i < 32; i++) {
        elapsed = UTY_MulDiv(tim->tally.history[n % 32], *unit, rate);
        if (*time >= elapsed) {
            break;
        }
        n--;
    }
    *pos = n;
    *time = *time - elapsed;
    if (*time < 0) {
        *time = 0;
    }
    sfd_Unlock(guard);
    return ret;
}
