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

/* Does one round of work for the picture-output stage: checks whether the pictures have ended and whether the stage
   is ready. Does nothing when the movie shows no pictures.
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

/* Says whether the last picture's time has passed; always yes when the movie keeps no time.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c sfvom_IsTerm
int sfvom_IsTerm(SfdPly *hn) {
    if (SFSET_GetCond(hn, SFD_COND_SYNCMODE) == 0) {
        return 1;
    }
    return SFTIM_IsVideoTerm(hn) != 0;
}

/* The picture-output stage has nothing to wait for before it is ready: always 1.
   Games: Both games; File 2 also has its own copy in sfd_mps_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c sfvom_IsPrepEnd
int sfvom_IsPrepEnd(SfdPly *hn) {
    return 1;
}

/* The picture-output stage's own work in a round: nothing, since the player fetches the pictures. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c sfvom_OutputServer
int sfvom_OutputServer(SfdPly *hn) {
    return 0;
}

/* The picture-output stage's "make": nothing to set up. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c SFVOM_Create
int SFVOM_Create(void) {
    return 0;
}
