// cc: ee-gcc2.96 -O2
/* From a matched decomp.me scratch (decomp.me/scratch/8x5mt): 8x5mt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define MWSFSFX_GetSfxHn mwPlyGetSfdHn
#define SFX_SetOutZoffset SFD_SetSpeed
#define mwPlyFxSetOutZoffset func_00160660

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
	MWSFD_LUMIKEY_BLACK		= 0,
	MWSFD_LUMIKEY_WHITE		= 1,
	MWSFD_LUMIKEY_END
} MwsfdLumiKey;

typedef struct {
	struct MwsfdIf *vtbl;
    char _pad[0x3C];
    void* sfply; // SFPLY
    char _p2[0x44];
    void* sfx; // SFX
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

void *mwPlyGetSfdHn(MWPLY mwply);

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

typedef SFXA_OBJ *SFXA;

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

typedef SFXZ_OBJ *SFXZ;

typedef unsigned int undefined4;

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
    char _pad[0x60];
} SFX_OBJ;

typedef SFX_OBJ *SFX;

extern char D_002280C8[];

// src: DECOMPME 8x5mt.c mwPlyFxSetOutZoffset
void mwPlyFxSetOutZoffset(MWPLY mwply, Sint32 z_offset)  {
    SFX sfx;
    
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(D_002280C8 /* "E2011920: mwPlyFxSetOutZoffset: handle is invalid." */);
        return;
    }

    sfx = MWSFSFX_GetSfxHn(mwply);
    SFX_SetOutZoffset(sfx, z_offset);
}
