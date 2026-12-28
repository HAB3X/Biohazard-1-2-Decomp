// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > memcpy.c */
/* C library (newlib): memcpy, in Sony's version for the EE, which copies 16 bytes at a time.
   From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00125F38.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
typedef unsigned int size_t;
typedef int u128 __attribute__((mode(TI)));

/* Copies len0 bytes from src0 to dst0. When both start on a 16-byte line and there are 32 bytes or more, it copies
   blocks of 32 bytes, then of 8; the rest goes byte by byte. Out: dst0.
   Name: the C library's own name.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/func_00125F38.c memcpy
void *memcpy(void *dst0, const void *src0, size_t len0) {
    char *dst = dst0;
    const char *src = src0;
    u128 *aligned_dst;
    const u128 *aligned_src;
    int len = len0;

    if (!(len < 32U) && !(((long)src & 15) | ((long)dst & 15))) {
        aligned_dst = (u128 *)dst;
        aligned_src = (const u128 *)src;
    big:
        {
            /* match: the game keeps the two quads in v1 and v0 so the loop test lands in a0 */
            register u128 quadA __asm__("$3");
            register u128 quadB __asm__("$2");
            quadA = *aligned_src++;
            *aligned_dst++ = quadA;
            quadB = *aligned_src++;
            *aligned_dst++ = quadB;
        }
        len -= 32;
        if (len >= 32U) {
            goto big;
        }

        if (len >= 8U) {
        word:
            /* match: empty asm counts as an instruction so ee-gcc's r5900 short-loop pass keeps the delay slot filled */
            __asm__ volatile ("");
            *(long *)aligned_dst = *(long *)aligned_src;
            aligned_dst = (u128 *)((long *)aligned_dst + 1);
            aligned_src = (u128 *)((long *)aligned_src + 1);
            len -= 8;
            if (len >= 8U) {
                goto word;
            }
        }

        dst = (char *)aligned_dst;
        src = (char *)aligned_src;
    }

    len--;
    {
        int k = -1;
        if (len != k) {
            int m;
            /* match: empty asm makes the loop's -1 a register copy of k (daddu a0, v0, zero) */
            __asm__ ("" : "=r"(m) : "0"(k));
        byte:
            *dst++ = *src++;
            len--;
            if (len != m) {
                goto byte;
            }
        }
    }

    return dst0;
}
