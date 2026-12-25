// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_TrCreate.c */
/* CRI Sofdec handles: creating the elements.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Makes every stage of a movie decoder. The stages are the decoder's parts that hand the movie on, one to the next: the
   file's input, the splitter that sorts it into pictures and sound, the picture decoder, the sound decoder and the
   outputs. It calls function 3 ("Create") of each stage. Out: 0, or the first stage's error.
   Runs when the game sets up a movie player, before a movie starts (create_movie_player, through SFD_Create and
   sfply_InitHn).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_TrCreate
int sfply_TrCreate(SfdPly *h) {
    return SFTRN_CallTrSetup(h, 3);
}
