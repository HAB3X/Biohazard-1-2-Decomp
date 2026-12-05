// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxenc.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/skg.h"

typedef struct IirFilt {
    signed char used;   /* 0x00 */
    char rsv1;          /* 0x01 */
    short rsv2;         /* 0x02 */
    short k0;           /* 0x04 */
    short k1;           /* 0x06 */
    short d0;           /* 0x08 */
    short d1;           /* 0x0a */
} IirFilt;

typedef struct PredictFilt {
    char used;                  /* 0x00 */
    char rsv1;                  /* 0x01 */
    short rsv2;                 /* 0x02 */
    short k0;                   /* 0x04 */
    short k1;                   /* 0x06 */
    short d0;                   /* 0x08 */
    short d1;                   /* 0x0a */
    short d0_0;                 /* 0x0c */
    short d1_0;                 /* 0x0e */
    short d0_1;                 /* 0x10 */
    short d1_1;                 /* 0x12 */
    int nsmpl;                  /* 0x14 */
    short rsig[32];             /* 0x18 */
    signed char rsig_q[32];     /* 0x58 */
    int max;                    /* 0x78 */
    short gain;                 /* 0x7c */
    char pad126[2];
    double dgain;               /* 0x80 */
    IirFilt *iflt;              /* 0x88 */
    char pad140[4];
} PredictFilt;

extern struct AdxEnc {
    signed char used;            
    signed char stat;            
    signed char maxnch;          
    signed char endflag;         
    SfdSj *sji[2];               
    SfdSj *sjo;                  
    SfdSjChunk cki[2];           
    SfdSjChunk cko;              
    int total_encsmpl;           
    int total_encdtlen;          
    int encpos;                  
    int maxencsmpl;              
    int org_nsmpl;               
    int total_nsmpl;             
    int strm_nsmpl;              
    int nsmpl_blk;               
    int hdinfo_size;             
    int code;                    
    int blklen;                  
    int bps;                     
    int nch;                     
    int sfreq;                   
    int encd_nsmpl;              
    int cof;                     
    int ins_nsmpl;               
    int nloop;                   
    int lp_spos;                 
    int lp_sofst;                
    int lp_epos;                 
    int lp_eofst;                
    PredictFilt *pflt[2];        
    short preblk_d0[2];          
    short preblk_d1[2];          
    short osig[2][32];           
    short rsig[2][32];           
    short rsig_g[2][32];         
    short rsig_q[2][32];         
    short gain[2];               
    char pad660[4];
    double dgain[2];             
    int sdata[2][4];             
    short idly0[2];              
    short idly1[2];              
    unsigned short key;          
    unsigned short km;           
    unsigned short ka;           
    signed char ainf_flg;        
    char dataid[16];             
    char pad743;
    short outvol;                
    short outpan[2];             
     
};

extern AdxEnc adxsje_obj[8];

int ADXKEY_Finish(void);

PredictFilt *pflt_create(int nsmpl);

// src: DW4 src/cri/adxenc.c ADXSJE_Finish
void ADXSJE_Finish(void)  {
    ADXKEY_Finish();
    memset(adxsje_obj, 0, sizeof(adxsje_obj));
}

/* Takes a free encoder for nch input streams and one output stream, with the defaults: 4-bit ADX at 44100 Hz
 * in 18-byte blocks, a cutoff of 500 and no loop. */
// src: DW4 src/cri/adxenc.c ADXSJE_Create
AdxEnc *ADXSJE_Create(int nch, SfdSj **in, SfdSj *out)  {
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

void ADXSJE_ExecHndl(AdxEnc *e);

// src: DW4 src/cri/adxenc.c ADXSJE_ExecServer
void ADXSJE_ExecServer(void)  {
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
