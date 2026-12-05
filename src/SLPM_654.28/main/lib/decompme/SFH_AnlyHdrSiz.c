// cc: ee-gcc2.96 -O2 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/krcqq): krcqq.c.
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

// src: DECOMPME krcqq.c SFH_AnlyHdrSiz
Bool SFH_AnlyHdrSiz(SfhObj* sfh, Sint32* hdr_size)  {
    Bool is_ok;
    Sint32* data = sfh->header_data + 0x80;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *hdr_size = *data;
        return TRUE;
    }
    return is_ok;
}
