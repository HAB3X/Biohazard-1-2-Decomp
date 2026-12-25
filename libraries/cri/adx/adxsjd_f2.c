// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxsjd_f2.c */
/* CRI ADX stream decoder: starting the library.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxsjd.c.
   Words used here: the decoder (unpacker) turns packed sound data back into sound values.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define ADXB_Init initialize_ADXB_decoder_pools_and_clear_sixteen_decoder_objects_candidate
#define adxsjd_objs adxsjd_obj
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

extern AdxSjdObj adxsjd_objs[ADXSJD_MAX_OBJ];

/* Starts the sound decoders: the unpackers underneath, and all decoder records cleared.
   ADXT_Init calls it when the sound library starts, at start-up.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_Init
void ADXSJD_Init(void) {
    ADXB_Init();
    memset(adxsjd_objs, 0, sizeof(adxsjd_objs));
}
