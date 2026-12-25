// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > ah_choose.c */
/* NETDNAS.BIN and NETHTTP.BIN: picking how a scrambler does its sums, and the library's start, next-data and finish
   steps for scrambling, from RSA's scrambling library (BSAFE). To scramble is to encrypt. A block scrambler (DES or
   AES, say) scrambles fixed-size pieces of data (blocks); a chaining rule mixes each block with the one before so equal
   blocks do not come out equal. The library may have more than one implementation (way of doing the sums) of each; when
   a job starts it picks one from the caller's list (the chooser) and "brings it to life": asks how much working memory
   it needs, takes that memory, and starts it. An algorithm record is the record of one scrambling job. Error numbers
   from the implementations are turned into the library's own numbering (ConvertAlgaeError).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/ah_choose.c
#include "rcom/ah.h"
#include "rcom/bsafe.h"


static int AHChooseBlockCryptorInstantiate(AlgaChoice *slot, void *info, void *initArg, AlgaEntry *alg,
                                           void *extError, void *surrender);
static int AHChooseFeedbackInstantiate(AlgaChoice *slot, void *info, void *initArg, AlgaEntry *alg,
                                       void *extError, void *surrender);


/* Makes the part of a chained scrambler that picks and holds its block scrambler, in the memory given or in newly taken
   memory: notes the error record, the block scrambler's descriptor (the fixed table that names it) and its settings,
   and how to bring the chosen implementation to life. Out: the record, or 0 when memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *AHChooseBlockCryptorConstructor(void *this_, BsafeExtendedError *extError, void *tag, void *params)
{
    AHChooseBlockCryptor *t = this_;
    if (t == 0) {
        t = T_malloc(sizeof(AHChooseBlockCryptor));
        if (t == 0)
            return 0;
    }
    t->base.destroy = 0;
    t->base.extError = extError;
    ResizeContextConstructor(&t->choice.context);
    t->choice.instantiate = (AlgaChooseFn)AHChooseBlockCryptorInstantiate;
    t->choice.tag = tag;
    t->choice.params = params;
    return t;
}

/* Gives back the working memory of the chosen block scrambler.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void AHChooseBlockCryptorDestructor(AHChooseBlockCryptor *this_)
{
    ResizeContextDestructor(&this_->choice.context);
}

/* Asks the chosen block scrambler for its block size in bytes. Out: 0, or the scrambler's error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AHChooseBlockCryptorGetBlockLen(AHChooseBlockCryptor *this_, unsigned int *outLen)
{
    AHGetBlockLenFn fn;
    int status;
    fn = ((A_BlockCipherAlga *)this_->choice.methods)->GetBlockLen;
    status = fn(this_->choice.context.dataPtr, outLen);
    if (status != 0)
        return ConvertAlgaeError(status);
    return 0;
}

/* Picks an implementation of the block scrambler that can scramble and starts it with the key. Out: 0, or an error
   number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AHChooseBlockCryptorEncryptInit(void *this_, void *key, void *chooser, void *surrender)
{
    return AlgaChoiceChoose(this_, &((AHChooseBlockCryptor *)this_)->choice, 1, key, 0, chooser, surrender);
}

/* Picks an implementation of the block scrambler that can unscramble and starts it with the key. Out: 0, or an error
   number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AHChooseBlockCryptorDecryptInit(void *this_, void *key, void *chooser, void *surrender)
{
    return AlgaChoiceChoose(this_, &((AHChooseBlockCryptor *)this_)->choice, 0, key, 0, chooser, surrender);
}

/* Brings the picked block scrambler to life: asks how much working memory it needs, takes that memory, runs its extra
   set-up step when it has one, then starts it with its settings. Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int AHChooseBlockCryptorInstantiate(AlgaChoice *slot, void *info,
                                           void *initArg, AlgaEntry *alg,
                                           void *extError, void *surrender)
{
    unsigned int size;
    AHAlgPrepFn prepFn;
    int status;

    status = ((A_BlockCipherAlga *)alg->methods)->Query(&size, info, slot->params, alg, extError);
    if (status != 0)
        return ConvertAlgaeError(status);
    status = ResizeContextMakeNewContext(&slot->context, size);
    if (status != 0)
        return status;
    prepFn = ((A_BlockCipherAlga *)alg->methods)->SetContextDestructor;
    if (prepFn != 0) {
        status = prepFn(&slot->context);
        if (status != 0)
            return ConvertAlgaeError(status);
    }
    status = ((A_BlockCipherAlga *)alg->methods)->Init(slot->context.dataPtr, info, slot->params,
                                                        initArg, alg, extError, surrender);
    if (status != 0)
        return ConvertAlgaeError(status);
    return 0;
}

/* Makes the part of a chained scrambler that picks and holds its chaining rule, in the memory given or in newly taken
   memory, as AHChooseBlockCryptorConstructor does, with no new starting value asked for yet. Out: the record, or 0 when
   memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *AHChooseFeedbackConstructor(void *this_, BsafeExtendedError *extError, void *tag, void *params)
{
    AHChooseFeedback *t = this_;
    if (t == 0) {
        t = T_malloc(sizeof(AHChooseFeedback));
        if (t == 0)
            return 0;
    }
    t->base.destroy = 0;
    t->base.extError = extError;
    ResizeContextConstructor(&t->choice.context);
    t->choice.instantiate = (AlgaChooseFn)AHChooseFeedbackInstantiate;
    t->choice.tag = tag;
    t->choice.params = params;
    t->ivFlag = 0;
    return t;
}

/* Gives back the working memory of the chosen chaining rule.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void AHChooseFeedbackDestructor(AHChooseFeedback *this_)
{
    ResizeContextDestructor(&this_->choice.context);
}

/* Asks the chosen chaining rule for its block size in bytes. Out: 0, or its error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AHChooseFeedbackGetBlockLen(AHChooseFeedback *this_, unsigned int *outLen)
{
    AHGetBlockLenFn fn;
    int status;
    fn = ((A_FeedbackAlga *)this_->choice.methods)->GetBlockLen;
    status = fn(this_->choice.context.dataPtr, outLen);
    if (status != 0)
        return ConvertAlgaeError(status);
    return 0;
}

/* Picks an implementation of the chaining rule for scrambling and starts it. A chaining rule has no key of its own.
   Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AHChooseFeedbackEncryptInit(void *this_, void *chooser, void *surrender)
{
    return AlgaChoiceChoose(this_, &((AHChooseFeedback *)this_)->choice, 1, 0, 0, chooser, surrender);
}

/* Picks an implementation of the chaining rule for unscrambling and starts it. Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AHChooseFeedbackDecryptInit(void *this_, void *chooser, void *surrender)
{
    return AlgaChoiceChoose(this_, &((AHChooseFeedback *)this_)->choice, 0, 0, 0, chooser, surrender);
}


/* Runs data through the chosen chaining rule, which calls the block scrambler given for each block. Out: 0, or an error
   number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AHChooseFeedbackUpdate(AHChooseFeedback *this_, void *blockMethods, void *blockState,
                            void *output, unsigned int *outLen, void *input, unsigned int inputLen,
                            void *surrender)
{
    void *cipherState;
    int status;
    cipherState = this_->choice.context.dataPtr;
    status = ((A_FeedbackAlga *)this_->choice.methods)->Update(cipherState, blockMethods, blockState, output, outLen,
                                                               input, inputLen, surrender);
    if (status != 0)
        return ConvertAlgaeError(status);
    return 0;
}


/* Notes that the next finish should load a new starting value (the made-up block the chaining rule mixes into the first
   block). Out: 1.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AHChooseFeedbackSetNewIVFlag(AHChooseFeedback *this_)
{
    this_->ivFlag = 1;
    return 1;
}

/* The chaining rule's routine that loads a new starting value takes two values. */
typedef int (*AHIvStep2Fn)(void *, void *);

/* Finishes a message in the chaining rule: first loads the new starting value, when one was asked for, then runs the
   rule's finish step. Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AHChooseFeedbackFinal(AHChooseFeedback *this_, void *blockMethods, void *blockState)
{
    int status;
    if (this_->ivFlag == 1) {
        AHIvStep2Fn stepFn;
        stepFn = ((A_FeedbackAlga *)this_->choice.methods)->ResetIV;
        status = stepFn(this_->choice.context.dataPtr, this_->choice.params);
        if (status != 0)
            return ConvertAlgaeError(status);
    }
    this_->ivFlag = 0;
    {
        AHFeedbackFinalFn finalFn;
        finalFn = ((A_FeedbackAlga *)this_->choice.methods)->Final;
        status = finalFn(this_->choice.context.dataPtr, blockMethods, blockState);
    }
    if (status != 0)
        return ConvertAlgaeError(status);
    return 0;
}

/* Brings the picked chaining rule to life: asks how much working memory it needs, takes that memory, runs its extra
   set-up step when it has one, then starts it with its settings. Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int AHChooseFeedbackInstantiate(AlgaChoice *slot, void *info,
                                       void *initArg, AlgaEntry *alg,
                                       void *extError, void *surrender)
{
    unsigned int size;
    AHAlgPrepFn prepFn;
    int status;

    status = ((A_FeedbackAlga *)alg->methods)->Query(&size, info, slot->params, alg, extError);
    if (status != 0)
        return ConvertAlgaeError(status);
    status = ResizeContextMakeNewContext(&slot->context, size);
    if (status != 0)
        return status;
    prepFn = ((A_FeedbackAlga *)alg->methods)->SetContextDestructor;
    if (prepFn != 0) {
        status = prepFn(&slot->context);
        if (status != 0)
            return ConvertAlgaeError(status);
    }
    status = ((A_FeedbackAlga *)alg->methods)->Init(slot->context.dataPtr, info, slot->params,
                                                     initArg, alg, extError, surrender);
    if (status != 0)
        return ConvertAlgaeError(status);
    return 0;
}

/* The kind mark of scrambler records (random-byte makers have their own). */
static void AHCipherDestroy(void *self);

/* Sets up the part every scrambler record starts with: its kind mark (the place of AHCipherDestroy, which says "this is
   a scrambler") and its error record.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void AHEncryptDecryptConstructor(void *this_, BsafeExtendedError *extError)
{
    AHObject *obj = this_;
    obj->destroy = AHCipherDestroy;
    obj->extError = extError;
}



/* Starts scrambling with an algorithm record and a key; the rest of the library comes in here. Checks the record is a
   scrambler, runs its own start routine, notes which implementation was picked (for the record's device name), and
   marks the record as started. Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_AlgorithmEncryptInit(BsafeAlgorithmObj *obj, BsafeKeyObj *key, void *chooser, BsafeAlgorithmObj *surrender)
{
    BsafeAlgSub *sub;
    int status = B_AlgorithmCheckType(obj, (void *)AHCipherDestroy);
    if (status != 0)
        return status;
    obj->sub->base.chosen = 0;
    sub = obj->sub;
    status = sub->methods->encryptInit(sub, key, chooser, surrender);
    if (status != 0)
        return status;
    if (obj->sub->base.chosen != 0) {
        AlgaChoice *chosen = obj->sub->base.chosen;
        status = SetDeviceName(obj, chosen->tag, 1, chosen->methods, chooser);
        if (status != 0)
            return status;
    }
    obj->flags |= 1;
    return 0;
}

/* Starts unscrambling with an algorithm record and a key, like B_AlgorithmEncryptInit. Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_AlgorithmDecryptInit(BsafeAlgorithmObj *obj, BsafeKeyObj *key, void *chooser, BsafeAlgorithmObj *surrender)
{
    BsafeAlgSub *sub;
    int status = B_AlgorithmCheckType(obj, (void *)AHCipherDestroy);
    if (status != 0)
        return status;
    obj->sub->base.chosen = 0;
    sub = obj->sub;
    status = sub->methods->decryptInit(sub, key, chooser, surrender);
    if (status != 0)
        return status;
    if (obj->sub->base.chosen != 0) {
        AlgaChoice *chosen = obj->sub->base.chosen;
        status = SetDeviceName(obj, chosen->tag, 0, chosen->methods, chooser);
        if (status != 0)
            return status;
    }
    obj->flags |= 1;
    return 0;
}

/* Scrambles the next stretch of data with an algorithm record that is a scrambler and has been started. Out: 0, or an
   error number (also when the record is not a started scrambler).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_AlgorithmEncryptUpdate(BsafeAlgorithmObj *obj, void *output, unsigned int *outLen, unsigned int maxOutLen,
                              void *input, unsigned int inputLen, BsafeAlgorithmObj *randomAlg, void *surrender)
{
    BsafeAlgSub *sub;
    int status = B_AlgorithmCheckTypeAndInitFlag(obj, (void *)AHCipherDestroy);
    if (status != 0)
        return status;
    sub = obj->sub;
    return sub->methods->encryptUpdate(sub, output, outLen, maxOutLen, input, inputLen, randomAlg, surrender);
}

/* Unscrambles the next stretch of data with an algorithm record that is a scrambler and has been started. Out: 0, or an
   error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_AlgorithmDecryptUpdate(BsafeAlgorithmObj *obj, void *output, unsigned int *outLen, unsigned int maxOutLen,
                              void *input, unsigned int inputLen, BsafeAlgorithmObj *randomAlg, void *surrender)
{
    BsafeAlgSub *sub;
    int status = B_AlgorithmCheckTypeAndInitFlag(obj, (void *)AHCipherDestroy);
    if (status != 0)
        return status;
    sub = obj->sub;
    return sub->methods->decryptUpdate(sub, output, outLen, maxOutLen, input, inputLen, randomAlg, surrender);
}

/* Finishes scrambling with a started algorithm record and writes the last bytes of output (the filled-out last block,
   say). Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_AlgorithmEncryptFinal(BsafeAlgorithmObj *obj, void *output, unsigned int *outLen, unsigned int maxOutLen,
                             BsafeAlgorithmObj *randomAlg, void *surrender)
{
    BsafeAlgSub *sub;
    int status = B_AlgorithmCheckTypeAndInitFlag(obj, (void *)AHCipherDestroy);
    if (status != 0)
        return status;
    sub = obj->sub;
    return sub->methods->encryptFinal(sub, output, outLen, maxOutLen, randomAlg, surrender);
}

/* Finishes unscrambling with a started algorithm record and writes the last bytes of output (the last block, with its
   filling taken off). Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_AlgorithmDecryptFinal(BsafeAlgorithmObj *obj, void *output, unsigned int *outLen, unsigned int maxOutLen,
                             BsafeAlgorithmObj *randomAlg, void *surrender)
{
    BsafeAlgSub *sub;
    int status = B_AlgorithmCheckTypeAndInitFlag(obj, (void *)AHCipherDestroy);
    if (status != 0)
        return status;
    sub = obj->sub;
    return sub->methods->decryptFinal(sub, output, outLen, maxOutLen, randomAlg, surrender);
}


/* Frees a scrambler record through its own free routine. Its place in memory is also the kind mark that says a record
   is a scrambler (random-byte makers have AHRandomDestroy instead).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static void AHCipherDestroy(void *self)
{
    BsafeAlgSub *sub = self;
    sub->methods->destroy(sub);
}
