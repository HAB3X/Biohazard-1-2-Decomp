// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define ADXKEY_Finish func_0012D7A0
#define ADXKEY_Init func_0012D780
#define ADXSJE_ExecHndl func_0012FCB8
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

extern int adxkey_init_cnt;
extern void (*adxkey_err_func)(void *obj, const char *msg);
extern void *adxkey_err_obj;
extern int AdxGainDataMax;
extern char *cri_str;
extern AdxEnc adxsje_obj[8];
extern IirFilt adxsje_iirflt_obj[16];
extern PredictFilt adxsje_prdflt_obj[16];
extern const char CRI_MW[];
extern const char text_ADXENC_DLL_Ver_1_09_Oct_6_2004[];

int abs(int value);
int adxsje_calc_rsig(AdxEnc *e, int ch);
void adxsje_set_rsig(AdxEnc *e, int ch);
int adxsje_output_header(AdxEnc *e, SfdSj *out);

int ADXKEY_NopFunc(void);

int ADXKEY_EntryErrFunc(void (*func)(void *obj, const char *msg), void *obj);

int ADXKEY_CallErrFunc(const char *msg);

int ADXKEY_Init(void);

int ADXKEY_Finish(void);

int ADXKEY_GenerateKey(const char *str, int len, unsigned short *k0, unsigned short *k1, unsigned short *k2);

int ADXKEY_GetDefKey(unsigned short *k0, unsigned short *k1, unsigned short *k2);

int ADXKEY_GetNextKey(unsigned short *x, unsigned short *mul, unsigned short *add);

int ADXSJE_GetVersion(void);

const char *ADXSJE_GetVerStr(void);

int adxsje_nsmpl_to_ofst(int count, int base, int bits);

void ADXSJE_CalcLpInfo(int nch, int len, int len2, int *hdrlen, int *pad, int *size, int *size2);

int ADXSJE_GetInfo(unsigned char *data, int size, int *out_c, int *out_e, int *out_f, int *out_g);

int adxsje_write68(void *src, int size, int n, SfdSj *sj);

void iirflt_init(void);

IirFilt *iirflt_create(void);

void iirflt_destroy(IirFilt *entry);

void iirflt_set_coef(IirFilt *p, short k0, short k1);

void iirflt_set_delay(IirFilt *p, short h0, short h1);

void iirflt_get_delay(IirFilt *p, unsigned short *h0, unsigned short *h1);

short iirflt_put_sig(IirFilt *state, short input);

PredictFilt *pflt_create(int nsmpl);

void pflt_destroy(PredictFilt *entry);

void pflt_set_coef(PredictFilt *f, short k0, short k1);

void pflt_calc_coef(PredictFilt *f, int id, int arg);

void pflt_set_delay(PredictFilt *f, short h0, short h1);

void pflt_put_sig(PredictFilt *f, int i, short input);

void pflt_calc_gain(PredictFilt *f);

short pflt_get_rsig(PredictFilt *f, int i);

int pflt_get_rsig_q(PredictFilt *f, int i);

void pflt_set_rsig_q(PredictFilt *f, int i, signed char v);


// src: DW4 src/cri/adxenc.c adxsje_get_pcm_data
int adxsje_get_pcm_data(AdxEnc *x, int pos, int n, short **bufs) {
    SfdSjChunk ck;
    int i;
    int cnt;
    SfdSj **sj;

    sj = x->sji;
    cnt = 0;
    for (i = 0; i < x->nch; i++) {
        cnt = sj[i]->vtbl->getNumData(sj[i], 1) / sizeof(short);
        if (cnt < n) {
            return 0;
        }
    }
    for (i = 0; i < x->nch; i++) {
        for (cnt = 0; cnt < n;) {
            sj[i]->vtbl->getChunk(sj[i], 1, n * 2, &ck);
            memcpy(&bufs[i][cnt], ck.data, ck.len);
            cnt += (short)(ck.len / sizeof(short));
            sj[i]->vtbl->putChunk(sj[i], 0, &ck);
        }
    }
    return cnt;
}

int adxsje_calc_rsig(AdxEnc *e, int ch);

void adxsje_set_rsig(AdxEnc *e, int ch);


// src: DW4 src/cri/adxenc.c adxsje_encode_blk
int adxsje_encode_blk(AdxEnc *e) {
    short *bufs[2];
    unsigned short h0;
    unsigned short h1;
    int n;
    int i;
    int ch;
    PredictFilt *f;
    IirFilt *pred;

    bufs[0] = e->osig[0];
    bufs[1] = e->osig[1];
    n = e->total_nsmpl - e->encpos;
    if (e->nsmpl_blk < n) {
        n = e->nsmpl_blk;
    }
    if (adxsje_get_pcm_data(e, e->encpos, n, bufs) == 0) {
        return 0;
    }
    if (n < e->nsmpl_blk) {
        for (i = 0; i < e->nch; i++) {
            if (bufs[i] != 0) {
                memset(bufs[i] + n, 0, (e->nsmpl_blk - n) * 2);
            }
        }
    }
    e->encpos += e->nsmpl_blk;
    for (ch = 0; ch < e->nch; ch++) {
        adxsje_calc_rsig(e, ch);
        f = e->pflt[ch];
        pred = f->iflt;
        e->gain[ch] = f->gain;
        e->dgain[ch] = f->dgain;
        iirflt_get_delay(pred, &h0, &h1);
        e->preblk_d0[ch] = h0;
        e->preblk_d1[ch] = h1;
        adxsje_set_rsig(e, ch);
    }
    return e->nsmpl_blk;
}

int adxsje_output_sdata(AdxEnc *e);

int adxsje_encode_data(AdxEnc *e);

int adxsje_write_end_code(AdxEnc *e);

#define ADXSJE_PUT(p, size, n)                                    \
    if (adxsje_write68((p), (size), (n), sj) != (n)) {            \
        goto err;                                                 \
    }                                                             \
    len += (size) * (n)

int adxsje_output_header(AdxEnc *e, SfdSj *sj);


// src: DW4 src/cri/adxenc.c ADXSJE_Init
void ADXSJE_Init(void) {
    ADXKEY_Init();
    memset(adxsje_obj, 0, sizeof(adxsje_obj));
}


// src: DW4 src/cri/adxenc.c ADXSJE_Finish
void ADXSJE_Finish(void) {
    ADXKEY_Finish();
    memset(adxsje_obj, 0, sizeof(adxsje_obj));
}

AdxEnc *ADXSJE_Create(int nch, SfdSj **in, SfdSj *out);

void ADXSJE_Destroy(AdxEnc *e);

void ADXSJE_Start(AdxEnc *x);

int ADXSJE_GetStat(AdxEnc *e);

void ADXSJE_Stop(AdxEnc *e);

void ADXSJE_SetSfreq(AdxEnc *e, int v);

void ADXSJE_SetHdInfoSize(AdxEnc *e, int v);

void ADXSJE_SetNumChan(AdxEnc *e, int v);

void ADXSJE_SetOutBps(AdxEnc *e, int v);

void ADXSJE_SetBlkSmpl(AdxEnc *e, int blklen);

void ADXSJE_SetBlkLen(AdxEnc *e, int v);

void ADXSJE_SetTotalNumSmpl(AdxEnc *e, int v);

void ADXSJE_SetCof(AdxEnc *e, int v);

void ADXSJE_SetNumLoop(AdxEnc *e, int v);

void ADXSJE_SetLpInsNsmpl(AdxEnc *e, int v);

void ADXSJE_SetLpStartPos(AdxEnc *e, int v);

void ADXSJE_SetLpStartOfst(AdxEnc *e, int v);

void ADXSJE_SetLpEndPos(AdxEnc *e, int v);

void ADXSJE_SetLpEndOfst(AdxEnc *e, int v);

void ADXSJE_SetAinfOutputVol(AdxEnc *e, int v);

void ADXSJE_SetAinfOutputPan(AdxEnc *e, int i, int v);

void ADXSJE_SetAinfDataId(AdxEnc *e, const char *name);

void ADXSJE_ClearAinf(AdxEnc *e);

void ADXSJE_SetCommonInf(AdxEnc *e, void *cinf, int len);

void ADXSJE_SetConfigSfa(AdxEnc *e, int nch, int sfreq, int nsmpl);

void ADXSJE_SetExtString(AdxEnc *e, const char *text);

int ADXSJE_GetEncDtLen(AdxEnc *e);

int ADXSJE_GetEncNumSmpl(AdxEnc *e);

void ADXSJE_SetEncPos(AdxEnc *e, int v);

int ADXSJE_GetEncPos(AdxEnc *e);

void ADXSJE_SetInSj(AdxEnc *e, unsigned int i, SfdSj *sj);

void ADXSJE_SetOutSj(AdxEnc *e, SfdSj *sj);

void adxsje_encode_prep(AdxEnc *e);

void adxsje_encode_exec(AdxEnc *e);

void ADXSJE_ExecHndl(AdxEnc *e);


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
