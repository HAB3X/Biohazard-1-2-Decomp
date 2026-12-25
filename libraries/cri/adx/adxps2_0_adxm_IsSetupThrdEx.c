// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_IsSetupThrdEx.c */
/* CRI ADX on the PS2: whether the two user threads are there.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define adxm_usridle_mode adxm_init_ex

extern int adxm_usridle_mode;

/* Says whether the jobs were set up in the fuller form, with the two extra jobs for the game's functions.
   The library's job code asks it before it touches the two extra jobs (adxm_vsync_proc, ADXPS2_ExecVint,
   ADXPS2_ResumeIdleThrd and others).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c adxm_IsSetupThrdEx
int adxm_IsSetupThrdEx(void) {
    return adxm_usridle_mode;
}
