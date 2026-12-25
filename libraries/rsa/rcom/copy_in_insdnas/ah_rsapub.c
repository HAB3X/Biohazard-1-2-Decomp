// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > ah_rsapub.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (ah_rsapub.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/ah_rsapub.c
/*
 * The RSA public key encryptor (AH_RSAEncrypPublicConstructor) and its PKCS #1 padding.
 */
#include "rcom/ah.h"
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

/* Type 2 padding to encrypt, type 1 unpadding to verify. */
extern AHRsaMethods ah_rsapub_ahRsaPublicMethods;

/* Makes the RSA scrambler that works with a public key, in the memory given or in fresh memory. Out: the record, or
   0 when memory runs out.
   Name: RCOM's own name, from its published source (ah_rsapub.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void *AH_RSAEncrypPublicConstructor(void *this_, BsafeExtendedError *extError)
{
    AH_RSAEncryption *t = this_;
    if (t == 0) {
        t = T_malloc(sizeof(AH_RSAEncryption));
        if (t == 0)
            return 0;
    }
    AH_RSAEncryptionConstructor1(t, extError, &AIT_RSAPublic);
    t->rsaMethods = &ah_rsapub_ahRsaPublicMethods;
    return t;
}

/* Fills data out to a full RSA block in the standard way for scrambling: the bytes 00 02, then random bytes that are
   never zero, then a 00, then the data. Out: 0, or an error when the data leaves no room.
   Name: RCOM's own name, from its published source (ah_rsapub.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
static int AHRsaPkcsPad(AH_RSAEncryption *this_, void *randomAlg, void *surrender)
{
    unsigned char b;
    unsigned int i;
    unsigned int padLen;
    unsigned int avail;
    int status;

    if (this_->accumAllocSize < this_->accumUsed + 3)
        return BE_INPUT_LEN;

    avail = this_->accumAllocSize - 3;
    padLen = avail - this_->accumUsed;
    T_memmove(this_->accumBuffer + padLen + 3,
              this_->accumBuffer, this_->accumUsed);
    this_->accumBuffer[0] = 0;
    this_->accumBuffer[1] = 2;

    for (i = 2; i < padLen + 2; i++) {
        do {
            status = B_AlgorithmGenerateRandomBytes(randomAlg, &b, 1, surrender);
            if (status != 0)
                return status;
        } while (b == 0);
        this_->accumBuffer[i] = b;
    }
    this_->accumBuffer[padLen + 2] = 0;
    return 0;
}

/* Takes the standard filling off an RSA block used for a signature: it must begin 00 01, continue with 0xFF bytes,
   and reach a 00; what follows is the signed value. Out: 0, or an error for wrong filling.
   Name: RCOM's own name, from its published source (ah_rsapub.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
static int AHRsaPkcsUnpad(AH_RSAEncryption *this_, ITEM *out, unsigned int len)
{
    unsigned int i;

    if (this_->accumBuffer[0] != 0 ||
        this_->accumBuffer[1] != 1)
        return BE_INPUT_DATA;
    for (i = 2; i < len && this_->accumBuffer[i] == 0xff; i++)
        ;
    i++;
    if (i > len || this_->accumBuffer[i - 1] != 0)
        return BE_INPUT_DATA;
    out->len = len - i;
    out->data = this_->accumBuffer + i;
    return 0;
}
