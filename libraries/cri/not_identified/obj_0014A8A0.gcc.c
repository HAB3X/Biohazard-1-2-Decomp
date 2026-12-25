// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014A8A0.gcc.c */
/* CRI ADX stream decoder (ADXSJD), the part that turns packed ADX sound into playable sound: four small getters and
   setters. The decoder has a "trap": it counts the sound values it makes, and when the count reaches a set number it
   calls a set function. The ADX player uses this to loop music: at the loop's end the trap sends decoding back to the
   loop's start (adxtsvr.c). Alongside the count it keeps how many bytes of packed data it used since the trap was set.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014A8A0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

/* Sets the trap's byte count: how many bytes of packed data count as already used since the trap was set. The ADX
   player sets it to the loop start's place in the data when music loops back, and to 0 when a new sound is linked on.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014A8A0.gcc.c func_0014A958 (the same bytes as this function, under the donor's name)
void ADXSJD_SetTrapDtLen(AdxSjdObj *sjd, int len) {
    sjd->dtrpdtlen = len;
}

/* Gives the trap's byte count: the bytes of packed data used since the trap was set (see the file top).
   Nothing in the game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014A8A0.gcc.c func_0014A960 (the same bytes as this function, under the donor's name)
int ADXSJD_GetTrapDtLen(AdxSjdObj *sjd) {
    return sjd->dtrpdtlen;
}

/* Gives the kind of packed sound an ADX decoder is working on (the format number in the sound's header; what each
   number stands for is not known yet), from its unpacker (ADXB). Runs as the ADX player starts a sound and reads its
   header (adxt_stat_decinfo).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014A8A0.gcc.c func_0014A998 (the same bytes as this function, under the donor's name)
int ADXSJD_GetFormat(AdxSjdObj *sjd) {
    return ADXB_GetFormat(sjd->adxb);
}

/* Gives the sampling rate of the sound an ADX decoder is working on: how many sound values make one second (for
   example 44,100). The ADX player uses it to turn a count of sound values into a play time (ADXT_GetTime).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014A8A0.gcc.c func_0014A9B0 (the same bytes as this function, under the donor's name)
int ADXSJD_GetSfreq(AdxSjdObj *sjd) {
    return ADXB_GetSfreq(sjd->adxb);
}
