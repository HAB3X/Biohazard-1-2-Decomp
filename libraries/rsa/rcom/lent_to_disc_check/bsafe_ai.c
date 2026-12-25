// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai.c */
/* NETDNAS.BIN and NETHTTP.BIN: the descriptor of a chained scrambler, from RSA's scrambling library (BSAFE). A
   descriptor is a fixed table that names one kind of scrambling job and holds the routines that store its settings and
   build it; a caller picks a scrambler by giving an algorithm record (the record of one job) a descriptor and its
   settings. A chained scrambler is a block scrambler (DES, AES and so on: it scrambles fixed-size blocks) with a
   chaining rule (ECB none, CBC, OFB, CFB and their variants: how each block is mixed with the one before) and a filling
   rule ("nopad" none, "pad" standard filling, "stream" none needed). The caller names each by text; the three tables
   below list the names the library knows.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai.c
#include "rcom/bsafe_aitype.h"
#include "rcom/ah.h"
#include "rcom/bsafe.h"

typedef struct BsafeInfoCacheFwd BsafeInfoCacheFwd;


/* The 40 bytes of stored settings of a chained scrambler: the three names (copied), the block scrambler's and the
   chaining rule's own stored settings, their descriptors, and the filling and chaining kinds. */

typedef struct FeedbackCipherInfo {
    B_BLK_CIPHER_W_FEEDBACK_PARAMS params;  /* 0, copied names; the cached cipher and feedback infos
                                               in place of their parameters, paddingParams unused */
    B_AlgorithmInfoType *encryptionAIT;     /* 24 */
    B_AlgorithmInfoType *feedbackAIT;       /* 28 */
    int paddingType;              /* 32 */
    int feedbackType;             /* 36 */
} FeedbackCipherInfo;



extern AIAttrEntry bsafe_ai_AIE_aes;
extern AIAttrEntry bsafe_ai_AIE_des;
extern AIAttrEntry bsafe_ai_AIE_desx;
extern AIAttrEntry bsafe_ai_AIE_des_ede;
extern AIAttrEntry bsafe_ai_AIE_rc5;
extern AIAttrEntry bsafe_ai_AIE_rc5_64;
extern AIAttrEntry bsafe_ai_AIE_rc6;
extern AIAttrEntry bsafe_ai_AIE_rc2;
extern AIAttrEntry bsafe_ai_AIE_gencrypt;
extern AIAttrEntry bsafe_ai_AIE_cbc;
extern AIAttrEntry bsafe_ai_AIE_cbc_interleaved;
extern AIAttrEntry bsafe_ai_AIE_ecb;
extern AIAttrEntry bsafe_ai_AIE_ofb;
extern AIAttrEntry bsafe_ai_AIE_ofb_pipelined;
extern AIAttrEntry bsafe_ai_AIE_cfb;
extern AIAttrEntry bsafe_ai_AIE_cfb_pipelined;
extern AIAttrEntry bsafe_ai_AIE_nopad;
extern AIAttrEntry bsafe_ai_AIE_pad;
extern AIAttrEntry bsafe_ai_AIE_stream;

extern AIAttrEntry *bsafe_ai_FEEDBACK_ENCRYPTION_TABLE[];
extern AIAttrEntry *bsafe_ai_FEEDBACK_FEEDBACK_TABLE[];
extern AIAttrEntry *bsafe_ai_FEEDBACK_PADDING_TABLE[];

static int AITFeedbackCipherAddInfo();
static int AIFeedbackCipherNewHandler();

extern B_AlgorithmInfoTypeVTable bsafe_ai_V_TABLE;
extern B_AlgorithmInfoType AIT_FeedbackCipher;

/* Gives the descriptor for a chained scrambler (a block scrambler with a chaining rule and a filling rule). Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_FeedbackCipher(void **info)
{
    *info = &AIT_FeedbackCipher;
    return 0;
}

/* Stores a chained scrambler's settings in an algorithm record. The caller names the block scrambler, the chaining rule
   and the filling rule by text, each with its own settings. Each name is looked up in its table; the stream filling
   rule (2) is refused unless the chaining rule is one of the two stream kinds (CFB, 6 or 7). The block scrambler's and
   the chaining rule's own settings are stored through their descriptors, the names are copied, and the 40-byte record
   of it all is filed under this descriptor. Out: 0; the bad-settings error; an error for a name not in its table; or
   the out-of-memory error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int AITFeedbackCipherAddInfo(void *key, BsafeAlgorithmObj *algorithm,
                                    B_BLK_CIPHER_W_FEEDBACK_PARAMS *params)
{
    AIAttrEntry *encryption;
    AIAttrEntry *feedback;
    AIAttrEntry *padding;
    FeedbackCipherInfo *info;
    int status;

    /* Look up the three names in their tables. */
    if ((status = GetInternalAttributes(&encryption, bsafe_ai_FEEDBACK_ENCRYPTION_TABLE,
                                        params->encryptionMethodName)) != 0)
        return status;
    if ((status = GetInternalAttributes(&feedback, bsafe_ai_FEEDBACK_FEEDBACK_TABLE,
                                        params->feedbackMethodName)) != 0)
        return status;
    if ((status = GetInternalAttributes(&padding, bsafe_ai_FEEDBACK_PADDING_TABLE,
                                        params->paddingMethodName)) != 0)
        return status;
    /* Stream filling only goes with a stream chaining rule (CFB, kinds 6 and 7). */
    if (padding->type == 2 && feedback->type != 6 && feedback->type != 7)
        return BE_ALGORITHM_INFO;

    /* The 40-byte record, and a copy of the block scrambler's name; then its own settings are stored. */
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

    /* The same for the chaining rule. */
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

    /* A copy of the filling rule's name; then the record is marked and filed under this descriptor. */
    if ((status = B_MemoryPoolAllocAndCopy
         (&algorithm->cache.pool, (void **)&info->params.paddingMethodName, params->paddingMethodName,
          T_strlen(params->paddingMethodName) + 1)) != 0)
        return status;

    algorithm->flags |= 8;
    return B_InfoCacheAddInfo(&algorithm->cache, key, info);
}

/* Builds the chained scrambler record from the settings AITFeedbackCipherAddInfo stored, when a job starts. Out: the
   new record; or 0 when no settings were stored or memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
