// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > ah_rsaenc.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (ah_rsaenc.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/ah_rsaenc.c
/* This overlay's C already defines these under their address names. */
#define T_free func_006C8E58

/*
 * AH_RSAEncryption: the AH object of RSA encryption and of RSA signature verification.
 */
#include "rcom/ah.h"

/* The method tables of AH_RSAEncryption and AH_RSASignature: Update serves both directions, the
 * signature only changes DecryptFinal. */
extern BsafeAlgMethods ah_rsaenc_ahRsaEncryptionMethods;
extern BsafeAlgMethods ah_rsaenc_ahRsaSignatureMethods;

static int AH_RSAEncryptionInitCommon(AH_RSAEncryption *this_, int isEncrypt);

/* Sets up an RSA scrambler record, with nothing collected yet. (RSA is the two-key method: what one key of a pair
   scrambles, only the other can unscramble.)
   Name: RCOM's own name, from its published source (ah_rsaenc.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void AH_RSAEncryptionConstructor1(void *this_, BsafeExtendedError *extError, void *tag)
{
    AH_RSAEncryption *t = this_;
    AHChooseEncryptConstructor2(&t->base, extError, tag, 0);
    T_memset(&t->accumBuffer, 0, 8);
    t->base.base.methods = &ah_rsaenc_ahRsaEncryptionMethods;
}

/* Frees an RSA scrambler record: wipes and frees its collected data, then the chosen implementation.
   Name: RCOM's own name, from its published source (ah_rsaenc.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void AH_RSAEncryptionDestructor(AH_RSAEncryption *this_)
{
    T_memset(this_->accumBuffer, 0, this_->accumAllocSize);
    T_free(this_->accumBuffer);
    AHChooseEncryptDestructor(&this_->base);
}

/* An RSA scrambler does not tell its block size: always answers "not supported".
   Name: RCOM's own name, from its published source (ah_rsaenc.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int AH_RSAEncryptionGetBlockLen(void *this_, unsigned int *outLen)
{
    (void)this_;
    (void)outLen;
    return BE_NOT_SUPPORTED;
}

/* Starts an RSA scrambler for scrambling with a key. The chosen implementation may bring its own filling function.
   Name: RCOM's own name, from its published source (ah_rsaenc.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Starts an RSA scrambler for unscrambling with a key. The chosen implementation may bring its own function for
   taking the filling off.
   Name: RCOM's own name, from its published source (ah_rsaenc.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Collects data for RSA; nothing comes out until the finish, because RSA works on one block. Out: 0, or an error
   when the data does not fit in a block.
   Name: RCOM's own name, from its published source (ah_rsaenc.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Finishes RSA scrambling: fills the collected data out to a full block and scrambles it as one. Out: 0, or an
   error.
   Name: RCOM's own name, from its published source (ah_rsaenc.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Finishes RSA unscrambling: unscrambles the collected block, takes the filling off, and copies the data out. Out:
   0, or an error for wrong filling or too little output room.
   Name: RCOM's own name, from its published source (ah_rsaenc.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Finishes the RSA step of checking a signature: unscrambles the collected block into the output memory, takes the
   filling off, and leaves the signed value there. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_rsaenc.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Sizes an RSA scrambler's collecting memory to the key's block size; for scrambling, 11 bytes less, the room the
   standard filling needs. Out: 0, or an error.
   Name: RCOM's own name, from its published source (ah_rsaenc.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Gives an RSA scrambler record the function table used for signatures. Out: the table.
   Name: RCOM's own name, from its published source (ah_rsaenc.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void *AH_RSAEncrypSignatureConstructor2(void *this_)
{
    BsafeAlgMethods *methods = &ah_rsaenc_ahRsaSignatureMethods;
    ((AH_RSAEncryption *)this_)->base.base.methods = methods;
    return methods;
}
