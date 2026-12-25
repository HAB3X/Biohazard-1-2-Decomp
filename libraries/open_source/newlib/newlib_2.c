// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > newlib_2.c */
/* C library (newlib): memmove. memchr (Libc_Memchr), next to it in the game, was written in assembly with the EE's
   128-bit instructions; it builds from the split's assembly and counts as assembly (tools/functions.py).
   memcpy, before it in the game, is still built from the split's assembly: newlib's memcpy.c shape with the EE
   quadword (two lq/sq per 32 bytes while both are 16-byte aligned, then ld/sd, then bytes) is 11 words from the
   game at best (a compiler build we do not have: see memmove's note and docs/KNOWN_GAPS.md), and a definition here
   would disagree with the tree's many memcpy declarations.
   From Dark Ages of the Rose's decomp (kira-502/dotr-decomp, CC0): src/sdk/newlib_2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef int s32;
typedef unsigned int u32;

#ifdef NON_MATCHING /* memmove: the game's memmove is 65 instructions that read like hand-written assembly (no delay
   slot filled, the arguments used in the registers they arrive in); it was matched only by pasting that assembly into
   C, which does not count. This is newlib's plain C (40 instructions), kept as the behaviour.
   2026-12-23 (ng-B): the game's body is newlib's speed version with the EE's quadword: two u_long128 copies per 32
   bytes while both are 16-byte aligned, then 8-byte longs, then bytes, all with an unsigned length. Written so
   (api-run/rewrite/scratch/ng-B/mm3.c) it is 70 instructions for 65 at ee-gcc 2.96 (74 at 2.9); the original keeps
   dst_void in t0 and copies it, and leaves the byte loop's delay slot empty.
   gap-check (2026-12-24), KNOWN GAP (compiler build): with newlib's own `int len = len0;` (not unsigned) memcpy is
   11 words from the game at the SN ee-gcc 2.95.2 / 2.95.3 builds, every one a register choice (the game keeps
   dst0 in t0, the two 128-bit values in v1 and v0, the loop flag in a0, and copies -1 from v0), and 20 at ee-gcc
   2.96, 29 at 2.9; memmove 46 / 61 / 57. No build we have pads short loops as the game does either (a nop in the
   byte loop's delay slot, the 8-byte loop's slot filled): 2.9 leaves both slots empty and 2.96 puts its nop before
   the branch; none of 248 flag sets per build gives the game's pair. Sony's own 2.95-line compiler built this libc; we do not have it.
   docs/KNOWN_GAPS.md. */
/* Copies bytes from one place to another, safely even when the two areas overlap (the C library's memmove). In: `dst`,
   `src`, `n`. Out: `dst`.
   Code note: this C does the same job as the game's memmove but does not build to the game's exact bytes, so the
   build uses the game's own machine code instead; the note above says why, for programmers.
   Name: the C library's own name, as Dark Ages of the Rose's decomp has it. The online code calls it: the web
   address code (addresses.c), the message queues (packet_queue_send_receive.c) and the memory block resizer
   (resizing_a_memory_block.c).
   Games: Both games.
   Versions: Japanese. */
// src: DOTR src/sdk/newlib_2.c memmove
void *memmove(void *dst, const void *src, u32 n) {
    char *d = dst;
    const char *s = src;

    /* When the destination starts inside the source, copy from the last byte backwards, so no byte is overwritten
       before it is copied. Otherwise copy forwards. */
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
