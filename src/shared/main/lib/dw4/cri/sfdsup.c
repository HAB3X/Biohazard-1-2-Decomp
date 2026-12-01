// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdsup.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sfd.h"

int sfsup_Init(void);

int sfsup_Finish(void);


// src: DW4 src/cri/sfdsup.c sfsup_ExecServer
int sfsup_ExecServer(SfdPly *hn) {
    SFBUF_SetPrepFlg(hn, hn->trn[0].bufOut[0], 1);
    return 0;
}

int sfsup_Create(void);

int sfsup_Destroy(void);

int sfsup_Prep(void);

int sfsup_Start(void);

int sfsup_Stop(void);

int sfsup_Pause(void);

void sfsup_GetWrite(SfdPly *hn, SfdBufStat *stat);


// src: DW4 src/cri/sfdsup.c sfsup_AddWrite
void sfsup_AddWrite(SfdPly *hn, int len, int tail) {
    SFBUF_RingAddWrite(hn, hn->trn[0].bufOut[0], len, tail);
}

void sfsup_GetRead(SfdPly *hn);

void sfsup_AddRead(SfdPly *hn);

int sfsup_LoadRec(void);
