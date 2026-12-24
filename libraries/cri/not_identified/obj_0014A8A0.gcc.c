// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014A8A0.gcc.c */
/* CRI ADX stream decoder (ADXSJD): the trap length, the format and the sampling rate.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014A8A0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

/* Stores a byte count that an ADX sound decoder keeps for its "reached this point" function.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014A8A0.gcc.c func_0014A958 (the same bytes as this function, under the donor's name)
void ADXSJD_SetTrapDtLen(AdxSjdObj *sjd, int len) {
    sjd->dtrpdtlen = len;
}

/* Gives the byte count an ADX sound decoder keeps for its "reached this point" function.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014A8A0.gcc.c func_0014A960 (the same bytes as this function, under the donor's name)
int ADXSJD_GetTrapDtLen(AdxSjdObj *sjd) {
    return sjd->dtrpdtlen;
}

/* Gives the format of the sound an ADX decoder is working on.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014A8A0.gcc.c func_0014A998 (the same bytes as this function, under the donor's name)
int ADXSJD_GetFormat(AdxSjdObj *sjd) {
    return ADXB_GetFormat(sjd->adxb);
}

/* Gives the sampling rate of the sound an ADX decoder is working on.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014A8A0.gcc.c func_0014A9B0 (the same bytes as this function, under the donor's name)
int ADXSJD_GetSfreq(AdxSjdObj *sjd) {
    return ADXB_GetSfreq(sjd->adxb);
}
