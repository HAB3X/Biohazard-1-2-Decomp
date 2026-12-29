// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 0034e140.c */
/* CRI Sofdec movies: the sequence header's fix mark in a movie header. From God Hand's decomp (god-hand-decomp, MIT):
   src/cod/0034e140.c.
   The words these comments use are explained in libraries/README.md. */


extern void *getElemInfPtr();

extern int isEnableVidFtr();

/* Reads the "main header is fixed" mark of one picture track from a movie file's header (the main header is MPEG's
   "sequence header", the one at the front of the pictures); it is the fifth of the yes-or-no marks packed into one byte
   of the track's details. Runs as a movie starts, when the movie decoder reads the movie file's header
   (SFHDS_ProcessHdr). In: the header reader's record; the track's number; where to put the answer. Out: 1 when read; 0
   when the header has no such track or the track carries no such details.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: GODHAND src/cod/0034e140.c SFH_AnlyFtrShcFixFlg
int SFH_AnlyFtrShcFixFlg(void *a0, int a1, int *out)  {
    void *p;
    unsigned char k;
    unsigned char b;

    k = a1 & 0xFF;
    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    p = getElemInfPtr(a0, k);
    if (p == 0)
        return 0;
    if (isEnableVidFtr(k, p) == 0)
        return 0;
    /* Byte 35 of the track's entry is its marks byte; 0x10 picks the fifth of its eight yes-or-no marks. */
    b = (*(unsigned char *)((char *)p + 0x23)) & 0x10;
    *out = b != 0;
    return 1;
}
