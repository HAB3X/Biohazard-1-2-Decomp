// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_scan.c */
/* CRI Sofdec handles: waiting for the start, pausing for want of data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int SFPL2_Pause(SfdPly *h, unsigned int mode);
int sfply_IsBpaOn(SfdPly *h);
int sfply_IsBpaOff(SfdPly *h);
int sfply_IsEtrg(SfdPly *h);

/* Says whether a movie on standby may start now. It may start at once unless a setting makes the pictures wait for
   the screen's rhythm; then it starts once that rhythm has been caught, a set number of refreshes has gone by, or
   the movie is already over.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_IsStartSync
int sfply_IsStartSync(SfdPly *h) {
    int *c = h->cond;
    SfdTim *d = &h->tim;
    if (c[14] == 0) {
        return 1;
    }
    if (c[SFD_COND_VIDEO] == 0) {
        return 1;
    }
    if (d->disp_sync_cnt != 0) {
        return 1;
    }
    if (d->count >= c[45]) {
        return 1;
    }
    return sfply_IsEtrg(h) != 0;
}

/* Pauses a playing movie by itself when the disc has not kept up, and lets it carry on when data is back. Each such
   stall is counted. Out: 0, or an error from pausing.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_ChkBpa
int sfply_ChkBpa(SfdPly *h) {
    char lock[16];
    SfdPlyInf *t = &h->plyInf;
    int result;
    sfd_Lock(lock);
    result = 0;
    if (t->bpaActive == 0) {
        if (sfply_IsBpaOn(h) != 0) {
            t->bpaActive = 1;
            t->noSupply++;
            result = SFPL2_Pause(h, 1);
        }
    } else if (sfply_IsBpaOff(h) != 0) {
        t->bpaActive = 0;
        result = SFPL2_Pause(h, 0);
    }
    sfd_Unlock(lock);
    return result;
}
