// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdusr.c.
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

int sfaoap_OutputServer(SfdPly *h);
void sfaoap_ChkPrepFlg(SfdPly *h);
void sfaoap_ChkTermFlg(SfdPly *h);
void sfaoap_InitInf(SfdAoap *iface);


// src: DW4 src/cri/sfdusr.c SFD_SetOutPan
void SFD_SetOutPan(void *sfd, int a, int b) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        sfd_ReportError(0, 0xFF0001A1);
        return;
    }
    if (SFSET_GetCond(h, 6) != 0) {
        h->trn[7].hn.aoap->setOutPan(h, a, b);
    }
}


// src: DW4 src/cri/sfdusr.c SFD_GetOutPan
int SFD_GetOutPan(void *sfd, int a) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        sfd_ReportError(0, 0xFF0001A2);
        return 0;
    }
    if (SFSET_GetCond(h, 6) == 0) {
        return 0;
    }
    return h->trn[7].hn.aoap->getOutPan(h, a);
}


// src: DW4 src/cri/sfdusr.c SFD_SetOutVol
void SFD_SetOutVol(void *sfd, int a) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        sfd_ReportError(0, 0xFF0001A3);
        return;
    }
    if (SFSET_GetCond(h, 6) != 0) {
        h->trn[7].hn.aoap->setOutVol(h, a);
    }
}


// src: DW4 src/cri/sfdusr.c SFD_GetOutVol
int SFD_GetOutVol(void *sfd) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        sfd_ReportError(0, 0xFF0001A4);
        return 0;
    }
    if (SFSET_GetCond(h, 6) == 0) {
        return 0;
    }
    return h->trn[7].hn.aoap->getOutVol(h);
}


// src: DW4 src/cri/sfdusr.c SFAOAP_SetSpeed
void SFAOAP_SetSpeed(void *sfd, int a) {
    SfdPly *h = sfd;
    void (*fn)(SfdPly *, int);
    if (SFSET_GetCond(h, 6) != 0) {
        fn = h->trn[7].hn.aoap->setSpeed;
        if (fn != 0) {
            fn(h, a);
        }
    }
}

int SFAOAP_Init(void);

int SFAOAP_Finish(void);

void SFAOAP_ExecServer(SfdPly *h);

int sfaoap_OutputServer(SfdPly *h);


// src: DW4 src/cri/sfdusr.c sfaoap_ChkPrepFlg
void sfaoap_ChkPrepFlg(SfdPly *h) {
    if (SFTRN_GetPrepFlg(h, 7) != 1 && SFBUF_GetPrepFlg(h, h->trn[7].bufIn) == 1) {
        SFTRN_SetPrepFlg(h, 7, 1);
    }
}

void sfaoap_ChkTermFlg(SfdPly *h);

int SFAOAP_Create(SfdPly *h);

void sfaoap_InitInf(SfdAoap *iface);

int SFAOAP_Destroy(void);

int SFAOAP_Standby(SfdPly *h);

int SFAOAP_Start(SfdPly *h);

int SFAOAP_Stop(SfdPly *h);

int SFAOAP_Pause(SfdPly *h, int value);

void SFAOAP_GetWrite(SfdPly *h);

void SFAOAP_AddWrite(SfdPly *h);

void SFAOAP_GetRead(SfdPly *h);

void SFAOAP_AddRead(SfdPly *h);

int SFAOAP_Seek(void);
