// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > ah_choose.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (ah_choose.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/ah_choose.c
/*
 * AHChooseBlockCryptor and AHChooseFeedback, the AH object base constructor and the
 * B_Algorithm{En,De}crypt{Init,Update,Final} wrappers that dispatch to the AH object of an algorithm.
 */
#include "rcom/ah.h"
#include "rcom/bsafe.h"

static int AHChooseBlockCryptorInstantiate(AlgaChoice *slot, void *info, void *initArg, AlgaEntry *alg,
                                           void *extError, void *surrender);
static int AHChooseFeedbackInstantiate(AlgaChoice *slot, void *info, void *initArg, AlgaEntry *alg,
                                       void *extError, void *surrender);

/* Makes the part of a chained scrambler that picks and holds its block scrambler, in the memory given or in fresh
   memory. Out: the record, or 0 when memory runs out.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Frees the working memory of the chosen block scrambler.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void AHChooseBlockCryptorDestructor(AHChooseBlockCryptor *this_)
{
    ResizeContextDestructor(&this_->choice.context);
}

/* Asks the chosen block scrambler for its block size. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Picks an implementation of the block scrambler that can scramble, and starts it with the key.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHChooseBlockCryptorEncryptInit(void *this_, void *key, void *chooser, void *surrender)
{
    return AlgaChoiceChoose(this_, &((AHChooseBlockCryptor *)this_)->choice, 1, key, 0, chooser, surrender);
}

/* Picks an implementation of the block scrambler that can unscramble, and starts it with the key.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHChooseBlockCryptorDecryptInit(void *this_, void *key, void *chooser, void *surrender)
{
    return AlgaChoiceChoose(this_, &((AHChooseBlockCryptor *)this_)->choice, 0, key, 0, chooser, surrender);
}

/* Brings the chosen block scrambler to life: asks how much working memory it needs, takes it, runs its optional
   preparation step and its start. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Makes the part of a chained scrambler that picks and holds its chaining rule, in the memory given or in fresh
   memory. Out: the record, or 0 when memory runs out.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Frees the working memory of the chosen chaining rule.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void AHChooseFeedbackDestructor(AHChooseFeedback *this_)
{
    ResizeContextDestructor(&this_->choice.context);
}

/* Asks the chosen chaining rule for its block size. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHChooseFeedbackEncryptInit(void *this_, void *chooser, void *surrender)
{
    return AlgaChoiceChoose(this_, &((AHChooseFeedback *)this_)->choice, 1, 0, 0, chooser, surrender);
}

/* Picks an implementation of the chaining rule for unscrambling and starts it.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHChooseFeedbackDecryptInit(void *this_, void *chooser, void *surrender)
{
    return AlgaChoiceChoose(this_, &((AHChooseFeedback *)this_)->choice, 0, 0, 0, chooser, surrender);
}

/* Runs data through the chaining rule, which calls the block scrambler for each block. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Notes that the next finish should load a new starting value. Out: 1.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHChooseFeedbackSetNewIVFlag(AHChooseFeedback *this_)
{
    this_->ivFlag = 1;
    return 1;
}

/* The method at slot 8 (the IV step) takes two arguments. */
typedef int (*AHIvStep2Fn)(void *, void *);

/* Finishes a message in the chaining rule, after loading the new starting value if one was asked for. Out: 0, or an
   error.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Brings the chosen chaining rule to life: asks how much working memory it needs, takes it, runs its optional
   preparation step and its start. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* The class tag of the cipher AH objects (the random generators have their own). */
static void AHCipherDestroy(void *self);

/* Sets up the part every scrambler record starts with: its "this is a scrambler" mark and its error record.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void AHEncryptDecryptConstructor(void *this_, BsafeExtendedError *extError)
{
    AHObject *obj = this_;
    obj->destroy = AHCipherDestroy;
    obj->extError = extError;
}

/* The type of an algorithm object is the address of a function: for the ciphers the forwarder to
 * slot 0 of the methods (AHCipherDestroy below), for the random generators AHRandomDestroy.
 * B_AlgorithmCheckType compares that pointer. */

/* Starts scrambling with an algorithm record and a key. This is the public entry the rest of the library calls. It
   checks the record is a scrambler, calls its own start function, and notes which implementation was chosen. Out: 0,
   or an error.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Starts unscrambling with an algorithm record and a key. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Scrambles more data with a started algorithm record. Out: 0, or an error (also when the record was not started).
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Unscrambles more data with a started algorithm record. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Finishes scrambling and writes the last of the output. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Finishes unscrambling and writes the last of the output. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Frees a scrambler record through its own "free" function. Its address also serves as the mark that a record is a
   scrambler.
   Name: RCOM's own name, from its published source (ah_choose.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
static void AHCipherDestroy(void *self)
{
    BsafeAlgSub *sub = self;
    sub->methods->destroy(sub);
}
