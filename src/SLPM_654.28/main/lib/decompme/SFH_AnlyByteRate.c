// cc: ee-gcc2.96 -O2 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/EPPaC): EPPaC.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define FALSE	(0)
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

// src: DECOMPME EPPaC.c SFH_AnlyByteRate
Bool SFH_AnlyByteRate(SfhObj* sfh, Sint32* byte_rate)  {
    Bool is_ok;
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        if (sfh->sfm_version < 0x6E) {
            return FALSE;
        }
        *byte_rate = *(Sint32*)(data + 0x4);
        return TRUE;
    }
    return is_ok;
}
