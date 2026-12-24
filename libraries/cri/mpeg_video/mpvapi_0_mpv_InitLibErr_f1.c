// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > mpeg video > mpvapi_0_mpv_InitLibErr_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

extern char D_0021F5E0[];

void scePrintf(const char *fmt, ...);

/* Would clear the sound output's overflow mark (when sound data came in faster than it could be played); in this
   library it only prints "PS2RNA_ClearOverflow: not implemented" on the debug console, a developer's screen no player
   sees. The code is the same as DW4's mpv_InitLibErr, hence the src line.
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/mpvapi.c mpv_InitLibErr (the same bytes as this function, under the donor's name)
void PS2RNA_ClearOverflow(void)  {
    scePrintf(D_0021F5E0 /* "PS2RNA_ClearOverflow: not implemented\n" */);
}
