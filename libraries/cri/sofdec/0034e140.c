// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 0034e140.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/0034e140.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/globals_2.h"

extern void *getElemInfPtr();

extern int isEnableVidFtr();

/* Reads the "sequence header is fixed" mark (bit 4 of the marks byte) of one picture track from a movie file's
   header. In: the header reader's record; the track's number; where to put the answer. Out: 1 when read; 0 when the
   header has no such track or the track carries no such details.
   Games: Both games; File 2 also has its own copy in SFH_AnlyFtrShcFixFlg_f2.c.
   Versions: Japanese. */
// src: GODHAND src/cod/0034e140.c SFH_AnlyFtrShcFixFlg
int SFH_AnlyFtrShcFixFlg(void *a0, int a1, int *out)  {
    void *p;
    unsigned char k;
    unsigned char b;

    k = a1 & 0xFF;
    /* Outbreak's leaves the output alone until it is set */
    p = getElemInfPtr(a0, k);
    if (p == 0)
        return 0;
    if (isEnableVidFtr(k, p) == 0)
        return 0;
    b = (*(unsigned char *)((char *)p + 0x23)) & 0x10;
    *out = b != 0;
    return 1;
}
