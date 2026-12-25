// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 003272c0.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/003272c0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/MpvDec.h"

extern void *getElemInfPtr(void *, int);

/* Reads the MPEG layer of one sound track from a movie file's header (MPEG sound comes in three layers, 1 to 3, each a
   different way of packing the sound). Runs as a movie starts, when the movie decoder reads the movie file's header
   (SFHDS_ProcessHdr). In: the header reader's record; the track's number; where to put the answer. Out: 1 when read; 0
   when the header has no such track or it is not a sound track, or its packing is not kind 1 (MPEG sound), the only
   kind that has layers.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy in SFH_AnlyElemLayer_f2.c.
   Versions: Japanese. */
// src: GODHAND src/cod/003272c0.c SFH_AnlyElemLayer
int SFH_AnlyElemLayer(void *a0, int a1, int *a2)  {
    int *s2;
    int s0;
    void *s1;
    int v0;
    int v1;
    s2 = a2;
    s0 = a1 & 0xFF;
    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    s1 = getElemInfPtr(a0, s0);
    if (!s1) {
        return 0;
    }
    /* The track's stream number says its kind: 0xC0 marks a sound track, 0xE0 a picture track. */
    v0 = chkStmId(s0);
    if (v0 != 0xC0) {
        return 0;
    }
    v1 = *(unsigned char *)((char *)s1 + 0x19); /* byte 25 of the track's entry in the header */
    /* Only packing kind 1 (MPEG sound) has layers. */
    if (v1 != 1) {
        return 0;
    }
    v1 = *(unsigned char *)((char *)s1 + 0x1A); /* byte 26 of the track's entry in the header */
    *s2 = v1;
    return 1;
}
