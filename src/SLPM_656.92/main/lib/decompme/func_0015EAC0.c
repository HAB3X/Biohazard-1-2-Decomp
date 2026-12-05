// cc: ee-gcc2.96 -O2
/* From a matched decomp.me scratch (decomp.me/scratch/GITdW): GITdW.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define MWSFLIB_SetSeekFlg func_0015EAC0

typedef unsigned char Uint8;

typedef signed char Sint8;

typedef short unsigned int Uint16;

typedef unsigned int Uint32;

typedef int Sint32;

typedef float Float32;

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
	void (*EntryErrFunc)(SJ sj, void (*func)(void *obj, Sint32 ecode), void *obj);
} SJ_IF;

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

#ifndef MWPLY_DEFINED
#define MWPLY_DEFINED

typedef struct {
	struct MwsfdIf *vtbl;
} MW_PLY_OBJ;

typedef MW_PLY_OBJ *MWPLY;

#endif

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

typedef unsigned int undefined4;

#define MAX_MWSFD_HANDLES 8

typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ Float32 vsync_frequency;
    /* 0x8  */ Sint32 disp_update_cycle;
    /* 0xC  */ Sint32 disp_latency;
    /* 0x10 */ MwsfdDecSvr decode_server;
    /* 0x14 */ undefined4 field_0x14;
    /* 0x18 */ undefined4 field_0x18;
    /* 0x1C */ undefined4 field_0x1C;
    /* 0x20 */ undefined4 field_0x20;
    /* 0x24 */ undefined4 field_0x24;
    /* 0x28 */ void* usr_malloc_fn;
    /* 0x2C */ void* usr_free_fn;
    /* 0x30 */ undefined4 field_0x30;
    /* 0x34 */ Sint32 seek_flg;
    /* 0x38 */ Sint32 use_pic_usr;
    /* 0x3C */ Sint32 pause_bdr;
    // ...
    /* 0x58 */ Sint32 mwsfd_svr_flg;
    // ...
    /* 0x64 */ Sint32 error_code;
    /* 0x68 */ MW_PLY_OBJ server_handles[MAX_MWSFD_HANDLES];
} MWSFD_LIBWORK;

MWSFD_LIBWORK* MWSFLIB_GetLibWorkPtr();

// src: DECOMPME GITdW.c MWSFLIB_SetSeekFlg
void MWSFLIB_SetSeekFlg(Sint32 seek_flg)  {
    MWSFLIB_GetLibWorkPtr()->seek_flg = seek_flg;
}
