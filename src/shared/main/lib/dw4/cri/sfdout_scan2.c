// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdout.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define SFTRN_SetTermFlg func_001779A0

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


// src: DW4 src/cri/sfdout.c SFVOM_Init
int SFVOM_Init(void) {
    return 0;
}


// src: DW4 src/cri/sfdout.c SFVOM_Finish
int SFVOM_Finish(void) {
    return 0;
}

int SFVOM_ExecServer(SfdPly *hn);


// src: DW4 src/cri/sfdout.c sfvom_ChkTermFlg
void sfvom_ChkTermFlg(SfdPly *hn) {
    if (SFTRN_GetTermFlg(hn, SFOUT_SLOT) != 1 && SFBUF_GetTermFlg(hn, hn->trn[SFOUT_SLOT].bufIn) == 1
        && sfvom_IsTerm(hn) != 0) {
        SFTRN_SetTermFlg(hn, SFOUT_SLOT, 1);
    }
}

int sfvom_IsTerm(SfdPly *hn);

void sfvom_ChkPrepFlg(SfdPly *hn);

int sfvom_IsPrepEnd(SfdPly *hn);

int sfvom_OutputServer(SfdPly *hn);

int SFVOM_Create(void);


// src: DW4 src/cri/sfdout.c SFVOM_Destroy
int SFVOM_Destroy(void) {
    return 0;
}

int SFVOM_Standby(void);

int SFVOM_Start(void);

int SFVOM_Stop(void);


// src: DW4 src/cri/sfdout.c SFVOM_Pause
int SFVOM_Pause(void) {
    return 0;
}

void SFVOM_GetWrite(SfdPly *hn);

void SFVOM_AddWrite(SfdPly *hn);

int SFVOM_GetRead(SfdPly *hn, SfdFrameInfo **data);

void SFVOM_AddRead(SfdPly *hn, SfdFrameInfo *frm);

int SFVOM_Seek(void);
