// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmps_scan6.c */
/* CRI Sofdec stream splitter: its set-up for a handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mps_ob.h" /* Outbreak's layout */

void sfmps_InitInf(SfdMpsPrm *prm);
void sfmps_ErrFn(void *hn, int code);
int sfmps_DestroySub(MpsHn *mps);

/* Makes the splitter stage (step 3, "Create", of stage 1's table): clears its record and makes its file-format reader,
   with the decoder's error function registered. Out: 0, or CRI's error 0xFF000D08 (no reader) or 0xFF000D09 (the error
   function could not be set).
   Runs when the game sets up a movie player (sfply_TrCreate).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_Create
int SFMPS_Create(SfdPly *hn) {
    SfdMpsPrm *prm = &hn->mps;
    MpsHn *mps;
    int r;

    hn->trn[1].hn.mps = prm;
    sfmps_InitInf(prm);
    mps = MPS_Create();
    if (mps == 0) {
        return SFLIB_SetErr(hn, 0xFF000D08);
    }
    r = MPS_SetErrFn(mps, (MpsErrFn)sfmps_ErrFn, hn);
    if (r != 0) {
        sfmps_DestroySub(mps);
        return SFLIB_SetErr(hn, 0xFF000D09);
    }
    prm->mps = mps;
    return r;
}
