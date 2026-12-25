// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxac3_f2.c */
/* CRI ADX decoder: the input of AC-3 data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxac3.c.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the decoder (unpacker) turns packed sound data back into sound values;
   AHX and AC-3 are two other ways of packing sound (AHX mostly for speech, AC-3 for surround sound).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define adxb_ac3_setinsjfn ac3setsjifunc
#include "cri/adxb_ob.h" /* Outbreak's layout */

extern void (*adxb_ac3_setinsjfn)(void *ac3, SfdSj *sj);

/* Tells an unpacker's AC-3 part which pipe its packed data comes from (a pipe is CRI's holder for data on its way from
   one part to another), when it has such a part: unkBC, the unpacker's handle on its AC-3 part, is not empty.
   ADXSJD_SetInSj runs it when a sound player starts.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxac3.c ADXB_Ac3TermSupply (the same bytes as this function, under the donor's name)
void ADXB_SetAc3InSj(AdxbObj *adxb, SfdSj *sj) {
    if (adxb->ac3 != 0) {
        adxb_ac3_setinsjfn(adxb->ac3, sj);
    }
}
