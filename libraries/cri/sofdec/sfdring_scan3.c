// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdring_scan3.c */
/* CRI Sofdec time stamps (SFPTS): making a queue.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdring.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

/* Makes a list of time stamps in the memory given. The list starts on a 4-byte boundary (an address that divides by 4):
   the start is moved up by up to 3 bytes, so 4 bytes are held back from the size to leave room for that move.
   Runs from SFD_SetVideoPts, which nothing in either game calls.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdring.c sfpts_SetupPtsQue
void sfpts_SetupPtsQue(SfdRing *ring, char *buffer, int size) {
    char *base = (char *)((((unsigned int)buffer + 3) >> 2) << 2);
    int usable = size - 4;
    memset(base, 0, usable);
    ring->items = (SfdItem *)base;
    ring->size = usable / (int)sizeof(SfdItem);
    ring->count = 0;
    ring->wr = 0;
    ring->rd = 0;
}
