// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_SFSEE_FixAvPlay.c */
/* CRI Sofdec seeking (SFSEE): whether the movie has video and audio.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Notes in the jump record whether the movie has pictures and sound, the first time this is known. Each of the two
   marks starts at -1 ("not known yet"), and only a mark still below 0 takes the new value.
   Runs once a movie has got ready (sfply_FixAvPlay), but does nothing in either game: neither gives a jump record.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFSEE_FixAvPlay
void SFSEE_FixAvPlay(void *sfd, int video, int audio) {
    SfdPly *hn = sfd;
    SfdRec *record = hn->see.rec;

    if (record != 0) {
        if (record->hasVideo < 0) {
            record->hasVideo = video;
        }
        if (record->hasAudio < 0) {
            record->hasAudio = audio;
        }
    }
}
