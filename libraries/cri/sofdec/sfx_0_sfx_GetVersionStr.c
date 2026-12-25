// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_sfx_GetVersionStr.c */
/* CRI SFX: its version text.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
extern char sfx_ver_str[];
/* Gives the picture converter library's version text.
   Name: CRI's, from Monster Hunter's symbol list. Runs once, when the picture converter starts (SFX_Init).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c sfx_GetVersionStr
char *sfx_GetVersionStr(void) {
    return sfx_ver_str /* "\nCRI SFX/PS2EE Ver.1.30 Build:Jul 29 2003 15:13:54\n" */;
}
