// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */

#define MWSFLSC_GetStat func_001626B8
#define MWSFLSC_GetStmRdSct func_00162718
#define MWSFLSC_GetStmStat func_00162700
#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxf.h"

char *MWSFLSC_GetStmFname(MwsfdPly *ply, int id);

// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStat
int MWSFLSC_GetStat(MwsfdPly *ply)  {
    return LSC_GetStat(ply->lsc);
}

// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStmFname
char *MWSFLSC_GetStmFname(MwsfdPly *ply, int id)  {
    return LSC_GetStmFname(ply->lsc, id);
}

// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStmStat
int MWSFLSC_GetStmStat(MwsfdPly *ply, int id)  {
    return LSC_GetStmStat(ply->lsc, id);
}

// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStmRdSct
int MWSFLSC_GetStmRdSct(MwsfdPly *ply, int id)  {
    return LSC_GetStmRdSct(ply->lsc, id);
}

// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetFlowLimit
void MWSFLSC_GetFlowLimit(MwsfdPly *ply, int *min)  {
    *min = LSC_GetFlowLimit(ply->lsc);
}
