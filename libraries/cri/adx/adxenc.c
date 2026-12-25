// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc.c */
/* CRI ADX encoder (ADXSJE): ending the library, taking an encoder and the server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a channel is one track of a sound,
   such as the left or the right; a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes:
   free room (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxdcd.h"
#include "cri/adxenc.h"
#include "cri/string_2.h"

typedef struct PredictFilt PredictFilt;

/* An encoder, as far as Outbreak's goes (DW4's has three more members for a comment block). */
struct AdxEnc {
    signed char used;       /* 0x00 */
    signed char stat;       /* 0x01 */
    signed char maxnch;     /* 0x02 */
    signed char endflag;    /* 0x03 */
    SfdSj *sji[2];          /* 0x04 */
    SfdSj *sjo;             /* 0x0C */
    SfdSjChunk cki[2];      /* 0x10 */
    SfdSjChunk cko;         /* 0x20 */
    int total_encsmpl;      /* 0x28 */
    int total_encdtlen;     /* 0x2C */
    int encpos;             /* 0x30 */
    int maxencsmpl;         /* 0x34 */
    int org_nsmpl;          /* 0x38 */
    int total_nsmpl;        /* 0x3C */
    int strm_nsmpl;         /* 0x40 */
    int nsmpl_blk;          /* 0x44 */
    int hdinfo_size;        /* 0x48 */
    int code;               /* 0x4C */
    int blklen;             /* 0x50 */
    int bps;                /* 0x54 */
    int nch;                /* 0x58 */
    int sfreq;              /* 0x5C */
    int encd_nsmpl;         /* 0x60 */
    int cof;                /* 0x64 */
    int ins_nsmpl;          /* 0x68 */
    int nloop;              /* 0x6C */
    int lp_spos;            /* 0x70 */
    int lp_sofst;           /* 0x74 */
    int lp_epos;            /* 0x78 */
    int lp_eofst;           /* 0x7C */
    PredictFilt *pflt[2];   /* 0x80 */
    short preblk_d0[2];     /* 0x88 */
    short preblk_d1[2];     /* 0x8C */
    short osig[2][32];      /* 0x90 */
    short rsig[2][32];      /* 0x110 */
    short rsig_g[2][32];    /* 0x190 */
    short rsig_q[2][32];    /* 0x210 */
    short gain[2];          /* 0x290 */
    char pad294[4];
    double dgain[2];        /* 0x298 */
    int sdata[2][4];        /* 0x2A8 */
    short idly0[2];         /* 0x2C8 */
    short idly1[2];         /* 0x2CC */
    unsigned short key;     /* 0x2D0 */
    unsigned short km;      /* 0x2D2 */
    unsigned short ka;      /* 0x2D4 */
    signed char ainf_flg;   /* 0x2D6 */
    char dataid[16];        /* 0x2D7 */
    char pad2E7;
    short outvol;           /* 0x2E8 */
    short outpan[2];        /* 0x2EA */
}; /* size 0x2F0 */

AdxEnc adxsje_obj[8] = {0};

int ADXKEY_Finish(void);
PredictFilt *pflt_create(int nsmpl);

/* Shuts the sound packers down: the key part, and all 8 packer records. (A packer turns plain sound into ADX; the
   game itself has no use for it.)
   ADXT_InsertHdrSfa calls it when it has written a movie sound track's header; that is the packer's only use in the
   game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adxenc_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c ADXSJE_Finish
void ADXSJE_Finish(void) {
    ADXKEY_Finish();
    memset(adxsje_obj, 0, sizeof(adxsje_obj));
}

/* Makes a sound packer with the usual settings: 4-bit ADX at 44,100 values a second in 18-byte blocks. In: `nch`,
   the channels; `in`, the pipes the plain sound comes from; `out`, the pipe the ADX goes to. Out: the packer, or 0
   when all 8 are in use.
   ADXT_InsertHdrSfa makes one to write a movie sound track's header.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adxenc_f2.c.
   Games: Both games.
   Versions: Japanese. */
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
