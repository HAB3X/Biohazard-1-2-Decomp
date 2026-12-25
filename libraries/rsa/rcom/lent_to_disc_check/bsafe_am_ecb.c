// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_am_ecb.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_ecb.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_ecb.c
/*
 * AM_ECB_ENCRYPT and AM_ECB_DECRYPT: the ECB feedback mode.
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_amtype.h"
#include "rcom/bsafe_aitype.h"


/* ECB: the context is {void *block; unsigned int len;} */
typedef struct EcbContext {
    void *block;
    unsigned int len;
} EcbContext;

/* One of the routines of the "no chaining" rule (each block is scrambled on its own), which the library calls from a
   list: says how much working memory it needs (8 bytes). Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int ECBQuery(unsigned int *contextLen)
{
    *contextLen = 8;
    return 0;
}

/* One of the routines of the "no chaining" rule (each block is scrambled on its own), which the library calls from a
   list: takes memory for one block; the block's size in bytes is the first byte of the settings. Out: 0, or 16 when
   memory runs out.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int ECBInit(EcbContext *ctx, void *unused, const unsigned char *info)
{
    unsigned int len = *info;
    void *p = T_malloc(len);

    ctx->block = p;
    if (p == 0)
        return 16;
    ctx->len = len;
    return 0;
}

/* Copies a cipher block by 32-bit words (len a multiple of 8). */
#define CBC_COPY_BLOCK(d, s, len) {                                 \
        unsigned char *dst = (d);                                    \
        const unsigned char *src = (s);                              \
                                                                     \
        for (i = 0; i < (len); i += 8) {                             \
            unsigned int w0, w1;                                     \
            w0 = *(const unsigned int *)(src + i);                   \
            *(unsigned int *)(dst + i) = w0;                         \
            w1 = *(const unsigned int *)(src + i + 4);               \
            *(unsigned int *)(dst + i + 4) = w1;                     \
        }                                                            \
    }

/* One of the routines of the "no chaining" rule (each block is scrambled on its own), which the library calls from a
   list: scrambles every whole block of the data, each on its own. Bytes left over that make less than a block are not
   scrambled and not counted. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int ECBEncryptUpdate(EcbContext *ctx, A_BlockCipherAlga *ops, void *algCtx,
                            unsigned char *output, unsigned int *outputLen,
                            const unsigned char *input, unsigned int inputLen)
{
    unsigned int blockLen = ctx->len;
    unsigned char *block = (unsigned char *)ctx->block;
    unsigned int i;
    unsigned int total = 0;

    while (inputLen >= blockLen) {
        CBC_COPY_BLOCK(block, input, blockLen);
        ops->Encrypt(algCtx, block, block);
        for (i = 0; i < blockLen; i += 8) {
            *(unsigned int *)(output + i) = *(const unsigned int *)(block + i);
            *(unsigned int *)(output + i + 4) = *(const unsigned int *)(block + i + 4);
        }
        input += blockLen;
        inputLen -= blockLen;
        output += blockLen;
        total += blockLen;
    }
    *outputLen = total;
    return 0;
}

/* One of the routines of the "no chaining" rule (each block is scrambled on its own), which the library calls from a
   list: unscrambles every whole block of the data, each on its own. Bytes left over that make less than a block are
   skipped. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int ECBDecryptUpdate(EcbContext *ctx, A_BlockCipherAlga *ops, void *algCtx,
                            unsigned char *output, unsigned int *outputLen,
                            const unsigned char *input, unsigned int inputLen)
{
    unsigned int blockLen = ctx->len;
    unsigned int total = 0;
    unsigned char *block = (unsigned char *)ctx->block;
    unsigned int i;

    while (inputLen >= blockLen) {
        CBC_COPY_BLOCK(block, input, blockLen);
        ops->Decrypt(algCtx, block, block);
        for (i = 0; i < blockLen; i += 8) {
            *(unsigned int *)(output + i) = *(const unsigned int *)(block + i);
            *(unsigned int *)(output + i + 4) = *(const unsigned int *)(block + i + 4);
        }
        input += blockLen;
        inputLen -= blockLen;
        output += blockLen;
        total += blockLen;
    }
    *outputLen = total;
    return 0;
}

/* One of the routines of the "no chaining" rule (each block is scrambled on its own), which the library calls from a
   list: nothing to finish. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int ECBFinal(EcbContext *ctx)
{
    return 0;
}

/* One of the routines of the "no chaining" rule (each block is scrambled on its own), which the library calls from a
   list: gives the block size. Out: 0, or 11 when it has not been set.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int ECBGetBlockLen(EcbContext *ctx, unsigned int *blockLen)
{
    unsigned int len = ctx->len;

    *blockLen = len;
    return len ? 0 : 11;
}

static int ECBContextDestructor(EcbContext *ctx);

/* One of the routines of the "no chaining" rule (each block is scrambled on its own), which the library calls from a
   list: arranges for its block memory to be freed when its working record (the memory it keeps while it runs) is freed.
   Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int ECBSetContextDestructor(BsafePoolEntry *entry)
{
    entry->destructor = (BsafeDestructorFn)ECBContextDestructor;
    return 0;
}

/* Wipes and frees the "no chaining" rule's block memory. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int ECBContextDestructor(EcbContext *ctx)
{
    if (ctx == 0)
        return 0;
    if (ctx->block != 0) {
        T_memset(ctx->block, 0, ctx->len);
        T_free(ctx->block);
    }
    return 0;
}

/* One of the routines of the "no chaining" rule (each block is scrambled on its own), which the library calls from a
   list: fills the list's place for "change the starting value". This rule has no starting value (no block mixed into
   the first one), so it only answers 9 ("not supported"). RSA named it Restart.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int ECBRestart(void)
{
    return 9;
}

extern A_FeedbackAlga bsafe_am_ecb_A_ECB_ENCRYPT_ALGA;

extern B_AlgorithmMethod AM_ECB_ENCRYPT;

extern A_FeedbackAlga bsafe_am_ecb_A_ECB_DECRYPT_ALGA;

extern B_AlgorithmMethod AM_ECB_DECRYPT;
