// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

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
    signed char cinf_flg;        
    char pad751;
    void *cinf;                  
    int cinf_len;                
};

int adxsje_output_header(AdxEnc *e, SfdSj *out);

void pflt_calc_coef(PredictFilt *f, int id, int arg);

int adxsje_output_header(AdxEnc *e, SfdSj *sj);

// src: DW4 src/cri/adxenc.c adxsje_encode_prep
void adxsje_encode_prep(AdxEnc *e)  {
    SfdSjChunk ck;
    SfdSj *out;
    int i;
    int n;

    out = e->sjo;
    for (i = 0; i < e->nch; i++) {
        e->sji[i]->vtbl->getChunk(e->sji[i], 1, 2, &ck);
        if (ck.len == 0) {
            break;
        }
        e->idly0[i] = e->idly1[i] = *(short *)ck.data;
        e->sji[i]->vtbl->ungetChunk(e->sji[i], 1, &ck);
    }
    if (i < e->nch) {
        return;
    }
    for (i = 0; i < e->nch; i++) {
        e->preblk_d0[i] = e->idly0[i];
        e->preblk_d1[i] = e->idly1[i];
    }
    n = adxsje_output_header(e, out);
    if (n == 0) {
        return;
    }
    e->total_encdtlen += n;
    for (i = 0; i < e->nch; i++) {
        pflt_calc_coef(e->pflt[i], e->cof, e->sfreq);
    }
    e->stat = 2;
}
