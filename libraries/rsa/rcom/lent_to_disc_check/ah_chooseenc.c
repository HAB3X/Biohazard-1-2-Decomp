// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > ah_chooseenc.c */
/* NETDNAS.BIN and NETHTTP.BIN: public-key scrambler records that pick how they do their sums, and the library's
   random-byte makers, from RSA's scrambling library (BSAFE). To scramble is to encrypt. A public-key scrambler (RSA)
   has a public key that anyone may hold and a private key only its owner has. The library may have more than one
   implementation (way of doing the sums) of a scrambler; when a job starts it picks one from the caller's list (the
   chooser) and brings it to life: asks how much working memory it needs, takes that memory, and starts it. Error
   numbers from the implementations are turned into the library's own numbering (ConvertAlgaeError). A random-byte maker
   is an algorithm record (the record of one job) that makes random bytes for keys and filling.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/ah_chooseenc.c
#include "rcom/ah.h"


/* The routines a public-key scrambler record lists in its table. */
extern int AHChooseEncryptGetBlockLen(), AHChooseEncryptEncryptInit();
extern int AHChooseEncryptDecryptInit(), AHChooseEncryptEncryptUpdate();
extern int AHChooseEncryptDecryptUpdate(), AHChooseEncryptEncryptFinal();

extern BsafeAlgMethods ah_chooseenc_ahChooseEncryptMethods;


static int AHChooseEncryptInstantiate(AlgaChoice *slot, void *info, void *initArg, AlgaEntry *alg,
                                      void *extError, void *surrender);


/* Makes a public-key scrambler record that picks its implementation when it is started, in the memory given or in newly
   taken memory: sets its kind mark and error record, its routines, and the scrambler's descriptor (the fixed table that
   names it) and settings. Out: the record, or 0 when memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Gives back the working memory of the picked implementation.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void AHChooseEncryptDestructor(AHChooseEncrypt *this_)
{
    ResizeContextDestructor(&this_->choice.context);
}

/* Asks the picked implementation for its block size in bytes (for RSA, the key's size). Out: 0, or its error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Picks an implementation that can scramble, starts it with the key, and notes the pick in the record (the library
   later names the device from it). Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AHChooseEncryptEncryptInit(AHChooseEncrypt *this_, void *key, void *chooser, void *surrender)
{
    void *slot = &this_->choice;
    int status = AlgaChoiceChoose(this_, slot, 1, key, this_->initArg, chooser, surrender);
    if (status != 0)
        return status;
    this_->base.base.chosen = slot;
    return 0;
}

/* Picks an implementation that can unscramble, starts it with the key, and notes the pick in the record. Out: 0, or an
   error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AHChooseEncryptDecryptInit(AHChooseEncrypt *this_, void *key, void *chooser, void *surrender)
{
    void *slot = &this_->choice;
    int status = AlgaChoiceChoose(this_, slot, 0, key, this_->initArg, chooser, surrender);
    if (status != 0)
        return status;
    this_->base.base.chosen = slot;
    return 0;
}

/* Scrambles the next stretch of data with the picked implementation. Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Unscrambles the next stretch of data with the picked implementation (the same code as for scrambling: the
   implementation already knows its direction). Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Finishes scrambling with the picked implementation and writes the last bytes. Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Finishes unscrambling with the picked implementation and writes the last bytes. Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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


/* Brings the picked implementation to life: asks how much working memory it needs, takes that memory, runs its extra
   set-up step when it has one, then starts it with its settings. Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* The kind mark of random-byte maker records. */
static void AHRandomDestroy(void *self);


/* Sets up the part every random-byte maker record starts with: its kind mark (the place of AHRandomDestroy, which says
   "this is a random-byte maker") and its error record.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void AHRandomConstructor(void *this_, BsafeExtendedError *extError)
{
    AHObject *obj = this_;
    obj->destroy = AHRandomDestroy;
    obj->extError = extError;
}



/* Starts a random-byte maker: checks the record is one, runs its own start routine, and marks it as started. Out: 0, or
   an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Adds seed data (unpredictable bytes, which make the output harder to guess) to a started random-byte maker. Out: 0;
   the not-started error for a maker that was not started; or another error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_AlgorithmRandomUpdate(BsafeAlgorithmObj *obj, void *data, unsigned int len, void *surrender)
{
    int status = B_AlgorithmCheckTypeAndInitFlag(obj, (void *)AHRandomDestroy);
    if (status != 0)
        return (status == BE_ALGORITHM_NOT_INITIALIZED) ? BE_RANDOM_NOT_INITIALIZED : status;
    return ((BsafeRandomMethods *)obj->sub->methods)->randomUpdate(obj->sub, data, len, surrender);
}

/* Fills memory with the given number of random bytes from a started random-byte maker; keys and filling bytes come from
   here. Out: 0; the bad-random-maker error when none is given; the not-started error; or another error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Frees a random-byte maker record through its own free routine. Its place in memory is also the kind mark that says a
   record is a random-byte maker (scramblers have AHCipherDestroy instead).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static void AHRandomDestroy(void *self)
{
    BsafeAlgSub *sub = self;
    ((BsafeRandomMethods *)sub->methods)->destroy(sub);
}
