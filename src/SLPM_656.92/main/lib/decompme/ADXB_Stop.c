// cc: ee-gcc2.96 -O2 -G0
/* From a matched decomp.me scratch (decomp.me/scratch/TeW2R): TeW2R.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#ifndef NULL
#ifdef __cplusplus
#define NULL	(0)
#else
#define NULL	((void *)0)
#endif
#endif

#ifndef FALSE
#define FALSE	(0)
#endif
#ifndef TRUE
#define TRUE	(1)
#endif

#ifndef OFF
#define OFF		(0)
#endif
#ifndef ON
#define ON		(1)
#endif

#ifndef OK
#define OK		(0)			/* 成功 */
#endif
#ifndef NG
#define NG		(-1)		/* 失敗 */
#endif

#ifndef _TYPEDEF_Uint8
#define _TYPEDEF_Uint8
typedef unsigned char			Uint8;
#endif

#ifndef _TYPEDEF_Sint8
#define _TYPEDEF_Sint8
typedef signed char				Sint8;
#endif

#ifndef _TYPEDEF_Uint16
#define _TYPEDEF_Uint16
typedef unsigned short			Uint16;
#endif

#ifndef _TYPEDEF_Sint16
#define _TYPEDEF_Sint16
typedef signed short			Sint16;
#endif

#ifndef _TYPEDEF_Uint32
#define _TYPEDEF_Uint32
typedef unsigned int			Uint32;
#endif

#ifndef _TYPEDEF_Sint32
#define _TYPEDEF_Sint32
typedef signed int				Sint32;
#endif

#ifndef _TYPEDEF_Uint64
#define _TYPEDEF_Uint64
typedef unsigned long			Uint64;
#endif

#ifndef _TYPEDEF_Sint64
#define _TYPEDEF_Sint64
typedef signed long				Sint64;
#endif

#ifndef _TYPEDEF_Uint128
#define _TYPEDEF_Uint128					/* 符号なし16バイト整数 */
typedef unsigned int			Uint128 __attribute__ ((mode (TI)));
#endif

#ifndef _TYPEDEF_Sint128
#define _TYPEDEF_Sint128					/* 符号つき16バイト整数 */
typedef int						Sint128 __attribute__ ((mode (TI)));
#endif

#ifndef _TYPEDEF_Uint64
#define _TYPEDEF_Uint64
typedef unsigned long long		Uint64;
#endif

#ifndef _TYPEDEF_Sint64
#define _TYPEDEF_Sint64
typedef signed long long		Sint64;
#endif

#ifndef _TYPEDEF_Uint128
#define _TYPEDEF_Uint128
typedef struct {							/* 符号なし16バイト整数 */
	Uint64	h;								/* 上位64ビット */
	Uint64	l;								/* 下位64ビット */
} Uint128;
#endif

#ifndef _TYPEDEF_Sint128
#define _TYPEDEF_Sint128
typedef struct {							/* 符号つき16バイト整数 */
	Uint64	h;								/* 上位64ビット */
	Uint64	l;								/* 下位64ビット */
} Sint128;
#endif

#ifndef _TYPEDEF_Uint64
#define _TYPEDEF_Uint64
typedef unsigned __int64		Uint64;
#endif

#ifndef _TYPEDEF_Sint64
#define _TYPEDEF_Sint64
typedef signed __int64			Sint64;
#endif

#ifndef _TYPEDEF_Uint128
#define _TYPEDEF_Uint128
typedef struct {							/* 符号なし16バイト整数 */
	Uint64	h;								/* 上位64ビット */
	Uint64	l;								/* 下位64ビット */
} Uint128;
#endif

#ifndef _TYPEDEF_Sint128
#define _TYPEDEF_Sint128
typedef struct {							/* 符号つき16バイト整数 */
	Sint64	h;								/* 上位64ビット */
	Uint64	l;								/* 下位64ビット */
} Sint128;
#endif

#ifndef _TYPEDEF_Uint32
#define _TYPEDEF_Uint32
typedef unsigned int			Uint32;
#endif

#ifndef _TYPEDEF_Sint32
#define _TYPEDEF_Sint32
typedef signed int				Sint32;
#endif

#ifndef _TYPEDEF_Uint32
#define _TYPEDEF_Uint32
typedef unsigned long			Uint32;
#endif

#ifndef _TYPEDEF_Sint32
#define _TYPEDEF_Sint32
typedef signed long				Sint32;
#endif

#ifndef _TYPEDEF_Float16
#define _TYPEDEF_Float16
typedef signed short			Float16;
#endif

#ifndef _TYPEDEF_Float32
#define _TYPEDEF_Float32
typedef float					Float32;
#endif

#ifndef _TYPEDEF_Float64
#define _TYPEDEF_Float64
typedef double					Float64;
#endif

#ifndef _TYPEDEF_Fixed32
#define _TYPEDEF_Fixed32
typedef signed long				Fixed32;
#endif

#ifndef _TYPEDEF_Bool
#define _TYPEDEF_Bool
typedef Sint32					Bool;
#endif

#ifndef _TYPEDEF_Char8
#define _TYPEDEF_Char8
typedef char					Char8;
#endif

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

#define	SJ_LIN_FREE	(0)			/*	フリーチャンクライン				*/

#define	SJ_LIN_DATA	(1)			/*	データチャンクライン				*/

#define SJ_ERR_FATAL		(-1)
#define SJ_ERR_INTERNAL		(-2)
#define SJ_ERR_PRM			(-3)

#define	SJCK_LEN_MAX		(0x7fffffff)

#ifndef UUID_DEFINED
#define UUID_DEFINED
typedef struct _UUID {
    Uint32 Data1;
    Uint16 Data2;
    Uint16 Data3;
    Uint8 Data4[8];
} UUID;
#define uuid_t UUID
#endif

#ifndef SJCK_DEFINED
#define SJCK_DEFINED
typedef struct {
	Sint8 *data;				/*	開始アドレス						*/
								/*	Begin address						*/
	Sint32 len;					/*	バイト数							*/
								/*	Size of chunk length				*/
} SJCK;
#endif

typedef struct {
	struct _sj_vtbl *vtbl;		/*	インタフェース						*/
								/*	Interfaces							*/
} SJ_OBJ;
#ifndef SJ_DEFINED
#define SJ_DEFINED
typedef SJ_OBJ *SJ;
#endif

typedef struct _sj_vtbl {
	void (*QueryInterface)();		/*		for COM compatibility			*/
	void (*AddRef)();				/*		for COM compatibility			*/
	void (*Release)();				/*		for COM compatibility			*/
	void (*Destroy)(SJ sj);			/*		ハンドルの消去					*/
									/*		Destroys specified SJ handle	*/
	UUID *(*GetUuid)(SJ sj);		/*		UUIDの取得						*/
									/*		Get a UUID						*/
	void (*Reset)(SJ sj);			/*		リセット						*/
									/*		Resets SJ						*/
	/*	チャンクの取得	(FIFOの先頭から取得)								*/
	/*	Get a chunk	(Get chunk from top of FIFO)							*/
	void (*GetChunk)(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck);
	/*	チャンクを戻す　(FIFOの先頭に挿入)									*/
	/*	Unget a chunk	(Insert chunk in top of FIFO)						*/
	void (*UngetChunk)(SJ sj, Sint32 id, SJCK *ck);
	/*	チャンクを挿入	(FIFOの最後に挿入)									*/
	/*	Put a chunk	(Insert chunk in last of FIFO)							*/
	void (*PutChunk)(SJ sj, Sint32 id, SJCK *ck);
	/*	取得できるデータのバイト数の取得									*/
	/*	Get the data number which can be got								*/
	Sint32 (*GetNumData)(SJ sj, Sint32 id);
	/*	チャンクの取得可能の判定											*/
	/*	Check whether can get chunk											*/
	Sint32 (*IsGetChunk)(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte);
	/*	エラー発生時に起動する関数の登録									*/
	/*	Entry error callback function										*/
	void (*EntryErrFunc)(SJ sj,
					void (*func)(void *obj, Sint32 ecode), void *obj);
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

typedef enum {
	CVE_FS_ST_IDLE = 0,
	CVE_FS_ST_COMPLETE = 1,
	CVE_FS_ST_TRANS = 2,
	CVE_FS_ST_ERR = 3,
	CVE_FS_ST_NUM = 4
} CVE_FS_ST;

typedef struct _vfs_vtbl { // 0x68
	/* 0x00 */ void (*ExecServer)(/* parameters unknown */);
	/* 0x04 */ void (*EntryErrFunc)(/* parameters unknown */);
	/* 0x08 */ Sint32 (*GetFileSize)(/* parameters unknown */);
	/* 0x0c */ Sint32 (*GetFreeSize)(/* parameters unknown */);
	/* 0x10 */ void* (*Open)(/* parameters unknown */);
	/* 0x14 */ void (*Close)(/* parameters unknown */);
	/* 0x18 */ Sint32 (*Seek)(/* parameters unknown */);
	/* 0x1c */ Sint32 (*Tell)(/* parameters unknown */);
	/* 0x20 */ Sint32 (*ReqRd)(/* parameters unknown */);
	/* 0x24 */ Sint32 (*ReqWr)(/* parameters unknown */);
	/* 0x28 */ void (*StopTr)(/* parameters unknown */);
	/* 0x2c */ CVE_FS_ST (*GetStat)(/* parameters unknown */);
	/* 0x30 */ Sint32 (*GetSctLen)(/* parameters unknown */);
	/* 0x34 */ void (*SetSctLen)(/* parameters unknown */);
	/* 0x38 */ Sint32 (*GetNumTr)(/* parameters unknown */);
	/* 0x3c */ Sint32 (*ChangeDir)(/* parameters unknown */);
	/* 0x40 */ Sint32 (*IsExistFile)(/* parameters unknown */);
	/* 0x44 */ Sint32 (*GetNumFiles)(/* parameters unknown */);
	/* 0x48 */ Sint32 (*LoadDirInfo)(/* parameters unknown */);
	/* 0x4c */ Sint32 (*GetMaxByteRate)(/* parameters unknown */);
	/* 0x50 */ Sint32 (*MakeDir)(/* parameters unknown */);
	/* 0x54 */ Sint32 (*RemoveDir)(/* parameters unknown */);
	/* 0x58 */ Sint32 (*DeleteFile)(/* parameters unknown */);
	/* 0x5c */ Sint32 (*GetFileSizeEx)(/* parameters unknown */);
	/* 0x60 */ Sint32 (*OptFn1)(/* parameters unknown */);
	/* 0x64 */ Sint32 (*OptFn2)(/* parameters unknown */);
} CVS_FS_IF;

typedef CVS_FS_IF *CVFS_IF;

typedef struct { // 0x8
	/* 0x0 */ CVFS_IF vtbl;
	/* 0x4 */ void *obj;
} CVS_FS_OBJ;

typedef CVS_FS_OBJ *CVFS;

typedef void *ADXSTM;

typedef struct _adxstm_file 
{ 
	Sint8 used;
	Sint8 stat;
	Sint8 rdflg;
	Sint8 errcnt;
	SJ sj;
	CVFS fp;
	Sint32 stpos;
	Sint32 fofst;
	Sint32 fsize;
	Sint32 maxsize;
	Sint32 minsize;
	Sint32 reqsct;
	SJCK reqck;
	Sint32 rdsct;
	Sint32 esct;
	Sint32 tbyte;
	void (*eosfunc)();
	void *eosobj;
} ADXSTM_FILE;
typedef ADXSTM_FILE *ADXSTMF;

typedef struct _adx_xpnd_param
{ 
	Sint32 nch;
	Sint8 *ibuf;
	Sint32 nblk;
	Sint16 *obuf_l;
	Sint16 *obuf_r;
} ADXPDPRM;

typedef struct _adx_xpdobj
{ 
	Sint32 used;
	Sint32 xno;
	Sint32 mode;
	Sint32 stat;
	Sint32 ndecblk;
	ADXPDPRM xprm;
	Sint16 dly[2][2];
	Sint16 k[2];
} ADX_XPDOBJ;
typedef ADX_XPDOBJ *ADXPD;

typedef struct _adx_dec_para 
{ // 0x30
	/* 0x00 */ Sint8 *ibuf;
	/* 0x04 */ Sint32 niblk;
	/* 0x08 */ Sint32 nch;
	/* 0x0c */ Sint32 blksize;
	/* 0x10 */ Sint32 blknsmpl;
	/* 0x14 */ Sint8 *pcmbuf;
	/* 0x18 */ Sint32 pcmbsize;
	/* 0x1c */ Sint32 pcmbdist;
	/* 0x20 */ Sint32 wpos;
	/* 0x24 */ Sint32 nroom;
	/* 0x28 */ Sint32 lp_nsmpl;
	/* 0x2c */ Sint32 ndecsmpl;
} AdxDecPara;

typedef struct _adx_intbuf 
{ // 0xb0
	/* 0x00 */ Sint16 used;
	/* 0x02 */ Sint16 hdcdflag;
	/* 0x04 */ Sint32 stat;
	/* 0x08 */ ADXPD xpd;
	/* 0x0c */ Sint8 code;
	/* 0x0d */ Sint8 bps;
	/* 0x0e */ Sint8 nch;
	/* 0x0f */ Sint8 blklen;
	/* 0x10 */ Sint32 blknsmpl;
	/* 0x14 */ Sint32 sfreq;
	/* 0x18 */ Sint32 total_nsmpl;
	/* 0x1c */ Sint16 cof;
	/* 0x1e */ Sint16 rsv1;
	/* 0x20 */ Sint32 lp_ins_nsmpl;
	/* 0x24 */ Sint16 nloop;
	/* 0x26 */ Sint16 lp_type;
	/* 0x28 */ Sint32 lp_spos;
	/* 0x2c */ Sint32 lp_sofst;
	/* 0x30 */ Sint32 lp_epos;
	/* 0x34 */ Sint32 lp_eofst;
	/* 0x38 */ Sint32 maxnch;
	/* 0x3c */ Sint16 *pcmbuf;
	/* 0x40 */ Sint32 pcmbsize;
	/* 0x44 */ Sint32 pcmbdist;
	/* 0x48 */ AdxDecPara dp;
	/* 0x78 */ void* (*getwrfunc)(/* parameters unknown */);
	/* 0x7c */ void *getwrobj;
	/* 0x80 */ void (*addwrfunc)(/* parameters unknown */);
	/* 0x84 */ void *addwrobj;
	/* 0x88 */ Sint32 total_ndecsmpl;
	/* 0x8c */ Sint32 curwpos;
	/* 0x90 */ Sint32 ndecsmpl;
	/* 0x94 */ Sint32 ndeclen;
	/* 0x98 */ Sint16 fmttype2;
	/* 0x9a */ Sint16 cdctype2;
	/* 0x9c */ Sint32 k0;
	           Sint32 total_decsmpl;
               Sint32 total_decdtlen;
               Sint16 fmttype;
               Sint16 cdctype;
} ADX_BASIC;
typedef ADX_BASIC *ADXB;

#ifndef ADXSJD_DEFINED
#define ADXSJD_DEFINED
typedef struct 
{ // 0x9c
	/* 0x00 */ Sint8 used;
	/* 0x01 */ Sint8 stat;
	/* 0x02 */ Sint8 maxnch;
	/* 0x03 */ Sint8 empty_end;
	/* 0x04 */ ADXB adxb;
	/* 0x08 */ SJ sji;
	/* 0x0c */ SJ sjo[2];
	/* 0x14 */ SJCK cki;
	/* 0x1c */ SJCK cko[2];
	/* 0x2c */ Sint32 total_decsmpl;
	/* 0x30 */ Sint32 total_decdtlen;
	/* 0x34 */ Sint32 decpos;
	/* 0x38 */ Sint32 maxdecsmpl;
	/* 0x3c */ Sint32 dtrpsmpl;
	/* 0x40 */ Sint32 dtrpcnt;
	/* 0x44 */ Sint32 dtrpdtlen;
	/* 0x48 */ void (*dtrpfunc)(/* parameters unknown */);
	/* 0x4c */ void *dtrpobj;
	/* 0x50 */ void (*dfltfunc)(/* parameters unknown */);
	/* 0x54 */ void *dfltobj;
	/* 0x58 */ Sint8 spsdinfo[64];
	/* 0x98 */ Sint32 hdrlen;
} ADX_SJDEC;
typedef ADX_SJDEC *ADXSJD;
#endif

typedef unsigned char		u_char;
typedef unsigned short		u_short;
typedef unsigned int		u_int;
typedef unsigned long		u_long;

extern struct ThreadParam 
{
    int     status;
    void    *entry;
    void    *stack;
    int     stackSize;
    void    *gpReg;
    int     initPriority;
    int     currentPriority;
    u_int   attr;
    u_int   option;
    int	    waitType;
    int	    waitId;
    int	    wakeupCount;
};

typedef struct ThreadParam ThreadParam;
void ADXPD_Stop(ADXPD xpd);

// src: DECOMPME TeW2R.c ADXB_Stop
void ADXB_Stop(ADXB adxb) {
    ADXPD_Stop(adxb->xpd);
    
    adxb->stat = 0;
}
