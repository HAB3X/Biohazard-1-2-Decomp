// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_encdec.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the outside steps of
   scrambling and unscrambling: start, feed data, finish. Each checks the records it is given, then passes on to the
   algorithm record's own step. The DNAS check (Sony's disc and network check, run before File 2 goes online) uses
   this library to scramble, unscramble and check its data; the player sees only the check's progress. Names are
   RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator). Words such as
   algorithm record and key record are explained in libraries/README.md. The values: the chooser is the list of
   versions (implementations) of each algorithm the caller allows; the random record is an optional random-number
   maker, used by scramblers that add random filling; the cancel check is a function long sums call now and then, so
   a caller can stop them.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_encdec.c
#include "rcom/bsafe.h"

/* Starts scrambling: checks the algorithm record and the key record, then starts the algorithm with the key, picking
   its version from the chooser. Out: 0, or an error. Runs during the DNAS check, before it scrambles a message.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Scrambles more data: checks the algorithm record and the optional random record, then passes the data on. Out: 0,
   or an error.
   Not built into the game: INSDNAS's own copy is func_006C2AE0, in func_00BF3020_f2.c.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Finishes scrambling: checks the algorithm record and the optional random record, then writes the last output. Out:
   0, or an error. Runs during the DNAS check, when a scrambled message ends.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Starts unscrambling: checks the algorithm record and the key record, then starts the algorithm with the key,
   picking its version from the chooser. Out: 0, or an error. Runs during the DNAS check, before it unscrambles a
   message.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Unscrambles more data: checks the algorithm record and the optional random record, then passes the data on. Out:
   0, or an error.
   Not built into the game: INSDNAS's own copy is func_006C2D08, in func_00BF3020_1_f2.c.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Finishes unscrambling: checks the algorithm record and the optional random record, then writes the last output.
   Out: 0, or an error. Runs during the DNAS check, when an unscrambled message ends.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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
