// cc: ee-gcc2.96 -O2 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/iu8hx): iu8hx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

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

// src: DECOMPME iu8hx.c SFH_AnlyHdrToolVer
Bool SFH_AnlyHdrToolVer(SfhObj* sfh, Sint32 major_version, Sint32 minor_version)  {
    SfhToolInfo tool_inf;
    char pad[0x10]; // Maybe part of SfhToolInfo
    Bool is_ok;

    is_ok = SFH_AnlyHdrToolInf(sfh, &tool_inf);
    if (is_ok) {
        is_ok = getToolVer(&tool_inf, major_version, minor_version) != 0;
    }
    return is_ok;
}
