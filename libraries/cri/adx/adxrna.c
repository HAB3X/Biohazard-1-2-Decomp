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

/* Sets up the sound chip's voices for a number of sound players (CRI's players of one sound each, not the game's
   players). In: `nste`, how many stereo players (two channels: left and right); `nmono`, how many one-channel players.
   It runs on the second processor (the IOP, the console's input-output processor, which also drives the sound chip).
   The game calls it once at start-up, after it restarts that processor (reset_iop_and_init_usb).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_SetupVoice
void ADXPS2_SetupVoice(int nste, int nmono) {
    PS2RNA_SetupVoice(nste, nmono);
}

/* Says how many sound values (samples, see the file top) of one channel wait on the main processor's side to be sent
   across to the second processor (the IOP, which drives the sound chip). The pipe counts bytes; each value is 2 bytes,
   so `>> 1` halves the count. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_GetNumDataSjtmp
unsigned int ADXPS2_GetNumDataSjtmp(AdxtObj *adxt, int ch) {
    SfdSj *sj = adxt->rna->psj[ch]->sjuni;
    return (unsigned int)sj->vtbl->getNumData(sj, SJ_LIN_DATA) >> 1;
}

/* Says how many more sound values of one channel the main processor's side has room for (bytes halved: 2 bytes a
   value). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_GetNumRoomSjtmp
unsigned int ADXPS2_GetNumRoomSjtmp(AdxtObj *adxt, int ch) {
    SfdSj *sj = adxt->rna->psj[ch]->sjuni;
    return (unsigned int)sj->vtbl->getNumData(sj, SJ_LIN_FREE) >> 1;
}

/* Says how many sound values of one channel wait on the second processor's side (the IOP, which drives the sound chip)
   to be played (bytes halved: 2 bytes a value). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_GetNumDataSjiop
unsigned int ADXPS2_GetNumDataSjiop(AdxtObj *adxt, int ch) {
    return (unsigned int)SJRMT_GetNumData(adxt->rna->psj[ch]->sjrmt, SJ_LIN_DATA) >> 1;
}

/* Says how many more sound values of one channel the second processor's side has room for (bytes halved: 2 bytes a
   value). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_GetNumRoomSjiop
unsigned int ADXPS2_GetNumRoomSjiop(AdxtObj *adxt, int ch) {
    return (unsigned int)SJRMT_GetNumData(adxt->rna->psj[ch]->sjrmt, SJ_LIN_FREE) >> 1;
}

/* Sends the output mode (mono, stereo and so on) to the second processor (the IOP, which drives the sound chip). No
   code in either game calls it.
   Name: from Digimon World 4's decomp.
   How the games differ: File 2 also has its own copy in adxrna_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_SendOutMode
void ADXPS2_SendOutMode(int outmode) {
    PS2RNA_RestoreIopSnd(outmode);
}

/* Switches the Dolby Digital output on: surround sound for a home cinema amplifier. No code in either game calls it.
   Name: from Digimon World 4's decomp; its link name ADXPS2_BeginDolbyDigital is CRI's own, from Capcom
   Fighting Evolution's symbol table.
   How the games differ: File 2 also has its own copy in adxrna_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_StartAux
void ADXPS2_StartAux(void) {
    PS2RNA_SetupDolby();
}

/* Switches the Dolby Digital output off (see ADXPS2_StartAux). No code in either game calls it.
   Name: from Digimon World 4's decomp; its link name ADXPS2_EndDolbyDigital is CRI's own, from Capcom
   Fighting Evolution's symbol table.
   How the games differ: File 2 also has its own copy in adxrna_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_StopAux
void ADXPS2_StopAux(void) {
    PS2RNA_ShutdownDolby();
}

/* Sets whether a sound player's sound goes to the Dolby Digital output (`sw` 1) or the ordinary one (0). No code in
   either game calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adxrna_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXPS2_SetStmType
void ADXPS2_SetStmType(AdxtObj *adxt, int sw) {
    PS2RNA_SetAuxSw(adxt->rna, sw);
}

/* Starts the sound output part of the library (RNA: the part that sends finished sound to the speakers), by starting
   the PlayStation 2 version of it (PS2RNA). The sound player calls it when it starts (ADXT_Init).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_Init
void ADXRNA_Init(void) {
    PS2RNA_Init();
}

/* Shuts the sound output part down (PS2RNA_Finish). The sound player calls it when it shuts down (ADXT_Finish).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_Finish
void ADXRNA_Finish(void) {
    PS2RNA_Finish();
}

/* Would store an error function for the sound output to call; the PlayStation 2 version stores none, so it does
   nothing. The sound player calls it when it starts (ADXT_Init).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_EntryErrFunc
void ADXRNA_EntryErrFunc(AdxErrFunc func, void *obj) {
}

/* Makes a sound output that plays what arrives on the given pipes (CRI's data queues, see the file top), one pipe for
   each channel. In: `sjo`, the output pipes; `maxnch`, the most channels the sound will have. Out: the new output. The
   sound player calls it when it makes a player (ADXT_Create).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_Create
Ps2Rna *ADXRNA_Create(SfdSj **sjo, int maxnch) {
    return PS2RNA_Create(sjo, maxnch);
}

/* Stops a sound output and frees it. The sound player calls it when it frees a player (ADXT_Destroy).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_Destroy
void ADXRNA_Destroy(Ps2Rna *rna) {
    PS2RNA_SetPlaySw(rna, 0);
    PS2RNA_SetTransSw(rna, 0);
    PS2RNA_Destroy(rna);
}

/* Starts the whole sound output part (it takes no single output). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adxrna_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_Start
void ADXRNA_Start(void) {
    PS2RNA_Start();
}

/* Stops a sound output: the sound it holds is no longer played. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adxrna_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_Stop
void ADXRNA_Stop(Ps2Rna *rna) {
    PS2RNA_Stop(rna);
}

/* Switches a sound output's playing on (`sw` 1) or off (0) without freeing it, so it can carry on from where it was; it
   is how a sound pauses. The sound player calls it to start a sound once enough is ready, to pause and to stop
   (ADXT_Pause, adxt_stat_prep, adxt_stat_decend).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_SetPlaySw
void ADXRNA_SetPlaySw(Ps2Rna *rna, int sw) {
    PS2RNA_SetPlaySw(rna, sw);
}

/* Gives how long a sound output has been playing: in `ncount`, a count of sound values played; in `tscale`, how many
   values make a second, so ncount / tscale is seconds. The sound player passes it on (ADXT_GetTimeSfreq).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_GetTime
void ADXRNA_GetTime(Ps2Rna *rna, int *ncount, int *tscale) {
    PS2RNA_GetTime(rna, ncount, tscale);
}

/* Says how many sound values wait in a sound output to be heard. The sound player asks it to know when a sound has
   played out (adxt_stat_decend).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_GetNumData
int ADXRNA_GetNumData(Ps2Rna *rna) {
    return PS2RNA_GetNumData(rna);
}

/* Says how many more sound values a sound output has room for. The sound player asks it while it fills the output
   before a sound starts (adxt_stat_prep).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_GetNumRoom
int ADXRNA_GetNumRoom(Ps2Rna *rna) {
    return PS2RNA_GetNumRoom(rna);
}

/* Not made for this console: prints "ADXRNA_GetStat: not implemented" on the developers' debug screen and then waits
   for ever, so the game would freeze. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_GetStat
void ADXRNA_GetStat(void) {
    ADXMSG_PrintErr(D_0021C9A8 /* "ADXRNA_GetStat: not implemented\n" */);
    for (;;) {
    }
}

/* Does one round of work (one pass over every sound output, moving sound on to the sound chip). The sound player's
   server runs it each time it runs (ADXT_ExecServer).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_ExecServer
void ADXRNA_ExecServer(void) {
    PS2RNA_ExecServer();
}

/* Calls the PlayStation 2 sound output's "set the starting position". No position is taken or passed; that output has
   no such setting and only prints so. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adxrna_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_SetStartSmpl
void ADXRNA_SetStartSmpl(void) {
    PS2RNA_SetStartSmpl();
}

/* Sets how many channels a sound output plays (1 for mono, 2 for stereo: left and right). The sound player sets it from
   the sound's header when it reads one (adxt_stat_decinfo).
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adxrna_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_SetNumChan
void ADXRNA_SetNumChan(Ps2Rna *rna, int nch) {
    PS2RNA_SetNumChan(rna, nch);
}

/* Sets a sound output's rate: how many sound values it plays a second. The sound player sets it from the sound's header
   when it reads one (adxt_stat_decinfo).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_SetSfreq
void ADXRNA_SetSfreq(Ps2Rna *rna, int sfreq) {
    PS2RNA_SetSfreq(rna, sfreq);
}
