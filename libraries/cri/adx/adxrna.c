// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxrna.c */
/* CRI ADX sound output: calls passed on to the PS2 output library PS2RNA.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxrna.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   channel is one track of a sound, such as the left or the right; a pipe is CRI's queue of data (SJ) between two parts
   of the library, with two lanes: free room (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the sound player (ADXT) plays
   one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define ADXMSG_PrintErr scePrintf
#include "cri/adxrna.h"
#include "cri/adxmsg.h"

extern char D_0021C9A8[];

void ADXPS2_StartAux(void) __asm__("ADXPS2_BeginDolbyDigital");
void ADXPS2_StopAux(void) __asm__("ADXPS2_EndDolbyDigital");

/* Sets up the second processor's sound channels for a number of stereo and mono players. In: `nste`, `nmono`.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_SetupVoice
void ADXPS2_SetupVoice(int nste, int nmono) {
    PS2RNA_SetupVoice(nste, nmono);
}

/* Says how many sound values of one channel are waiting on this side to be sent across to the second processor.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_GetNumDataSjtmp
unsigned int ADXPS2_GetNumDataSjtmp(AdxtObj *adxt, int ch) {
    SfdSj *sj = adxt->rna->psj[ch]->sjuni;
    return (unsigned int)sj->vtbl->getNumData(sj, SJ_LIN_DATA) >> 1;
}

/* Says how many more sound values of one channel this side has room for.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_GetNumRoomSjtmp
unsigned int ADXPS2_GetNumRoomSjtmp(AdxtObj *adxt, int ch) {
    SfdSj *sj = adxt->rna->psj[ch]->sjuni;
    return (unsigned int)sj->vtbl->getNumData(sj, SJ_LIN_FREE) >> 1;
}

/* Says how many sound values of one channel are waiting on the second processor's side.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_GetNumDataSjiop
unsigned int ADXPS2_GetNumDataSjiop(AdxtObj *adxt, int ch) {
    return (unsigned int)SJRMT_GetNumData(adxt->rna->psj[ch]->sjrmt, SJ_LIN_DATA) >> 1;
}

/* Says how many more sound values of one channel the second processor's side has room for.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_GetNumRoomSjiop
unsigned int ADXPS2_GetNumRoomSjiop(AdxtObj *adxt, int ch) {
    return (unsigned int)SJRMT_GetNumData(adxt->rna->psj[ch]->sjrmt, SJ_LIN_FREE) >> 1;
}

/* Sends the output mode (mono, stereo and so on) to the second processor.
   Games: Both games; File 2 also has its own copy in adxrna_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_SendOutMode
void ADXPS2_SendOutMode(int outmode) {
    PS2RNA_RestoreIopSnd(outmode);
}

/* Switches the extra (Dolby) sound output on.
   Games: Both games; File 2 also has its own copy in adxrna_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_StartAux
void ADXPS2_StartAux(void) {
    PS2RNA_SetupDolby();
}

/* Switches the extra (Dolby) sound output off.
   Games: Both games; File 2 also has its own copy in adxrna_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_StopAux
void ADXPS2_StopAux(void) {
    PS2RNA_ShutdownDolby();
}

/* Sets whether a sound player's sound goes to the extra (Dolby) output.
   Games: Both games; File 2 also has its own copy in adxrna_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_SetStmType
void ADXPS2_SetStmType(AdxtObj *adxt, int sw) {
    PS2RNA_SetAuxSw(adxt->rna, sw);
}

/* Starts the sound output part, by starting this console's version of it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_Init
void ADXRNA_Init(void) {
    PS2RNA_Init();
}

/* Shuts the sound output part down.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_Finish
void ADXRNA_Finish(void) {
    PS2RNA_Finish();
}

/* Would register an error function for the sound output; this console's version registers none.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_EntryErrFunc
void ADXRNA_EntryErrFunc(AdxErrFunc func, void *obj) {
}

/* Makes a sound output that plays what arrives on the given pipes, one for each channel. In: `sjo`, the pipes;
   `maxnch`, the most channels.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_Create
Ps2Rna *ADXRNA_Create(SfdSj **sjo, int maxnch) {
    return PS2RNA_Create(sjo, maxnch);
}

/* Stops a sound output and frees it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_Destroy
void ADXRNA_Destroy(Ps2Rna *rna) {
    PS2RNA_SetPlaySw(rna, 0);
    PS2RNA_SetTransSw(rna, 0);
    PS2RNA_Destroy(rna);
}

/* Starts the whole sound output part (it takes no single output).
   Games: Both games; File 2 also has its own copy in adxrna_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_Start
void ADXRNA_Start(void) {
    PS2RNA_Start();
}

/* Stops a sound output.
   Games: Both games; File 2 also has its own copy in adxrna_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_Stop
void ADXRNA_Stop(Ps2Rna *rna) {
    PS2RNA_Stop(rna);
}

/* Switches a sound output's playing on or off.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_SetPlaySw
void ADXRNA_SetPlaySw(Ps2Rna *rna, int sw) {
    PS2RNA_SetPlaySw(rna, sw);
}

/* Gives how long a sound output has been playing, as a count of sound values and the number of values in a second.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_GetTime
void ADXRNA_GetTime(Ps2Rna *rna, int *ncount, int *tscale) {
    PS2RNA_GetTime(rna, ncount, tscale);
}

/* Says how much sound is waiting in a sound output to be heard.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_GetNumData
int ADXRNA_GetNumData(Ps2Rna *rna) {
    return PS2RNA_GetNumData(rna);
}

/* Says how much more sound a sound output has room for.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_GetNumRoom
int ADXRNA_GetNumRoom(Ps2Rna *rna) {
    return PS2RNA_GetNumRoom(rna);
}

/* Not made for this console: prints that for developers and halts.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_GetStat
void ADXRNA_GetStat(void) {
    ADXMSG_PrintErr(D_0021C9A8 /* "ADXRNA_GetStat: not implemented\n" */);
    for (;;) {
    }
}

/* Does one round of work for every sound output.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_ExecServer
void ADXRNA_ExecServer(void) {
    PS2RNA_ExecServer();
}

/* Calls this console's sound output for "set the starting position". No position is taken or passed; the console's
   output has no such setting and only prints that.
   Games: Both games; File 2 also has its own copy in adxrna_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_SetStartSmpl
void ADXRNA_SetStartSmpl(void) {
    PS2RNA_SetStartSmpl();
}

/* Sets how many channels a sound output plays.
   Games: Both games; File 2 also has its own copy in adxrna_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_SetNumChan
void ADXRNA_SetNumChan(Ps2Rna *rna, int nch) {
    PS2RNA_SetNumChan(rna, nch);
}

/* Sets a sound output's sampling rate.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_SetSfreq
void ADXRNA_SetSfreq(Ps2Rna *rna, int sfreq) {
    PS2RNA_SetSfreq(rna, sfreq);
}
