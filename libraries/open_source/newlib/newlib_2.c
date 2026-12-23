// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > newlib_2.c */
/* C library (newlib): memmove. memchr (Libc_Memchr), next to it in the game, was written in assembly with the EE's
   128-bit instructions; it builds from the split's assembly and counts as assembly (tools/functions.py).
   memcpy, before it in the game, is still built from the split's assembly: newlib's memcpy.c shape with the EE
   quadword (two lq/sq per 32 bytes while both are 16-byte aligned, then ld/sd, then bytes) compiles 42 words off at
   ee-gcc 2.96 (the original keeps dst in t0), and a definition here would disagree with the tree's many memcpy
   declarations.
   From Dark Ages of the Rose's decomp (kira-502/dotr-decomp, CC0): src/sdk/newlib_2.c. */

typedef int s32;
typedef unsigned int u32;

#ifdef NON_MATCHING /* memmove: the game's memmove is 65 instructions that read like hand-written assembly (no delay
   slot filled, the arguments used in the registers they arrive in); it was matched only by pasting that assembly into
   C, which does not count. This is newlib's plain C (40 instructions), kept as the behaviour.
   2026-12-23 (ng-B): the game's body is newlib's speed version with the EE's quadword: two u_long128 copies per 32
   bytes while both are 16-byte aligned, then 8-byte longs, then bytes, all with an unsigned length. Written so
   (api-run/rewrite/scratch/ng-B/mm3.c) it is 70 instructions for 65 at ee-gcc 2.96 (74 at 2.9); the original keeps
   dst_void in t0 and copies it, and leaves the byte loop's delay slot empty. */
/* Copies n bytes between areas that may overlap and returns dst. */
// src: DOTR src/sdk/newlib_2.c memmove
void *memmove(void *dst, const void *src, u32 n) {
    char *d = dst;
    const char *s = src;

    if (s < d && d < s + n) {
        s += n;
        d += n;
        while (n--) {
            *--d = *--s;
        }
    } else {
        while (n--) {
            *d++ = *s++;
        }
    }
    return dst;
}
#endif
