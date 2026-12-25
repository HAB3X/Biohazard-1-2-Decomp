// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014AAA0.gcc.c */
/* CRI ADX stream decoder (ADXSJD): the header bytes, and saving the decoder's state.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014AAA0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

/* Gives the start of the sound's header, as an ADX decoder kept it. Runs as the ADX player starts a sound and reads its
   header (adxt_stat_decinfo).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014AAA0.gcc.c func_0014AC20 (the same bytes as this function, under the donor's name)
char *ADXSJD_GetSpsdInfo(AdxSjdObj *sjd) {
    return sjd->hdr;
}

/* Saves the state of an ADX decoder's unpacker, so it can be put back later (ADXSJD_RestoreSnapshot). Runs when looping
   music reaches the place its loop starts (adxt_trap_entry_lps), so the ADX player can come back to that state each
   time the music goes round.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014AAA0.gcc.c func_0014AC28 (the same bytes as this function, under the donor's name)
void ADXSJD_TakeSnapshot(AdxSjdObj *sjd) {
    ADXB_TakeSnapshot(sjd->adxb);
}

/* Does nothing and answers 0: an empty stand-in of ADXKEY, a part of CRI's sound library. Nothing in the game calls it.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014AAA0.gcc.c func_0012D7A8 (DW4 src/cri/adxenc.c ADXKEY_NopFunc, the same bytes)
int ADXKEY_NopFunc(void) {
    return 0;
}
