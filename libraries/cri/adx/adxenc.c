// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc.c */
/* CRI ADX encoder (ADXSJE): ending the library, taking an encoder and the server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a channel is one track of a sound,
   such as the left or the right; a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes:
   free room (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxdcd.h"
#include "cri/adxenc.h"
#include "cri/string_2.h"

AdxEnc adxsje_obj[8] = {0};

int ADXKEY_Finish(void);
PredictFilt *pflt_create(int nsmpl);

/* Shuts the sound packers down: the key part, and all 8 packer records. (A packer turns plain sound into ADX; the
   game itself has no use for it.)
   ADXT_InsertHdrSfa calls it when it has written a movie sound track's header; that is the packer's only use in the
   game.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c ADXSJE_Finish
void ADXSJE_Finish(void) {
    ADXKEY_Finish();
    memset(adxsje_obj, 0, sizeof(adxsje_obj));
}

/* Makes a sound packer with the usual settings: 4-bit ADX at 44,100 values a second in 18-byte blocks. In: `nch`,
   the channels; `in`, the pipes the plain sound comes from; `out`, the pipe the ADX goes to. Out: the packer, or 0
   when all 8 are in use.
   ADXT_InsertHdrSfa makes one to write a movie sound track's header.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c ADXSJE_Create
AdxEnc *ADXSJE_Create(int nch, SfdSj **in, SfdSj *out) {
    AdxEnc *e;
    int i;
    int j;

    for (i = 0; i < 8; i++) {
        if (adxsje_obj[i].used == 0) {
            break;
        }
    }
    if (i == 8) {
        return 0;
    }
    e = &adxsje_obj[i];
    e->maxnch = nch;
    for (j = 0; j < nch; j++) {
        e->sji[j] = in[j];
    }
    e->sjo = out;
    e->stat = 0;
    e->total_encsmpl = 0;
    e->total_encdtlen = 0;
    e->encpos = 0;
    e->maxencsmpl = 0x7fff0000;
    e->hdinfo_size = ADX_CalcHdrInfoLen(0, 0, 4, 4);
    e->code = 3;
    e->nch = nch;
    e->sfreq = 44100;
    e->bps = 4;
    e->blklen = 18;
    e->nsmpl_blk = (e->blklen - 2) * 8 / e->bps;
    e->encd_nsmpl = 0x7fff0000;
    e->cof = 500;
    e->ins_nsmpl = 0;
    e->nloop = 0;
    e->lp_spos = 0;
    e->lp_sofst = 0;
    e->lp_epos = 0;
    e->lp_eofst = 0;
    e->org_nsmpl = 0;
    e->total_nsmpl = 0;
    e->strm_nsmpl = ((e->encd_nsmpl - 1) / e->nsmpl_blk + 1) * e->nsmpl_blk;
    e->pflt[0] = pflt_create(e->nsmpl_blk);
    e->pflt[1] = pflt_create(e->nsmpl_blk);
    e->idly0[0] = e->idly1[0] = 0;
    e->idly0[1] = e->idly1[1] = 0;
    e->ainf_flg = 0;
    e->outvol = 0;
    e->outpan[0] = -128;
    e->outpan[1] = -128;
    memset(e->dataid, 0, 16);
    e->used = 1;
    return e;
}

/* Does one round of work for every sound packer in use.
   ADXT_InsertHdrSfa runs it until the header is written.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c ADXSJE_ExecServer
void ADXSJE_ExecServer(void) {
    int i;
    AdxEnc *e;

    e = adxsje_obj;
    i = 7;
    do {
        if (e->used == 1) {
            ADXSJE_ExecHndl(e);
        }
        i -= 1;
        e++;
    } while (i >= 0);
}
