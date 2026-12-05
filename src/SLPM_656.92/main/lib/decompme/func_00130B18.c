// cc: ee-gcc2.96 -O2 -G0
/* From a matched decomp.me scratch (decomp.me/scratch/1JC65): 1JC65.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define ADXSTM_GetCvdfsStat func_00130B18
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
	Sint32 bsize;
	Sint8 pauseflg;
	Sint8 rsv;
	Sint16 rsv2;
} ADXSTM_FILE;

typedef ADXSTM_FILE *ADXSTMF;

CVE_FS_ST cvFsGetStat(CVFS cvfs);

// src: DECOMPME 1JC65.c ADXSTM_GetCvdfsStat
void ADXSTM_GetCvdfsStat(ADXSTM stm, Sint32 *cvfsst)  {
    ADXSTMF stmf;

    stmf = stm;
    
    *cvfsst = cvFsGetStat(stmf->fp);
}
