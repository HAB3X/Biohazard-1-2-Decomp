// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdout_scan.c */
/* CRI Sofdec video output element: handing out frames, and the prepared mark.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdout.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

#define SFOUT_SLOT 6

int sfvom_IsPrepEnd(SfdPly *hn);

/* Marks the picture-output stage as ready once its input area is.
   Games: Both games; File 2 also has its own copy in sfdout_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c sfvom_ChkPrepFlg
void sfvom_ChkPrepFlg(SfdPly *hn) {
    if (SFTRN_GetPrepFlg(hn, SFOUT_SLOT) != 1 && SFBUF_GetPrepFlg(hn, hn->trn[SFOUT_SLOT].bufIn) == 1
        && sfvom_IsPrepEnd(hn) != 0) {
        SFTRN_SetPrepFlg(hn, SFOUT_SLOT, 1);
    }
}

/* Gives the next picture to show, but only when the movie is on standby or playing and that picture's time has come;
   otherwise none. Out: 0, or an error from fetching.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c SFVOM_GetRead
int SFVOM_GetRead(SfdPly *hn, SfdFrameInfo **data) {
    int result;

    if ((unsigned int)(hn->stat - 3) >= 2) {
        *data = 0;
        return 0;
    }
    result = SFBUF_VfrmGetRead(hn, hn->trn[SFOUT_SLOT].bufIn, data);
    if (result != 0) {
        return result;
    }
    result = SFTIM_IsGetFrmTime(hn, *data);
    if (result == 0) {
        *data = 0;
        return result;
    }
    return 0;
}
