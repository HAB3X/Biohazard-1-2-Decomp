// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfdrec_0_SFD_IsHeadAnalyEnd_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mwply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

void sfsee_IsHeadAnalyEnd(SfdRec *record, int *finished);

/* Says, through `finished`, whether the reading of the movie's header and rates has finished (1) or not (0). Out: 0. An
   invalid decoder record is reported as CRI's error 0xFF000154.
   Nothing in File 1 calls it; the game never starts a movie part-way.
   Name: CRI's, from Digimon World 4's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFD_IsHeadAnalyEnd
int SFD_IsHeadAnalyEnd(SfdPly *hn, int *finished)  {
    *finished = 0;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000154);
    }
    sfsee_IsHeadAnalyEnd(hn->see.rec, finished);
    return 0;
}
