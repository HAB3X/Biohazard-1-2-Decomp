// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_am_ecb.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the function table of the
   "no chaining" rule (ECB): each block of data is scrambled or unscrambled on its own, with nothing carried from one
   block to the next. The DNAS check (Sony's disc and network check, run before File 2 goes online) uses this library
   to scramble, unscramble and check its data; the player sees only the check's progress. Names are RSA's, from the
   RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator). Words such as function table, block
   and chaining rule are explained in libraries/README.md. Error numbers here are the inner ones (9 not supported, 11
   not set up yet, 16 out of memory), listed in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_ecb.c
/* This overlay's C already defines these under their address names. */
#define T_free func_006C8E58

#include "rcom/bsafe.h"
#include "rcom/bsafe_amtype.h"
#include "rcom/bsafe_aitype.h"

/* ECB: the context is {void *block; unsigned int len;} */
typedef struct EcbContext {
    void *block;
    unsigned int len;
} EcbContext;

/* Says how much working memory the "no chaining" rule needs: 8 bytes (where its block memory is, and the block
   size). Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int ECBQuery(unsigned int *contextLen)
{
    *contextLen = 8;
    return 0;
}

/* Takes memory for one block. The block size in bytes is the first byte of the settings. Out: 0, or 16 when memory
   runs out. Runs during the DNAS check, when a scrambler with the "no chaining" rule starts.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Scrambles every whole block of the data, each on its own. A part block left at the end is not touched and not
   counted in the output length. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.

   Code note: the block copy helper is called CBC_COPY_BLOCK because this file shares it with the usual chaining rule
   (CBC); it only copies.

   Games: File 2 only.
   Versions: Japanese. */
static int ECBEncryptUpdate(EcbContext *ctx, A_BlockCipherAlga *ops, void *algCtx,
                            unsigned char *output, unsigned int *outputLen,
                            const unsigned char *input, unsigned int inputLen)
{
    unsigned int blockLen = ctx->len;
    unsigned char *block = (unsigned char *)ctx->block;
    unsigned int i;
    unsigned int total = 0;

    /* For each whole block: copy it in, scramble it in place, copy it out, move on. */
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

/* Unscrambles every whole block of the data, each on its own. A part block left at the end is not touched and not
   counted in the output length. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int ECBDecryptUpdate(EcbContext *ctx, A_BlockCipherAlga *ops, void *algCtx,
                            unsigned char *output, unsigned int *outputLen,
                            const unsigned char *input, unsigned int inputLen)
{
    unsigned int blockLen = ctx->len;
    unsigned int total = 0;
    unsigned char *block = (unsigned char *)ctx->block;
    unsigned int i;

    /* For each whole block: copy it in, unscramble it in place, copy it out, move on. */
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

/* Finishes a message; the "no chaining" rule has nothing to finish. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int ECBFinal(EcbContext *ctx)
{
    return 0;
}

/* Gives the block size in bytes. Out: 0, or 11 ("not set up yet") when it has not been set.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int ECBGetBlockLen(EcbContext *ctx, unsigned int *blockLen)
{
    unsigned int len = ctx->len;

    *blockLen = len;
    return len ? 0 : 11;
}

static int ECBContextDestructor(EcbContext *ctx);

/* Arranges for the block memory to be wiped and freed when the scrambler's working record (its working memory) is
   freed. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int ECBSetContextDestructor(BsafePoolEntry *entry)
{
    entry->destructor = (BsafeDestructorFn)ECBContextDestructor;
    return 0;
}

/* Wipes the block memory with zeros, so no data is left behind, and frees it. Out: 0. Runs during the DNAS check,
   when a scrambler with the "no chaining" rule is destroyed.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Fills the table's "change the starting value" place: the "no chaining" rule has no starting value (RSA named this
   stand-in Restart). Out: 9, "not supported".
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int ECBRestart(void)
{
    return 9;
}
