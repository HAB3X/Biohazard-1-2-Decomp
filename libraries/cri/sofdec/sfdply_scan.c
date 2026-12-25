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

/* Says whether a movie on standby may start now. Out: 1 to start, 0 to wait.
   It starts at once when setting 14 (the pictures wait for the TV's beat) is off, or the movie has no pictures. Else it
   waits until the pictures have caught the TV's beat (the TV shows a new picture 60 times a second), or until setting
   45, a number of TV pictures, have gone by, or until the movie has already ended.
   Runs while a movie gets ready or waits on standby (sfply_StatPrep, sfply_StatStby).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_IsStartSync
int sfply_IsStartSync(SfdPly *h) {
    int *c = h->cond;
    SfdTim *d = &h->tim;
    /* Setting 14 off: the pictures need not wait for the TV's beat. */
    if (c[14] == 0) {
        return 1;
    }
    if (c[SFD_COND_VIDEO] == 0) {
        return 1;
    }
    /* The beat has been caught, or setting 45's number of TV pictures has gone by. */
    if (d->disp_sync_cnt != 0) {
        return 1;
    }
    if (d->count >= c[45]) {
        return 1;
    }
    return sfply_IsEtrg(h) != 0;
}

/* Pauses a playing movie by itself when the disc has not kept up, and lets it carry on when the data is back. The
   player sees the movie hold still for a moment. Each such stall is counted. Out: 0, or an error from pausing. ("Bpa"
   is CRI's short name for this automatic pause.)
   Runs over and over while a movie plays (from sfply_StatPlay).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_ChkBpa
int sfply_ChkBpa(SfdPly *h) {
    char lock[16];
    SfdPlyInf *t = &h->plyInf;
    int result;
    /* Hold the library's lock (see libraries/README.md) so the movie's other job cannot change the pause meanwhile. */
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
