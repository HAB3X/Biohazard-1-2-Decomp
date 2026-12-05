// cc: ee-gcc2.96 -O2 -G0 -g3
/* From a matched decomp.me scratch (decomp.me/scratch/QxXsS): QxXsS.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define MWSFD_GetAdxtHn MWSFD_GetFrmSync
#define mwPlyGetAdxtHn func_0015D4E0
#define NULL ((void *)0)

typedef unsigned char Uint8;

typedef signed char Sint8;

typedef short unsigned int Uint16;

typedef unsigned int Uint32;

typedef int Sint32;

typedef Sint32 Bool;

typedef char Char8;

typedef void* ADXT;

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

typedef struct {
	struct MwsfdIf *vtbl;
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

ADXT mwPlyGetAdxtHn(MWPLY mwply);

extern char f2_D_002274A0[];

// src: DECOMPME QxXsS.c mwPlyGetAdxtHn
ADXT mwPlyGetAdxtHn(MWPLY mwply)  {
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(f2_D_002274A0 /* "E1122639: mwPlyGetAdxtHn: handle is invalid." */);
        return NULL;
    }
    return MWSFD_GetAdxtHn(mwply);
}
