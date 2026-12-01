// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdusr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

int sfaoap_OutputServer(SfdPly *h);
void sfaoap_ChkPrepFlg(SfdPly *h);
void sfaoap_ChkTermFlg(SfdPly *h);
void sfaoap_InitInf(SfdAoap *iface);

void SFD_SetOutPan(void *sfd, int a, int b);

int SFD_GetOutPan(void *sfd, int a);

void SFD_SetOutVol(void *sfd, int a);

int SFD_GetOutVol(void *sfd);

void SFAOAP_SetSpeed(void *sfd, int a);


// src: DW4 src/cri/sfdusr.c SFAOAP_Init
int SFAOAP_Init(void) {
    return 0;
}


// src: DW4 src/cri/sfdusr.c SFAOAP_Finish
int SFAOAP_Finish(void) {
    return 0;
}


// src: DW4 src/cri/sfdusr.c SFAOAP_ExecServer
void SFAOAP_ExecServer(SfdPly *h) {
    if (SFSET_GetCond(h, 6) != 0) {
        sfaoap_OutputServer(h);
    }
}


// src: DW4 src/cri/sfdusr.c sfaoap_OutputServer
int sfaoap_OutputServer(SfdPly *h) {
    sfaoap_ChkPrepFlg(h);
    sfaoap_ChkTermFlg(h);
    return 0;
}

void sfaoap_ChkPrepFlg(SfdPly *h);

void sfaoap_ChkTermFlg(SfdPly *h);

int SFAOAP_Create(SfdPly *h);


// src: DW4 src/cri/sfdusr.c sfaoap_InitInf
void sfaoap_InitInf(SfdAoap *iface) {
}

int SFAOAP_Destroy(void);


// src: DW4 src/cri/sfdusr.c SFAOAP_Standby
int SFAOAP_Standby(SfdPly *h) {
    if (SFSET_GetCond(h, 6) != 0) {
        SFTRN_CallTrtTrif(h, 3, 5, 0, 0);
    }
}


// src: DW4 src/cri/sfdusr.c SFAOAP_Start
int SFAOAP_Start(SfdPly *h) {
    if (SFSET_GetCond(h, 6) != 0) {
        SFTRN_CallTrtTrif(h, 3, 6, 0, 0);
    }
}


// src: DW4 src/cri/sfdusr.c SFAOAP_Stop
int SFAOAP_Stop(SfdPly *h) {
    if (SFSET_GetCond(h, 6) != 0) {
        SFTRN_CallTrtTrif(h, 3, 7, 0, 0);
    }
}


/* matching construct: manual — declared int with no return statement (implicit-int style), which keeps the final call a jal */
// src: DW4 src/cri/sfdusr.c SFAOAP_Pause
int SFAOAP_Pause(SfdPly *h, int value) {
    if (SFSET_GetCond(h, 6) != 0) {
        SFTRN_CallTrtTrif(h, 3, 8, value, 0);
    }
}


// src: DW4 src/cri/sfdusr.c SFAOAP_GetWrite
void SFAOAP_GetWrite(SfdPly *h) {
    sfd_ReportError(h, 0xFF000A01);
}


// src: DW4 src/cri/sfdusr.c SFAOAP_AddWrite
void SFAOAP_AddWrite(SfdPly *h) {
    sfd_ReportError(h, 0xFF000A01);
}


// src: DW4 src/cri/sfdusr.c SFAOAP_GetRead
void SFAOAP_GetRead(SfdPly *h) {
    sfd_ReportError(h, 0xFF000A01);
}


// src: DW4 src/cri/sfdusr.c SFAOAP_AddRead
void SFAOAP_AddRead(SfdPly *h) {
    sfd_ReportError(h, 0xFF000A01);
}


// src: DW4 src/cri/sfdusr.c SFAOAP_Seek
int SFAOAP_Seek(void) {
    return 0;
}
