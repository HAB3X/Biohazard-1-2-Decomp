// cc: ee-gcc2.96 -O2 -G0
/* From a matched decomp.me scratch (decomp.me/scratch/TiPov): TiPov.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define cvFsOptFn2 func_001367D0

typedef unsigned char		u_char;
typedef unsigned short		u_short;
typedef unsigned int		u_int;
typedef unsigned long		u_long;

typedef struct {
	u_char trycount;	/* trycount   */
	u_char spindlctrl;	/* spindlctrl */
	u_char datapattern;	/* datapattern */
	u_char pad;		/* pad        */
} sceCdRMode;

typedef struct {
	u_int   lsn;		/* file location */
	u_int	size;		/* file size */
	char	name[16];	/* file name (body) */
	u_char  date[8];	/* date		    */
} sceCdlFILE;

#define SCE_SEEK_SET	0
#define SCE_SEEK_CUR	1
#define SCE_SEEK_END	2

#define SCE_RDONLY      0x0001
#define SCE_WRONLY      0x0002
#define SCE_RDWR        0x0003
#define SCE_NBLOCK      0x0010  /* Non-Blocking I/O */
#define SCE_APPEND      0x0100  /* append (writes guaranteed at the end) */
#define SCE_CREAT       0x0200  /* open with file create */
#define SCE_TRUNC       0x0400  /* open with truncation */
#define SCE_NOBUF       0x4000  /* no device buffer and console interrupt */
#define SCE_NOWAIT      0x8000  /* asyncronous i/o */

#define SCE_FS_EXECUTING	0x1

#define SCECdErFAIL             -1      /* sceCdGetError()関数の
発行に失敗した      */
#define SCECdErNO		0x00    /* No Error                         */
#define SCECdErEOM		0x32    /* 再生中に最外周に達した	    */
#define SCECdErTRMOPN		0x31	/* 再生中に蓋があけられた  	    */
#define SCECdErREAD		0x30	/* 読みだし中問題がに発生した	    */
#define SCECdErPRM		0x22	/* 一般コマンドのパラメータに誤り   */
#define SCECdErILI		0x21	/* 転送長指定が誤り		    */
#define SCECdErIPI		0x20	/* 転送開始アドレス指定が誤り	    */
#define SCECdErCUD		0x14	/* ドライブ中のディスクには不適切   */
#define SCECdErNORDY		0x13    /* コマンド処理中		    */
#define SCECdErNODISC		0x12	/* ディスクが無い		    */
#define SCECdErOPENS		0x11	/* 蓋が開いている		    */
#define SCECdErCMD		0x10	/* 未サポートのコマンド発行	    */
#define SCECdErABRT		0x01	/* コマンド処理中にアボート発行	    */

/*****************************************************************************
 * 定数マクロ
 *****************************************************************************/

/* NULL ポインタ型 */
#ifndef NULL
#ifdef __cplusplus
#define NULL	(0)
#else
#define NULL	((void *)0)
#endif
#endif

/* 論理定数１（偽、真） */
#ifndef FALSE
#define FALSE	(0)
#endif
#ifndef TRUE
#define TRUE	(1)
#endif

/* 論理定数２（スイッチ） */
#ifndef OFF
#define OFF		(0)
#endif
#ifndef ON
#define ON		(1)
#endif
                                                                                                        
/* 結果判定の定数（成功、失敗） */
#ifndef OK
#define OK		(0)			/* 成功 */
#endif
#ifndef NG
#define NG		(-1)		/* 失敗 */
#endif

/*****************************************************************************
 * 基本データ型宣言
 *****************************************************************************/

/*****************************************************************************
 * Uint8 Sint8 Uint16 Sint16 に関しては共通
 *****************************************************************************/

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

typedef struct 
{ 
	Uint32 lsn;
	Uint32 size;
    Char8   fname[128]; 
    Sint8   pad[4];
} DVS_CI_FCACHE;

typedef struct 
{ 
	DVS_CI_FCACHE *finf;
	Sint32 num;
	Sint32 num_max;
	Sint32 fname_max;
} DVCI_FLIST_TBL;

typedef struct 
{
	Sint8 used;
	Sint8 cache;
	Sint8 stat;
	Sint8 instat;
    Sint32 fnsct;
	Uint32 fsize;
	Sint32 skpos;
	Sint32 req_nsct;
    Sint8 *buf;
	Sint32 tr_nsct;
	sceCdlFILE fp;
	sceCdRMode mode;
} DVS_CI_OBJ;
typedef DVS_CI_OBJ *DVCI;

typedef enum 
{
	CVE_FS_ST_IDLE = 0,
	CVE_FS_ST_COMPLETE = 1,
	CVE_FS_ST_TRANS = 2,
	CVE_FS_ST_ERR = 3,
	CVE_FS_ST_NUM = 4
} CVE_FS_ST;

typedef enum 
{
	CVE_FS_OP_READ = 0,
	CVE_FS_OP_WRITE = 1,
	CVE_FS_OP_NUM = 2
} CVE_FS_OP;

typedef enum 
{
	CVE_FS_SK_SET = 0,
	CVE_FS_SK_CUR = 1,
	CVE_FS_SK_END = 2,
	CVE_FS_SK_NUM = 3
} CVE_FS_SK;

typedef void (*CVF_FS_ERRFN)(void *err_obj, const Sint8 *msg, void *obj);

typedef struct CVS_FS_OBJ CVS_FS_OBJ;
typedef CVS_FS_OBJ *CVFS;

typedef struct _vfs_vtbl 
{
	void (*ExecServer)(void);
	void (*EntryErrFunc)(CVF_FS_ERRFN errfn, void *obj);
	Sint32 (*GetFileSize)(const Sint8 *fname);
	Sint32 (*GetFreeSize)(Sint8 *devname);
	void* (*Open)(const Sint8 *fname, void *prm, CVE_FS_OP op_mode);
	void (*Close)(CVFS cvfs);
	Sint32 (*Seek)(CVFS cvfs, Sint32 nsct, CVE_FS_SK sk_mode);
	Sint32 (*Tell)(CVFS cvfs);
	Sint32 (*ReqRd)(CVFS cvfs, Sint32 nsct, void *buf);
	Sint32 (*ReqWr)(CVFS cvfs, Sint32 nsct, void *buf);
	void (*StopTr)(CVFS cvfs);
	CVE_FS_ST (*GetStat)(CVFS cvfs);
	Sint32 (*GetSctLen)(CVFS cvfs);
	void (*SetSctLen)(CVFS cvfs, Sint32 sctlen);
	Sint32 (*GetNumTr)(CVFS cvfs);
	Sint32 (*ChangeDir)(const Sint8 *dirname);
	Sint32 (*IsExistFile)(const Sint8 *fname);
	Sint32 (*GetNumFiles)(const Sint8 *devname);
	Sint32 (*LoadDirInfo)(const Sint8 *name, void *inf, Sint32 num);
	Sint32 (*GetMaxByteRate)(CVFS cvfs);
	Sint32 (*MakeDir)(const Sint8 *dirname);
	Sint32 (*RemoveDir)(const Sint8 *dirname);
	Sint32 (*DeleteFile)(const Sint8 *fname);
	Sint32 (*GetFileSizeEx)(const Sint8 *fname, void *prm);
	Sint32 (*OptFn1)(CVFS cvfs, Sint32 p0, Sint32 p1, Sint32 p2);
	Sint32 (*OptFn2)(CVFS cvfs, Sint32 p0, Sint32 p1, Sint32 p2);
} CVS_FS_IF;
typedef CVS_FS_IF *CVFS_IF;
typedef CVFS_IF (*CVF_FS_VTBLFN)();

typedef struct 
{ 
	CVFS_IF vtbl;
	Sint8 dname[9];
} CVF_FS_TBL;

extern struct CVS_FS_OBJ
{ 
	CVFS_IF vtbl;
	void *obj;
};

void cvFsError(const Sint8 *msg);

extern char f2_D_002249A0[];
extern char f2_D_00224980[];
// src: DECOMPME TiPov.c cvFsOptFn2
Sint32 cvFsOptFn2(CVFS cvfs, Sint32 p0, Sint32 p1, Sint32 p2) {
    Sint32 val;

    val = 0;
    
    if (cvfs == NULL) 
    {
        cvFsError((const Sint8*)f2_D_00224980 /* "cvFsOptFn2 #1:handle error" */);
        
        return val;
    }
    
    if (cvfs->vtbl->OptFn2 != NULL) 
    {
        val = cvfs->vtbl->OptFn2(cvfs->obj, p0, p1, p2);
    } 
    else 
    {
        cvFsError((const Sint8*)f2_D_002249A0 /* "cvFsOptFn2 #2:vtbl error" */);
    }
    
    return val;
}
