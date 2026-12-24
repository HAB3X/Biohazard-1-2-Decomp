// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > mpvapi_1.c */
/* CRI MPV movie decoder: going to the next picture in a stream joint; and a call of PS2RNA, the CRI sound output.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the decoder (unpacker) turns packed sound data back into sound values;
   the error numbers and texts are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mpv.h"

extern char D_0021F630[]; /* "PS2RNA_SetTotalNumSmpl: not implemented\n" */
void scePrintf(const char *fmt, ...);
int MPVERR_SetCode(MpvHn *mpv, int code);

/* Would tell a sound output the sound's length; this console's output has no use for it and only prints a note for
   developers.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/ps2rna.c PS2RNA_SetTotalNumSmpl
void PS2RNA_SetTotalNumSmpl(void) {
    scePrintf(D_0021F630);
}

/* Skips forward in a pipe of movie data to the next place a picture can start: a picture, a group of pictures, or a
   sequence's start or end. Out: 0 when one was found; an error code for a bad decoder record or when the data ran
   out first.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvapi.c MPV_SkipFrmSj
int MPV_SkipFrmSj(MpvHn *mpv, SfdSj *sj) {
    int code;
    int kind;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return MPVERR_SetCode(0, 0xFF03020A);
    }
    code = 0xFF030305;
    for (;;) {
        kind = MPV_GoNextDelimSj(sj);
        if (kind == 0) {
            break;
        }
        if (kind & 0xCC) {
            code = 0;
            break;
        }
        if (MPV_MoveChunk(sj, 1, 4) != 4) {
            break;
        }
    }
    return MPVERR_SetCode(mpv, code);
}
