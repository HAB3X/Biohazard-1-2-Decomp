// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxrna_f2.c */
/* CRI ADX sound output: calls passed on to the PS2 output library PS2RNA.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxrna.c.
   Words used here: a channel is one track of a sound, such as the left or the right; the sound player (ADXT) plays one
   sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define ADXPS2_SetStmType func_0012C2D8
#define ADXPS2_SendOutMode func_0012C290
#define ADXPS2_StartAux func_0012C2A8
#define ADXPS2_StopAux func_0012C2C0
#define ADXRNA_SetStartSmpl func_0012C470
#define ADXRNA_Start func_0012C378
#define ADXRNA_Stop func_0012C390
#include "cri/adxrna.h"

/* Sends the output mode (mono, stereo and so on) to the second processor.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_SendOutMode
void ADXPS2_SendOutMode(int outmode) {
    PS2RNA_RestoreIopSnd(outmode);
}

/* Switches the extra (Dolby) sound output on.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_StartAux
void ADXPS2_StartAux(void) {
    PS2RNA_SetupDolby();
}

/* Switches the extra (Dolby) sound output off.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_StopAux
void ADXPS2_StopAux(void) {
    PS2RNA_ShutdownDolby();
}

/* Sets whether a sound player's sound goes to the extra (Dolby) output.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_SetStmType
void ADXPS2_SetStmType(AdxtObj *adxt, int sw) {
    PS2RNA_SetAuxSw(adxt->rna, sw);
}

/* Starts the whole sound output part (it takes no single output).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_Start
void ADXRNA_Start(void) {
    PS2RNA_Start();
}

/* Stops a sound output.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_Stop
void ADXRNA_Stop(Ps2Rna *rna) {
    PS2RNA_Stop(rna);
}

/* Calls this console's sound output for "set the starting position". No position is taken or passed; the console's
   output has no such setting and only prints that.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_SetStartSmpl
void ADXRNA_SetStartSmpl(void) {
    PS2RNA_SetStartSmpl();
}

/* Sets how many channels a sound output plays.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_SetNumChan
void ADXRNA_SetNumChan(Ps2Rna *rna, int nch) {
    PS2RNA_SetNumChan(rna, nch);
}
