// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA8478.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   bn_mont_ctx_new_word: allocates a Montgomery method record together with its BN_MONT_CTX in one block; returns 1
   when out of memory.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - block: the fixed-size piece of data a method works on at a time (8 bytes for DES and RC2, 64 for MD5 and SHA-1).
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   - function table, method: a record listing the functions that do one kind of job, so the library can swap one kind
     for another.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   - Montgomery speed-up: a way of doing many multiply-and-take-remainder sums against the same number quickly.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* The shared headers below still use the address names (func_...) of the decomp the code came from; these lines
   turn them into the library's own names. */
#define func_00BA5648 BN_MONT_CTX_init
#include "http/montgomery_state.h"
#include "nethttp/sslc/mem.h"

typedef struct {
    int method;
    unsigned char reserved04[12];
    BN_MONT_CTX *mont;
    int field14, field18;
    unsigned char reserved1c[4];
} MontgomeryWork;

typedef struct {
    MontgomeryWork work;
    BN_MONT_CTX storage;
} MontgomeryAllocation;

extern void *memset(void *dst, int value, size_t size);

/* Makes the working memory for the one-digit form of the Montgomery speed-up (the form that works one 64-bit digit at
   a time): a cleared record with its speed-up record inside and two empty work areas. Out: 0, or 1 when memory runs
   out.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA8478.c func_00BA8478
int bn_mont_ctx_new_word(int method, MontgomeryWork **out) {
    MontgomeryAllocation *allocation = R_malloc(sizeof(*allocation));
    if (!allocation) {
        return 1;
    }
    memset(&allocation->work, 0, sizeof(allocation->work));
    allocation->work.method = method;
    allocation->work.mont = &allocation->storage;
    BN_MONT_CTX_init(&allocation->storage);
    allocation->work.field14 = 0;
    allocation->work.field18 = 0;
    *out = &allocation->work;
    return 0;
}
