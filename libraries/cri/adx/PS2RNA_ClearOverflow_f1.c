// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > PS2RNA_ClearOverflow_f1.c */
/* CRI PS2RNA (the sound output): the overflow mark.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   The donor has the same bytes under another name. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md. */

extern char D_0021F5E0[];

void scePrintf(const char *fmt, ...);

/* Would clear the sound output's overflow mark (when sound data came in faster than it could be played); in this
   library it only prints "PS2RNA_ClearOverflow: not implemented" on the debug console, a developer's screen no player
   sees. Nothing in the game calls it. Digimon World 4's decomp has the same code under the name mpv_InitLibErr (the
   "// src:" line below the comment names the donor's file and function).
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/mpvapi.c mpv_InitLibErr (the same bytes as this function, under the donor's name)
void PS2RNA_ClearOverflow(void)  {
    scePrintf(D_0021F5E0 /* "PS2RNA_ClearOverflow: not implemented\n" */);
}
