// cc: ee-gcc2.96 -O2 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/2M24x): 2M24x.c.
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

typedef struct {
    char buffer[0x20];
} SfhToolInfo;

// src: DECOMPME 2M24x.c SFH_AnlyHdrToolInf
Bool SFH_AnlyHdrToolInf(SfhObj* sfh, SfhToolInfo* tool_inf)  {
    Bool is_ok;
    SfhToolInfo* data = sfh->header_data + 0x60;
    is_ok = isEffectiveObj(sfh);
    if (is_ok) {
        is_ok = TRUE;
        memset(tool_inf, 0, sizeof(SfhToolInfo) + 1);
        *tool_inf = *data;
    }
    return is_ok;
}
