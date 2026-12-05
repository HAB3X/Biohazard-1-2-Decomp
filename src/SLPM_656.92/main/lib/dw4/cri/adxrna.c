// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxrna.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */

#define ADXPS2_RestoreIopSnd func_0012C2D8
#define ADXPS2_SendOutMode func_0012C290
#define ADXPS2_StartAux func_0012C2A8
#define ADXPS2_StopAux func_0012C2C0
#define ADXRNA_SetStartSmpl func_0012C470
#define ADXRNA_Start func_0012C378
#define ADXRNA_Stop func_0012C390
#define PS2RNA_SetNumChan func_0013EC38
#define PS2RNA_SetStartSmpl func_0013EC18
#define PS2RNA_Start func_0013E848
#include "dw4/cri/adxrna.h"
#include "dw4/cri/adxmsg.h"

// src: DW4 src/cri/adxrna.c ADXPS2_SendOutMode
void ADXPS2_SendOutMode(int outmode)  {
    PS2RNA_SendOutMode(outmode);
}

// src: DW4 src/cri/adxrna.c ADXPS2_StartAux
void ADXPS2_StartAux(void)  {
    PS2RNA_StartAux();
}

// src: DW4 src/cri/adxrna.c ADXPS2_StopAux
void ADXPS2_StopAux(void)  {
    PS2RNA_StopAux();
}

// src: DW4 src/cri/adxrna.c ADXPS2_RestoreIopSnd
void ADXPS2_RestoreIopSnd(AdxtObj *adxt, int sw)  {
    PS2RNA_SetAuxSw(adxt->rna, sw);
}

// src: DW4 src/cri/adxrna.c ADXRNA_Start
void ADXRNA_Start(void)  {
    PS2RNA_Start();
}

// src: DW4 src/cri/adxrna.c ADXRNA_Stop
void ADXRNA_Stop(Ps2Rna *rna)  {
    PS2RNA_Stop(rna);
}

// src: DW4 src/cri/adxrna.c ADXRNA_SetStartSmpl
void ADXRNA_SetStartSmpl(void)  {
    PS2RNA_SetStartSmpl();
}

// src: DW4 src/cri/adxrna.c ADXRNA_SetNumChan
void ADXRNA_SetNumChan(Ps2Rna *rna, int nch)  {
    PS2RNA_SetNumChan(rna, nch);
}
