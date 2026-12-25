// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvapi_0_MPV_SkipFrm.c */
/* CRI MPV movie decoder: going to the next picture in memory.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   Words used here: a marker is the 4 bytes that start each header of a movie: 0, 0, 1 and one byte for its kind; a
   header is the short description in front of each part of a movie (the whole movie, a group of pictures, one picture);
   error numbers starting 0xFF are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define mpv_ReportError MPVERR_SetCode
#include "cri/mpv.h"

/* Finds where the next picture, group of pictures, main header or end marker starts in a block of movie data. In:
   `buf`, the block; `ofst`, where to put the offset (the block's length when there is none). Out: 0 when found; error
   0xFF030305 when not; 0xFF03020A for a record that is not a valid decoder. Nothing in the game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvapi.c MPV_SkipFrm
int MPV_SkipFrm(MpvHn *mpv, SfdSjChunk *buf, int *ofst) {
    char *data;
    int len;
    char *hit;
    int code;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020A);
    }
    data = buf->data;
    len = buf->len;
    /* 0xCC is the four kinds wanted added together (see MPV_CheckDelim): 128 the end marker, 64 the main header, 8 a
       group of pictures, 4 a picture. */
    hit = MPV_SearchDelim(data, len, 0xCC);
    code = 0xFF030305;
    if (hit == 0) {
        *ofst = len;
    } else {
        *ofst = hit - data;
        code = 0;
    }
    return mpv_ReportError(mpv, code);
}
