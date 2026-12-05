// cc: ee-gcc2.96 -O2
/* From a matched decomp.me scratch (decomp.me/scratch/sOUZH): sOUZH.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define TRUE	(1)

typedef int Sint32;

typedef Sint32 Bool;

#ifndef MWPLY_DEFINED
#define MWPLY_DEFINED
#endif

typedef struct {
    Sint32 status;
    void* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

// src: DECOMPME sOUZH.c SFH_AnlyMaxPlyLenAud
Bool SFH_AnlyMaxPlyLenAud(SfhObj* sfh, Sint32* max_ply_len_aud)  {
    Bool is_ok;
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *max_ply_len_aud = *(Sint32*)(data + 0x8);
        return TRUE;
    }
    return is_ok;
}
