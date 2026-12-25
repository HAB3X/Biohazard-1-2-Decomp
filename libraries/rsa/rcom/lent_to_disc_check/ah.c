// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > ah.c */
/* NETDNAS.BIN and NETHTTP.BIN: chained scramblers, from RSA's scrambling library (BSAFE). To scramble is to encrypt. A
   block scrambler (DES or AES, say) scrambles fixed-size pieces of data (blocks); a chaining rule mixes each block with
   the one before so equal blocks do not come out equal, and some rules (kinds 4 to 7) turn the block scrambler into a
   stream that works on any number of bytes. A chained scrambler is the two together, with holding memory of two blocks
   where data waits until a whole block is there. The filling rule says how the last block is filled out: 0 none (the
   data must fill whole blocks), 1 standard filling (each added byte holds the count of bytes added, 1 to a whole
   block), 2 stream (no blocks to fill).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/ah.c
#include "rcom/ah.h"


/* The routines a chained scrambler record lists in its table: free, block size, start, next data and finish (each
   for scrambling and unscrambling). */
extern int AHFeedbackCipherGetBlockLen(), AHFeedbackCipherEncryptInit();
extern int AHFeedbackCipherDecryptInit(), AHFeedbackCipherEncryptUpdate();
extern int AHFeedbackCipherDecryptUpdate(), AHFeedbackCipherEncryptFinal();

extern BsafeAlgMethods ah_ahFeedbackCipherMethods;


/* Makes a chained scrambler record, in the memory given or in newly taken memory: clears it, gives it its routines,
   notes the filling rule and the chaining rule's kind, and sets up its chaining rule and its block scrambler from their
   descriptors (the fixed tables that name each one) and settings. Out: the record, or 0 when memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Frees what a chained scrambler record holds: its chaining rule, its block scrambler, and its holding memory, which is
   wiped to zeros first.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void AHFeedbackCipherDestructor(AHFeedbackCipher *this_)
{
    AHChooseFeedbackDestructor(&this_->feedback);
    AHChooseBlockCryptorDestructor(&this_->blockCryptor);
    if (this_->buffer != 0) {
        T_memset(this_->buffer, 0, this_->blockLen * 2);
        T_free(this_->buffer);
    }
}

/* Gives a chained scrambler's block size in bytes, as found when it was started. Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AHFeedbackCipherGetBlockLen(AHFeedbackCipher *this_, unsigned int *outLen)
{
    *outLen = this_->blockLen;
    return 0;
}

/* Starts a chained scrambler for scrambling, with a key: starts the block scrambler and the chaining rule, checks they
   use the same block size, and takes holding memory of two blocks (wiping and giving back any it had). Out: 0; the
   wrong-data error when the block sizes differ; the out-of-memory error; or the error of a starting step.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Starts a chained scrambler for unscrambling, with a key, like AHFeedbackCipherEncryptInit. The stream-like chaining
   rules (kinds 4 to 7) undo their mixing by running the block scrambler forwards again, so for them the block scrambler
   is started for scrambling. Out: 0, or an error number as for scrambling.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Scrambles the next stretch of data. With the stream filling rule (2) the data goes straight through. Otherwise data
   is collected into whole blocks: a piece too short to finish a block is only held; a longer one first finishes the
   held block, then all whole blocks go through, and the bytes left over are held for next time. Out: 0; the no-room
   error when the output room is smaller than the whole blocks to write; or the chaining rule's error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

    /* Stream filling: no blocks, everything goes straight through. */
    if (this_->paddingType == 2) {
        if (maxOutLen < inLen)
            return BE_OUTPUT_LEN;
        return AHChooseFeedbackUpdate(&this_->feedback, this_->blockCryptor.choice.methods,
                                      this_->blockCryptor.choice.context.dataPtr, output, outLen,
                                      in, inLen, surrender);
    }

    /* Not enough for a whole block yet: hold it. */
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

        /* Finish the held block with the first new bytes and scramble it. */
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
        /* Then the rest of the whole blocks, straight from the caller's data. */
        if (produced < bytesToProcess) {
            status = AHChooseFeedbackUpdate(&this_->feedback, this_->blockCryptor.choice.methods,
                                            this_->blockCryptor.choice.context.dataPtr, outCursor, &produced,
                                            inCursor, bytesToProcess - produced, surrender);
            if (status != 0)
                return status;
            *outLen = *outLen + produced;
        }
        /* Hold the bytes left over for next time. */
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

/* Finishes scrambling by the filling rule: 0 (none), the held data must be empty; 1 (standard), the held block is
   filled out with bytes that each hold the count added, and scrambled; 2 (stream), nothing is left. Then the chaining
   rule finishes. Out: 0; the too-short error (also, oddly, when the output room is too small for the last block); the
   not-supported error for another filling rule; or the chaining rule's error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Unscrambles the next stretch of data. With the stream filling rule (2) the data goes straight through. Otherwise
   whole blocks go through as for scrambling, except that with standard filling (1) the last whole block is always held
   back, because the finishing step has to take the filling off it; with no filling (0) nothing is held back but a part
   block. Out: 0; the no-room error; or the chaining rule's error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

    if (paddingType == 2) {
        if (maxOutLen < inLen)
            return BE_OUTPUT_LEN;
        return AHChooseFeedbackUpdate(&this_->feedback, this_->blockCryptor.choice.methods,
                                      this_->blockCryptor.choice.context.dataPtr, output, outLen,
                                      in, inLen, surrender);
    }

    /* Hold the data while there is not more than will be held back: up to a whole block with standard filling, a
       part block with none. Otherwise work out the whole blocks to unscramble now. */
    {
        unsigned int limit = blockLen - (paddingType == 0);
        if (totalAvailable <= limit) {
            T_memcpy((char *)this_->buffer + leftover, in, inLen);
            this_->bufferedLen += inLen;
            return 0;
        }
    }
    bytesToProcess = totalAvailable - (paddingType != 0);
    bytesToProcess = (bytesToProcess / blockLen) * blockLen;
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

/* Finishes unscrambling by the filling rule. With standard filling (1), the held last block (which must be a whole
   block) is unscrambled, and its last byte must give a count from 1 to the block size that every one of the last count
   bytes repeats; those bytes are taken off. Wrong filling is the wrong-data error (most often from a wrong key). With
   no filling (0) nothing may be held; with stream filling (2) nothing is left. Then the chaining rule finishes. Out: 0,
   or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

        /* The last byte is the filling count; each of the last count bytes must repeat it. */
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

/* Gives a chained scrambler a new starting value (the made-up block the chaining rule mixes into the first block) of
   the same length as the old, to be loaded at its next finish. Out: 0, or the too-short error when the lengths differ.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AHFeedbackCipherReInitIV(AHFeedbackCipher *this_, ITEM *curInfo, ITEM *newInfo)
{
    unsigned int len = curInfo->len;
    if (len != newInfo->len)
        return BE_INPUT_LEN;
    T_memcpy(curInfo->data, newInfo->data, len);
    AHChooseFeedbackSetNewIVFlag(&this_->feedback);
    return 0;
}
