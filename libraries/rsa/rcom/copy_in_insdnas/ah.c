// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > ah.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (ah.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/ah.c
/* This overlay's C already defines these under their address names. */
#define T_free func_006C8E58

/*
 * AHFeedbackCipher: a block cipher in a feedback mode, both chosen at Init (see ah.h).
 */
#include "rcom/ah.h"

/* The method table of AHFeedbackCipher: Destructor, GetBlockLen, Encrypt/DecryptInit,
 * Encrypt/DecryptUpdate, Encrypt/DecryptFinal. */
extern BsafeAlgMethods ah_ahFeedbackCipherMethods;

/* Makes a chained scrambler (a block scrambler joined to a chaining rule, which mixes each block with the one before
   so equal blocks do not come out equal), in the memory given or in fresh memory, from the kind of block scrambler,
   the chaining rule, and how the last block is filled. Out: the record, or 0 when memory runs out.
   Name: RCOM's own name, from its published source (ah.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void *AHFeedbackCipherConstructor(void *this_, BsafeExtendedError *extError, void *encryptionAIT, void *encryptionInfo,
                                    void *feedbackAIT, void *feedbackInfo, int paddingType, int feedbackType)
{
    AHFeedbackCipher *t = this_;
    if (t == 0) {
        t = T_malloc(sizeof(AHFeedbackCipher));
        if (t == 0)
            return 0;
    }
    T_memset(t, 0, sizeof(AHFeedbackCipher));
    AHEncryptDecryptConstructor(t, extError);
    t->base.methods = &ah_ahFeedbackCipherMethods;
    t->paddingType = paddingType;
    t->feedbackType = feedbackType;
    AHChooseFeedbackConstructor(&t->feedback, extError, feedbackAIT, feedbackInfo);
    AHChooseBlockCryptorConstructor(&t->blockCryptor, extError, encryptionAIT, encryptionInfo);
    return t;
}

/* Frees a chained scrambler: its chaining rule, its block scrambler, and its holding memory, which is wiped first.
   Name: RCOM's own name, from its published source (ah.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void AHFeedbackCipherDestructor(AHFeedbackCipher *this_)
{
    AHChooseFeedbackDestructor(&this_->feedback);
    AHChooseBlockCryptorDestructor(&this_->blockCryptor);
    if (this_->buffer != 0) {
        T_memset(this_->buffer, 0, this_->blockLen * 2);
        T_free(this_->buffer);
    }
}

/* Gives a chained scrambler's block size, as found when it was started. Out: 0.
   Name: RCOM's own name, from its published source (ah.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHFeedbackCipherGetBlockLen(AHFeedbackCipher *this_, unsigned int *outLen)
{
    *outLen = this_->blockLen;
    return 0;
}

/* Starts a chained scrambler for scrambling, with a key: starts the block scrambler and the chaining rule, checks
   they use the same block size, and takes holding memory of two blocks. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHFeedbackCipherEncryptInit(AHFeedbackCipher *this_, void *key, void *chooser, void *surrender)
{
    unsigned int blockLenA, blockLenB;
    void *newBuf;
    int status;

    status = AHChooseBlockCryptorEncryptInit(&this_->blockCryptor, key, chooser, surrender);
    if (status != 0)
        return status;
    status = AHChooseBlockCryptorGetBlockLen(&this_->blockCryptor, &blockLenA);
    if (status != 0)
        return status;
    status = AHChooseFeedbackEncryptInit(&this_->feedback, chooser, surrender);
    if (status != 0)
        return status;
    status = AHChooseFeedbackGetBlockLen(&this_->feedback, &blockLenB);
    if (status != 0)
        return status;
    if (blockLenB != blockLenA)
        return BE_INPUT_DATA;

    if (this_->buffer != 0) {
        T_memset(this_->buffer, 0, this_->blockLen * 2);
        T_free(this_->buffer);
    }
    this_->blockLen = blockLenB;
    newBuf = T_malloc(blockLenB * 2);
    this_->buffer = newBuf;
    this_->bufferedLen = 0;
    return newBuf != 0 ? 0 : BE_ALLOC;
}

/* Starts a chained scrambler for unscrambling, with a key. (Some chaining rules run the block scrambler forwards
   even when unscrambling.) Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHFeedbackCipherDecryptInit(AHFeedbackCipher *this_, void *key, void *chooser, void *surrender)
{
    unsigned int blockLenA, blockLenB;
    void *newBuf;
    int status;

    if ((unsigned int)(this_->feedbackType - 4) < 4)
        status = AHChooseBlockCryptorEncryptInit(&this_->blockCryptor, key, chooser, surrender);
    else
        status = AHChooseBlockCryptorDecryptInit(&this_->blockCryptor, key, chooser, surrender);
    if (status != 0)
        return status;
    status = AHChooseBlockCryptorGetBlockLen(&this_->blockCryptor, &blockLenA);
    if (status != 0)
        return status;
    status = AHChooseFeedbackDecryptInit(&this_->feedback, chooser, surrender);
    if (status != 0)
        return status;
    status = AHChooseFeedbackGetBlockLen(&this_->feedback, &blockLenB);
    if (status != 0)
        return status;
    if (blockLenB != blockLenA)
        return BE_INPUT_DATA;

    if (this_->buffer != 0) {
        T_memset(this_->buffer, 0, this_->blockLen * 2);
        T_free(this_->buffer);
    }
    this_->blockLen = blockLenB;
    newBuf = T_malloc(blockLenB * 2);
    this_->buffer = newBuf;
    this_->bufferedLen = 0;
    return newBuf != 0 ? 0 : BE_ALLOC;
}

/* Scrambles more data. Data is collected into whole blocks: a short piece is only held; a longer one first completes
   the held block, then whole blocks go through, and the rest is held. Stream-style scramblers pass data straight
   through. Out: 0, or an error when the output room is too small.
   Name: RCOM's own name, from its published source (ah.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHFeedbackCipherEncryptUpdate(AHFeedbackCipher *this_, void *output, unsigned int *outLen, unsigned int maxOutLen,
                                    void *in, unsigned int inLen, void *randomAlg, void *surrender)
{
    unsigned int leftover;
    unsigned int blockLen;
    unsigned int totalAvailable;
    unsigned int produced = 0;
    int status;
    (void)randomAlg;

    *outLen = 0;
    leftover = this_->bufferedLen;
    blockLen = this_->blockLen;

    if (this_->paddingType == 2) {
        if (maxOutLen < inLen)
            return BE_OUTPUT_LEN;
        return AHChooseFeedbackUpdate(&this_->feedback, this_->blockCryptor.choice.methods,
                                      this_->blockCryptor.choice.context.dataPtr, output, outLen,
                                      in, inLen, surrender);
    }

    totalAvailable = leftover + inLen;
    if (totalAvailable < blockLen) {
        T_memcpy((char *)this_->buffer + leftover, in, inLen);
        this_->bufferedLen += inLen;
        return 0;
    }
    {
        unsigned int numBlocks = totalAvailable / blockLen;
        unsigned int bytesToProcess = numBlocks * blockLen;
        void *inCursor;
        void *outCursor;

        if (maxOutLen < bytesToProcess)
            return BE_OUTPUT_LEN;
        inCursor = in;
        outCursor = output;

        produced = 0;
        if (leftover != 0) {
            inCursor = this_->buffer;
            T_memcpy((char *)inCursor + leftover, in, blockLen - leftover);
            status = AHChooseFeedbackUpdate(&this_->feedback, this_->blockCryptor.choice.methods,
                                            this_->blockCryptor.choice.context.dataPtr, outCursor, &produced,
                                            inCursor, blockLen, surrender);
            if (status != 0)
                return status;
            inCursor = (char *)in + blockLen - leftover;
            outCursor = (char *)outCursor + produced;
            *outLen = produced;
        }
        if (produced < bytesToProcess) {
            status = AHChooseFeedbackUpdate(&this_->feedback, this_->blockCryptor.choice.methods,
                                            this_->blockCryptor.choice.context.dataPtr, outCursor, &produced,
                                            inCursor, bytesToProcess - produced, surrender);
            if (status != 0)
                return status;
            *outLen = *outLen + produced;
        }
        leftover = totalAvailable - bytesToProcess;
        if (bytesToProcess < totalAvailable) {
            T_memcpy(this_->buffer, (char *)in + inLen - leftover, leftover);
            this_->bufferedLen = leftover;
        } else {
            this_->bufferedLen = 0;
        }
        return 0;
    }
}

/* Finishes scrambling, by the filling rule: none (the held data must be exactly empty), standard filling (the last
   block is filled with bytes that each say how many were added), or stream (nothing to do). Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHFeedbackCipherEncryptFinal(AHFeedbackCipher *this_, void *output, unsigned int *outLen, unsigned int maxOutLen,
                                   void *randomAlg, void *surrender)
{
    int status;
    unsigned int leftover;
    unsigned int i;
    unsigned int pad;
    (void)randomAlg;

    switch ((unsigned int)this_->paddingType) {
    case 0:
        if (this_->bufferedLen != 0)
            return BE_INPUT_LEN;
        *outLen = 0;
        break;
    case 1:
        if (maxOutLen < this_->blockLen)
            return BE_INPUT_LEN;
        /* padding: every byte holds the number of bytes added */
        leftover = this_->bufferedLen;
        pad = this_->blockLen - leftover;
        for (i = leftover; i < this_->blockLen; i++)
            ((unsigned char *)this_->buffer)[i] = (unsigned char)pad;
        status = AHChooseFeedbackUpdate(&this_->feedback, this_->blockCryptor.choice.methods,
                                        this_->blockCryptor.choice.context.dataPtr, output, outLen,
                                        this_->buffer, this_->blockLen, surrender);
        if (status != 0)
            return status;
        this_->bufferedLen = 0;
        break;
    case 2:
        *outLen = 0;
        break;
    default:
        return BE_NOT_SUPPORTED;
    }
    return AHChooseFeedbackFinal(&this_->feedback, this_->blockCryptor.choice.methods,
                                 this_->blockCryptor.choice.context.dataPtr);
}

/* Unscrambles more data, block by block. Filling rules (`paddingType`): 0 none, 1 the standard filling, 2 stream
   style (any length, no blocks held). With the standard filling the last whole block is held back for the finishing
   step, which takes the filling off it; with no filling every whole block is unscrambled now and only a part block
   waits. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHFeedbackCipherDecryptUpdate(AHFeedbackCipher *this_, void *output, unsigned int *outLen, unsigned int maxOutLen,
                                    void *in, unsigned int inLen, void *randomAlg, void *surrender)
{
    unsigned int leftover;
    unsigned int blockLen;
    unsigned int totalAvailable;
    unsigned int bytesToProcess;
    unsigned int produced = 0;
    void *inCursor;
    void *outCursor;
    int status;
    int paddingType;
    (void)randomAlg;

    *outLen = 0;
    leftover = this_->bufferedLen;
    paddingType = this_->paddingType;
    blockLen = this_->blockLen;
    totalAvailable = leftover + inLen;

    /* Stream style (2): everything goes straight through, still unscrambled, nothing held. */
    if (paddingType == 2) {
        if (maxOutLen < inLen)
            return BE_OUTPUT_LEN;
        return AHChooseFeedbackUpdate(&this_->feedback, this_->blockCryptor.choice.methods,
                                      this_->blockCryptor.choice.context.dataPtr, output, outLen,
                                      in, inLen, surrender);
    }

    /* Not yet more than the bytes that must wait (a block with standard filling, a block less one byte without):
       keep them and finish. */
    {
        unsigned int limit = blockLen - (paddingType == 0);
        if (totalAvailable <= limit) {
            T_memcpy((char *)this_->buffer + leftover, in, inLen);
            this_->bufferedLen += inLen;
            return 0;
        }
    }
    /* How much to do now: whole blocks only, and with standard filling at least one byte (so the last block) kept
       back. */
    bytesToProcess = totalAvailable - (paddingType != 0);
    bytesToProcess = (bytesToProcess / blockLen) * blockLen;
    if (maxOutLen < bytesToProcess)
        return BE_OUTPUT_LEN;
    inCursor = in;
    outCursor = output;

    /* First finish the block begun last time, from the bytes kept plus new ones; then the rest straight from the
       input. */
    produced = 0;
    if (leftover != 0) {
        inCursor = this_->buffer;
        T_memcpy((char *)inCursor + leftover, in, blockLen - leftover);
        status = AHChooseFeedbackUpdate(&this_->feedback, this_->blockCryptor.choice.methods,
                                        this_->blockCryptor.choice.context.dataPtr, outCursor, &produced,
                                        inCursor, blockLen, surrender);
        if (status != 0)
            return status;
        inCursor = (char *)in + blockLen - leftover;
        outCursor = (char *)outCursor + produced;
        *outLen = produced;
    }
    if (produced < bytesToProcess) {
        status = AHChooseFeedbackUpdate(&this_->feedback, this_->blockCryptor.choice.methods,
                                        this_->blockCryptor.choice.context.dataPtr, outCursor, &produced,
                                        inCursor, bytesToProcess - produced, surrender);
        if (status != 0)
            return status;
        *outLen = *outLen + produced;
    }
    /* Keep what was not done for next time. */
    leftover = totalAvailable - bytesToProcess;
    if (bytesToProcess < totalAvailable) {
        T_memcpy(this_->buffer, (char *)in + inLen - leftover, leftover);
        this_->bufferedLen = leftover;
    } else {
        this_->bufferedLen = 0;
    }
    return 0;
}

/* Finishes unscrambling: with standard filling, unscrambles the held last block, checks that its last bytes all name
   the same count, and removes them. Wrong filling is an error (usually a wrong key). Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHFeedbackCipherDecryptFinal(AHFeedbackCipher *this_, void *output, unsigned int *outLen, unsigned int maxOutLen,
                                   void *randomAlg, void *surrender)
{
    int status;
    unsigned char padValue;
    unsigned int i;
    (void)randomAlg;

    switch ((unsigned int)this_->paddingType) {
    case 0:
        if (this_->bufferedLen != 0)
            return BE_INPUT_LEN;
        *outLen = 0;
        break;
    case 1:
        if (this_->bufferedLen != this_->blockLen)
            return BE_INPUT_LEN;
        if (maxOutLen < this_->blockLen)
            return BE_OUTPUT_LEN;

        status = AHChooseFeedbackUpdate(&this_->feedback, this_->blockCryptor.choice.methods,
                                        this_->blockCryptor.choice.context.dataPtr, output, outLen,
                                        this_->buffer, this_->blockLen, surrender);
        if (status != 0)
            return status;

        padValue = ((unsigned char *)output)[*outLen - 1];
        if (padValue == 0)
            return BE_INPUT_DATA;
        if (this_->blockLen < padValue)
            return BE_INPUT_DATA;
        for (i = this_->blockLen - padValue; i < this_->blockLen; i++)
            if (((unsigned char *)output)[i] != padValue)
                return BE_INPUT_DATA;
        *outLen -= padValue;
        this_->bufferedLen = 0;
        break;
    case 2:
        *outLen = 0;
        break;
    default:
        return BE_NOT_SUPPORTED;
    }
    return AHChooseFeedbackFinal(&this_->feedback, this_->blockCryptor.choice.methods,
                                 this_->blockCryptor.choice.context.dataPtr);
}

/* Gives a chained scrambler a new starting value of the same length, to be loaded at its next finish. Out: 0, or an
   error when the length differs.
   Name: RCOM's own name, from its published source (ah.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AHFeedbackCipherReInitIV(AHFeedbackCipher *this_, ITEM *curInfo, ITEM *newInfo)
{
    unsigned int len = curInfo->len;
    if (len != newInfo->len)
        return BE_INPUT_LEN;
    T_memcpy(curInfo->data, newInfo->data, len);
    AHChooseFeedbackSetNewIVFlag(&this_->feedback);
    return 0;
}
