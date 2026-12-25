// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > ah_rsapub.c */
/* NETDNAS.BIN and NETHTTP.BIN: the RSA scrambler that works with a public key, and its standard filling (PKCS #1), from
   RSA's scrambling library (BSAFE). RSA is a public-key scrambler: the public key, which anyone may hold, scrambles
   data for the key's owner or checks the owner's signature. RSA works on one block the size of the key; the filling is
   the extra bytes the standard adds to fill the block out.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/ah_rsapub.c
#include "rcom/ah.h"
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"


/* Type 2 padding to encrypt, type 1 unpadding to verify. */
static int AHRsaPkcsPad();
static int AHRsaPkcsUnpad();
extern AHRsaMethods ah_rsapub_ahRsaPublicMethods;


/* Makes an RSA scrambler record that works with a public key, in the memory given or in newly taken memory, with the
   standard filling routines below (fill for scrambling, take off for checking signatures). Out: the record, or 0 when
   memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Fills collected data out to a full RSA block the standard way for scrambling (type 2): the bytes 0 and 2, then random
   bytes that are never 0 (from the random-byte maker given), then a 0 byte, then the data, moved to the end of the
   block. The random bytes make the same message scramble differently each time. Out: 0; the too-long error when the
   data leaves less than 3 bytes of room; or the random-byte maker's error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Takes the standard filling off an RSA block checked as a signature (type 1): the block must begin with the bytes 0
   and 1, go on with bytes of 255 (0xFF), and reach a 0 byte; what follows is the signed value. Out: 0, with where the
   signed value starts and its length; or the wrong-data error for wrong filling.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
