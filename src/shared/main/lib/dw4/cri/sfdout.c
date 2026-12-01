// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdout.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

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


// src: DW4 src/cri/sfdout.c SFVOM_ExecServer
int SFVOM_ExecServer(SfdPly *hn) {
    int result;

    if (SFSET_GetCond(hn, 5) == 0) {
        return 0;
    }
    sfvom_ChkTermFlg(hn);
    result = sfvom_OutputServer(hn);
    sfvom_ChkPrepFlg(hn);
    return result;
}

void sfvom_ChkTermFlg(SfdPly *hn);


// src: DW4 src/cri/sfdout.c sfvom_IsTerm
int sfvom_IsTerm(SfdPly *hn) {
    if (SFSET_GetCond(hn, 15) == 0) {
        return 1;
    }
    return SFTIM_IsVideoTerm(hn) != 0;
}

void sfvom_ChkPrepFlg(SfdPly *hn);


// src: DW4 src/cri/sfdout.c sfvom_IsPrepEnd
int sfvom_IsPrepEnd(SfdPly *hn) {
    return 1;
}


// src: DW4 src/cri/sfdout.c sfvom_OutputServer
int sfvom_OutputServer(SfdPly *hn) {
    return 0;
}


// src: DW4 src/cri/sfdout.c SFVOM_Create
int SFVOM_Create(void) {
    return 0;
}

int SFVOM_Destroy(void);

int SFVOM_Standby(void);

int SFVOM_Start(void);

int SFVOM_Stop(void);

int SFVOM_Pause(void);

void SFVOM_GetWrite(SfdPly *hn);

void SFVOM_AddWrite(SfdPly *hn);

int SFVOM_GetRead(SfdPly *hn, SfdFrameInfo **data);

void SFVOM_AddRead(SfdPly *hn, SfdFrameInfo *frm);

int SFVOM_Seek(void);
