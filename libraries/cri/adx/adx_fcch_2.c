// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adx_fcch_2.c */
/* Source: decompiled for this project from the game's code; no donor.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* CRI: SJERR_CallErr passes both arguments on to SVM. */

void SVM_CallErr1(void *a, int b);

/* Reports a pipe error through the library's error path.
   Games: Both games.
   Versions: Japanese. */
void SJERR_CallErr(void *a, int b) {
    SVM_CallErr1(a, b);
}
