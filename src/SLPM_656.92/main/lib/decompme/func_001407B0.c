// cc: ee-gcc2.96 -O2 -G0
/* From a matched decomp.me scratch (decomp.me/scratch/ahEF8): ahEF8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define SJRBF_CreateRmt func_001407B0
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

typedef enum 
{
	SJRMT_RBF_CREATE = 32,
	SJRMT_MEM_CREATE = 33,
	SJRMT_UNI_CREATE = 34,
	SJRMT_DESTROY = 35,
	SJRMT_GET_UUID = 36,
	SJRMT_RESET = 37,
	SJRMT_GET_CHUNK = 38,
	SJRMT_UNGET_CHUNK = 39,
	SJRMT_PUT_CHUNK = 40,
	SJRMT_GET_NUM_DATA = 41,
	SJRMT_IS_GET_CHUNK = 42,
	SJRMT_INIT = 43,
	SJRMT_FINISH = 44,
	SJRMT_CMD_END = 45
} SJRMT_CMD;

Sint32 DTX_CallUrpc(Sint32 fno, Sint32 *in, Sint32 nin, Sint32 *out, Sint32 nout);

extern Sint32 sjrmt_rbuf[4];

extern Sint32 sjrmt_sbuf[4];

// src: DECOMPME ahEF8.c SJRBF_CreateRmt
SJ SJRBF_CreateRmt(Sint8 *buf, Sint32 bsize, Sint32 xsize)  {
    sjrmt_sbuf[0] = (Sint32)buf;
    sjrmt_sbuf[1] = bsize;
    sjrmt_sbuf[2] = xsize;
    
    DTX_CallUrpc(SJRMT_RBF_CREATE, sjrmt_sbuf, 3, sjrmt_rbuf, 1);
    
    return (SJ)sjrmt_rbuf[0];
}
