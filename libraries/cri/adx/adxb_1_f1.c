// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxb_1_f1.c */
/* CRI ADX decoder: ending the library.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c.
   Words used here: the decoder (unpacker) turns packed sound data back into sound values.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/adxb.h"
#include "cri/string_2.h"
#include "cri/skg.h"

extern AdxbObj adxb_obj[16];

/* Shuts the unpackers down: the expanding workers, the key maker, and all 16 unpacker records.
   No code in File 1 calls it.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_Finish
void ADXB_Finish(void) {
    ADXPD_Finish();
    SKG_Finish();
    memset(adxb_obj, 0, sizeof(adxb_obj));
}
