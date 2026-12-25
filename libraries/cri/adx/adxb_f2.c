// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxb_f2.c */
/* CRI ADX decoder: starting the library.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c.
   Words used here: the decoder (unpacker) turns packed sound data back into sound values.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define ADXB_Init initialize_ADXB_decoder_pools_and_clear_sixteen_decoder_objects_candidate
#define ADXPD_Init initialize_sixteen_ADX_predictor_context_pool_candidate
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/skg.h"

extern AdxbObj adxb_obj[16];

/* Starts the unpackers: the expanding workers, the key maker, and all 16 unpacker records cleared.
   The source tag below names ADXB_Finish, whose code has the same shape: the two differ only in which parts they
   call (the Init parts here, the Finish parts there).
   ADXSJD_Init calls it when the sound library starts (ADXT_Init, at start-up).
   Name: from Digimon World 4's decomp (CRI's own name); File 2's symbol list still keeps a placeholder for it.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_Finish (the same bytes as this function, under the donor's name)
void ADXB_Init(void) {
    ADXPD_Init();
    SKG_Init();
    memset(adxb_obj, 0, sizeof(adxb_obj));
}
