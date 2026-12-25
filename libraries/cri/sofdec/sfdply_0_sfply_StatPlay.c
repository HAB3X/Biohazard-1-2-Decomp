// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_StatPlay.c */
/* CRI Sofdec handles: the step of a playing movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfply_ChkBpa(SfdPly *h);
int sfply_ChkFin(SfdPly *h);

/* A decoder's round for a playing movie (state 4): looks for the movie's end (sfply_ChkFin) and for data running short
   (sfply_ChkBpa); if either acted, the state stays as it is for this round. Otherwise it stays playing while states 2
   to 4 are asked for, and moves to ended (state 6) when that was asked for. Out: the state to be in next. sfply_ExecOne
   runs it on each round while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_StatPlay
int sfply_StatPlay(SfdPly *h) {
    int req;
    int st;
    if (sfply_ChkFin(h) != 0 || sfply_ChkBpa(h) != 0) {
        return h->stat;
    }
    req = h->reqStat;
    st = h->stat;
    if (req >= 2) {
        if (req < 5) {
            return st;
        }
        if (req == 6) {
            st = 6;
        }
    }
    return st;
}
