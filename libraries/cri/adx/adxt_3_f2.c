// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxt_3_f2.c */
/* CRI ADX player: playing from memory or a stream joint, and silence.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a sound value (a sample) is one
   measurement of the sound wave (tens of thousands make a second); a channel is one track of a sound, such as the left
   or the right; a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define E02080810_ADXT_StartMemIdx_parameter_error D_0021D2E0
#define E02080812_ADXT_StartSj_parameter_error D_0021CB78
#define E8101207_can_t_create_sj_ADXT_StartMemIdx D_0021D310
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */
#include "cri/cri_adxt.h"
#include "cri/string_2.h"
#include "cri/adxcrs.h"
#include "cri/adxerrs.h"
#define ADXT_MEM_SIZE 0x40000000 /* an in-memory stream of unknown length */
#define BSWAP32(x) ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | ((x) << 24))

extern char E02080812_ADXT_StartSj_parameter_error[];
extern char E02080810_ADXT_StartMemIdx_parameter_error[];
extern char E8101207_can_t_create_sj_ADXT_StartMemIdx[];

/* Starts a sound player on sound data that arrives through a pipe (CRI's queue that passes data from one part to the
   next) the caller supplies. The movie player's sound part (SFADXT_Create) uses it for a movie's sound track. A missing
   player or pipe is reported as an error.
   Name: from Digimon World 4's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_StartSj
void ADXT_StartSj(AdxtObj *adxt, SfdSj *sj) {
    if (adxt == 0 || sj == 0) {
        ADXERR_CallErrFunc1(E02080812_ADXT_StartSj_parameter_error);
        return;
    }
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    adxt_start_sj(adxt, sj);
    adxt->pmode = ADXT_PMODE_SJ;
    adxt->lnkflg = 1;
    ADXCRS_Unlock();
}

/* Puts silent ADX blocks into a sound player's input, to fill a gap in a movie's sound. An ADX block is 18 bytes for 32
   sound values (samples) of one channel; all zeros is silence. The input is a ring: its free room may run to the end of
   the store and go on again at the start, so the room comes in up to two pieces and the work is done in two goes. In:
   `adxt`, the sound player; `nch`, how many channels (1 mono, 2 stereo); `nsmpl`, how many sound values of silence.
   Out: how many sound values of silence went in. The movie player's sound part calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_InsertSilence
int ADXT_InsertSilence(AdxtObj *adxt, int nch, int nsmpl) {
    SfdSj *sj;
    SfdSjChunk ck;
    SfdSjChunk rest;
    int flen;
    int total;
    int done;
    int n;
    int nblk;

    sj = adxt->sji;
    if (sj == 0) {
        return 0;
    }
    nblk = nsmpl / 32;
    flen = nch * 18;
    total = nblk * flen;
    done = 0;
    sj->vtbl->getChunk(sj, SJ_LIN_FREE, total, &ck);
    n = ck.len / flen * flen;
    memset(ck.data, 0, n);
    SJ_SplitChunk(&ck, n, &ck, &rest);
    sj->vtbl->putChunk(sj, SJ_LIN_DATA, &ck);
    sj->vtbl->ungetChunk(sj, SJ_LIN_FREE, &rest);
    done += n;
    sj->vtbl->getChunk(sj, SJ_LIN_FREE, total - done, &ck);
    n = ck.len / flen * flen;
    memset(ck.data, 0, n);
    SJ_SplitChunk(&ck, n, &ck, &rest);
    sj->vtbl->putChunk(sj, SJ_LIN_DATA, &ck);
    sj->vtbl->ungetChunk(sj, SJ_LIN_FREE, &rest);
    done += n;
    return done / flen * 32;
}

/* Starts playing one sound out of a bundle of sounds held in memory (an "ACX" file, which begins with a table of where
   each sound starts). In: `adxt`, the sound player; `acx`, the bundle; `no`, the sound's number. No code in File 2
   calls it.
   Name: from Digimon World 4's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_StartMemIdx
void ADXT_StartMemIdx(AdxtObj *adxt, AcxHeader *acx, int no) {
    SfdSj *sj;

    if (adxt == 0 || acx == 0 || no < 0) {
        ADXERR_CallErrFunc1(E02080810_ADXT_StartMemIdx_parameter_error);
        return;
    }
    ADXT_Stop(adxt);
    if (no >= BSWAP32(acx->count) || no < 0) {
        return;
    }
    ADXCRS_Lock();
    sj = SJMEM_Create((char *)acx + BSWAP32((acx->ent + no)->ofst), ADXT_MEM_SIZE);
    if (sj == 0) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc1(E8101207_can_t_create_sj_ADXT_StartMemIdx);
        return;
    }
    adxt_start_sj(adxt, sj);
    adxt->pmode = ADXT_PMODE_MEM;
    adxt->lnkflg = 0;
    ADXCRS_Unlock();
}
