// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdsync_scan3.c */
/* CRI Sofdec joined files (SFCON): the lengths of the files' audio.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdsync.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Notes the length, in sound values, of a file's sound and its sampling rate (sound values a second), for the picture
   side of the clock, in a list of 32. It holds the library's lock (see libraries/README.md) so the reader on the other
   side never sees a half-written entry. Out: 1, or 0 when the list is full.
   Runs while a movie plays, each time the sound decoder reads a sound header (sfadxt_HeadDecCallBack).
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdsync.c SFCON_WriteTotSmplQue
int SFCON_WriteTotSmplQue(void *sfd, int nsmpl, int sfreq) {
    SfdPly *hn = sfd;
    SfdTim *tim = &hn->tim;
    char guard[16];
    int ok = 0;

    sfd_Lock(guard);
    if (tim->queue.wr - tim->queue.rd < 32) {
        tim->queue.last = sfreq;
        tim->queue.items[tim->queue.wr % 32] = nsmpl;
        ok = 1;
        tim->queue.wr++;
    }
    sfd_Unlock(guard);
    return ok;
}
