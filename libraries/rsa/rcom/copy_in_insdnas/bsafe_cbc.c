// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_cbc.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the function table of the
   usual chaining rule (CBC): before a block is scrambled it is mixed with the scrambled block before it, and the
   first block with the starting value, so equal blocks in one message do not scramble alike. The DNAS check (Sony's
   disc and network check, run before File 2 goes online) uses this library to scramble, unscramble and check its
   data; the player sees only the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the
   published source of Sony's BB Navigator). Words such as function table, block, chaining rule and starting value
   are explained in libraries/README.md. Mixing is "exclusive or": each bit of one block is flipped where the other
   block's bit is set; doing it twice gives the block back. Error numbers here are the inner ones (6 wrong input
   length, 11 not set up yet, 16 out of memory), listed in libraries/README.md. The working memory is 16 bytes: where
   the starting value is, where the current mix is (the last scrambled block), a spare block, and the block size.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_cbc.c
/* This overlay's C already defines these under their address names. */
#define T_free func_006C8E58

#include "rcom/bsafe.h"
#include "rcom/bsafe_amtype.h"
#include "rcom/bsafe_aitype.h"

typedef struct CbcContext {
    void *iv;
    void *ivWork;
    void *block;
    unsigned int len;
} CbcContext;

/* Says how much working memory the usual chaining rule needs: 16 bytes. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CBCQuery(unsigned int *contextLen)
{
    *contextLen = 16;
    return 0;
}

/* Takes three blocks of memory and copies the starting value into two of them: one stays as it is, so each new
   message can go back to it, and one becomes the current mix. Out: 0, or 16 when memory runs out. Runs during the
   DNAS check, when a scrambler with the usual chaining rule starts.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Scrambles every whole block of the data, first mixing each with the scrambled block before it (the starting value
   for the first). A part block left at the end is not touched and not counted in the output length. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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
        /* Copy the block into the spare block. */
        for (i = 0; i < blockLen; i += 8) {
            unsigned int w0, w1;
            w0 = *(const unsigned int *)(input + i);
            *(unsigned int *)(block + i) = w0;
            w1 = *(const unsigned int *)(input + i + 4);
            *(unsigned int *)(block + i + 4) = w1;
        }
        /* Mix it with the current mix, 4 bytes at a time. */
        for (i = 0; i < words; i++)
            ((unsigned int *)block)[i] ^= ((unsigned int *)ctx->ivWork)[i];
        /* Scramble it; the scrambled block becomes the mix for the next block. */
        ops->Encrypt(algCtx, block, block);
        for (i = 0; i < words; i++)
            ((unsigned int *)ctx->ivWork)[i] = ((unsigned int *)block)[i];
        /* Copy it out and move on to the next block. */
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

/* Unscrambles every whole block of the data, then takes out the mix with the scrambled block before it (the starting
   value for the first). A part block left at the end is not touched and not counted in the output length. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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
        /* Copy the block into the spare block. */
        for (i = 0; i < blockLen; i += 8) {
            unsigned int w0, w1;
            w0 = *(const unsigned int *)(input + i);
            *(unsigned int *)(block + i) = w0;
            w1 = *(const unsigned int *)(input + i + 4);
            *(unsigned int *)(block + i + 4) = w1;
        }
        /* Unscramble it, then mix it with the current mix to take the mix back out. */
        ops->Decrypt(algCtx, block, block);
        for (i = 0; i < words; i++)
            ((unsigned int *)block)[i] ^= ((unsigned int *)ctx->ivWork)[i];
        for (i = 0; i < words; i++)
            /* The scrambled block as it came in becomes the mix for the next block. */
            ((unsigned int *)ctx->ivWork)[i] = ((const unsigned int *)input)[i];
        /* Copy it out and move on to the next block. */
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

/* Ends a message by setting the current mix back to the starting value, ready for the next message. Out: 0. Runs
   during the DNAS check, when a message ends.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CBCFinal(CbcContext *ctx)
{
    T_memcpy(ctx->ivWork, ctx->iv, ctx->len);
    return 0;
}

/* Gives the block size in bytes. Out: 0, or 11 ("not set up yet") when it has not been set.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CBCGetBlockLen(CbcContext *ctx, unsigned int *blockLen)
{
    unsigned int len = ctx->len;
    *blockLen = len;
    return len ? 0 : 11;
}

static int CBCContextDestructor(CbcContext *ctx);

/* Arranges for the three blocks of memory to be wiped and freed when the scrambler's working record (its working
   memory) is freed. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CBCSetContextDestructor(BsafePoolEntry *entry)
{
    entry->destructor = (BsafeDestructorFn)CBCContextDestructor;
    return 0;
}

/* Wipes the three blocks of memory with zeros, so no key data is left behind, and frees them. Out: 0. Runs during
   the DNAS check, when a scrambler with the usual chaining rule is destroyed.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Sets a new starting value of the same length, used from the next message on. Out: 0, or 6 ("wrong input length")
   for another length. Runs during the DNAS check, when a caller changes the starting value (AIT_RESET_IVAddInfo).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CBCResetIV(CbcContext *ctx, ITEM *info)
{
    if (ctx->len != info->len)
        return 6;
    T_memcpy(ctx->iv, info->data, ctx->len);
    return 0;
}
