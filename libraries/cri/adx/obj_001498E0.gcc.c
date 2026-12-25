// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > obj_001498E0.gcc.c */
/* CRI ADX stream decoder (ADXSJD): its state, its stream joints and its sample limit.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001498E0.gcc.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a sound value (a sample) is one
   measurement of the sound wave (tens of thousands make a second); a channel is one track of a sound, such as the left
   or the right; a header is the short description at the front of a sound file (its rate, channels, loop points and so
   on); a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room (SJ_LIN_FREE) and
   waiting data (SJ_LIN_DATA); the decoder (unpacker) turns packed sound data back into sound values; AHX and AC-3 are
   two other ways of packing sound (AHX mostly for speech, AC-3 for surround sound).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

/* Gives a sound decoder's state (the decoder is the part that unpacks the sound): stopped, reading the header (the
   short description at the front of a sound file), unpacking or finished. The sound server checks it while a sound
   starts and plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001498E0.gcc.c func_00149940 (the same bytes as this function, under the donor's name)
char ADXSJD_GetStat(AdxSjdObj *sjd) {
    return sjd->stat;
}

/* Sets the pipe (CRI's queue that passes data from one part to the next) a sound decoder takes its packed data from, in
   its AHX part (CRI's packed format for speech) and its AC-3 part (Dolby surround sound) too. adxt_start_sj calls it
   when a sound player starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001498E0.gcc.c func_00149948 (the same bytes as this function, under the donor's name)
void ADXSJD_SetInSj(AdxSjdObj *sjd, SfdSj *sji) {
    sjd->sji = sji;
    ADXB_SetAhxInSj(sjd->adxb, sji);
    ADXB_SetAc3InSj(sjd->adxb, sji);
}

/* Sets the pipe that receives one channel's unpacked sound. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001498E0.gcc.c func_00149988 (the same bytes as this function, under the donor's name)
void ADXSJD_SetOutSj(AdxSjdObj *sjd, int ch, SfdSj *sjo) {
    sjd->sjo[ch] = sjo;
}

/* Sets the most sound values (samples) a decoder unpacks in one pass of the sound server, in its AHX and AC-3 parts
   too. The sound server sets it when a sound starts and when a loop starts again.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001498E0.gcc.c func_00149998 (the same bytes as this function, under the donor's name)
void ADXSJD_SetMaxDecSmpl(AdxSjdObj *sjd, int nsmpl) {
    sjd->maxdecsmpl = nsmpl;
    ADXB_SetAhxDecSmpl(sjd->adxb, nsmpl);
    ADXB_SetAc3DecSmpl(sjd->adxb, nsmpl);
}
