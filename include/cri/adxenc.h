/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md. */
/* CRI ADXSJE: the ADX encoder, which encodes PCM from one input SJ per channel into ADX in an output SJ;
 * CRI's adxenc.c. */
#ifndef DW4_CRI_ADXENC_H
#define DW4_CRI_ADXENC_H

#include "cri/sj.h"

#ifdef __cplusplus
extern "C" {
#endif

/* One of the packer's smoothing filters. */
typedef struct IirFilt {
    signed char used;   /* 0x00 */
    char rsv1;          /* 0x01 */
    short rsv2;         /* 0x02 */
    short k0;           /* 0x04 */
    short k1;           /* 0x06 */
    short d0;           /* 0x08 */
    short d1;           /* 0x0a */
} IirFilt;

/* The packer's predictor for one channel. */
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

typedef struct AdxEnc AdxEnc;
/* A packer, as far as Outbreak's goes (DW4's has three more members for a comment block). */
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

int ADXSJE_GetVersion(void);
const char *ADXSJE_GetVerStr(void);
void ADXSJE_Init(void);
void ADXSJE_Finish(void);
AdxEnc *ADXSJE_Create(int nch, SfdSj **in, SfdSj *out);
void ADXSJE_Destroy(AdxEnc *enc);
void ADXSJE_Start(AdxEnc *enc);
int ADXSJE_GetStat(AdxEnc *enc);
void ADXSJE_Stop(AdxEnc *enc);
void ADXSJE_SetSfreq(AdxEnc *enc, int sfreq);
void ADXSJE_SetHdInfoSize(AdxEnc *enc, int size);
void ADXSJE_SetNumChan(AdxEnc *enc, int nch);
void ADXSJE_SetOutBps(AdxEnc *enc, int bps);
void ADXSJE_SetBlkSmpl(AdxEnc *enc, int nsmpl);
void ADXSJE_SetBlkLen(AdxEnc *enc, int len);
void ADXSJE_SetTotalNumSmpl(AdxEnc *enc, int nsmpl);
void ADXSJE_SetCof(AdxEnc *enc, int cof);
void ADXSJE_SetNumLoop(AdxEnc *enc, int nloop);
void ADXSJE_SetLpInsNsmpl(AdxEnc *enc, int nsmpl);
void ADXSJE_SetLpStartPos(AdxEnc *enc, int pos);
void ADXSJE_SetLpStartOfst(AdxEnc *enc, int ofst);
void ADXSJE_SetLpEndPos(AdxEnc *enc, int pos);
void ADXSJE_SetLpEndOfst(AdxEnc *enc, int ofst);
void ADXSJE_SetConfigSfa(AdxEnc *enc, int nch, int sfreq, int nsmpl);
int ADXSJE_GetEncDtLen(AdxEnc *enc);
int ADXSJE_GetEncNumSmpl(AdxEnc *enc);
void ADXSJE_SetEncPos(AdxEnc *enc, int pos);
int ADXSJE_GetEncPos(AdxEnc *enc);
void ADXSJE_SetInSj(AdxEnc *enc, unsigned int ch, SfdSj *sj);
void ADXSJE_SetOutSj(AdxEnc *enc, SfdSj *sj);
void ADXSJE_ExecHndl(AdxEnc *enc);
void ADXSJE_ExecServer(void);

#ifdef __cplusplus
}
#endif

#endif
