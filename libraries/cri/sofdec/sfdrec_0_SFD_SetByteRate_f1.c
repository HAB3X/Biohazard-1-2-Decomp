// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfdrec_0_SFD_SetByteRate_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mwply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

int sfsee_UpdateEByteRate(SfdPly *hn);

/* Stores the movie's data rate (bytes a second), as the game knows it, in the jump record, and works out again the rate
   used for jumping. Out: 0. An invalid decoder record is reported as CRI's error 0xFF00015B.
   Nothing in File 1 calls it; the game never starts a movie part-way.
   Name: CRI's, from Digimon World 4's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFD_SetByteRate
int SFD_SetByteRate(void *sfd, int value)  {
    SfdPly *hn = sfd;
    SfdRec *record;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF00015B);
    }
    record = hn->see.rec;
    if (record == 0) {
        return 0;
    }
    record->byterate = value;
    sfsee_UpdateEByteRate(hn);
    return 0;
}
