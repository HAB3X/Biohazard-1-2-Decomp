// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvapi_0_MPV_SkipFrmSj.c */
/* CRI M2V movie decoder: going to the next picture in a stream joint. DW4's MPV decoder has the same code.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   Words used here: a pipe is CRI's queue of data (SJ) that carries movie data from one part of the library to the next;
   a marker is the 4 bytes that start each header of a movie: 0, 0, 1 and one byte for its kind; a header is the short
   description in front of each part of a movie (the whole movie, a group of pictures, one picture); error numbers
   starting 0xFF are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mpv.h"

// src: DW4 src/cri/mpvapi.c MPV_SkipFrmSj

/* Throws away movie data in a pipe up to the next picture, group of pictures, main header or end marker. Out: 0 when
   one was reached; error 0xFF030305 when the data ran out first; 0xFF03020A for a record that is not a valid MPEG-2
   decoder. It is the "skip a picture" entry of the picture decoder's table of MPEG-2 jobs (mpv_InstallHooks puts it
   there); nothing in the game runs that entry.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
int m2v_SkipFrm(M2vObj *hn, SfdSj *sj) {
    int code;
    int kind;

    if (M2VLIB_CheckHn(hn) != 0) {
        return M2VERR_SetCode(0, 0xFF03020A);
    }
    code = 0xFF030305;
    for (;;) {
        kind = MPV_GoNextDelimSj(sj);
        if (kind == 0) {
            break;
        }
        /* 0xCC: the end marker (128), the main header (64), a group of pictures (8) or a picture (4); see
           MPV_CheckDelim. Anything else is passed over, 4 bytes at a time. */
        if (kind & 0xCC) {
            code = 0;
            break;
        }
        if (MPV_MoveChunk(sj, 1, 4) != 4) {
            break;
        }
    }
    return M2VERR_SetCode(hn, code);
}
