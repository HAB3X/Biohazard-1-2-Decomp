// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_ai_pkcs_rsapub.c */
/* NETDNAS.BIN and NETHTTP.BIN: the descriptor of RSA scrambling with a public key and the standard filling (PKCS #1),
   from RSA's scrambling library (BSAFE). RSA is a public-key scrambler: the public key, which anyone may hold,
   scrambles data for the key's owner or checks the owner's signature. A descriptor is a fixed table that names one kind
   of scrambling job (or one kind of setting) and holds the routines that store its settings and build it; a caller
   picks a scrambler by giving an algorithm record (the record of one job) a descriptor and its settings, which are
   stored in the record's store of settings.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_pkcs_rsapub.c
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/ah.h"

extern B_AlgorithmInfoTypeVTable bsafe_ai_pkcs_rsapub_V_TABLE;
extern B_AlgorithmInfoType AIT_PKCS_RSAPublic;

/* Gives the descriptor for RSA scrambling with a public key and the standard filling. Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AI_PKCS_RSAPublic(void **info)
{
    *info = &AIT_PKCS_RSAPublic;
    return 0;
}

/* Builds the RSA public-key scrambler record when a job starts, without looking at stored settings (this descriptor has
   none), and sets the record's start value to 241, which is handed to the implementation when it starts (what it
   selects is not shown here). Out: the new record, or 0 when memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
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
