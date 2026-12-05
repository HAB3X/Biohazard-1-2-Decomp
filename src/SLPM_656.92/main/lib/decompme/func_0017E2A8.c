// cc: ee-gcc2.96 -O2 -G0
/* From a matched decomp.me scratch (decomp.me/scratch/YjAyx): YjAyx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define SUD_AnalyTypeCcs func_0017E2A8
#define FALSE	(0)

typedef int Sint32;

typedef Sint32 Bool;

extern char D_00229DC8[];

// src: DECOMPME YjAyx.c SUD_AnalyTypeCcs
Bool SUD_AnalyTypeCcs(void* usr_data, Sint32 usr_data_size)  {
    if (!usr_data || (usr_data_size < 0)) {
        return FALSE;
    }
    return strncmp(usr_data + 0x13, D_00229DC8 /* "C" */, 1) == 0;
}
