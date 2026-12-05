// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define mpv_ReportError MPVERR_SetCode
#define mpv_ResetErr scePrintf
#define mpv_err_global D_0021F630
#include "dw4/cri/mpv.h"
#include "dw4/cri/sj.h"

extern MpvErrObj mpv_err_global;

// src: DW4 src/cri/mpvapi.c mpv_InitLibErr
void mpv_InitLibErr(void) __asm__("PS2RNA_SetTotalNumSmpl");

void mpv_InitLibErr(void)  {
    mpv_ResetErr(&mpv_err_global);
}

void mpv_ResetErr(MpvErrObj *err);

int mpv_ReportError(MpvHn *mpv, int code);

/* As MPV_SkipFrm, skipping through a stream joint up to the delimiter. */
// src: DW4 src/cri/mpvapi.c MPV_SkipFrmSj
int MPV_SkipFrmSj(MpvHn *mpv, SfdSj *sj)  {
    int code;
    int kind;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020A);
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
    return mpv_ReportError(mpv, code);
}
