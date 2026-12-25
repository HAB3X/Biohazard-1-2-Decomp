// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* FILE 2 ONLY | libraries > cri > adx > adx_sjd_3_f2.c */
/* CRI ADX stream decoder: its input, and what the data is like.
   From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_sjd.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   channel is one track of a sound, such as the left or the right; a pipe is CRI's queue of data (SJ) between two parts
   of the library, with two lanes: free room (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the decoder (unpacker) turns
   packed sound data back into sound values; AHX and AC-3 are two other ways of packing sound (AHX mostly for speech,
   AC-3 for surround sound).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define ADXB_SetAhxInSj notify_optional_AHX_plugin_of_outer_input_stream_replacement
#include "cri/adx_bahx.h"
#include "cri/adx_bsc.h"

/* Sets the pipe a sound decoder takes its packed data from (a pipe is CRI's holder for data on its way from one part
   to another), and tells the AHX and AC-3 parts about it too. adxt_start_sj runs it when a sound player starts.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c ADXSJD_SetInSj
void ADXSJD_SetInSj(ADXSJD sjd, SJ sj) {
    sjd->sji = sj;
    ADXB_SetAhxInSj(sjd->adxb, sj);
    ADXB_SetAc3InSj(sjd->adxb, sj);
}

/* Gives the sampling rate (sound values a second) of the sound a decoder is working on. The game asks it for a
   sound's time and rate (ADXT_GetTime, ADXT_GetSfreq), and a sound player when its sound starts.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c ADXSJD_GetSfreq
Sint32 ADXSJD_GetSfreq(ADXSJD sjd) {
    return ADXB_GetSfreq(sjd->adxb);
}

/* Gives how many sound values of one channel a block of the decoder's sound holds.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c ADXSJD_GetBlkSmpl
Sint32 ADXSJD_GetBlkSmpl(ADXSJD sjd) {
    return ADXB_GetBlkSmpl(sjd->adxb);
}
