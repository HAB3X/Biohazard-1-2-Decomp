// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxsjd_scan2.c */
/* CRI ADX stream decoder (ADXSJD): starting the library, the channels and the output bits.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxsjd.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   channel is one track of a sound, such as the left or the right; the decoder (unpacker) turns packed sound data back
   into sound values.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define adxsjd_objs adxsjd_obj
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

extern AdxSjdObj adxsjd_objs[ADXSJD_MAX_OBJ];

/* Starts the sound decoders: the unpackers underneath, and all decoder records cleared.
   ADXT_Init calls it when the sound library starts, at start-up.
   Name: from Digimon World 4's decomp (CRI's own name).
   How the games differ: File 2 also has its own copy in adxsjd_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_Init
void ADXSJD_Init(void) {
    ADXB_Init();
    memset(adxsjd_objs, 0, sizeof(adxsjd_objs));
}

/* Gives how many channels a decoder's sound has.
   The sound player asks it while it starts and plays a sound (ADXT_GetNumChan, adxt_stat_decinfo, adxt_stat_playing and
   others).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetNumChan
int ADXSJD_GetNumChan(AdxSjdObj *sjd) {
    return ADXB_GetNumChan(sjd->adxb);
}

/* Gives how many bits each unpacked sound value has.
   ADXT_GetTime and adxt_stat_decinfo ask it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetOutBps
int ADXSJD_GetOutBps(AdxSjdObj *sjd) {
    return ADXB_GetOutBps(sjd->adxb);
}
