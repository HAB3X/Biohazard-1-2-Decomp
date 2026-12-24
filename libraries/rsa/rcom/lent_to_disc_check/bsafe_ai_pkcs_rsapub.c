// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_pkcs_rsapub.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_pkcs_rsapub.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_pkcs_rsapub.c
/*
 * The algorithm info type PKCS_RSAPublic (AI_PKCS_RSAPublic, AIT_PKCS_RSAPublicNewHandler).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/ah.h"

extern B_AlgorithmInfoTypeVTable bsafe_ai_pkcs_rsapub_V_TABLE;
extern B_AlgorithmInfoType AIT_PKCS_RSAPublic;

/* Hands back the descriptor for "RSA scrambling with a public key and the standard filling". (An algorithm is chosen
   in this library by passing one of these descriptors, with its settings, to an algorithm record.) Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_PKCS_RSAPublic(void **info)
{
    *info = &AIT_PKCS_RSAPublic;
    return 0;
}

/* Builds the RSA public-key scrambler directly.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *AIT_PKCS_RSAPublicNewHandler(void *unused, BsafeAlgorithmObj *algorithm)
{
    AH_RSAEncryption *obj = AH_RSAEncrypPublicConstructor(0, &algorithm->extError);
    if (obj == 0)
        return 0;
    obj->base.initArg = 241;
    return obj;
}
