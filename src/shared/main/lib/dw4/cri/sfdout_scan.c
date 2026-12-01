// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdout.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

#define SFOUT_SLOT 6

int sfvom_IsTerm(SfdPly *hn);
int sfvom_IsPrepEnd(SfdPly *hn);
int sfvom_OutputServer(SfdPly *hn);
void sfvom_ChkTermFlg(SfdPly *hn);
void sfvom_ChkPrepFlg(SfdPly *hn);

int SFVOM_Init(void);

int SFVOM_Finish(void);

int SFVOM_ExecServer(SfdPly *hn);

void sfvom_ChkTermFlg(SfdPly *hn);

int sfvom_IsTerm(SfdPly *hn);


// src: DW4 src/cri/sfdout.c sfvom_ChkPrepFlg
void sfvom_ChkPrepFlg(SfdPly *hn) {
    if (SFTRN_GetPrepFlg(hn, SFOUT_SLOT) != 1 && SFBUF_GetPrepFlg(hn, hn->trn[SFOUT_SLOT].bufIn) == 1
        && sfvom_IsPrepEnd(hn) != 0) {
        SFTRN_SetPrepFlg(hn, SFOUT_SLOT, 1);
    }
}

int sfvom_IsPrepEnd(SfdPly *hn);

int sfvom_OutputServer(SfdPly *hn);

int SFVOM_Create(void);

int SFVOM_Destroy(void);

int SFVOM_Standby(void);

int SFVOM_Start(void);

int SFVOM_Stop(void);

int SFVOM_Pause(void);

void SFVOM_GetWrite(SfdPly *hn);

void SFVOM_AddWrite(SfdPly *hn);


/* Only while playing, and only data whose time has come. */
// src: DW4 src/cri/sfdout.c SFVOM_GetRead
int SFVOM_GetRead(SfdPly *hn, SfdFrameInfo **data) {
    int result;

    if ((unsigned int)(hn->stat - 3) >= 2) {
        *data = 0;
        return 0;
    }
    result = SFBUF_VfrmGetRead(hn, hn->trn[SFOUT_SLOT].bufIn, data);
    if (result != 0) {
        return result;
    }
    result = SFTIM_IsGetFrmTime(hn, *data);
    if (result == 0) {
        *data = 0;
        return result;
    }
    return 0;
}

void SFVOM_AddRead(SfdPly *hn, SfdFrameInfo *frm);

int SFVOM_Seek(void);
