// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > system > mpsutl.c */
/* CRI stream splitter (MPS): copying and filling memory in unrolled loops.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpsutl.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Copies `n` bytes. The odd bytes go first one at a time; the rest go in blocks of 32, written out longhand for speed.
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

/* Copies `n` 32-bit numbers. The odd ones go first one at a time; the rest go in blocks of 16, written out longhand
   for speed.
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

/* Fills `count` bytes with one value, working backwards from the end: the odd bytes first, then blocks of 16.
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

/* Fills `count` 32-bit numbers with one value, working backwards from the end: the odd ones first, then blocks of 16.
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

/* Would start a small helper part of the library; there is nothing to start.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpsutl.c mpsutl_Init
void mpsutl_Init(void) {
}

/* Would end a small helper part of the library; there is nothing to end.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpsutl.c mpsutl_Finish
void mpsutl_Finish(void) {
}
