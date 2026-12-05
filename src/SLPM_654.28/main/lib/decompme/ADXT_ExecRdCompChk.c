// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/yHHqA): yHHqA.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define NULL 0

typedef int s32;

typedef unsigned char Uint8;

typedef char Sint8;

typedef unsigned short Uint16;

typedef signed short Sint16;

typedef unsigned int Uint32;

typedef signed int Sint32;

typedef Sint32 Bool;

typedef char Char8;

typedef struct _UUID {
    Uint32 Data1;
    Uint16 Data2;
    Uint16 Data3;
    Uint8 Data4[8];
} UUID;

typedef struct {
 Sint8 *data;
 Sint32 len;
} SJCK;

typedef struct {
 struct _sj_vtbl *vtbl;
} SJ_OBJ;

typedef SJ_OBJ *SJ;

typedef struct _sj_vtbl {
 void (*QueryInterface)();
 void (*AddRef)();
 void (*Release)();
 void (*Destroy)(SJ sj);
 UUID *(*GetUuid)(SJ sj);
 void (*Reset)(SJ sj);
 void (*GetChunk)(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck);
 void (*UngetChunk)(SJ sj, Sint32 id, SJCK *ck);
 void (*PutChunk)(SJ sj, Sint32 id, SJCK *ck);
 Sint32 (*GetNumData)(SJ sj, Sint32 id);
 Sint32 (*IsGetChunk)(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte);
 void (*EntryErrFunc)(SJ sj,
     void (*func)(void *obj, Sint32 ecode), void *obj);
} SJ_IF;

typedef void *ADXSTM;

typedef void *ADXSJD;

typedef void *ADXRNA;

typedef struct _adx_talk {
            Sint8 used;
            Sint8 stat;
            Sint8 pmode;
            Sint8 maxnch;
            ADXSJD sjd;
            ADXSTM stm;
            ADXRNA rna;
            SJ sjf;
            SJ sji;
            SJ sjo[(2)];
            Sint8 *ibuf;
            Sint32 ibuflen;
            Sint32 ibufxlen;
            Sint16 *obuf;
            Sint32 obufsize;
            Sint32 obufdist;
            Sint32 svrfreq;
            Sint16 maxsct;
            Sint16 minsct;
            Sint16 outvol;
            Sint16 outpan[(2)];
            Sint16 unk46;
            Sint32 maxdecsmpl;
            Sint32 lpcnt;
            Sint32 lp_skiplen;
            Sint32 trp;
            Sint32 wpos;
            Sint32 mofst;
            Sint16 ercode;
            Sint32 edecpos;
            Sint16 edeccnt;
            Sint16 eshrtcnt;
            Sint8 lpflg;
            Sint8 autorcvr;
            Sint8 fltmode;
            Sint8 execflag;
            Sint8 pstwait_flag;
            Sint8 pstready_flag;
            Sint8 pause_flag;
            void *amp;
            SJ ampsji[(2)];
            SJ ampsjo[(2)];
            Sint32 time_ofst;
            Sint32 lesct;
            Sint32 trpnsmpl;
            void *lsc;
            Sint8 lnkflg;
            Sint8 rsv;
            Sint16 rsv2;
            Uint32 tvofst;
            Uint32 svcnt;
            Uint32 decofst;
            Sint32 flush_nsmpl;
            Sint8 unkAC;
            Sint8 padAD[1];
               Char8* unkB0;
               Sint32 padB4;
               Sint32 padB8;
               Sint32 padBC;
               Sint32 padC0;
} ADX_TALK;

typedef ADX_TALK *ADXT;

Sint32 ADXT_GetStat(ADXT adxt);

void ADXT_EntryErrFunc(void (*func)(void *obj, Sint8 *msg), void *obj);

void ADXM_SetCbUsrVsync(Bool (*func)(void *obj), void *obj);

void ADXM_SetCbUsrIdle(Bool (*func)(void *obj), void *obj);

extern ;

void ADXSJD_TermSupply(void*);

s32 ADXSTM_GetStat(void*);

// src: DECOMPME yHHqA.c ADXT_ExecRdCompChk
void ADXT_ExecRdCompChk(ADXT adxt)  {
    Sint8 pmode;

    if ((adxt->stm == NULL) || (ADXT_GetStat(adxt) == 0)) {
        return;
    }

    pmode = adxt->pmode;

    switch (pmode) {
    case 0:
    case 1:
        if (ADXSTM_GetStat(adxt->stm) == 3) {
            ADXSJD_TermSupply(adxt->sjd);
        }
        
        break;
        
    case 2:
        ADXSJD_TermSupply(adxt->sjd);
        break;

    case 3:
    case 4:
    default:
        // Do nothing
        break;
    }
}
