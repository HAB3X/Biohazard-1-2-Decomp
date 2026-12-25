// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > system > mpsutl.c */
/* CRI stream splitter (MPS): copying and filling memory. The loops are "unrolled": each turn copies a block of
   several values written out one by one, so the loop turns fewer times and runs faster. The film player uses these
   on the data it splits out of a film.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpsutl.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Copies `n` bytes. The left-over bytes (what is left after whole blocks of 32) go first one at a time; the rest go in
   blocks of 32 bytes, written out one by one for speed.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   The movie decoder uses it to save and restore its state (sfmpvp_SaveMpvp, sfmpvp_RestoreMpvp).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpsutl.c UTY_MemcpyByte
void UTY_MemcpyByte(void *dst, void *src, unsigned int n) {
    char *to = dst;
    char *from = src;
    int i;
    int a, b, c, d;

    for (i = n & 31; i != 0; i--) {
        *to++ = *from++;
    }
    for (n >>= 5; n != 0; n--) {
        a = *from++; b = *from++; c = *from++; d = *from++;
        to[0] = a; to[1] = b; to[2] = c; to[3] = d;
        a = *from++; b = *from++; c = *from++; d = *from++;
        to[4] = a; to[5] = b; to[6] = c; to[7] = d;
        a = *from++; b = *from++; c = *from++; d = *from++;
        to[8] = a; to[9] = b; to[10] = c; to[11] = d;
        a = *from++; b = *from++; c = *from++; d = *from++;
        to[12] = a; to[13] = b; to[14] = c; to[15] = d;
        to += 16;
        a = *from++; b = *from++; c = *from++; d = *from++;
        to[0] = a; to[1] = b; to[2] = c; to[3] = d;
        a = *from++; b = *from++; c = *from++; d = *from++;
        to[4] = a; to[5] = b; to[6] = c; to[7] = d;
        a = *from++; b = *from++; c = *from++; d = *from++;
        to[8] = a; to[9] = b; to[10] = c; to[11] = d;
        a = *from++; b = *from++; c = *from++; d = *from++;
        to[12] = a; to[13] = b; to[14] = c; to[15] = d;
        to += 16;
    }
}

/* Copies `n` 4-byte words (whole numbers of 4 bytes each). The left-over words (after whole blocks of 16) go first one
   at a time; the rest go in blocks of 16 words, written out one by one for speed.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   The movie decoder uses it when it sets up (mpvlib_InitWork, mpvlib_InitHn).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpsutl.c UTY_MemcpyDword
void UTY_MemcpyDword(void *dst, void *src, unsigned int n) {
    int *to = dst;
    int *from = src;
    int i;
    int a, b, c, d;

    for (i = n & 15; i != 0; i--) {
        *to++ = *from++;
    }
    for (n >>= 4; n != 0; n--) {
        a = *from++; b = *from++; c = *from++; d = *from++;
        to[0] = a; to[1] = b; to[2] = c; to[3] = d;
        a = *from++; b = *from++; c = *from++; d = *from++;
        to[4] = a; to[5] = b; to[6] = c; to[7] = d;
        a = *from++; b = *from++; c = *from++; d = *from++;
        to[8] = a; to[9] = b; to[10] = c; to[11] = d;
        a = *from++; b = *from++; c = *from++; d = *from++;
        to[12] = a; to[13] = b; to[14] = c; to[15] = d;
        to += 16;
    }
}

/* Fills `count` bytes with one value, working backwards from the end: the left-over bytes (after whole blocks of 16)
   first, then blocks of 16 bytes. (The code does not show why it goes backwards; it fills the same bytes either way.)
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   The movie decoder uses it when it starts (SFMPVP_Init).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpsutl.c UTY_MemsetByte
void UTY_MemsetByte(void *dst, char value, unsigned int count) {
    char *p = (char *)dst + count;
    unsigned int n;

    for (n = count & 15; n != 0; n--) {
        *--p = value;
    }
    for (count >>= 4; count != 0; count--) {
        *--p = value; *--p = value; *--p = value; *--p = value;
        *--p = value; *--p = value; *--p = value; *--p = value;
        *--p = value; *--p = value; *--p = value; *--p = value;
        *--p = value; *--p = value; *--p = value; *--p = value;
    }
}

/* Fills `count` 4-byte words with one value, working backwards from the end: the left-over words (after whole blocks
   of 16) first, then blocks of 16 words.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   The movie library uses it to clear its records when it starts and when a movie opens.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpsutl.c UTY_MemsetDword
void UTY_MemsetDword(void *dst, int value, unsigned int count) {
    int *p = (int *)dst + count;
    unsigned int n;

    for (n = count & 15; n != 0; n--) {
        *--p = value;
    }
    for (count >>= 4; count != 0; count--) {
        *--p = value; *--p = value; *--p = value; *--p = value;
        *--p = value; *--p = value; *--p = value; *--p = value;
        *--p = value; *--p = value; *--p = value; *--p = value;
        *--p = value; *--p = value; *--p = value; *--p = value;
    }
}

/* Would start this helper part of the library; there is nothing to start. The stream splitter's start-up (mps.c)
   still calls it.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpsutl.c mpsutl_Init
void mpsutl_Init(void) {
}

/* Would end this helper part of the library; there is nothing to end (the pair to mpsutl_Init).
   Name: from Digimon World 4's decomp.
   Runs when the movie library's stream reader shuts down (MPS_Finish).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpsutl.c mpsutl_Finish
void mpsutl_Finish(void) {
}
