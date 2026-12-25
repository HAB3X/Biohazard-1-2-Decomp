// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sftim_scan6.c */
/* CRI Sofdec clock: the kept time.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit);

/* Gives the movie's time as the library kept it at its last pass of work. When none has been kept yet, it reads the
   clock instead and gives back that reading's answer. Out: 0 when a kept time is used.
   Name: CRI's, from Monster Hunter's symbol list. The movie player asks it while a movie plays: to see whether a
   picture is late, and whether a set pause or end time has come.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTIM_GetTime
int SFTIM_GetTime(void *sfd, int *time, int *unit) {
    SfdPly *hn = sfd;
    SfdTim *tim = &hn->tim;
    if (tim->cached_pos == -5) {
        return SFTIM_GetNowTime(hn, time, unit);
    }
    *time = tim->cached_pos;
    *unit = tim->cached_rate;
    return 0;
}
