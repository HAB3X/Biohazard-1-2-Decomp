// cc: ee-gcc2.96 -O2 -G0 -g3
/* From a matched decomp.me scratch (decomp.me/scratch/IeX9K): IeX9K.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define NULL ((void *)0)
typedef enum bool {
    false,
    true,
} bool;
typedef signed char    s8;
typedef signed short   s16;
typedef signed int     s32;
typedef signed long    s64;
typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;
typedef unsigned long  u64;
typedef float  f32;
typedef double f64;
typedef volatile s8   vs8;
typedef volatile s16  vs16;
typedef volatile s32  vs32;
typedef volatile s64  vs64;
typedef volatile u8   vu8;
typedef volatile u16  vu16;
typedef volatile u32  vu32;
typedef volatile u64  vu64;
typedef volatile float  vf32;
typedef volatile double vf64;

#define FALSE	(0)
#define TRUE	(1)
#define OFF		(0)
#define ON
#define OK		(0)
#define NG		(-1)

typedef unsigned char Uint8;
typedef signed char Sint8;
typedef short unsigned int Uint16;
typedef short int Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef long unsigned int Uint64;
typedef long int Sint64;
typedef short int Float16;
typedef float Float32;
typedef double Float64;
typedef long int Fixed32;
typedef Sint32 Bool;
typedef char Char8;

typedef void ADXT;

#define SJ_VOID_PTR(adr)	((void *)(adr))
#define SJ_OFF_LSB(val, n)	((((Uint32)(val)) >> (n)) << (n))
#define SJ_OFF_LSB1(val)	((((Uint32)(val)) >> (1)) << (1))
#define SJ_OFF_LSB2(val)	((((Uint32)(val)) >> (2)) << (2))
#define SJ_OFF_LSB3(val)	(((Uint32)(val)) & (0xfffffff8))
#define SJ_OFF_LSB4(val)	(((Uint32)(val)) & (0xfffffff0))
#define SJ_OFF_LSB5(val)	(((Uint32)(val)) & (0xffffffe0))
#define SJ_OFF_LSB6(val)	(((Uint32)(val)) & (0xffffffc0))
#define SJ_OFF_LSB7(val)	(((Uint32)(val)) & (0xffffff80))
#define SJ_OFF_LSB8(val)	((((Uint32)(val)) >> (8)) << (8))
#define SJ_OFF_LSB16(val)	((((Uint32)(val)) >> (16)) << (16))
#define SJ_BACK_BND2(ptr)	SJ_VOID_PTR(SJ_OFF_LSB1(ptr))
#define SJ_BACK_BND4(ptr)	SJ_VOID_PTR(SJ_OFF_LSB2(ptr))
#define SJ_BACK_BND8(ptr)	SJ_VOID_PTR(SJ_OFF_LSB3(ptr))
#define SJ_BACK_BND16(ptr)	SJ_VOID_PTR(SJ_OFF_LSB4(ptr))
#define SJ_BACK_BND32(ptr)	SJ_VOID_PTR(SJ_OFF_LSB5(ptr))
#define SJ_FORE_BND2(ptr)	SJ_BACK_BND2( ((Uint32)(ptr)) +  1)
#define SJ_FORE_BND4(ptr)	SJ_BACK_BND4( ((Uint32)(ptr)) +  3)
#define SJ_FORE_BND8(ptr)	SJ_BACK_BND8( ((Uint32)(ptr)) +  7)
#define SJ_FORE_BND16(ptr)	SJ_BACK_BND16(((Uint32)(ptr)) + 15)
#define SJ_FORE_BND32(ptr)	SJ_BACK_BND32(((Uint32)(ptr)) + 31)
#define SJ_SIZ_BND32(siz)	((siz) + 32)
#define	SJ_ADR_BND32(adr)	SJ_FORE_BND32(adr)
#define SJ_GET_ENDPOS(bgn, num)		((bgn) + (num) - 1)
#define SJ_INNER_NUM(bgn, end)		((end) - (bgn) + 1)
#define SJ_IS_INNER(x, bgn, end) ( ((x) >= (bgn)) && ((x) <= (end)) )

#define	SJ_LIN_FREE	(0)
#define	SJ_LIN_DATA	(1)
#define SJ_ERR_FATAL		(-1)
#define SJ_ERR_INTERNAL		(-2)
#define SJ_ERR_PRM			(-3)

#define	SJCK_LEN_MAX		(0x7fffffff)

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
	void (*EntryErrFunc)(SJ sj, void (*func)(void *obj, Sint32 ecode), void *obj);
} SJ_IF;
typedef SJ_IF *SJIF;

#define SJ_Destroy(sj) \
		(*(sj)->vtbl->Destroy)(sj)
#define SJ_Reset(sj) \
		(*(sj)->vtbl->Reset)(sj)
#define SJ_GetChunk(sj, id, nbyte, ck) \
		(*(sj)->vtbl->GetChunk)(sj, id, nbyte, ck)
#define SJ_UngetChunk(sj, id, ck) \
		(*(sj)->vtbl->UngetChunk)(sj, id, ck)
#define SJ_PutChunk(sj, id, ck) \
		(*(sj)->vtbl->PutChunk)(sj, id, ck)
#define SJ_GetNumData(sj, id) \
		(*(sj)->vtbl->GetNumData)(sj, id)
#define SJ_GetUuid(sj) \
		(*(sj)->vtbl->GetUuid)(sj)
#define SJ_EntryErrFunc(sj, f, o) \
		(*(sj)->vtbl->EntryErrFunc)(sj, f, o)
#define SJ_IsGetChunk(sj, id, nbyte, rbyte) \
			(*(sj)->vtbl->IsGetChunk)(sj, id, nbyte, rbyte)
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
#define	SJUNI_MODE_SEPA			(0)
#define	SJUNI_MODE_JOIN			(1)
#define	SJUNI_CALC_WORK(nck)	((nck)*16)
void SJUNI_Init(void);
void SJUNI_Finish(void);
SJ SJUNI_Create(Sint32 mode, Sint8 *work, Sint32 wksize);
Sint32 SJUNI_GetNumChunk(SJ sj, Sint32 id);
Sint32 SJUNI_GetNumChainPool(SJ sj);
void SJCRS_Lock(void);
void SJCRS_Unlock(void);

#define MWSFD_VHZ_59_94		(59.94f)
#define MWSFD_VHZ_50_00		(50.00f)
#define MWSFD_VHZ_60_00		(60.00f)
#define	MWSFD_FTYPE_NON			(0)
#define	MWSFD_FTYPE_SFD			(1)
#define	MWSFD_FTYPE_MPV			(2)
#define MWSFD_FTYPE_VONLYSFD	(3)
#define MWSFD_COMPO_AUTO		(0x00000000)
#define MWSFD_COMPO_OPAQ		(0x00000011)
#define MWSFD_COMPO_ALPHFULL	(0x00000021)
#define	MWSFD_COMPO_ALPHLUMI	(0x00000031)
#define	MWSFD_COMPO_ALPH3		(0x00000041)
#define MWSFD_COMPO_Z			(0x00000101)
#define MWSFD_SYNCMODE_NONE		(0)
#define MWSFD_SYNCMODE_VSYNC	(1)
#define MWSFD_SYNCMODE_AUDIO	(2)
#define	MWSFD_OUTVOL_MAX		(0)
#define	MWSFD_OUTVOL_MIN		(-960)
#define MWSFD_CH_L				(0)
#define MWSFD_CH_R				(1)
#define	MWSFD_PAN_LEFT			(-15)
#define	MWSFD_PAN_CENTER		(0)
#define	MWSFD_PAN_RIGHT			(15)
#define	MWSFD_PAN_AUTO			(-128)
#define MWSFD_DFL_OUTBUFSIZE		(0)
#define MWSFD_FRMPRM_BUF_MAX		(4)
#define	MWD_PLY_FTYPE_NON		MWSFD_FTYPE_NON
#define	MWD_PLY_FTYPE_SFD		MWSFD_FTYPE_SFD
#define	MWD_PLY_FTYPE_MPV		MWSFD_FTYPE_MPV
#define MWD_PLY_COMPO_OPEQ		MWSFD_COMPO_OPAQ
#define MWD_PLY_SYNC_NONE		MWSFD_SYNCMODE_NONE
#define MWD_PLY_SYNC_VSYNC		MWSFD_SYNCMODE_VSYNC
#define MWD_PLY_SYNC_AUDIO		MWSFD_SYNCMODE_AUDIO
#define MWD_CH_L				MWSFD_CH_L
#define MWD_CH_R				MWSFD_CH_R
#define	MWD_PAN_LEFT			MWSFD_PAN_LEFT
#define	MWD_PAN_CENTER			MWSFD_PAN_CENTER
#define	MWD_PAN_RIGHT			MWSFD_PAN_RIGHT
#define	MWD_PAN_AUTO			MWSFD_PAN_AUTO
#define	MWSFD_TIME2SEC(ncount, tscale)		((ncount) / (tscale))
#define	MWSFD_TIME2MSEC(ncount, tscale)	((1000 * (ncount)) / (tscale))
#define	MWD_PLY_TIME2SEC(ncount, tscale)	MWSFD_TIME2SEC((ncount), (tscale))
#define	MWD_PLY_TIME2MSEC(ncount, tscale)	MWSFD_TIME2MSEC((ncount), (tscale))

typedef	enum {
	MWSFD_STAT_STOP			= 0,
	MWSFD_STAT_PREP			= 1,
	MWSFD_STAT_PLAYING		= 2,
	MWSFD_STAT_PLAYEND		= 3,
	MWSFD_STAT_ERROR		= 4,
	MWE_PLY_STAT_STOP		= 0,
	MWE_PLY_STAT_PREP		= 1,
	MWE_PLY_STAT_PLAYING	= 2,
	MWE_PLY_STAT_PLAYEND	= 3,
	MWE_PLY_STAT_ERROR		= 4,
	MWSFD_STAT_END
} MwsfdStat, MWE_PLY_STAT;

typedef enum {
	MWSFD_DEC_SVR_IDLE		= 0,
	MWSFD_DEC_SVR_MAIN		= 1,
	MWSFD_DEC_SVR_END
} MwsfdDecSvr;

typedef enum {
    MWSFD_BUFFMT_DEFAULT		= 0,
    MWSFD_BUFFMT_MB_YCC420		= 1,
    MWSFD_BUFFMT_MB_ARGB8888	= 2,
    MWSFD_BUFFMT_PLN_YCC420		= 3,
    MWE_PLY_BUFFMT_MB_YCC420    = 1,
    MWE_PLY_BUFFMT_MB_ARGB8888  = 2,
    MWE_PLY_BUFFMT_PLN_YCC420   = 3,
    MWSFD_BUFFMT_END
} MwsfdBufFmt, MWE_PLY_BUFFMT;

typedef enum {
    MWSFD_PTYPE_I			= 1,
    MWSFD_PTYPE_P			= 2,
    MWSFD_PTYPE_B			= 3,
    MWSFD_PTYPE_D			= 4,
    MWE_PLY_PTYPE_I			= 1,
    MWE_PLY_PTYPE_P			= 2,
    MWE_PLY_PTYPE_B			= 3,
    MWE_PLY_PTYPE_D			= 4,
    MWSFD_PTYPE_END
} MwsfdPtype, MWE_PLY_PTYPE;

typedef enum {
	MWSFD_FRMSYNC_TIME		= 0,
	MWSFD_FRMSYNC_NONE		= 1,
	MWSFD_FRMSYNC_END
} MwsfdFrmSync;

typedef enum {
	MWSFD_LUMIKEY_BLACK		= 0,
	MWSFD_LUMIKEY_WHITE		= 1,
	MWSFD_LUMIKEY_END
} MwsfdLumiKey;

typedef enum {
	MWSFD_FRMFMT_I_YCC420PLN	= 1,
	MWSFD_FRMFMT_O_ARGB8888		= 101,
	MWSFD_FRMFMT_O_YCC422		= 102,
	MWSFD_FRMFMT_O_Y84C44		= 103,
    MWSFD_FRMFMT_END
} MwsfdFrmFmt;

typedef struct {
	Sint32	ftype;
	Sint32	max_bps;
	Sint32	max_width;
	Sint32	max_height;
	Sint32	nfrm_pool_wk;
	Sint32	max_stm;
	Sint8	*work;
	Sint32	wksize;
	Sint32  compo_mode;
	MwsfdBufFmt		buffmt;
	Sint32	rsv[2];
} MwsfdCrePrm, MWS_PLY_CPRM_SFD;

typedef struct {
	struct MwsfdIf *vtbl;
    Bool is_enabled;
    char _p1[0x4];
    MwsfdCrePrm cprm;
    char _pad[0x4];
    void* sfply; // SFPLY
    char _p2[0x44];
    void* sfx; // SFX
    char _p3[0x20];
    SJ alpha_inf_sj;
    Sint8* alpha_info_buf;
    Sint32 alpha_info_buf_size;
} MW_PLY_OBJ;
typedef MW_PLY_OBJ *MWPLY;

typedef struct MwsfdIf{
	void (*QueryInterface)();
	void (*AddRef)();
	void (*Release)();
	void (*VsyncHndl)(MWPLY mwply);
	Bool (*ExecSvrHndl)(MWPLY mwply);
	void (*Destroy)(MWPLY mwply);
	void (*StartFname)(MWPLY mwply, Char8 *fname);
	void (*Stop)(MWPLY mwply);
	MwsfdStat (*GetStat)(MWPLY mwply);
	void (*GetTime)(MWPLY mwply, Sint32 *ncount, Sint32 *tscale);
	void (*Pause)(MWPLY mwply, Sint32 sw);
	void (*SetOutVol)(MWPLY mwply, Sint32 vol);
	Sint32 (*GetOutVol)(MWPLY mwply);
	void (*SetOutPan)(MWPLY mwply, Sint32 chno, Sint32 pan);
	Sint32 (*GetOutPan)(MWPLY mwply, Sint32 chno);
	void (*StartSj)(MWPLY mwply, SJ sji);
	void (*StartMem)(MWPLY mwply, void *addr, Sint32 len);
} MwsfdIf;

typedef struct {
	Float32		vhz;
	Sint32		disp_cycle;
	Sint32		disp_latency;
	MwsfdDecSvr	dec_svr;
	Sint32		rsv[4];
} MwsfdInitPrm, MWS_PLY_INIT_SFD;

typedef struct {
	Uint8			*bufadr;
	MwsfdBufFmt		buffmt;
	Sint32			width;
	Sint32			height;
	Sint32			x_mb;
	Sint32			y_mb;
	MwsfdPtype		ptype;
	Sint32			fps;
	Sint32			fno;
	Sint32			time;
	Sint32			tunit;
	Sint32			concat_cnt;
	Sint32			fno_per_file;
	Sint32			time_per_file;
	Sint32			errcnt;
	Sint32			rcvcnt;
} MwsfdFrmObj, MWS_PLY_FRM;

typedef struct {
	Sint32	drop_frm_cnt;
	Sint32	skip_dec_cnt;
	Sint32	skip_disp_cnt;
	Sint32	skip_emptyb_cnt;
	Sint32	no_supply_cnt;
} MwsfdPlyInf;

typedef struct {
	Bool		playable;
	Sint32		ftype;
	Sint32		width;
	Sint32		height;
	Sint32		fps;
	Sint32		a_sfreq;
	Sint32		a_nch;
	Sint32		frmnum;
} MwsfdHdrInf;

typedef struct {
	Uint8 		*y_ptr;
	Uint8 		*cb_ptr;
	Uint8 		*cr_ptr;
	Sint32		y_width;
	Sint32		cb_width;
	Sint32		cr_width;
} MwsfdYccPlane, MWS_PLY_YCC_PLANE;

typedef struct {
	MwsfdFrmFmt	frmfmt;
	Sint32		width;
	Sint32		height;
	Sint32		rsv;
	Uint8		*buf[MWSFD_FRMPRM_BUF_MAX];
} MwsfdFrmPrm;

typedef void *(*MwsfdMallocFn)(void *obj, Uint32 size);
typedef void (*MwsfdFreeFn)(void *obj, void *ptr);

void mwPlyInitSfdFx(MwsfdInitPrm *iprm);
void mwPlyFinishSfdFx(void);
Sint32 mwPlyCalcWorkCprmSfd(MwsfdCrePrm *cprm);
MWPLY mwPlyCreateSofdec(MwsfdCrePrm *cprm);
#define mwPlyDestroy(mwply)		(*(mwply)->vtbl->Destroy)((mwply))
#define mwPlyStartFname(mwply, fname)	(*(mwply)->vtbl->StartFname)((mwply), (fname))
#define mwPlyStop(mwply)	(*(mwply)->vtbl->Stop)((mwply))
#define	mwPlyPause(mwply, sw)	(*(mwply)->vtbl->Pause)((mwply), (sw))
#define mwPlyGetStat(mwply)		(*(mwply)->vtbl->GetStat)((mwply))
#define mwPlyGetTime(mwply, ncount, tscale)	\
							(*(mwply)->vtbl->GetTime)((mwply), (ncount), (tscale))
void mwPlyGetCurFrm(MWPLY mwply, MwsfdFrmObj *frm);
void mwPlyRelCurFrm(MWPLY mwply);
void mwPlySwitchToIdle(void);
void mwPlySetAudioCh(MWPLY mwply, Sint32 ch);
void mwPlySetAudioSw(MWPLY mwply, Sint32 sw);
#define mwPlySetOutVol(mwply, vol)		(*(mwply)->vtbl->SetOutVol)((mwply), (vol))
#define mwPlyGetOutVol(mwply)			(*(mwply)->vtbl->GetOutVol)((mwply))
#define mwPlySetOutPan(mwply, c, p)		(*(mwply)->vtbl->SetOutPan)((mwply), (c), (p))
#define mwPlyGetOutPan(mwply, c)		(*(mwply)->vtbl->GetOutPan)((mwply), (c))
Sint32 mwPlyGetTotalFrmNum(MWPLY mwply);
Bool mwPlyIsNextFrmReady(MWPLY mwply);
Sint32 mwPlyGetSyncMode(MWPLY mwply);
MwsfdFrmSync mwPlyGetFrmSync(MWPLY mwply);
Bool mwPlyIsPause(MWPLY mwply);
void mwPlyGetPlyInf(MWPLY mwply, MwsfdPlyInf *plyinf);
Sint32 mwPlyGetNumDropFrm(MWPLY mwply);
Sint32 mwPlyGetNumSkipDec(MWPLY mwply);
Sint32 mwPlyGetNumSkipDisp(MWPLY mwply);
Sint32 mwPlyGetNumSkipEmptyB(MWPLY mwply);
Sint32 mwPlyGetNumTotalDec(MWPLY mwply);
Sint32 mwPlyGetNumDecPool(MWPLY mwply);
Bool mwPlyIsSvrBdr(void);
void mwPlyGetHdrInf(Sint8 *buf, Sint32 bsize, MwsfdHdrInf *hdrinf);
Sint32 mwPlyGetNumAudioCh(MWPLY mwply);
Sint32 mwPlyGetNumVideoCh(MWPLY mwply);
void mwPlySetSyncMode(MWPLY mwply, Sint32 mode);
void mwPlySetFrmSync(MWPLY mwply, MwsfdFrmSync frmsync);
void mwPlySetBpicSkip(MWPLY mwply, Bool sw);
void mwPlySetEmptyBpicSkip(MWPLY mwply, Bool sw);
void mwPlySetLimitTime(MWPLY mwply, Sint32 sec);
void mwPlySetVideoCh(MWPLY mwply, Sint32 ch);
void mwPlyStartFnameLp(MWPLY mwply, Char8 *fname);
void mwPlyReleaseLp(MWPLY mwply);
void mwPlyStartAfsLp(MWPLY mwply, Sint32 patid, Sint32 fid);
void mwPlyEntryFname(MWPLY mwply, Char8 *fname);
void mwPlyStartSeamless(MWPLY mwply);
void mwPlyReleaseSeamless(MWPLY mwply);
void mwPlySetSeamlessLp(MWPLY mwply, Sint32 flg);
void mwPlyEntryAfs(MWPLY mwply, Sint32 patid, Sint32 fid);
Sint32 mwPlyGetNumSlFiles(MWPLY mwply);
Char8 *mwPlyGetSlFname(MWPLY mwply, Sint32 stm_no);
void mwPlyStartAfs(MWPLY mwply, Sint32 patid, Sint32 fid);
#define mwPlyStartSj(mwply, sji)     (*(mwply)->vtbl->StartSj)((mwply), (sji))
#define	mwPlyStartMem(mwply, addr, len)		\
								   (*(mwply)->vtbl->StartMem)((mwply), (addr), (len))
void mwPlyFxCnvFrmARGB8888(MWPLY mwply, MwsfdFrmObj *frm, Uint8 *out);
void mwPlyFxCnvFrmYUV422(MWPLY mwply, MwsfdFrmObj *frm, Uint8 *out);
void mwPlyFxCnvFrmY84C44(MWPLY mwply, MwsfdFrmObj *frm, Uint8 *yout, Uint8 *cout);
void mwPlyFxSetOutBufSize(MWPLY mwply, Sint32 width, Sint32 height);
void mwPlyFxGetOutBufSize(MWPLY mwply, Sint32 *width, Sint32 *height);
void mwPlyFxSetCompoMode(MWPLY mwply, Sint32 mode);
Sint32 mwPlyFxGetCompoMode(MWPLY mwply);
void mwPlyFxSetLumiPrm(MWPLY mwply, Sint32 in_th, Sint32 out_th, MwsfdLumiKey key);
void mwPlyFxGetLumiPrm(MWPLY mwply, Sint32 *in_th, Sint32 *out_th, MwsfdLumiKey *key);
void mwPlyFxCnvFrmZ16(MWPLY mwply, MwsfdFrmObj *frm, Uint8 *zout);
void mwPlyFxCnvFrmZ32(MWPLY mwply, MwsfdFrmObj *frm, Uint8 *zout);
void mwPlyFxSetZclip(MWPLY mwply, Float32 znear, Float32 zfar);
void mwPlyFxGetZclip(MWPLY mwply, Float32 *znear, Float32 *zfar);
void mwPlyCalcYccPlane(Uint8 *bufptr, Sint32 width, Sint32 height, MwsfdYccPlane *ycc);
ADXT mwPlyGetAdxtHn(MWPLY mwply);
SJ mwPlyGetInputSj(MWPLY mwply);
void *mwPlyGetSfdHn(MWPLY mwply);
void mwPlySetMallocFn(MwsfdMallocFn mallocfn, MwsfdFreeFn freefn, void *obj);
#define mwPlyVsyncHndl(mwply)			(*(mwply)->vtbl->VsyncHndl)((mwply))
#define mwPlyExecSvrHndl(mwply)			(*(mwply)->vtbl->ExecSvrHndl)((mwply))

#define MAX_SFXA_HANDLES 0x8

typedef struct {
    MwsfdLumiKey lumi_key;
    Sint32 threshold_in;
    Sint32 threshold_out;
} AlphaKey;

typedef struct {
    Sint32 used;
    Bool need_updated_lumi_tbl;
    AlphaKey key;
} SFXA_OBJ;

typedef struct {
    Sint32 num_handles_allocated;
    Sint32 num_handles;
    SFXA_OBJ handles[MAX_SFXA_HANDLES];
} SFXA_LIBWORK;

typedef SFXA_OBJ *SFXA;

void sfxalp_InitHn(SFXA);
SFXA sfxalp_SearchFreeHn();
extern SFXA_LIBWORK sfxa_work;

typedef struct {
    char buffer[0xC];
} SfhFname;

typedef struct {
    char buffer[0xC];
} SfhTimestamp;

typedef struct {
    char buffer[0x20];
} SfhToolInfo;

typedef struct {
    char buffer[0x40];
} SfhComment;

typedef enum {
	SFH_STREAM_AUDIO		= 0xC0,
	SFH_STREAM_VIDEO		= 0xE0,
} SfhStreamType;

typedef struct {
    /* 0x0  */ SfhFname filename;
    /* 0xC  */ SfhTimestamp timestamp;
    /* 0x18 */ Uint8 stream_id;
    /* 0x19 */ Uint8 codec;
    /* 0x1A */ Uint8 layer;
    /* 0x1B */ Uint8 channel_num;
    /* 0x1C */ Sint32 sample_hz;
    /* 0x20 */ Uint8 is_enable_aud_ftr;
    /* 0x21 */ char reserved[0x1F];
} SFD_AUDIO_STREAM_HEADER;

typedef struct {
    /* 0x0  */ SfhFname filename;
    /* 0xC  */ SfhTimestamp timestamp;
    /* 0x18 */ Uint8 stream_id;
    /* 0x19 */ Uint8 codec;
    /* 0x1A */ Uint16 bit_rate;
    
    // 3 bytes where 3 nibbles for width, 3 nibbles for height (0xFFF 0xFFF)
    /* 0x1C */ Uint8 pic_width;
    /* 0x1D */ Uint8 pic_width_height;
    /* 0x1E */ Uint8 pic_height;
    
    /* 0x1F */ Uint8 pic_rate_type;
    /* 0x20 */ Uint8 is_enable_vid_ftr;
    /* 0x21 */ Uint8 col_type; // Color type?
    /* 0x22 */ Uint8 pic_type;
    /* 0x23 */ Uint8 flags; // Fix flag: 0x1, Shc Fix flag: 0x10
    /* 0x24 */ Uint8 ftr_expand;
    /* 0x25 */ Uint8 gop_n;
    /* 0x26 */ Uint8 gop_m;
    /* 0x20 */ char reserved[0x1A];
} SFD_VIDEO_STREAM_HEADER;

typedef struct {
    /* 0x0  */ SfhFname filename;
    /* 0xC  */ SfhTimestamp timestamp;
    /* 0x18 */ Uint8 streamId;
    /* 0x19 */ char reserved[0x27]; // Data here depends on stream ID
} SFD_STREAM_HEADER;

typedef struct {
    /* 0x0 */ Sint32 header_size;
    /* 0x4 */ Uint8 pack_type;
    char _pad_0x5[0x3];
    /* 0x8 */ Sint16 pack_size_len;
    char _pad_0xA[0x2];
    /* 0xC */ Sint32 pack_size;
} SFD_PACKET_HEADER;

typedef struct {
    /* 0x0 */ Uint8 num_elem_total;
    /* 0x1 */ Uint8 num_elem_audio;
    /* 0x2 */ Uint8 num_elem_video;
    /* 0x3 */ Uint8 num_elem_prv;
    /* 0x4 */ Sint32 byte_rate;
    /* 0x8 */ Sint32 max_ply_len_audio;
    /* 0xC */ Sint32 max_ply_len_video;
    /* 0x10 */ Sint32 max_frame_num;
} SFD_ELEM_HEADER;

typedef struct {
    /* 0x0  */ char field_0x0[0x20];
    /* 0x20 */ char signature[0x20];
    /* 0x40 */ SfhFname filename;
    /* 0x4C */ SfhTimestamp timestamp;
    /* 0x48 */ char reserved_0x48[0x8];
    /* 0x60 */ SfhToolInfo tool_inf;
    /* 0x80 */ SFD_PACKET_HEADER hdr_pket;
    /* 0x90 */ char field_0x90[0x20];
    /* 0xB0 */ SFD_ELEM_HEADER hdr_elem;
    /* 0xC4 */ char field_0xc4[0x1C];
    /* 0xE0 */ SfhComment comment;
    /* 0x120 */ char field_0x120[0x60];
    /* 0x180 */ SFD_STREAM_HEADER streamHeaders[0x1A];
} SFD_HEADER;

#define STM_HDR_AUD(stream_hdr) ((SFD_AUDIO_STREAM_HEADER*)stream_hdr)
#define STM_HDR_VID(stream_hdr) ((SFD_VIDEO_STREAM_HEADER*)stream_hdr)

typedef struct {
    Sint32 status;
    SFD_HEADER* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

typedef struct {
    Sint32 max_handles;
    Sint32 num_handles_in_use;
    SfhObj* work;
} SfhObjInfo;

typedef SfhObj *Sfh;

#define MAX_SFXZ_HANDLES 0x8

typedef struct {
    Sint32 status;
    SJCK chunk;
    char _pad[4];
} SFXZ_INFO;

typedef struct {
    /* 0x0  */ Bool used;
    /* 0x4  */ char _pad_0x4[0x4];
    /* 0x8  */ SFXZ_INFO inf;
    /* 0x18 */ SFXZ_INFO hdr;
    /* 0x28 */ SFXZ_INFO frm;
    /* 0x34 */ char _pad_0x34[8];
    /* 0x3C */ Float32 z_clip_near;
    /* 0x40 */ Float32 z_clip_far;
} SFXZ_OBJ;

typedef struct {
    Sint32 num_handles_allocated;
    Sint32 zbuf_type;
    Sint32 num_handles;
    SFXZ_OBJ handles[MAX_SFXZ_HANDLES];
} SFXZ_LIBWORK;

typedef SFXZ_OBJ *SFXZ;

extern SFXZ_LIBWORK sfxz_work;

#define MAX_SFHDS_OBJ 32
extern SfhObj sfhds_sfhlib_work[MAX_SFHDS_OBJ];

typedef struct {
    Sint32 num_elem_total;
    Sint32 num_audio_channels;
    Sint32 num_video_channels;
    Sint32 num_elem_prv;
    Sint32 max_ply_len_aud;
    Sint32 max_ply_len_vid;
    Sint32 max_num_frames;
    Sint32 stream_0xBD;
    Sint32 stream_0xBF;
    Sint32 audio_stream_id;
    Sint32 video_stream_id;
} SFHDS_SYS_INFO;

typedef struct {
    Sint32 codec;
    Sint32 layer;
    Sint32 channel_num;
    Sint32 sample_hz;
} SFHDS_AUDIO_INFO;

typedef struct {
    Sint32 codec;
    Sint32 bit_rate;
    Sint32 pic_width;
    Sint32 pic_height;
    Sint32 pic_rate;
} SFHDS_VIDEO_INFO;

typedef struct {
    Sint32 status;
    Sint32 major_version;
    Sint32 minor_version;
    Sint32 byte_rate;
    Sint32 header_size;
    Sint32 pack_type;
    Sint32 packet_size_len;
    Sint32 packet_size;
    SFHDS_SYS_INFO sys;
    SFHDS_AUDIO_INFO audio;
    SFHDS_VIDEO_INFO video;
    Sint32 has_ftr_info; // <- Struct start?
    Sint32 ftr_col_type;
    Sint32 ftr_pic_type;
    Sint32 ftr_fix_flag;
    Sint32 ftr_shc_fix_flag;
    Sint32 ftr_expand;
    Sint32 ftr_gop_n;
    Sint32 ftr_gop_m; // <- Struct end?
    Sint32 header_data_size;
    SFD_HEADER header_data;
} SFHDS_Fhd;

typedef SFHDS_Fhd *SFHDS;

typedef void* ADXSTM;
typedef void* CVFS;

typedef void (*MwErrorHandler)(void* obj, void* arg);

typedef struct {
    MwErrorHandler error_handler;
    void* obj;
    Sint32 error_code;
    Uint32 field_0xC;
    Uint32 field_0x10;
} MWERR_OBJ;

typedef MWERR_OBJ *MWERR;

typedef void* SFPLY;

typedef unsigned int undefined4;

#define SFD_NUM_TR_ENTRY 15
#define SFD_NUM_TR_SETUP 9

typedef Sint32 (*SfdTrFunction)(SFPLY sfd, u32, u32, u32);

typedef enum {
	SFD_TR_INIT = 0,
    SFD_TR_FINISH = 1,
    SFD_TR_EXEC_SERVER = 2,
    SFD_TR_CREATE = 3,
    SFD_TR_DESTROY = 4,
    SFD_TR_STANDBY = 5,
    SFD_TR_START = 6,
    SFD_TR_STOP = 7,
    SFD_TR_PAUSE = 8,
    SFD_TR_GET_WRITE = 9,
    SFD_TR_ADD_WRITE = 10,
    SFD_TR_GET_READ = 11,
    SFD_TR_ADD_READ = 12,
    SFD_TR_SEEK = 13
} SfdTrType;

typedef struct {
	Sint32 (*Init)();
	Sint32 (*Finish)();
	Sint32 (*ExecServer)();
	Sint32 (*Create)(SFPLY sfd);
	Sint32 (*Destroy)(SFPLY sfd);
	Sint32 (*Standby)();
	Sint32 (*Start)();
	Sint32 (*Stop)();
	Sint32 (*Pause)();
	Sint32 (*GetWrite)(SFPLY sfd);
	Sint32 (*AddWrite)(SFPLY sfd);
	Sint32 (*GetRead)(SFPLY sfd, void*);
	Sint32 (*AddRead)(SFPLY sfd, void*);
	Sint32 (*Seek)(SFPLY sfd);
} SfdTrVtable;

#define SFD_MAX_BUF_HANDLES 8

typedef struct {
    /* 0x0  */ SfdTrVtable* in_mem;
    /* 0x4  */ SfdTrVtable* mps;
    /* 0x8  */ SfdTrVtable* mpv;
    /* 0xC  */ SfdTrVtable* adxt;
    /* 0x10 */ SfdTrVtable* field_0x10;
    /* 0x14 */ SfdTrVtable* field_0x14;
    /* 0x18 */ SfdTrVtable* vo_manu;
    /* 0x1C */ SfdTrVtable* ao_auto;
    /* 0x20 */ SfdTrVtable* uo;
} SfdTrSetup;

typedef struct {
	/* 0x0   */ undefined4 prep_flg;
	/* 0x4   */ undefined4 term_flg;
	/* 0x8   */ undefined4 handle;
	char _pad[0x88C];
	/* 0x898 */ SfdTrVtable* tr_vtbl;
	/* 0x89C */ undefined4 buf_handle_idx_2;
	/* 0x8A0 */ undefined4 buf_handle_idx[3];
    /* 0x8AC */ Sint32 field_0x8AC;
	char _pad2[0x20];
} SF_TRN_OBJ;
typedef SF_TRN_OBJ *SFTRN;

typedef enum {
    SFD_BUF_SYSTEM = 0,
    SFD_BUF_VIDEO = 1,
    SFD_BUF_AUDIO = 2,
    SFD_BUF_VID_FRM_1 = 3,
    SFD_BUF_AUD_RING_1 = 4,
    SFD_BUF_VID_FRM_2 = 5,
    SFD_BUF_AUD_RING_2 = 6,
    SFD_BUF_UO = 7
} SfdBufferType;

typedef struct {
	/* 0x0  */ Sint32 sys_in_buf;
	/* 0x4  */ Sint32 vid_in_buf;
	/* 0x8  */ Sint32 aud_in_buf;
	/* 0xC  */ Sint32 field_0x14;
    /* 0x10 */ Sint32 field_0x18;
    /* 0x14 */ Sint32 field_0x1C;
    /* 0x18 */ Sint32 field_0x20;
    /* 0x1C */ Sint32 field_0x24;
} SfdBufferSizes;

typedef struct {
	/* 0x0  */ SfdTrSetup* tr_setup;
	/* 0x4  */ void* input_buf_data; // System, Video and Audio
	/* 0x8  */ SfdBufferSizes buffer_sizes;
	/* 0x28 */ Sint32 pack_size;
	/* 0x2C */ Sint32 num_frame_pools;
	/* 0x30 */ Sint32 max_width;
	/* 0x34 */ Sint32 max_height;
	/* 0x38 */ Sint32 buffer_format;
    /* 0x3C */ undefined4 field_0x3C;
} SfdCrePrm;

#define MAX_MWSFD_HANDLES 8

typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ MwsfdInitPrm iprm;
    /* 0x24 */ undefined4 field_0x24;
    /* 0x28 */ void* usr_malloc_fn;
    /* 0x2C */ void* usr_free_fn;
    /* 0x30 */ undefined4 field_0x30;
    /* 0x34 */ Sint32 seek_flg;
    /* 0x38 */ Sint32 use_pic_usr;
    /* 0x3C */ Sint32 pause_bdr;
    char _pad1[0x14];
    /* 0x58 */ Sint32 mwsfd_svr_flg;
    char _pad2[0xC];
    /* 0x64 */ Sint32 error_code;
    /* 0x68 */ MW_PLY_OBJ server_handles[MAX_MWSFD_HANDLES];
    char _pad4[0xD60];
} MWSFD_LIBWORK;

MWSFD_LIBWORK* MWSFLIB_GetLibWorkPtr(void);

typedef struct {
    /* 0x0 */ undefined4 field_0x0;
    /* 0x4 */ undefined4 field_0x4;
    /* 0x8 */ undefined4 video_sample_rate_hz; //Per second ex 59970Hz = 59.97 FPS
} SfdTime;

typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ undefined4 field_0x4;
    /* 0x8  */ undefined4 field_0x8;
    /* 0xC  */ undefined4 field_0xC;
    /* 0x10 */ undefined4 field_0x10;
    /* 0x14 */ undefined4 field_0x14;
    /* 0x18 */ undefined4 field_0x18;
} SfdTimeCode;

typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ SfdTimeCode time_code;
    /* 0x20 */ undefined4 field_0x20;
    /* 0x24 */ undefined4 field_0x24;
} SfdTtu;

typedef Sint32 (*SfdTimeFunction)(SFPLY sfd, u32, u32, u32);

typedef struct {
    /* 0x0   */ SfdTimeFunction time_functions[6];
    /* 0x18  */ undefined4 is_skip_fn;
    /* 0x1C  */ SfdTtu ttu1;
    /* 0x44  */ SfdTtu ttu2;
    /* 0x6C  */ SfdTtu ttu3;
    /* 0x94  */ SfdTtu ttu4;
    /* 0xBC  */ SfdTtu ttu5;
    /* 0xE4  */ SfdTtu ttu6;
    /* 0x10C */ undefined4 start_sample;
    /* 0x110 */ undefined4 sample_frequency;
    /* 0x114 */ Sint32 field_0x114;
    /* 0x118 */ Sint32 audio_sample_presentation_timestamp;
    /* 0x11C */ undefined4 field_0x11C;
    /* 0x120 */ undefined4 field_0x120;
    /* 0x124 */ undefined4 field_0x124;
    /* 0x128 */ undefined4 field_0x128[32];
    /* 0x1A8 */ undefined4 field_0x1A8;
    /* 0x1AC */ undefined4 field_0x1AC;
    /* 0x1B0 */ undefined4 field_0x1B0;
    /* 0x1B4 */ undefined4 field_0x1B4;
    /* 0x1B8 */ undefined4 field_0x1B8[32];
    /* 0x238 */ undefined4 field_0x238;
    /* 0x23C */ undefined4 field_0x23C;
    /* 0x240 */ undefined4 field_0x240;
    /* 0x244 */ undefined4 field_0x244;
    /* 0x248 */ undefined4 field_0x248;
    /* 0x24C */ undefined4 field_0x24C;
    /* 0x250 */ undefined4 field_0x250;
    /* 0x254 */ undefined4 field_0x254;
    /* 0x258 */ undefined4 field_0x258;
    /* 0x25C */ undefined4 field_0x25C;
    /* 0x260 */ undefined4 field_0x260;
    /* 0x264 */ Sint32 field_0x264;
    /* 0x268 */ undefined4 speed;
    /* 0x26C */ undefined4 field_0x26C;
    /* 0x270 */ undefined4 field_0x270;
    /* 0x274 */ undefined4 field_0x274;
    /* 0x278 */ undefined4 field_0x278;
    /* 0x27C */ Float32 field_0x27C;
    /* 0x280 */ undefined4 field_0x280;
    /* 0x284 */ Float32 field_0x284;
    /* 0x288 */ undefined4 field_0x288;
    /* 0x28C */ undefined4 field_0x28C;
    /* 0x290 */ undefined4 ext_clock_fn;
    /* 0x294 */ undefined4 field_0x294;
    /* 0x298 */ undefined4 field_0x298;
    /* 0x29C */ undefined4 sample_rate_hz;
} SF_TIM_OBJ;
typedef SF_TIM_OBJ *SFTIM;

typedef struct {
    unsigned int pad;
} SfdCs;

typedef struct {
    /* 0x0  */ SJCK cur_chunk;
    /* 0x8  */ SJCK next_chunk;
    /* 0x10 */ Sint32 field_0x10;
    /* 0x14 */ Sint32 field_0x14;
    /* 0x18 */ Sint32 field_0x18;
} SfdBufRingSub;

typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ undefined4 field_0x4;
} SfdBufDlm;

typedef struct {
    /* 0x0  */ char _pad1[0x4];
    /* 0x4  */ SJ ring_sj;
    /* 0x8  */ undefined4 field_0x18;
    /* 0xC  */ Sint32 ring_buf_size;
    /* 0x10 */ char _pad2[0x8];
    /* 0x18  */ SfdBufDlm dlm;
    /* 0x20 */ Sint32 wtot;
    /* 0x24 */ Sint32 rtot;    
} SfdBufRing;

typedef struct {
    /* 0x0   */ char _pad0[0x4];
    /* 0x4   */ Sint32 used;
    /* 0x8   */ Sint32 prep_flg;
    /* 0xC   */ Sint32 term_flg;
    /* 0x10  */ SfdBufRing ring;
    /* 0x38  */ char _pad3[0x3E8];
    /* 0x0   */ undefined4 tr_handle_index;
    /* 0x0   */ char _pad4[0x24];
} SF_BUF_OBJ;
typedef SF_BUF_OBJ *SFBUF;

typedef struct {
	/* 0x0    */ SfdCrePrm cprm;
	/* 0x40   */ char _pad0[0x30];
	/* 0x70   */ SFHDS_Fhd file_header;
	/* 0x904  */ char _pad1[0x94];
	/* 0x998  */ undefined4 conds[100];
	/* 0xB28  */ undefined4 usr_conds[100];
	/* 0xCB8  */ SF_TIM_OBJ sftim;
	/* 0xF58  */ char _pad2[0x1E0];
	/* 0x1138 */ SF_BUF_OBJ buffer_handles[8];
	/* 0x3378 */ SF_TRN_OBJ tr_in_mem;
	/* 0x3C48 */ SF_TRN_OBJ tr_mps;
	/* 0x4518 */ SF_TRN_OBJ tr_mpv;
	/* 0x4DE8 */ SF_TRN_OBJ tr_adxt;
	/* 0x56B8 */ SF_TRN_OBJ tr_4;
	/* 0x5F88 */ SF_TRN_OBJ tr_5;
	/* 0x6858 */ SF_TRN_OBJ tr_vo_manu; // Video Out Manual
	/* 0x7128 */ SF_TRN_OBJ tr_ao_auto; // Audio Out Auto
	/* 0x79F8 */ SF_TRN_OBJ tr_u0;
	// ...
} SF_PLY_OBJ;

#define MAX_SFX_HANDLES 8

typedef struct {
    void* buf;
    Sint32 size;
} SystemUserData;

typedef struct {
    /* 0x0  */ Bool used;
    /* 0x4  */ undefined4 composition_mode;
    /* 0x8  */ Sint32 out_buf_width;
    /* 0xC  */ Sint32 out_buf_height;
    /* 0x10 */ Bool has_tag_inf; // Tentative
    /* 0x14 */ Sint8* tag_inf_data;
    /* 0x18 */ Sint32 tag_inf_len;
    /* 0x1C */ undefined4 field_0x1C;
    /* 0x20 */ SFXZ sfxz;
    /* 0x24 */ undefined4 out_z_scale;
    /* 0x28 */ undefined4 out_z_offset;
    /* 0x2C */ SFXA sfxa;
    char _pad[0x28];
    SystemUserData sud;
    char _pad2[0x30];
} SFX_OBJ;

typedef SFX_OBJ *SFX;

typedef struct {
    /* 0x0  */ Sint32 num_handles_allocated;
    /* 0x4  */ Sint32 num_handles;
    /* 0x8  */ void* error_callback_fn;
    /* 0xC  */ void* error_obj;
    /* 0x10 */ Sint32 num_errors; // Tentative
    /* 0x14 */ SFX_OBJ handles[MAX_SFX_HANDLES];
} SFX_LIBWORK;

extern SFX_LIBWORK sfx_libwork;

Float64 floor(Float64);

// src: DECOMPME IeX9K.c UTY_MulDivRound
Sint32 UTY_MulDivRound(Sint32 value, Sint32 factor, Sint32 divident) {
    Float64 result;
    
    if (divident == 0) {
        return ((value ^ factor) >= 0) ? 0x7FFFFFFF : 0x80000000;
    }

    result =  (((Float64)value * (Float64)factor) / divident) + 0.5;
    result = floor(result);
    return result;
}
