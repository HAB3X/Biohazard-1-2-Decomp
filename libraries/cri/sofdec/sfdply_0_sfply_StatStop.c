// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_StatStop.c */
/* CRI Sofdec handles: the step of a stopped movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* The movie decoder's step for a stopped movie. (The decoder is the part of CRI's movie library that plays one movie
   file; a "round" is one pass of its work.) A request to get ready, stand by, play or finish (requests 2, 3, 4 and 6)
   moves it to state 2, getting ready; any other request leaves it stopped. Out: the state to be in next.
   The decoder's states, here and in the files around it: 0 not set up, 1 stopped, 2 getting ready, 3 on standby (ready,
   waiting to start), 4 playing, 6 finished.
   Runs when the game starts a movie (the opening, title, ending or another of its movies): sfply_ExecOne calls it on
   each round while the decoder is stopped.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_StatStop
int sfply_StatStop(SfdPly *h) {
    int req = h->reqStat;
    int st = h->stat;
    if (req >= 2 && (req < 5 || req == 6)) {
        st = 2;
    }
    return st;
}
