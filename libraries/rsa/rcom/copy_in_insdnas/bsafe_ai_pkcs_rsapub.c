// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_ai_pkcs_rsapub.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the descriptor for RSA
   scrambling with a public key and the standard filling (PKCS #1: the message is padded with set bytes up to the
   key's size before the sum). The DNAS check (Sony's disc and network check, run before File 2 goes online) uses
   this library to scramble, unscramble and check its data; the player sees only the check's progress. Names are
   RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator). Words such as
   descriptor, RSA and public key are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_pkcs_rsapub.c
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/ah.h"

/* Hands back the descriptor for "RSA scrambling with a public key and the standard filling". A caller hands a
   descriptor and its settings to an algorithm record to pick an algorithm. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int AI_PKCS_RSAPublic(void **info)
{
    *info = &AIT_PKCS_RSAPublic;
    return 0;
}

/* Builds the RSA public-key scrambler at once: unlike other descriptors it reads no stored settings first. It sets
   the scrambler's start number to 241 (0xF1), which AlgaChoiceChoose later hands to the Init step of the version it
   picks; RSA's code gives no reason for the number. Out: the scrambler's record, or 0 when memory runs out. Runs
   during the DNAS check, when an RSA scrambler is set up.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void *AIT_PKCS_RSAPublicNewHandler(void *unused, BsafeAlgorithmObj *algorithm)
{
    AH_RSAEncryption *obj = AH_RSAEncrypPublicConstructor(0, &algorithm->extError);
    if (obj == 0)
        return 0;
    obj->base.initArg = 241;
    return obj;
}
