// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdsync_scan2.c */
/* CRI Sofdec joined files (SFCON): adding up the files' lengths.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdsync.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Adds a finished file's length (in the picture clock's units) to the running total for end-to-end play, and keeps the
   last 32 totals so a time can be traced back to its file. It holds the library's lock (see libraries/README.md) so the
   movie's other job never reads a half-written total. It is declared to give a number back but gives none; no caller
   uses one.
   Code note: count++ is written on its own line; written as count = ... + 1 the compiler folds it into the remainder
   sum below and builds different code.
   Runs while a movie plays, as one joined file ends and the next begins (sfmpv_ConcatSub).
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdsync.c SFCON_UpdateConcatTime
int SFCON_UpdateConcatTime(void *sfd, int amount) {
    SfdPly *hn = sfd;
    char guard[16];
    SfdTim *tim = &hn->tim;
    int total;
    int count;

    sfd_Lock(guard);
    total = tim->tally.total + amount;
    count = tim->tally.count;
    count++;    /* see the code note above */
    tim->tally.total = total;
    tim->tally.history[count % 32] = total;
    tim->tally.count = count;
    sfd_Unlock(guard);
}
