// cc: ee-gcc2.96 -O2
/* From a matched decomp.me scratch (decomp.me/scratch/xA8Ur): xA8Ur.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define sfxa_work sfxa_lib

typedef int Sint32;

typedef Sint32 Bool;

typedef enum {
	MWSFD_LUMIKEY_BLACK		= 0,
	MWSFD_LUMIKEY_WHITE		= 1,
	MWSFD_LUMIKEY_END
} MwsfdLumiKey;

#ifndef MWPLY_DEFINED
#define MWPLY_DEFINED
#endif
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

extern SFXA_LIBWORK sfxa_work;

// src: DECOMPME xA8Ur.c sfxalp_InitLibWork
void sfxalp_InitLibWork(void)  {
    memset(&sfxa_work, 0, sizeof(SFXA_LIBWORK));
    sfxa_work.num_handles = MAX_SFXA_HANDLES;
}
