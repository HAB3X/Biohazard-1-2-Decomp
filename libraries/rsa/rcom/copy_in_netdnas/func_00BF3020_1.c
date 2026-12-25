// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BF3020_1.c */
/* netdnas: unscrambles more data in an unscrambling job. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Unscrambles the next stretch of data. First checks that the algorithm record and the random-byte maker given (when
   there is one) are real records of the library, by their check marks; then passes the data to the job. An algorithm
   record is the record of one scrambling job (which scrambler, its key, how far it has got). Out: 0 when it worked,
   else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BF3020.c func_00BF3020
s32 B_DecryptUpdate(BsafeAlgorithmObj *obj, u8 *output, u32 *outLen, u32 maxOutLen, const u8 *input, u32 inputLen,
                    BsafeAlgorithmObj *randomAlg, void *surrender) {
    s32 status = AlgorithmWrapCheck(obj);

    if (status == 0) {
        status = RandomAlgorithmCheck(randomAlg);
        if (status) {
            return status;
        }
        return B_AlgorithmDecryptUpdate(obj, output, outLen, maxOutLen, input, inputLen, randomAlg, surrender);
    }
    return status;
}
