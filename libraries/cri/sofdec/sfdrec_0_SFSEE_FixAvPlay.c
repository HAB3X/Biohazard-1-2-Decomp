// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_SFSEE_FixAvPlay.c */
/* CRI Sofdec seeking (SFSEE): whether the movie has video and audio.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Notes in the jump record whether the movie has pictures and sound, the first time this is known.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFSEE_FixAvPlay
void SFSEE_FixAvPlay(void *sfd, int video, int audio) {
    SfdPly *hn = sfd;
    SfdRec *record = hn->see.rec;

    if (record != 0) {
        if (record->id3512 < 0) {
            record->id3512 = video;
        }
        if (record->id3516 < 0) {
            record->id3516 = audio;
        }
    }
}
