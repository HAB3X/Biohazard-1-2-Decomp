// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"

void MWSFD_SetFlowLimit(MwsfdPly *ply, int limit, int cap);

int MWSFD_IsEnableHndl(MwsfdPly *ply);

extern char D_00221468[];

// src: DW4 src/cri/mwplyprm.c mwPlyGetInputSj
SfdSj *mwPlyGetInputSj(MwsfdPly *ply)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221468 /* "E1122624: mwPlyGetInputSj: handle is invalid." */);
        return 0;
    }
    return ply->defSj;
}

/* The stream's byte rate (maxBps / 8, rounded down to whole 2 KiB sectors) times `ratio`, capped
 * at the input buffer size. */
// src: DW4 src/cri/mwplyprm.c mwPlySetReloadTime
void mwPlySetReloadTime(MwsfdPly *ply, float ratio)  {
    int cap = ply->inputBufSize;
    int limit = (float)((ply->cre.maxBps / 16384) << 11) * ratio;

    if (cap < limit) {
        limit = cap;
    }
    MWSFD_SetFlowLimit(ply, limit, cap);
}

extern char D_002214F8[]; /* the invalid-handle message */

/* The playback speed as a factor, set on the stream in thousandths, rounded down. */
// src: DW4 src/cri/mwplyprm.c mwPlySetFloatSpeed
void mwPlySetFloatSpeed(MwsfdPly *ply, float speed) {
    void *sfd;
    double rounded;
    int milli;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002214F8);
        return;
    }
    sfd = mwPlyGetSfdHn(ply);
    rounded = speed * 1000.0f + 0.5;
    milli = (int)rounded;
    SFD_SetSpeed(sfd, (milli > rounded) ? milli - 1 : milli);
}
