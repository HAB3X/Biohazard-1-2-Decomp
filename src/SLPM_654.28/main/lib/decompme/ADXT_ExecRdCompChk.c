// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/yHHqA): yHHqA.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define ADXT_PAN_CENTER (0)
#define SJ_INNER_NUM(bgn,end) ((end) - (bgn) + 1)
#define TARGET_PS2 1
#define TRUE (1)
#define ADXT_WORKSIZE_AHX (12288)
#define ADXT_CH_L (0)
#define ADXT_CH_R (1)
#define SJ_OFF_LSB1(val) ((((Uint32)(val)) >> (1)) << (1))
#define SJ_OFF_LSB2(val) ((((Uint32)(val)) >> (2)) << (2))
#define SJ_OFF_LSB3(val) (((Uint32)(val)) & (0xfffffff8))
#define SJ_OFF_LSB5(val) (((Uint32)(val)) & (0xffffffe0))
#define SJ_OFF_LSB6(val) (((Uint32)(val)) & (0xffffffc0))
#define SJ_OFF_LSB7(val) (((Uint32)(val)) & (0xffffff80))
#define SJ_OFF_LSB8(val) ((((Uint32)(val)) >> (8)) << (8))
#define ADXT_PMODE_AFS (1)
#define ADXT_PREP_RDSCT (25)
#define ADXT_STAT_PREP (2)
#define ADXT_MAX_CDBSCT (75)
#define SJ_OFF_LSB(val,n) ((((Uint32)(val)) >> (n)) << (n))
#define COMMON_H 
#define _TYPEDEF_Sint16 
#define _TYPEDEF_Sint32 
#define SJ_Reset(sj) (*(sj)->vtbl->Reset)(sj)
#define CRI_XPT_H 
#define SJ_LIN_DATA (1)
#define ADXT_CALC_WORK(nch,stmflg,nstm,sfreq) (ADXT_CALC_IBUFSIZE(nch, nstm, sfreq)*(stmflg) + ADXT_CALC_OBUFSIZE(nch) + 64)
#define _TYPEDEF_Float32 
#define CRI_XPTS_H 
#define ADXT_MAX_IDX (0xFFFF)
#define ADXT_STAT_DECEND (4)
#define ADXT_MAX_NCH (2)
#define ADXT_OBUF_DIST (0x2060)
#define _TYPEDEF_Float16 
#define SJ_FORE_BND2(ptr) SJ_BACK_BND2( ((Uint32)(ptr)) + 1)
#define SJ_FORE_BND4(ptr) SJ_BACK_BND4( ((Uint32)(ptr)) + 3)
#define SJ_FORE_BND8(ptr) SJ_BACK_BND8( ((Uint32)(ptr)) + 7)
#define ADXT_CALC_IBUFSIZE0(nch,sfreq) (25000*(nch)*((sfreq)/1000)/44)
#define XPT_TGT_EE 
#define _TYPEDEF_Float64 
#define _TYPEDEF_Sint64 
#define SJ_DEFINED 
#define __STDC_HOSTED__ 0
#define SJCK_LEN_MAX (0x7fffffff)
#define ADXT_FLTMODE_SCSP (1)
#define SJUNI_MODE_JOIN (1)
#define SJ_OFF_LSB16(val) ((((Uint32)(val)) >> (16)) << (16))
#define ADXT_MAX_DATASIZE (0x40000000)
#define _TYPEDEF_Fixed32 
#define _TYPEDEF_Uint16 
#define _TYPEDEF_Uint32 
#define ALIGN_UP(x,a) (((x) + ((a) - 1)) & ~((a) - 1))
#define ADXT_PAN_LEFT (-15)
#define _TYPEDEF_Uint64 
#define SJCK_DEFINED 
#define _ADXT_H_INCLUDED 
#define ADXT_PMODE_MEM (2)
#define ADXT_STAT_ERROR (6)
#define ADXSJD_DEFINED 
#define ADXT_RMODE_REPLAY (2)
#define ADXT_PLY_STM (1)
#define SJ_Destroy(sj) (*(sj)->vtbl->Destroy)(sj)
#define ADXT_MAX_ENTRY_FILES (16)
#define M2CTX 1
#define S32_MAX 0x7FFFFFFF
#define _TYPEDEF_Uint8 
#define ADXT_VER "8.34"
#define SJ_LIN_FREE (0)
#define SJ_UngetChunk(sj,id,ck) (*(sj)->vtbl->UngetChunk)(sj, id, ck)
#define S32_INCREMENT_WRAPAROUND(val) (((val) != S32_MAX) ? ((val) + 1) : 0)
#define ADXT_ERR_OK (0)
#define SJ_VOID_PTR(adr) ((void *)(adr))
#define SJ_ADR_BND32(adr) SJ_FORE_BND32(adr)
#define DECODE_AHX 
#define LO_16_BITS(val) (val & 0xFFFF)
#define OFF (0)
#define SJ_ERR_FATAL (-1)
#define SJ_BACK_BND16(ptr) SJ_VOID_PTR(SJ_OFF_LSB4(ptr))
#define REINTERPRET_AS_U32(_num) (*(u32*)&(_num))
#define ADXT_DEF_SVRFREQ (60)
#define SJ_BACK_BND32(ptr) SJ_VOID_PTR(SJ_OFF_LSB5(ptr))
#define SJ_GetUuid(sj) (*(sj)->vtbl->GetUuid)(sj)
#define SJ_ERR_PRM (-3)
#define ADXT_STAT_PLAYEND (5)
#define ADXT_MIN_BUFDATA (64)
#define ADXT_RMODE_STOP (1)
#define ADXT_STAT_DECINFO (1)
#define _TYPEDEF_Sint8 
#define ADXT_PAN_RIGHT (15)
#define SJ_EntryErrFunc(sj,f,o) (*(sj)->vtbl->EntryErrFunc)(sj, f, o)
#define ADXT_IBUF_XLEN (36)
#define XPT_CCS_LEND 
#define uuid_t UUID
#define ADXT_CALC_OBUFSIZE(nch) ( ADXT_OBUF_DIST*(nch)*sizeof(Sint16))
#define __mips64 1
#define ADXT_STAT_PLAYING (3)
#define SPR 0x70000000
#define _SJ_H_INCLUDED 
#define NULL 0
#define ADXT_OBUF_SIZE (0x2000)
#define ADXSTM_DEFINED 
#define SJ_IsGetChunk(sj,id,nbyte,rbyte) (*(sj)->vtbl->IsGetChunk)(sj, id, nbyte, rbyte)
#define INCLUDE_RODATA(FOLDER,NAME) 
#define HI_16_BITS(val) ((val & 0xFFFF0000) >> 16)
#define ADXT_ERR_SHRTBUF (-1)
#define SJ_FORE_BND16(ptr) SJ_BACK_BND16(((Uint32)(ptr)) + 15)
#define SJ_GetChunk(sj,id,nbyte,ck) (*(sj)->vtbl->GetChunk)(sj, id, nbyte, ck)
#define ADXT_EWAIT_PLY (5)
#define SJ_FORE_BND32(ptr) SJ_BACK_BND32(((Uint32)(ptr)) + 31)
#define ADXT_PLY_MEM (0)
#define ADXT_CALC_IBUFSIZE(nch,nstm,sfreq) ((ADXT_CALC_IBUFSIZE0(nch, sfreq)*((nstm)+1)+2048)/2048*2048+ADXT_IBUF_XLEN)
#define __EE__ 
#define SJ_OFF_LSB4(val) (((Uint32)(val)) & (0xfffffff0))
#define ADXT_EWAIT_NOTPLY (20)
#define ADXT_MAX_SFREQ (48000)
#define FALSE (0)
#define ADXT_STAT_STOP (0)
#define SJ_GetNumData(sj,id) (*(sj)->vtbl->GetNumData)(sj, id)
#define ADXT_MIN_CDBSCT (65)
#define SJUNI_MODE_SEPA (0)
#define BOOL(_expr) ((_expr) ? 1 : 0)
#define SJUNI_CALC_WORK(nck) ((nck)*16)
#define ADXT_MAX_OBJ (16)
#define TYPES_H 
#define ADXT_FLTMODE_CPU (0)
#define _TYPEDEF_Char8 
#define ADXT_PMODE_FNAME (0)
#define ADXT_CalcDataLen(sec,nch,sfreq) ((sec)*(nch)*(sfreq)*18/32 + 256)
#define ADXT_DEF_OUTVOL (0)
#define ADXT_PAN_AUTO (-128)
#define ATTR_ALIGNED(value) 
#define ADXRNA_DEFINED 
#define NG (-1)
#define OK (0)
#define ON (1)
#define ADXT_ERR_SNDBLK (-2)
#define UUID_DEFINED 
#define SJ_PutChunk(sj,id,ck) (*(sj)->vtbl->PutChunk)(sj, id, ck)
#define SJ_IS_INNER(x,bgn,end) ( ((x) >= (bgn)) && ((x) <= (end)) )
#define _LANGUAGE_C 1
#define SJ_GET_ENDPOS(bgn,num) ((bgn) + (num) - 1)
#define SJ_VER "6.10"
#define ADXT_PMODE_SJ (3)
#define SJ_ERR_INTERNAL (-2)
#define ADXT_PMODE_SLFILE (4)
#define _MIPS_SZLONG 32
#define _TYPEDEF_Bool 
#define INCLUDE_ASM(FOLDER,NAME) 
#define ADXT_FMT_ADX (1)
#define SJ_SIZ_BND32(siz) ((siz) + 32)
#define SJ_BACK_BND2(ptr) SJ_VOID_PTR(SJ_OFF_LSB1(ptr))
#define ADXT_RMODE_NOACT (0)
#define SJ_BACK_BND4(ptr) SJ_VOID_PTR(SJ_OFF_LSB2(ptr))
#define SJ_BACK_BND8(ptr) SJ_VOID_PTR(SJ_OFF_LSB3(ptr))
#define ADXT_FMT_AHX (2)
typedef char int8_t;
typedef short int16_t;
typedef int int32_t;
typedef long long int64_t;
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef unsigned long u_long;
typedef unsigned int size_t;
typedef char s8;
typedef short s16;
typedef int s32;
typedef long long s64;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 intptr_t;
typedef u32 uintptr_t;
typedef s32 ptrdiff_t;
typedef s32 strlen_t;
typedef s32 ssize_t;
typedef unsigned char Uint8;
typedef char Sint8;
typedef unsigned short Uint16;
typedef signed short Sint16;
typedef unsigned int Uint32;
typedef signed int Sint32;
typedef unsigned long Uint64;
typedef signed long Sint64;
typedef signed short Float16;
typedef float Float32;
typedef double Float64;
typedef signed long Fixed32;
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
typedef SJ_IF *SJIF;
void SJ_SplitChunk(SJCK *ck, Sint32 nbyte, SJCK *ck1, SJCK *ck2);
void SJ_MakeTag(SJCK *ck, char *tag);
void SJ_GetTagContent(Sint8 *tag, SJCK *cko);
Sint8 *SJ_SearchTag(SJCK *cki, Char8 *kw, Char8 *endkw, SJCK *cko);
void SJRBF_Init(void);
void SJRBF_Finish(void);
SJ SJRBF_Create(Sint8 *buf, Sint32 bsize, Sint32 xsize);
void SJMEM_Init(void);
void SJMEM_Finish(void);
SJ SJMEM_Create(Sint8 *data, Sint32 bsize);
void SJUNI_Init(void);
void SJUNI_Finish(void);
SJ SJUNI_Create(Sint32 mode, Sint8 *work, Sint32 wksize);
Sint32 SJUNI_GetNumChunk(SJ sj, Sint32 id);
Sint32 SJUNI_GetNumChainPool(SJ sj);
void SJCRS_Lock(void);
void SJCRS_Unlock(void);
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
typedef struct _adxt_idx {
 Uint16 nidx;
 Uint16 top;
} ADXT_IDX;
typedef struct {
 int prio_lock;
 int prio_safe;
 int prio_vsync;
 int prio_main;
 int prio_mwidle;
} ADXM_TPRM;
typedef struct {
 int prio_lock;
 int prio_safe;
 int prio_usrvsync;
 int prio_vsync;
 int prio_main;
 int prio_mwidle;
 int prio_usridle;
} ADXM_TPRM_EX;
typedef struct {
 Sint32 fmt;
 Sint32 sfreq;
 Sint32 nch;
 Sint32 bps;
 Sint32 nsmpl;
 Sint32 lptype;
 Sint32 lpstart;
 Sint32 lpend;
} ADXHINFO;
void ADXT_Init(void);
void ADXT_Finish(void);
void ADXT_DestroyAll(void);
void ADXT_CloseAllHandles(void);
ADXT ADXT_Create(Sint32 maxnch, void *work, Sint32 worksize);
void ADXT_Destroy(ADXT adxt);
void ADXT_StartAfs(ADXT adxt, Sint32 patid, Sint32 fid);
void ADXT_StartFname(ADXT adxt, Char8 *fname);
void ADXT_StartSj(ADXT adxt, SJ sj);
void ADXT_StartMem(ADXT adxt, void *adxdat);
void ADXT_StartMem2(ADXT adxt, void *adxdat, Sint32 datlen);
void ADXT_StartMemIdx(ADXT adxt, void *acx, Sint32 no);
void ADXT_Stop(ADXT adxt);
Sint32 ADXT_GetStat(ADXT adxt);
void ADXT_GetTime(ADXT adxt, Sint32 *ncount, Sint32 *tscale);
Sint32 ADXT_GetTimeReal(ADXT adxt);
Sint32 ADXT_GetNumSmpl(ADXT adxt);
Sint32 ADXT_GetSfreq(ADXT adxt);
Sint32 ADXT_GetNumChan(ADXT adxt);
Sint32 ADXT_GetHdrLen(ADXT adxt);
Sint32 ADXT_GetFmtBps(ADXT adxt);
void ADXT_SetOutPan(ADXT adxt, Sint32 ch, Sint32 pan);
Sint32 ADXT_GetOutPan(ADXT adxt, Sint32 ch);
void ADXT_SetOutVol(ADXT adxt, Sint32 vol);
Sint32 ADXT_GetOutVol(ADXT adxt);
void ADXT_SetSvrFreq(ADXT adxt, Sint32 freq);
void ADXT_SetReloadTime(ADXT adxt, float time, Sint32 nch, Sint32 sfreq);
void ADXT_SetReloadSct(ADXT adxt, Sint32 minsct);
Sint32 ADXT_GetNumSctIbuf(ADXT adxt);
Sint32 ADXT_GetNumSmplObuf(ADXT adxt, Sint32 chno);
float ADXT_GetIbufRemainTime(ADXT adxt);
Sint32 ADXT_IsIbufSafety(ADXT adxt);
void ADXT_SetAutoRcvr(ADXT adxt, Sint32 rmode);
Sint32 ADXT_IsCompleted(ADXT adxt);
void ADXT_ExecHndl(ADXT adxt);
void ADXT_ExecServer(void);
void ADXT_ExecFsSvr(void);
Sint32 ADXT_IsActiveFsSvr(void);
Sint32 ADXT_GetErrCode(ADXT adxt);
void ADXT_ClearErrCode(ADXT adxt);
Sint32 ADXT_GetLpCnt(ADXT adxt);
void ADXT_SetLpFlg(ADXT adxt, Sint32 flg);
SJ ADXT_GetInputSj(ADXT adxt);
void ADXT_SetWaitPlayStart(ADXT adxt, Sint32 flg);
Sint32 ADXT_IsReadyPlayStart(ADXT adxt);
void ADXT_Pause(ADXT adxt, Sint32 sw);
Sint32 ADXT_GetStatPause(ADXT adxt);
void ADXT_SetDrctLvl(ADXT adxt, Sint32 drctlvl);
Sint32 ADXT_GetDrctLvl(ADXT adxt);
void ADXT_SetFx(ADXT adxt, Sint32 fxch, Sint32 fxlvl);
void ADXT_GetFx(ADXT adxt, Sint32 *fxch, Sint32 *fxlvl);
void ADXT_SetFilter(ADXT adxt, Sint32 coff, Sint32 q);
void ADXT_GetFilter(ADXT adxt, Sint32 *coff, Sint32 *q);
void ADXT_SetTranspose(ADXT adxt, Sint32 transps, Sint32 detune);
void ADXT_GetTranspose(ADXT adxt, Sint32 *transps, Sint32 *detune);
void ADXT_EntryErrFunc(void (*func)(void *obj, Sint8 *msg), void *obj);
Sint32 ADXT_DiscardSmpl(ADXT adxt, Sint32 nsmpl);
void ADXT_SetNumRetry(Sint32 num);
void ADXT_GetHdrInfo(Sint8 *buf, Sint32 bsize, ADXHINFO *hinfo);
Sint32 ADXT_GetStatRead(ADXT adxt);
void ADXT_EntryFltFunc(ADXT adxt,
  void (*f)(void *obj, Sint32 ch, void *data, Sint32 dtlen), void *obj);
Sint32 ADXT_GetDecNumSmpl(ADXT adxt);
void ADXT_EntryFname(ADXT adxt, Char8 *fname);
void ADXT_EntryAfs(ADXT adxt, Sint32 patid, Sint32 fid);
void ADXT_StartSeamless(ADXT adxt);
void ADXT_SetSeamlessLp(ADXT adxt, Sint32 flg);
void ADXT_StartFnameLp(ADXT adxt, Char8 *fname);
void ADXT_ReleaseSeamless(ADXT adxt);
Sint32 ADXT_GetNumFiles(ADXT adxt);
void ADXT_SetLnkSw(ADXT adxt, Sint32 sw);
Sint32 ADXT_GetLnkSw(ADXT adxt);
void ADXT_ResetEntry(ADXT adxt);
Sint32 ADXT_CalcAmpWork(Sint32 maxnch);
void ADXT_SetAmpWork(ADXT adxt, void *work, Sint32 wksize);
Sint32 ADXT_GetAmplitude(ADXT adxt, Sint32 ch);
Sint32 ADXT_GetAmplitude2(ADXT adxt, Sint32 ch, Sint32 msec, Sint32 *msec2);
void ADXT_InsertHdrSfa(ADXT adxt, Sint32 nch, Sint32 sfreq, Sint32 nsmpl);
void ADXT_SetTimeOfst(ADXT adxt, Sint32 ofst);
void ADXT_VsyncProc(void);
void ADXT_SetTimeMode(Sint32 mode);
Sint32 ADXT_IsHeader(Sint8 *adr, Sint32 siz, Sint32 *hdrsiz);
Sint32 ADXT_IsEndcode(Sint8 *adr, Sint32 siz, Sint32 *endsiz);
Sint32 ADXT_InsertSilence(ADXT adxt, Sint32 nch, Sint32 nsmpl);
void ADXT_SetOutputMono(Sint32 flag);
void ADXT_AttachAhx(ADXT adxt, void *work, Sint32 worksize);
void ADXT_DetachAhx(ADXT adxt);
void ADXT_SetKeyString(ADXT adxt, Char8 *str);
void ADXT_SetDefKeyString(Char8 *str);
void ADXT_SetKeyString(ADXT adxt, Char8 *str);
void ADXT_SetDefKeyString(Char8 *str);
void ADXM_SetupThrd(ADXM_TPRM *tprm);
void ADXM_ShutdownThrd(void);
void ADXM_SetupThrdEx(ADXM_TPRM_EX *tprm);
void ADXM_ShutdownThrdEx(void);
void ADXM_SetCbUsrVsync(Bool (*func)(void *obj), void *obj);
void ADXM_SetCbUsrIdle(Bool (*func)(void *obj), void *obj);
void ADXM_GotoUsrIdleBdr(void);
Sint32 ADXM_ExecSvrUsrVsync(void);
Sint32 ADXM_ExecSvrUsrIdle(void);
void ADXM_SetCbErr(void (*fn)(void *obj, Char8 *emsg), void *obj);
void ADXM_SetCbSleepMwIdle(void (*fn)(void *), void *obj);
Bool ADXM_IsSetupThrd(void);
void ADXM_Lock(void);
void ADXM_Unlock(void);
Sint32 ADXM_GetLockLevel(void);
void ADXM_WaitVsync(void);
Sint32 ADXM_ExecVint(Sint32 arg);
Sint32 ADXM_ExecMain(void);
Sint32 ADXM_ExecSvrVsync(void);
Sint32 ADXM_ExecSvrMain(void);
Sint32 ADXM_ExecSvrMwIdle(void);
Sint32 ADXM_ExecSvrAll(void);
extern ;
void ADXSJD_TermSupply(void*);
s32 ADXSTM_GetStat(void*);

// src: DECOMPME yHHqA.c ADXT_ExecRdCompChk
void ADXT_ExecRdCompChk(ADXT adxt) {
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
