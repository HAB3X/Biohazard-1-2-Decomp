// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpsutl.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/mps.h"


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


/* Both fills work backwards from the end: the remainder first, then blocks of 16. */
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


// src: DW4 src/cri/mpsutl.c mpsutl_Init
void mpsutl_Init(void) {
}


// src: DW4 src/cri/mpsutl.c mpsutl_Finish
void mpsutl_Finish(void) {
}
