// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxz_scan2.c */
/* CRI SFX, depth part (SFXZ): a frame's range of depths.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxz.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/stdio_2.h"
#include "cri/sj.h"

void sfxzmv_GetZfrmInf(SfxZHn *zhn, char *tag, char *endtag, char **data, int *size);

extern char D_002230D0[];
extern char D_002230E0[];
extern char D_002230E8[];
extern char D_002230F0[];
extern char D_002230F8[];

/* Reads one picture's nearest and farthest depth from a depth movie's tagged information. The information is text:
   one entry gives the length of a picture's line, and the lines themselves hold three numbers each in hexadecimal.
   With no information the range is "everything" (0 to the largest number).
   Name: CRI's, from Monster Hunter's symbol list. The depth table builders and the movie player (SFX_GetZfrmRange) ask
   it for each picture of a depth movie.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c SFXZ_GetZfrmRange
void SFXZ_GetZfrmRange(SfxZHn *zhn, int frame, int *first, int *second) {
    char *p;
    int len;
    int n;
    int x;
    int y;
    int z;
    char *str;
    sfxzmv_GetZfrmInf(zhn, D_002230E0 /* "ZMFSIZE" */, D_002230D0 /* "SFXINFE" */, &p, &len);
    if (p == 0) {
        *first = 0;
        *second = 0x7FFFFFFF;
        return;
    }
    sscanf(p, D_002230E8 /* "%x" */, &n);
    sfxzmv_GetZfrmInf(zhn, D_002230F0 /* "ZMFDATA" */, D_002230D0 /* "SFXINFE" */, &p, &len);
    str = p;
    if (str == 0) {
        *first = 0x7FFFFFFF; /* @bug: *second is left unset. */
        return;
    }
    sscanf(str + n * frame, D_002230F8 /* "%x %x %x" */, &x, &y, &z);
    *first = y;
    *second = z;
}

/* Finds one named entry in the per-picture group of a depth movie's tagged information: where it is and how long;
   nothing and 0 when there is no such group.
   Name: CRI's, from Monster Hunter's symbol list. SFXZ_GetZfrmRange calls it for each picture of a depth movie.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c sfxzmv_GetZfrmInf (given there as C in a comment)
void sfxzmv_GetZfrmInf(SfxZHn *zhn, char *tag, char *endtag, char **data, int *size) {
    SfxChunk *vfrm = &zhn->vfrm;
    SfdSjChunk in;
    SfdSjChunk out;

    if (vfrm->valid != 1 || vfrm->data == 0) {
        *data = 0;
        *size = 0;
        return;
    }
    in.data = vfrm->data;
    in.len = vfrm->size;
    SJ_SearchTag(&in, tag, endtag, &out);
    *data = out.data;
    *size = out.len;
}
