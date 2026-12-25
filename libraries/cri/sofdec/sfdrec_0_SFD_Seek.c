// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_SFD_Seek.c */
/* CRI Sofdec seeking (SFSEE): starting at another time.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Gets a movie ready to start from another time. It stops the movie, turns off setting 47 ("stop after the header"),
   switches off pictures or sound the file was found not to have, notes the time wanted, and calls function 13 ("Seek",
   get ready for data that begins part-way) of every stage. An invalid decoder record is reported as CRI's error
   0xFF000158.
   Nothing in either game calls it; neither game starts a movie part-way.
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFD_Seek
void SFD_Seek(SfdPly *hn, SfdRecSub *settings) {
    SfdRec *timing;
    if (SFLIB_CheckHn(hn) != 0) {
        SFLIB_SetErr(0, 0xFF000158);
        return;
    }
    timing = hn->see.rec;
    if (timing == 0) {
        return;
    }
    if (SFPLY_Stop(hn) != 0) {
        return;
    }
    SFSET_SetCond(hn, 47, 0);
    if (timing->hasVideo == 0) {
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
    }
    if (timing->hasAudio == 0) {
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
    }
    hn->see.sub = *settings;
    SFTRN_CallTrSetup(hn, 13);
}
