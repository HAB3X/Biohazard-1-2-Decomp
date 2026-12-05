// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
/* From a matched decomp.me scratch (decomp.me/scratch/bJRyR): bJRyR.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define LSC_GetFlowLimit func_0013D080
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
#endif
#ifndef _TYPEDEF_Sint64
#define _TYPEDEF_Sint64
#endif
#ifndef _TYPEDEF_Uint128
#define _TYPEDEF_Uint128					/* 符号なし16バイト整数 */
#endif
#ifndef _TYPEDEF_Sint128
#define _TYPEDEF_Sint128					/* 符号つき16バイト整数 */
#endif
#ifndef _TYPEDEF_Uint64
#define _TYPEDEF_Uint64
#endif
#ifndef _TYPEDEF_Sint64
#define _TYPEDEF_Sint64
#endif
#ifndef _TYPEDEF_Uint128
#define _TYPEDEF_Uint128
#endif
#ifndef _TYPEDEF_Sint128
#define _TYPEDEF_Sint128
#endif
#ifndef _TYPEDEF_Uint64
#define _TYPEDEF_Uint64
#endif
#ifndef _TYPEDEF_Sint64
#define _TYPEDEF_Sint64
#endif
#ifndef _TYPEDEF_Uint128
#define _TYPEDEF_Uint128
#endif
#ifndef _TYPEDEF_Sint128
#define _TYPEDEF_Sint128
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
#endif
#ifndef _TYPEDEF_Float32
#define _TYPEDEF_Float32
#endif
#ifndef _TYPEDEF_Float64
#define _TYPEDEF_Float64
#endif
#ifndef _TYPEDEF_Fixed32
#define _TYPEDEF_Fixed32
#endif
#ifndef _TYPEDEF_Bool
#define _TYPEDEF_Bool
#endif
#ifndef _TYPEDEF_Char8
#define _TYPEDEF_Char8

typedef char					Char8;

#endif
#ifndef UUID_DEFINED
#define UUID_DEFINED

typedef struct _UUID {
    Uint32 Data1;
    Uint16 Data2;
    Uint16 Data3;
    Uint8 Data4[8];
} UUID;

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

#ifndef	_CRI_LSC_H_INCLUDED
#define	_CRI_LSC_H_INCLUDED
#define	LSC_FNAME_MAX		(40)
#ifndef LSC_SINFO_DEFINED
#define LSC_SINFO_DEFINED

typedef struct _lsc_sinfo {
	Sint32 sid;
    Sint8 fname[LSC_FNAME_MAX];
    void *dir;
    Sint32 ofst;
    Sint32 fsct;
    Sint32 stat;
    Sint32 rdsct;
} LSC_SINFO;

#endif
#ifndef LSC_FP_DEFINED
#define LSC_FP_DEFINED

typedef void	*LSC_FP;

#endif
#ifndef LSC_DEFINED
#define LSC_DEFINED

typedef struct _lsc_obj {
    Sint8       used;
    Sint8       stat;
    Sint8       rdflg;
    Sint8       lpflg;
    Sint8       pause;
    Sint8       rsv1;
    Sint16      rsv2;
    SJ          sj;
    SJCK        ck;
    Sint32      bufmin;
    Sint32      bsize;
    Sint32      wpos;
    Sint32      rpos;
    Sint32      nstm;
    LSC_FP      fp;
    Sint32      fsct;
    Sint32      reqsct;
    Sint32      errcnt;
    LSC_SINFO   sinfo[16];
} LSC_OBJ;

typedef LSC_OBJ *LSC;

#endif
#ifdef __cplusplus
#endif

void LSC_CallErrFunc(const Char8* msg, ...);

extern char D_0021EFE8[];

// src: DECOMPME bJRyR.c LSC_GetFlowLimit
Sint32 LSC_GetFlowLimit(LSC lsc)  {
    if (lsc == NULL) 
    {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL" */);
        
        return -1;
    }
    
    return lsc->bufmin;
}
