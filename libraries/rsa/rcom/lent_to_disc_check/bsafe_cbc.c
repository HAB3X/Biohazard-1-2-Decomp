// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_cbc.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_cbc.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_cbc.c
/*
 * The CBC feedback mode of BSAFE (AM_CBC_ENCRYPT, AM_CBC_DECRYPT). The context is 16 bytes: the
 * reference IV, the current IV (realigned on the reference by CBCFinal), a block of scratch and the
 * IV length. The info is the {data, len} that AIT_CBCAddInfo stores in the cache.
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_amtype.h"
#include "rcom/bsafe_aitype.h"


typedef struct CbcContext {
    void *iv;
    void *ivWork;
    void *block;
    unsigned int len;
} CbcContext;

/* One of the routines of the usual chaining rule (each block is mixed with the scrambled block before it), which the
   library calls from a list: says how much working memory it needs (16 bytes). Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CBCQuery(unsigned int *contextLen)
{
    *contextLen = 16;
    return 0;
}

/* One of the routines of the usual chaining rule (each block is mixed with the scrambled block before it), which the
   library calls from a list: takes its three blocks of memory and copies the starting value into two of them. Out: 0,
   or 16 when memory runs out.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CBCInit(CbcContext *ctx, void *unused, ITEM *info)
{
    unsigned int len = info->len;
    ctx->len = len;
    ctx->iv = T_malloc(len);
    if (ctx->iv == 0)
        return 16;
    ctx->ivWork = T_malloc(len);
    if (ctx->ivWork == 0)
        return 16;
    ctx->block = T_malloc(len);
    if (ctx->block == 0)
        return 16;
    T_memcpy(ctx->iv, info->data, len);
    T_memcpy(ctx->ivWork, info->data, len);
    return 0;
}

/* One of the routines of the usual chaining rule (each block is mixed with the scrambled block before it), which the
   library calls from a list: scrambles every whole block of the data, first mixing each with the scrambled block before
   it (the starting value for the first). Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int CBCEncryptUpdate(CbcContext *ctx, A_BlockCipherAlga *ops, void *algCtx,
                            unsigned char *output, unsigned int *outputLen,
                            const unsigned char *input, unsigned int inputLen)
{
    unsigned int blockLen = ctx->len;
    unsigned int words = blockLen >> 2;
    unsigned int total = 0;
    unsigned char *block = (unsigned char *)ctx->block;
    unsigned int i;

    while (inputLen >= blockLen) {
        for (i = 0; i < blockLen; i += 8) {
            unsigned int w0, w1;
            w0 = *(const unsigned int *)(input + i);
            *(unsigned int *)(block + i) = w0;
            w1 = *(const unsigned int *)(input + i + 4);
            *(unsigned int *)(block + i + 4) = w1;
        }
        for (i = 0; i < words; i++)
            ((unsigned int *)block)[i] ^= ((unsigned int *)ctx->ivWork)[i];
        ops->Encrypt(algCtx, block, block);
        for (i = 0; i < words; i++)
            ((unsigned int *)ctx->ivWork)[i] = ((unsigned int *)block)[i];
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

/* One of the routines of the usual chaining rule (each block is mixed with the scrambled block before it), which the
   library calls from a list: unscrambles every whole block of the data, then takes out the mix with the scrambled block
   before it. It keeps each scrambled input block, because the next block needs it. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int CBCDecryptUpdate(CbcContext *ctx, A_BlockCipherAlga *ops, void *algCtx,
                            unsigned char *output, unsigned int *outputLen,
                            const unsigned char *input, unsigned int inputLen)
{
    unsigned char *block = (unsigned char *)ctx->block;
    unsigned int blockLen = ctx->len;
    unsigned int words = blockLen >> 2;
    unsigned int i;
    unsigned int total = 0;

    while (inputLen >= blockLen) {
        for (i = 0; i < blockLen; i += 8) {
            unsigned int w0, w1;
            w0 = *(const unsigned int *)(input + i);
            *(unsigned int *)(block + i) = w0;
            w1 = *(const unsigned int *)(input + i + 4);
            *(unsigned int *)(block + i + 4) = w1;
        }
        ops->Decrypt(algCtx, block, block);
        for (i = 0; i < words; i++)
            ((unsigned int *)block)[i] ^= ((unsigned int *)ctx->ivWork)[i];
        for (i = 0; i < words; i++)
            ((unsigned int *)ctx->ivWork)[i] = ((const unsigned int *)input)[i];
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

/* One of the routines of the usual chaining rule (each block is mixed with the scrambled block before it), which the
   library calls from a list: ends a message by going back to the starting value. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CBCFinal(CbcContext *ctx)
{
    T_memcpy(ctx->ivWork, ctx->iv, ctx->len);
    return 0;
}

/* One of the routines of the usual chaining rule (each block is mixed with the scrambled block before it), which the
   library calls from a list: gives the block size. Out: 0, or 11 when it has not been set.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CBCGetBlockLen(CbcContext *ctx, unsigned int *blockLen)
{
    unsigned int len = ctx->len;
    *blockLen = len;
    return len ? 0 : 11;
}

static int CBCContextDestructor(CbcContext *ctx);

/* One of the routines of the usual chaining rule (each block is mixed with the scrambled block before it), which the
   library calls from a list: arranges for its memory to be freed when its working record (the memory it keeps while it
   runs) is freed. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CBCSetContextDestructor(BsafePoolEntry *entry)
{
    entry->destructor = (BsafeDestructorFn)CBCContextDestructor;
    return 0;
}

/* Wipes and frees the usual chaining rule's three blocks of memory. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int CBCContextDestructor(CbcContext *ctx)
{
    if (ctx == 0)
        return 0;
    if (ctx->block != 0) {
        T_memset(ctx->block, 0, ctx->len);
        T_free(ctx->block);
    }
    if (ctx->iv != 0) {
        T_memset(ctx->iv, 0, ctx->len);
        T_free(ctx->iv);
    }
    if (ctx->ivWork != 0) {
        T_memset(ctx->ivWork, 0, ctx->len);
        T_free(ctx->ivWork);
    }
    return 0;
}

/* One of the routines of the usual chaining rule (each block is mixed with the scrambled block before it), which the
   library calls from a list: sets a new starting value of the same length, used from the next message on. Out: 0, or 6
   for another length.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CBCResetIV(CbcContext *ctx, ITEM *info)
{
    if (ctx->len != info->len)
        return 6;
    T_memcpy(ctx->iv, info->data, ctx->len);
    return 0;
}

/* The two method tables, each one just before its AM. */
extern A_FeedbackAlga bsafe_cbc_A_CBC_ENCRYPT_ALGA;

extern B_AlgorithmMethod AM_CBC_ENCRYPT;

extern A_FeedbackAlga bsafe_cbc_A_CBC_DECRYPT_ALGA;

extern B_AlgorithmMethod AM_CBC_DECRYPT;
