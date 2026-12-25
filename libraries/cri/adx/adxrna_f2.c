// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxrna_f2.c */
/* CRI ADX sound output: calls passed on to the PS2 output library PS2RNA.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxrna.c.
   Words used here: a channel is one track of a sound, such as the left or the right; the sound player (ADXT) plays one
   sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define ADXPS2_StartAux func_0012C2A8
#define ADXPS2_StopAux func_0012C2C0
#include "cri/adxrna.h"

/* Sends the output mode (mono, stereo and so on) to the second processor (the IOP, which drives the sound chip). No
   code in File 2 calls it.
   Name: from Digimon World 4's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_SendOutMode
void ADXPS2_SendOutMode(int outmode) {
    PS2RNA_RestoreIopSnd(outmode);
}

/* Switches the Dolby Digital output on: surround sound sent out of the console's optical socket to a home cinema
   amplifier. No code in File 2 calls it.
   Name: from Digimon World 4's decomp; CRI's own name for it is ADXPS2_BeginDolbyDigital (Capcom Fighting
   Evolution's symbol table; adxrna.c links File 1's copy under it).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_StartAux
void ADXPS2_StartAux(void) {
    PS2RNA_SetupDolby();
}

/* Switches the Dolby Digital output off (see ADXPS2_StartAux). No code in File 2 calls it.
   Name: from Digimon World 4's decomp; CRI's own name for it is ADXPS2_EndDolbyDigital (Capcom Fighting
   Evolution's symbol table; adxrna.c links File 1's copy under it).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_StopAux
void ADXPS2_StopAux(void) {
    PS2RNA_ShutdownDolby();
}

/* Sets whether a sound player's sound goes to the Dolby Digital output (`sw` 1) or the ordinary one (0). No code in
   File 2 calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_SetStmType
void ADXPS2_SetStmType(AdxtObj *adxt, int sw) {
    PS2RNA_SetAuxSw(adxt->rna, sw);
}

/* Starts the whole sound output part (it takes no single output). No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_Start
void ADXRNA_Start(void) {
    PS2RNA_Start();
}

/* Stops a sound output: the sound it holds is no longer played. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_Stop
void ADXRNA_Stop(Ps2Rna *rna) {
    PS2RNA_Stop(rna);
}

/* Calls the PlayStation 2 sound output's "set the starting position". No position is taken or passed; that output has
   no such setting and only prints so. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_SetStartSmpl
void ADXRNA_SetStartSmpl(void) {
    PS2RNA_SetStartSmpl();
}

/* Sets how many channels a sound output plays (1 for mono, 2 for stereo: left and right). The sound player sets it from
   the sound's header when it reads one (adxt_stat_decinfo).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_SetNumChan
void ADXRNA_SetNumChan(Ps2Rna *rna, int nch) {
    PS2RNA_SetNumChan(rna, nch);
}
