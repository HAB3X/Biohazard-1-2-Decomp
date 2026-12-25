// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adx_bsc_f2.c */
/* CRI ADX: single values read from the handles of the decoder, the file streams and the output.
   From fzero-gx-decomp (CC0): src/dol/adx/adx_bsc.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a sound value (a sample) is one
   measurement of the sound wave (tens of thousands make a second); a channel is one track of a sound, such as the left
   or the right; a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the decoder (unpacker) turns packed sound data back into sound values.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

typedef struct Ps2Rna {
    char pad0[0x28];
    int sfreq;      /* 0x28 */
} Ps2Rna;

/* Gives the pipe a file reader puts its data into (a pipe is CRI's holder for data on its way from one part to
   another).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_bsc.c fn_80045414 (the same bytes as this function, under the donor's name)
SfdSj *ADXSTM_GetSj(AdxStmObj *stm) {
    return stm->sj;
}

/* Gives a sound decoder's current position in the sound. It can be set, and it moves on as sound is unpacked.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_bsc.c fn_800454D4 (the same bytes as this function, under the donor's name)
int ADXSJD_GetDecPos(AdxSjdObj *sjd) {
    return sjd->decpos;
}

/* Gives how many bytes of packed data a sound decoder has unpacked so far.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_bsc.c fn_800454DC (the same bytes as this function, under the donor's name)
int ADXSJD_GetDecDtLen(AdxSjdObj *sjd) {
    return sjd->total_decdtlen;
}

/* Gives a sound output's sampling rate (sound values a second).
   No function in File 2 calls it by name, so the game never runs it.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_bsc.c fn_800454FC (the same bytes as this function, under the donor's name)
int func_0013EDA0(Ps2Rna *rna) {
    return rna->sfreq;
}

/* Gives how many sound values of one channel a block holds.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_bsc.c fn_80045514 (the same bytes as this function, under the donor's name)
int ADXB_GetBlkSmpl(AdxbObj *adxb) {
    return adxb->blknsmpl;
}

/* Gives the sound's sampling rate: how many sound values a second.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_bsc.c fn_80045594 (the same bytes as this function, under the donor's name)
int ADXB_GetSfreq(AdxbObj *adxb) {
    return adxb->sfreq;
}
