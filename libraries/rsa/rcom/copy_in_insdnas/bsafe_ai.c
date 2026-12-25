// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_ai.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940
#define B_MemoryPoolAllocAndCopy func_006BCD80
#define T_strlen func_006C8E80

/*
 * AIT_FeedbackCipher: the algorithm info type of a block cipher in a feedback mode, with the tables
 * that name the ciphers, the feedback modes and the paddings.
 */
#include "rcom/bsafe_aitype.h"
#include "rcom/ah.h"
#include "rcom/bsafe.h"

/* The cache entry of a feedback cipher. */
typedef struct FeedbackCipherInfo {
    B_BLK_CIPHER_W_FEEDBACK_PARAMS params;  /* 0, copied names; the cached cipher and feedback infos
                                               in place of their parameters, paddingParams unused */
    B_AlgorithmInfoType *encryptionAIT;     /* 24 */
    B_AlgorithmInfoType *feedbackAIT;       /* 28 */
    int paddingType;              /* 32 */
    int feedbackType;             /* 36 */
} FeedbackCipherInfo;

/* The names that the parameters may give, closed by 0. */
extern AIAttrEntry *bsafe_ai_FEEDBACK_ENCRYPTION_TABLE[];
extern AIAttrEntry *bsafe_ai_FEEDBACK_FEEDBACK_TABLE[];
extern AIAttrEntry *bsafe_ai_FEEDBACK_PADDING_TABLE[];

/* Hands back the descriptor for "a block scrambler with a chaining rule". (An algorithm is chosen in this library by
   passing one of these descriptors, with its settings, to an algorithm record.) Out: 0.
   Name: RCOM's own name, from its published source (bsafe_ai.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AI_FeedbackCipher(void **info)
{
    *info = &AIT_FeedbackCipher;
    return 0;
}

/* Takes the settings for a block scrambler with a chaining rule: the scrambler's name, the chaining rule's name and
   the filling rule's name, each with its own settings. The names are looked up in tables and the settings stored in
   the algorithm record. Out: 0, or an error for an unknown name or bad settings.
   Name: RCOM's own name, from its published source (bsafe_ai.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
static int AITFeedbackCipherAddInfo(void *key, BsafeAlgorithmObj *algorithm,
                                    B_BLK_CIPHER_W_FEEDBACK_PARAMS *params)
{
    AIAttrEntry *encryption;
    AIAttrEntry *feedback;
    AIAttrEntry *padding;
    FeedbackCipherInfo *info;
    int status;

    if ((status = GetInternalAttributes(&encryption, bsafe_ai_FEEDBACK_ENCRYPTION_TABLE,
                                        params->encryptionMethodName)) != 0)
        return status;
    if ((status = GetInternalAttributes(&feedback, bsafe_ai_FEEDBACK_FEEDBACK_TABLE,
                                        params->feedbackMethodName)) != 0)
        return status;
    if ((status = GetInternalAttributes(&padding, bsafe_ai_FEEDBACK_PADDING_TABLE,
                                        params->paddingMethodName)) != 0)
        return status;
    if (padding->type == 2 && feedback->type != 6 && feedback->type != 7)
        return BE_ALGORITHM_INFO;

    if ((status = B_MemoryPoolAlloc(&algorithm->cache.pool, (void **)&info, 40)) != 0)
        return status;
    info->paddingType = padding->type;

    if ((status = B_MemoryPoolAllocAndCopy
         (&algorithm->cache.pool, (void **)&info->params.encryptionMethodName, params->encryptionMethodName,
          T_strlen(params->encryptionMethodName) + 1)) != 0)
        return status;
    info->encryptionAIT = encryption->ait;
    if ((status = (*encryption->ait->vTable->AddInfo)
         (encryption->ait, algorithm, params->encryptionParams)) != 0)
        return status;
    if ((status = B_InfoCacheFindInfo(&algorithm->cache, &info->params.encryptionParams,
                                      encryption->ait)) != 0)
        return status;

    if ((status = B_MemoryPoolAllocAndCopy
         (&algorithm->cache.pool, (void **)&info->params.feedbackMethodName, params->feedbackMethodName,
          T_strlen(params->feedbackMethodName) + 1)) != 0)
        return status;
    info->feedbackType = feedback->type;
    info->feedbackAIT = feedback->ait;
    if ((status = (*feedback->ait->vTable->AddInfo)
         (feedback->ait, algorithm, params->feedbackParams)) != 0)
        return status;
    if ((status = B_InfoCacheFindInfo(&algorithm->cache, &info->params.feedbackParams,
                                      feedback->ait)) != 0)
        return status;

    if ((status = B_MemoryPoolAllocAndCopy
         (&algorithm->cache.pool, (void **)&info->params.paddingMethodName, params->paddingMethodName,
          T_strlen(params->paddingMethodName) + 1)) != 0)
        return status;

    algorithm->flags |= 8;
    return B_InfoCacheAddInfo(&algorithm->cache, key, info);
}

/* Builds the chained scrambler from the settings stored by AITFeedbackCipherAddInfo.
   Name: RCOM's own name, from its published source (bsafe_ai.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
static int AIFeedbackCipherNewHandler(void *key, BsafeAlgorithmObj *algorithm)
{
    FeedbackCipherInfo *info;
    void *encryptionInfo, *encryptionAIT, *feedbackAIT, *feedbackInfo;

    if (B_InfoCacheFindInfo(&algorithm->cache, &info, key) != 0)
        return 0;
    encryptionInfo = info->params.encryptionParams;
    encryptionAIT = info->encryptionAIT;
    feedbackAIT = info->feedbackAIT;
    feedbackInfo = info->params.feedbackParams;
    return (int)AHFeedbackCipherConstructor(0, &algorithm->extError, encryptionAIT, encryptionInfo,
                                            feedbackAIT, feedbackInfo,
                                            info->paddingType,
                                            info->feedbackType);
}
