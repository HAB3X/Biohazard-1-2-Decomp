// cc: ee-gcc2.96 -O2 -g2
/* FILE 1 ONLY | libraries > cri > sofdec > SFH_AnlyHdrToolInf_f1.c */
/* CRI Sofdec movies: the tool information in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/2M24x).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define TRUE	(1)

typedef int Sint32;
typedef Sint32 Bool;

typedef struct {
    Sint32 status;
    void* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

typedef struct {
    char buffer[0x20];
} SfhToolInfo;

/* Copies the text naming the tool that made the movie out of its header, with an ending zero byte added. Runs from
   SFH_AnlyHdrToolVer, as a movie starts. Out: 1 when copied; 0 when there is no valid header.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DECOMPME 2M24x.c SFH_AnlyHdrToolInf
Bool SFH_AnlyHdrToolInf(SfhObj* sfh, SfhToolInfo* tool_inf) {
    Bool is_ok;
    /* The values this reads start 96 bytes into the movie file's header (0x60). */
    SfhToolInfo* data = sfh->header_data + 0x60;
    is_ok = isEffectiveObj(sfh);
    if (is_ok) {
        is_ok = TRUE;
        memset(tool_inf, 0, sizeof(SfhToolInfo) + 1);
        *tool_inf = *data;
    }
    return is_ok;
}
