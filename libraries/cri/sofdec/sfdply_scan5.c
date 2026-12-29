// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_scan5.c */
/* CRI Sofdec handles: one decoder's round. From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the
   author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md. */

#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mwply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply.h"
#include "cri/sj.h"
#include "cri/mcp.h"
#include "cri/mps.h"
#include "cri/uty.h"
#include "cri/sfd.h"

void sfply_ExecOne(SfdPly *h);

void sfply_ExecOneSub(SfdPly *h);

int sfply_StatStop(SfdPly *h);

int sfply_StatPrep(SfdPly *h);

int sfply_StatStby(SfdPly *h);

int sfply_StatPlay(SfdPly *h);

int sfply_StatFin(SfdPly *h);

/* One round of work for one movie decoder. It runs only for a decoder that is stopped, getting ready, on standby or
   playing (states 1 to 4), and only when something has changed since last time ("pending"). For a decoder getting
   ready, on standby or playing it first gives every stage a turn. Then it runs the function for the decoder's present
   state, which decides the next state. The time the round took is added to the decoder's statistics.
   Runs over and over while a movie plays (from SFD_ExecOne and SFD_ExecServer).
   Name: CRI's, from Monster Hunter's symbol list. */
// src: DW4 src/cri/sfdply.c sfply_ExecOne
void sfply_ExecOne(SfdPly *h)  {
    int st = h->stat;
    long start;
    if (st < 1 || st > 4) return;
    if (h->pending == 0) return;
    /* Clear the "pending" mark. Code note: written as a forced store to memory (volatile); a plain store builds
       different code in both games. */
    *(volatile int *)&h->pending = 0;
    /* Step 1. For a movie getting ready, on standby or playing: run every stage once. */
    start = UTY_GetTmr();
    if (st >= 2 && st <= 4) {
        sfply_ExecOneSub(h);
    }
    /* Step 2. Run the present state's function and store the state it answers. */
    st = h->stat;
    switch (st) {
    case 0:
        break;
    case 1:
        st = sfply_StatStop(h);
        break;
    case 2:
        st = sfply_StatPrep(h);
        break;
    case 3:
        st = sfply_StatStby(h);
        break;
    case 4:
        st = sfply_StatPlay(h);
        break;
    case 6:
        st = sfply_StatFin(h);
        break;
    }
    h->stat = st;
    /* Step 3. Add the time taken to the statistics (place 5 of the decoder's time records). */
    SFTMR_AddTsum(&h->tmr.tsum[5], UTY_GetTmr() - start);
}
