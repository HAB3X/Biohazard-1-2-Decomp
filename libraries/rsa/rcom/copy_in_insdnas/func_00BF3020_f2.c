// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BF3020_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: the game's own copy of RSA's B_EncryptUpdate (bsafe_encdec.c has the
   library's). The DNAS check (Sony's disc and network check, run before File 2 goes online) uses the library to
   scramble, unscramble and check its data; the player sees only the check's progress. File 2's copy of netdnas's
   code; the matching C came from Pro Evolution Soccer 6's decomp (the // src: tag). Words such as algorithm record
   are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* Scrambles more data: checks the algorithm record and the optional random-number maker (none is allowed; one that
   is given must be a real record), then passes the data on to the record's scrambler. Out: 0, or an error. Runs
   during the DNAS check, whenever it scrambles data (the DES one-call scramblers reach it through func_006D4058).
   Probably RSA's B_EncryptUpdate: netdnas's copy has that name, and the same C builds these bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BF3020.c func_00BF3020
s32 func_006C2AE0(BsafeAlgorithmObj *obj, u8 *output, u32 *outLen, u32 maxOutLen, const u8 *input, u32 inputLen,
                  BsafeAlgorithmObj *randomAlg, void *surrender) {
    s32 status = AlgorithmWrapCheck(obj);

    if (status == 0) {
        status = RandomAlgorithmCheck(randomAlg);
        if (status) {
            return status;
        }
        return B_AlgorithmEncryptUpdate(obj, output, outLen, maxOutLen, input, inputLen, randomAlg, surrender);
    }
    return status;
}
