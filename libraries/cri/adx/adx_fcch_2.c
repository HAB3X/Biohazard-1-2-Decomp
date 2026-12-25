// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adx_fcch_2.c */
/* Source: decompiled for this project from the game's code; no donor.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* CRI: SJERR_CallErr passes both arguments on to SVM. */

void SVM_CallErr1(void *a, int b);

/* Reports a pipe error (a pipe is CRI's holder for data on its way from one part to another) by handing it to
   SVM_CallErr1, the library's one place for reporting errors. In: `a`, the error's text; `b`, a second value (the
   callers pass only the text, so it holds whatever was left over). The pipe kinds' own error functions (SJMEM_Error,
   SJRBF_Error, SJUNI_Error) run it.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
void SJERR_CallErr(void *a, int b) {
    SVM_CallErr1(a, b);
}
