// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAF0E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAD1A0 get_common_global
#define func_00BAF0E0 des_encrypt

#include "pes6/types.h"
typedef unsigned long DES_LONG;
typedef struct {
    u8 pad[0x240];
    DES_LONG sbox[8][64];
} Tables;
extern const Tables *func_00BAD1A0(void);
#define ROTATE(a, n) (((a) >> (n)) + ((a) << (32 - (n))))
#define LOAD_DATA_tmp(R, S, u, t, unused1, unused2)                                                \
    do {                                                                                           \
        u = (R) ^ s[(S)];                                                                          \
        t = (R) ^ s[(S) + 1];                                                                      \
    } while (0)
#define D_ENCRYPT(LL, R, S)                                                                        \
    {                                                                                              \
        DES_LONG shifted;                                                                          \
        const Tables *tables = func_00BAD1A0();                                                    \
        t = (R) ^ s[(S) + 1];                                                                      \
        u = (R) ^ s[(S)];                                                                          \
        shifted = (t >> 4) + (t << (32 - 4));                                                      \
        t = shifted;                                                                               \
        LL ^= tables->sbox[0][(u >> 2L) & 0x3f] ^ tables->sbox[2][(u >> 10L) & 0x3f] ^             \
              tables->sbox[4][(u >> 18L) & 0x3f] ^ tables->sbox[6][(u >> 26L) & 0x3f] ^            \
              tables->sbox[1][(t >> 2L) & 0x3f] ^ tables->sbox[3][(t >> 10L) & 0x3f] ^             \
              tables->sbox[5][(t >> 18L) & 0x3f] ^ tables->sbox[7][(t >> 26L) & 0x3f];             \
    }
#define PERM_OP(a, b, t, n, m) ((t) = ((((a) >> (n)) ^ (b)) & (m)), (b) ^= (t), (a) ^= ((t) << (n)))

#define IP(l, r)                                                                                   \
    {                                                                                              \
        register DES_LONG tt;                                                                      \
        PERM_OP(r, l, tt, 4, 0x0f0f0f0fL);                                                         \
        PERM_OP(l, r, tt, 16, 0x0000ffffL);                                                        \
        PERM_OP(r, l, tt, 2, 0x33333333L);                                                         \
        PERM_OP(l, r, tt, 8, 0x00ff00ffL);                                                         \
        PERM_OP(r, l, tt, 1, 0x55555555L);                                                         \
    }

#define FP(l, r)                                                                                   \
    {                                                                                              \
        register DES_LONG tt;                                                                      \
        PERM_OP(l, r, tt, 1, 0x55555555L);                                                         \
        PERM_OP(r, l, tt, 8, 0x00ff00ffL);                                                         \
        PERM_OP(l, r, tt, 2, 0x33333333L);                                                         \
        PERM_OP(r, l, tt, 16, 0x0000ffffL);                                                        \
        PERM_OP(l, r, tt, 4, 0x0f0f0f0fL);                                                         \
    }

// src: PES6 src/overlays/https/func_00BAF0E0.c func_00BAF0E0
void func_00BAF0E0(DES_LONG *data, const DES_LONG *ks, int enc) {
    register DES_LONG l, r, u, t;

    register int i;

    const DES_LONG *s;

    r = data[0];
    l = data[1];

    IP(r, l);

    r = ROTATE(r, 29) & 0xffffffffL;
    l = ROTATE(l, 29) & 0xffffffffL;

    s = ks;

    if (enc) {
        for (i = 0; i < 32; i += 8) {
            D_ENCRYPT(l, r, i + 0);
            D_ENCRYPT(r, l, i + 2);
            D_ENCRYPT(l, r, i + 4);
            D_ENCRYPT(r, l, i + 6);
        }

    } else {
        for (i = 30; i > 0; i -= 8) {
            D_ENCRYPT(l, r, i - 0);
            D_ENCRYPT(r, l, i - 2);
            D_ENCRYPT(l, r, i - 4);
            D_ENCRYPT(r, l, i - 6);
        }
    }

    l = ROTATE(l, 3) & 0xffffffffL;
    r = ROTATE(r, 3) & 0xffffffffL;

    FP(r, l);
    data[0] = l;
    data[1] = r;
    l = r = t = u = 0;
}
