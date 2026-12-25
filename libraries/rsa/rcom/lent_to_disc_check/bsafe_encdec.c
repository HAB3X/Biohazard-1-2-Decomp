// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_encdec.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_encdec.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_encdec.c
/*
 * B_EncryptInit/Update/Final and B_DecryptInit/Update/Final.
 */
#include "rcom/bsafe.h"


/* Starts scrambling: checks the algorithm record and the key, then starts. The DNAS check scrambles what it sends to
   Sony's server this way. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bsafe_encdec.c
int B_EncryptInit(BsafeAlgorithmObj *obj, BsafeKeyObj *key, void *chooser, BsafeAlgorithmObj *surrender)
{
    int status = AlgorithmWrapCheck(obj);
    if (status != 0)
        return status;
    status = KeyWrapCheck(key);
    if (status != 0)
        return status;
    return B_AlgorithmEncryptInit(obj, key, chooser, surrender);
}

/* Scrambles more data: checks the records, then passes the data on. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_EncryptUpdate(BsafeAlgorithmObj *obj, void *output, unsigned int *outLen, unsigned int maxOutLen,
                     void *input, unsigned int inputLen, BsafeAlgorithmObj *randomAlg, void *surrender)
{
    int status = AlgorithmWrapCheck(obj);
    if (status != 0)
        return status;
    status = RandomAlgorithmCheck(randomAlg);
    if (status != 0)
        return status;
    return B_AlgorithmEncryptUpdate(obj, output, outLen, maxOutLen, input, inputLen, randomAlg, surrender);
}

/* Finishes scrambling: checks the records, then writes the last output. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_EncryptFinal(BsafeAlgorithmObj *obj, void *output, unsigned int *outLen, unsigned int maxOutLen,
                    BsafeAlgorithmObj *randomAlg, void *surrender)
{
    int status = AlgorithmWrapCheck(obj);
    if (status != 0)
        return status;
    status = RandomAlgorithmCheck(randomAlg);
    if (status != 0)
        return status;
    return B_AlgorithmEncryptFinal(obj, output, outLen, maxOutLen, randomAlg, surrender);
}

/* Starts unscrambling: checks the algorithm record and the key, then starts. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_DecryptInit(BsafeAlgorithmObj *obj, BsafeKeyObj *key, void *chooser, BsafeAlgorithmObj *surrender)
{
    int status = AlgorithmWrapCheck(obj);
    if (status != 0)
        return status;
    status = KeyWrapCheck(key);
    if (status != 0)
        return status;
    return B_AlgorithmDecryptInit(obj, key, chooser, surrender);
}

/* Unscrambles more data: checks the records, then passes the data on. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_DecryptUpdate(BsafeAlgorithmObj *obj, void *output, unsigned int *outLen, unsigned int maxOutLen,
                     void *input, unsigned int inputLen, BsafeAlgorithmObj *randomAlg, void *surrender)
{
    int status = AlgorithmWrapCheck(obj);
    if (status != 0)
        return status;
    status = RandomAlgorithmCheck(randomAlg);
    if (status != 0)
        return status;
    return B_AlgorithmDecryptUpdate(obj, output, outLen, maxOutLen, input, inputLen, randomAlg, surrender);
}

/* Finishes unscrambling: checks the records, then writes the last output. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int B_DecryptFinal(BsafeAlgorithmObj *obj, void *output, unsigned int *outLen, unsigned int maxOutLen,
                    BsafeAlgorithmObj *randomAlg, void *surrender)
{
    int status = AlgorithmWrapCheck(obj);
    if (status != 0)
        return status;
    status = RandomAlgorithmCheck(randomAlg);
    if (status != 0)
        return status;
    return B_AlgorithmDecryptFinal(obj, output, outLen, maxOutLen, randomAlg, surrender);
}
