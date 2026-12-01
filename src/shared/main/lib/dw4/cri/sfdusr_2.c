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
void sfaoap_InitInf(SfdAoap *iface) __asm__("SFBUF_Finish");
void sfaoap_InitInf(SfdAoap *iface);

void SFD_SetOutPan(void *sfd, int a, int b);

int SFD_GetOutPan(void *sfd, int a);

void SFD_SetOutVol(void *sfd, int a);

int SFD_GetOutVol(void *sfd);

void SFAOAP_SetSpeed(void *sfd, int a);

int SFAOAP_Init(void);

int SFAOAP_Finish(void);

void SFAOAP_ExecServer(SfdPly *h);

int sfaoap_OutputServer(SfdPly *h);

void sfaoap_ChkPrepFlg(SfdPly *h);

void sfaoap_ChkTermFlg(SfdPly *h);

int SFAOAP_Create(SfdPly *h);


// src: DW4 src/cri/sfdusr.c sfaoap_InitInf
void sfaoap_InitInf(SfdAoap *iface) {
}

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
