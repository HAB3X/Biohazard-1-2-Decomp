// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdout.c */
/* CRI Sofdec video output element: its server step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdout.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfvom_OutputServer(SfdPly *hn);
void sfvom_ChkTermFlg(SfdPly *hn);
void sfvom_ChkPrepFlg(SfdPly *hn);

/* The picture-output stage's round (its share of the decoder's regular work; the stage is stage 6 of the decoder's
   chain and hands decoded pictures to the game). It checks whether the pictures have ended, does its own work (none),
   and checks whether it is ready. It does nothing when the movie shows no pictures (setting 5, "has pictures", off).
   Out: what its own work gives back, always 0. The decoder calls it through the stage's table of steps on each round
   while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c SFVOM_ExecServer
int SFVOM_ExecServer(SfdPly *hn) {
    int result;

    if (SFSET_GetCond(hn, SFD_COND_VIDEO) == 0) {
        return 0;
    }
    sfvom_ChkTermFlg(hn);
    result = sfvom_OutputServer(hn);
    sfvom_ChkPrepFlg(hn);
    return result;
}

/* Says whether the last picture's time has passed, by the movie clock. When the movie keeps no clock (setting "sync
   mode" 0), the answer is always 1 (yes). sfvom_ChkTermFlg asks it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c sfvom_IsTerm
int sfvom_IsTerm(SfdPly *hn) {
    if (SFSET_GetCond(hn, SFD_COND_SYNCMODE) == 0) {
        return 1;
    }
    return SFTIM_IsVideoTerm(hn) != 0;
}

/* Says whether the picture-output stage is ready. It has nothing to wait for, so the answer is always 1 (ready).
   sfvom_ChkPrepFlg asks it while a movie gets ready.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in sfd_mps_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c sfvom_IsPrepEnd
int sfvom_IsPrepEnd(SfdPly *hn) {
    return 1;
}

/* The picture-output stage's own work in a round. There is none, since the movie player fetches each picture itself
   (SFVOM_GetRead). Out: always 0. SFVOM_ExecServer calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c sfvom_OutputServer
int sfvom_OutputServer(SfdPly *hn) {
    return 0;
}

/* The picture-output stage's "make" step. It has nothing to set up. Out: always 0. The decoder calls it through the
   stage's table of steps when a movie player is made.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c SFVOM_Create
int SFVOM_Create(void) {
    return 0;
}
