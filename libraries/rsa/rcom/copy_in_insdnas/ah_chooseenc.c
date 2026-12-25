// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > ah_chooseenc.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (ah_chooseenc.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/ah_chooseenc.c
/*
 * AHChooseEncrypt, the random generator AH object and the B_AlgorithmRandom* wrappers.
 */
#include "rcom/ah.h"

/* The method table of AHChooseEncrypt. */

extern BsafeAlgMethods ah_chooseenc_ahChooseEncryptMethods;

static int AHChooseEncryptInstantiate(AlgaChoice *slot, void *info, void *initArg, AlgaEntry *alg,
                                      void *extError, void *surrender);

/* Makes a scrambler record that picks its implementation when it is started, in the memory given or in fresh memory.
   Out: the record, or 0 when memory runs out.
   Name: RCOM's own name, from its published source (ah_chooseenc.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void *AHChooseEncryptConstructor2(void *this_, BsafeExtendedError *extError, void *tag, void *params)
{
    AHChooseEncrypt *t = this_;
    if (t == 0) {
        t = T_malloc(sizeof(AHChooseEncrypt));
        if (t == 0)
            return 0;
    }
    AHEncryptDecryptConstructor(t, extError);
    ResizeContextConstructor(&t->choice.context);
    t->choice.instantiate = (AlgaChooseFn)AHChooseEncryptInstantiate;
    t->base.methods = &ah_chooseenc_ahChooseEncryptMethods;
    t->choice.tag = tag;
    t->choice.params = params;
    t->initArg = 0;
    return t;
}

/* Frees the working memory of the chosen implementation.
   Name: RCOM's own name, from its published source (ah_chooseenc.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void AHChooseEncryptDestructor(AHChooseEncrypt *this_)
{
    ResizeContextDestructor(&this_->choice.context);
}

/* Asks the chosen implementation for its block size. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_chooseenc.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHChooseEncryptGetBlockLen(AHChooseEncrypt *this_, unsigned int *outLen)
{
    AHGetBlockLenFn fn;
    int status;
    fn = ((A_PublicKeyAlga *)this_->choice.methods)->GetBlockLen;
    status = fn(this_->choice.context.dataPtr, outLen);
    if (status != 0)
        return ConvertAlgaeError(status);
    return 0;
}

/* Picks an implementation that can scramble, starts it with the key, and notes the choice. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_chooseenc.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHChooseEncryptEncryptInit(AHChooseEncrypt *this_, void *key, void *chooser, void *surrender)
{
    void *slot = &this_->choice;
    int status = AlgaChoiceChoose(this_, slot, 1, key, this_->initArg, chooser, surrender);
    if (status != 0)
        return status;
    this_->base.base.chosen = slot;
    return 0;
}

/* Picks an implementation that can unscramble, starts it with the key, and notes the choice. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_chooseenc.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHChooseEncryptDecryptInit(AHChooseEncrypt *this_, void *key, void *chooser, void *surrender)
{
    void *slot = &this_->choice;
    int status = AlgaChoiceChoose(this_, slot, 0, key, this_->initArg, chooser, surrender);
    if (status != 0)
        return status;
    this_->base.base.chosen = slot;
    return 0;
}

/* Scrambles more data with the chosen implementation. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_chooseenc.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHChooseEncryptEncryptUpdate(AHChooseEncrypt *this_, void *out, unsigned int *outLen, unsigned int maxOutLen,
                                  void *in, unsigned int inLen, void *randomAlg, void *surrender)
{
    void *cipherState;
    int status;
    (void)randomAlg;
    cipherState = this_->choice.context.dataPtr;
    status = ((A_PublicKeyAlga *)this_->choice.methods)->Update(cipherState, out, outLen, maxOutLen, in, inLen, surrender);
    if (status != 0)
        return ConvertAlgaeError(status);
    return 0;
}

/* Unscrambles more data with the chosen implementation. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_chooseenc.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHChooseEncryptDecryptUpdate(AHChooseEncrypt *this_, void *out, unsigned int *outLen, unsigned int maxOutLen,
                                   void *in, unsigned int inLen, void *randomAlg, void *surrender)
{
    void *cipherState;
    int status;
    (void)randomAlg;
    cipherState = this_->choice.context.dataPtr;
    status = ((A_PublicKeyAlga *)this_->choice.methods)->Update(cipherState, out, outLen, maxOutLen, in, inLen, surrender);
    if (status != 0)
        return ConvertAlgaeError(status);
    return 0;
}

/* Finishes scrambling with the chosen implementation. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_chooseenc.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHChooseEncryptEncryptFinal(AHChooseEncrypt *this_, void *out, unsigned int *outLen, unsigned int maxOutLen,
                                  void *randomAlg, void *surrender)
{
    void *cipherState;
    int status;
    (void)randomAlg;
    cipherState = this_->choice.context.dataPtr;
    status = ((A_PublicKeyAlga *)this_->choice.methods)->Final(cipherState, out, outLen, maxOutLen, surrender);
    if (status != 0)
        return ConvertAlgaeError(status);
    return 0;
}

/* Finishes unscrambling with the chosen implementation. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_chooseenc.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHChooseEncryptDecryptFinal(AHChooseEncrypt *this_, void *out, unsigned int *outLen, unsigned int maxOutLen,
                                   void *randomAlg, void *surrender)
{
    void *cipherState;
    int status;
    (void)randomAlg;
    cipherState = this_->choice.context.dataPtr;
    status = ((A_PublicKeyAlga *)this_->choice.methods)->Final(cipherState, out, outLen, maxOutLen, surrender);
    if (status != 0)
        return ConvertAlgaeError(status);
    return 0;
}

/* Brings the chosen implementation to life: asks how much working memory it needs, takes it, runs its optional
   preparation step and its start. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_chooseenc.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
static int AHChooseEncryptInstantiate(AlgaChoice *slot, void *info,
                                           void *initArg, AlgaEntry *alg,
                                           void *extError, void *surrender)
{
    unsigned int size;
    AHAlgPrepFn prepFn;
    int status;

    status = ((A_PublicKeyAlga *)alg->methods)->Query(&size, info, slot->params, alg, extError);
    if (status != 0)
        return ConvertAlgaeError(status);
    status = ResizeContextMakeNewContext(&slot->context, size);
    if (status != 0)
        return status;
    prepFn = ((A_PublicKeyAlga *)alg->methods)->SetContextDestructor;
    if (prepFn != 0) {
        status = prepFn(&slot->context);
        if (status != 0)
            return ConvertAlgaeError(status);
    }
    status = ((A_PublicKeyAlga *)alg->methods)->Init(slot->context.dataPtr, info, slot->params,
                                                      initArg, alg, extError, surrender);
    if (status != 0)
        return ConvertAlgaeError(status);
    return 0;
}

/* The class tag of the random generator AH objects. */
static void AHRandomDestroy(void *self);

/* Sets up the part every random-number record starts with: its "this is a random-number maker" mark and its error
   record.
   Name: RCOM's own name, from its published source (ah_chooseenc.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void AHRandomConstructor(void *this_, BsafeExtendedError *extError)
{
    AHObject *obj = this_;
    obj->destroy = AHRandomDestroy;
    obj->extError = extError;
}

/* Starts a random-number maker. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_chooseenc.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int B_AlgorithmRandomInit(BsafeAlgorithmObj *obj, void *chooser, void *surrender)
{
    int status = B_AlgorithmCheckType(obj, (void *)AHRandomDestroy);
    if (status != 0)
        return status;
    status = ((BsafeRandomMethods *)obj->sub->methods)->randomInit(obj->sub, chooser, surrender);
    if (status != 0)
        return status;
    obj->flags |= 1;
    return 0;
}

/* Stirs seed data (unpredictable bytes) into a random-number maker. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_chooseenc.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int B_AlgorithmRandomUpdate(BsafeAlgorithmObj *obj, void *data, unsigned int len, void *surrender)
{
    int status = B_AlgorithmCheckTypeAndInitFlag(obj, (void *)AHRandomDestroy);
    if (status != 0)
        return (status == BE_ALGORITHM_NOT_INITIALIZED) ? BE_RANDOM_NOT_INITIALIZED : status;
    return ((BsafeRandomMethods *)obj->sub->methods)->randomUpdate(obj->sub, data, len, surrender);
}

/* Fills memory with random bytes from a random-number maker. Keys and filling bytes come from here. Out: 0, or an
   error (also when no maker is given or it was not started).
   Name: RCOM's own name, from its published source (ah_chooseenc.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int B_AlgorithmGenerateRandomBytes(BsafeAlgorithmObj *obj, void *data, unsigned int len, void *surrender)
{
    int status;
    if (obj == 0)
        return BE_RANDOM_OBJ;
    status = B_AlgorithmCheckTypeAndInitFlag(obj, (void *)AHRandomDestroy);
    if (status != 0)
        return (status == BE_ALGORITHM_NOT_INITIALIZED) ? BE_RANDOM_NOT_INITIALIZED : status;
    return ((BsafeRandomMethods *)obj->sub->methods)->generateBytes(obj->sub, data, len, surrender);
}

/* Frees a random-number record through its own "free" function. Its address also serves as the mark that a record is
   a random-number maker.
   Name: RCOM's own name, from its published source (ah_chooseenc.c of RCOM 1.1.0), whose code has the same bytes.
   File 2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check
   (DNAS), before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
static void AHRandomDestroy(void *self)
{
    BsafeAlgSub *sub = self;
    ((BsafeRandomMethods *)sub->methods)->destroy(sub);
}
