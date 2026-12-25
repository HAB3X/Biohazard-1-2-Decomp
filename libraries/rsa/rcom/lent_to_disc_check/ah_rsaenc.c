// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > ah_rsaenc.c */
/* NETDNAS.BIN and NETHTTP.BIN: the RSA scrambler record, from RSA's scrambling library (BSAFE). RSA is a public-key
   scrambler: what one key of a pair scrambles, only the other can unscramble; the public key, which anyone may hold,
   scrambles data or checks a signature, and the private key unscrambles or signs. RSA works on one block the size of
   the key, so data is collected until the finish. The filling (padding) is the extra bytes the RSA standard adds to
   fill the block out: at least 11 bytes, so a block holds at most the key size less 11 bytes of data. The same record
   checks signatures with its own finish routine (AH_RSASignatureDecryptFinal).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/ah_rsaenc.c
#include "rcom/ah.h"


/* The routine tables of the RSA scrambler and of the signature check: they share all but the unscrambling finish. */
extern int AH_RSAEncryptionGetBlockLen(), AH_RSAEncryptionEncryptInit();
extern int AH_RSAEncryptionDecryptInit(), AH_RSAEncryptionUpdate();
extern int AH_RSAEncryptionEncryptFinal(), AH_RSAEncryptionDecryptFinal();

extern BsafeAlgMethods ah_rsaenc_ahRsaEncryptionMethods;
extern BsafeAlgMethods ah_rsaenc_ahRsaSignatureMethods;

static int AH_RSAEncryptionInitCommon(AH_RSAEncryption *this_, int isEncrypt);


/* Sets up an RSA scrambler record (a public-key scrambler record, with nothing collected yet) and gives it the RSA
   routines.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void AH_RSAEncryptionConstructor1(void *this_, BsafeExtendedError *extError, void *tag)
{
    AH_RSAEncryption *t = this_;
    AHChooseEncryptConstructor2(&t->base, extError, tag, 0);
    T_memset(&t->accumBuffer, 0, 8);
    t->base.base.methods = &ah_rsaenc_ahRsaEncryptionMethods;
}

/* Frees what an RSA scrambler record holds: wipes its collected data to zeros and gives that memory back, then frees
   the picked implementation's memory.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void AH_RSAEncryptionDestructor(AH_RSAEncryption *this_)
{
    T_memset(this_->accumBuffer, 0, this_->accumAllocSize);
    T_free(this_->accumBuffer);
    AHChooseEncryptDestructor(&this_->base);
}

/* Always refuses with the not-supported error; the RSA steps get the block size (the key's size) from the picked
   implementation instead (see AH_RSAEncryptionInitCommon).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AH_RSAEncryptionGetBlockLen(void *this_, unsigned int *outLen)
{
    (void)this_;
    (void)outLen;
    return BE_NOT_SUPPORTED;
}

/* Starts an RSA scrambling job with a key: lets the library pick the implementation (way of doing the sums), takes that
   implementation's own filling routine when it brings one, then sizes the collecting memory
   (AH_RSAEncryptionInitCommon). Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AH_RSAEncryptionEncryptInit(AH_RSAEncryption *this_, void *key, void *chooser, void *surrender)
{
    int status;
    int (*overrideFn)();

    this_->base.base.base.extError->methodOverride = 0;
    status = AHChooseEncryptEncryptInit(&this_->base, key, chooser, surrender);
    if (status != 0)
        return status;
    overrideFn = this_->base.base.base.extError->methodOverride;
    if (overrideFn != 0)
        this_->rsaMethods->pad = overrideFn;
    return AH_RSAEncryptionInitCommon(this_, 1);
}

/* Starts an RSA unscrambling job with a key: lets the library pick the implementation, takes its own routine for taking
   the filling off when it brings one, then sizes the collecting memory. Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AH_RSAEncryptionDecryptInit(AH_RSAEncryption *this_, void *key, void *chooser, void *surrender)
{
    int status;
    int (*overrideFn)();

    this_->base.base.base.extError->methodOverride = 0;
    status = AHChooseEncryptDecryptInit(&this_->base, key, chooser, surrender);
    if (status != 0)
        return status;
    overrideFn = this_->base.base.base.extError->methodOverride;
    if (overrideFn != 0)
        this_->rsaMethods->unpad = overrideFn;
    return AH_RSAEncryptionInitCommon(this_, 0);
}

/* Collects data for RSA; nothing comes out until the finish, because RSA works on one whole block. Used for both
   directions. Out: 0, or the too-long error when the data would not fit in the block's room.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AH_RSAEncryptionUpdate(AH_RSAEncryption *this_, void *unused1, unsigned int *outLen, void *unused3, void *in, unsigned int inLen)
{
    (void)unused1;
    (void)unused3;
    *outLen = 0;
    if (this_->accumCapacity < this_->accumUsed + inLen)
        return BE_INPUT_LEN;
    T_memcpy(this_->accumBuffer + this_->accumUsed, in, inLen);
    this_->accumUsed += inLen;
    return 0;
}

/* Finishes RSA scrambling: fills the collected data out to a full block with the filling routine (which may use the
   random-byte maker given), scrambles the block as one, and empties the collection. Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AH_RSAEncryptionEncryptFinal(AH_RSAEncryption *this_, void *output, unsigned int *outLen, unsigned int maxOutLen,
                                    void *randomAlg, void *surrender)
{
    AHRsaPrepFn prepFn;
    int status;
    unsigned int scratch;

    prepFn = this_->rsaMethods->pad;
    status = prepFn(this_, randomAlg, surrender);
    if (status != 0)
        return status;
    status = AHChooseEncryptEncryptUpdate(&this_->base, output, outLen, maxOutLen,
                                            this_->accumBuffer, this_->accumAllocSize, 0, surrender);
    if (status != 0)
        return status;
    status = AHChooseEncryptEncryptFinal(&this_->base, 0, &scratch, 0, 0, surrender);
    if (status != 0)
        return status;
    this_->accumUsed = 0;
    return 0;
}

/* Finishes RSA unscrambling: unscrambles the collected block, takes the filling off, and copies the data out. Out: 0;
   the wrong-data error when the filling is wrong or leaves more than the key size less 11 bytes; the no-room error when
   the output room is too small; or another error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AH_RSAEncryptionDecryptFinal(AH_RSAEncryption *this_, void *output, unsigned int *outLen, unsigned int maxOutLen,
                                    void *randomAlg, void *surrender)
{
    unsigned int decryptedLen;
    ITEM unpadded;
    int status;
    (void)randomAlg;

    status = AHChooseEncryptDecryptUpdate(&this_->base, this_->accumBuffer, &decryptedLen, this_->accumAllocSize,
                                            this_->accumBuffer, this_->accumUsed, 0, surrender);
    if (status != 0)
        return status;
    {
        unsigned int scratch2;
        status = AHChooseEncryptDecryptFinal(&this_->base, 0, &scratch2, 0, 0, surrender);
    }
    if (status != 0)
        return status;
    this_->accumUsed = 0;
    {
        AHRsaCryptFn decryptFn;
        decryptFn = this_->rsaMethods->unpad;
        status = decryptFn(this_, &unpadded, decryptedLen);
    }
    if (status != 0)
        return status;
    if (this_->accumAllocSize - 11 < unpadded.len)
        return BE_INPUT_DATA;
    *outLen = unpadded.len;
    if (maxOutLen < unpadded.len)
        return BE_OUTPUT_LEN;
    T_memcpy(output, unpadded.data, unpadded.len);
    return 0;
}

/* Finishes the RSA step of checking a signature: unscrambles the collected signature with the public key, takes the
   filling off, and leaves the signed value (a fingerprint of the signed data) in the output, for the caller to compare.
   Out: 0, or an error number as for AH_RSAEncryptionDecryptFinal.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AH_RSASignatureDecryptFinal(AH_RSAEncryption *this_, void *output, unsigned int *outLen, unsigned int maxOutLen,
                                   void *randomAlg, void *surrender)
{
    unsigned int decryptedLen;
    ITEM unpadded;
    int status;
    (void)randomAlg;

    decryptedLen = *outLen;
    status = AHChooseEncryptDecryptUpdate(&this_->base, output, &decryptedLen, this_->accumAllocSize,
                                            this_->accumBuffer, this_->accumUsed, 0, surrender);
    if (status != 0)
        return status;
    T_memcpy(this_->accumBuffer, output, decryptedLen);
    {
        unsigned int scratch2;
        status = AHChooseEncryptDecryptFinal(&this_->base, 0, &scratch2, 0, 0, surrender);
    }
    if (status != 0)
        return status;
    this_->accumUsed = 0;
    {
        AHRsaCryptFn decryptFn;
        decryptFn = this_->rsaMethods->unpad;
        status = decryptFn(this_, &unpadded, decryptedLen);
    }
    if (status != 0)
        return status;
    if (this_->accumAllocSize - 11 < unpadded.len)
        return BE_INPUT_DATA;
    *outLen = unpadded.len;
    if (maxOutLen < unpadded.len)
        return BE_OUTPUT_LEN;
    T_memcpy(output, unpadded.data, unpadded.len);
    return 0;
}

/* Sizes an RSA job's collecting memory to the key's block size in bytes. A block under 12 bytes is refused as not
   supported. For scrambling, the room for data is 11 bytes less than the block, the room the standard filling needs.
   Out: 0, the not-supported error, or the out-of-memory error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int AH_RSAEncryptionInitCommon(AH_RSAEncryption *this_, int isEncrypt)
{
    unsigned int blockLen;
    int status;
    void *newBuf;

    status = AHChooseEncryptGetBlockLen(&this_->base, &blockLen);
    if (status != 0)
        return status;
    if (blockLen < 12)
        return BE_NOT_SUPPORTED;
    this_->accumCapacity = isEncrypt ? (blockLen - 11) : blockLen;
    this_->accumUsed = 0;
    T_memset(this_->accumBuffer, 0, this_->accumAllocSize);
    newBuf = T_realloc(this_->accumBuffer, blockLen);
    this_->accumBuffer = newBuf;
    if (newBuf == 0) {
        this_->accumAllocSize = 0;
        return BE_ALLOC;
    }
    this_->accumAllocSize = blockLen;
    return 0;
}

/* Gives an RSA scrambler record the routines for checking signatures (the same, but with the signature finish). Out:
   the table of routines.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *AH_RSAEncrypSignatureConstructor2(void *this_)
{
    BsafeAlgMethods *methods = &ah_rsaenc_ahRsaSignatureMethods;
    ((AH_RSAEncryption *)this_)->base.base.methods = methods;
    return methods;
}
