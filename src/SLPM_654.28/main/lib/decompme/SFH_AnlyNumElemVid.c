// cc: ee-gcc2.96 -O2
/* From a matched decomp.me scratch (decomp.me/scratch/k2Nus): k2Nus.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define TRUE	(1)

typedef unsigned char Uint8;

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

// src: DECOMPME k2Nus.c SFH_AnlyNumElemVid
Bool SFH_AnlyNumElemVid(SfhObj* sfh, Sint32* num_elem_vid)  {
    Bool is_ok;
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *num_elem_vid = *(Uint8*)(data + 0x2);
        return TRUE;
    }
    return is_ok;
}
