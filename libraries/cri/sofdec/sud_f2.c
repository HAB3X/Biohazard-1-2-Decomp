// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sud_f2.c */
/* CRI SUD: starting the library.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sud.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

extern int sud_init_cnt;
extern char *volatile sud_version_ptr;

char *sud_GetVersionStr(void);

/* Starts the movie library's user-data part: notes its version text. Only the first call does anything.
   Name: CRI's, from Monster Hunter's symbol list. Runs once, when the picture converter starts (SFXSUD_Init).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sud.c SUD_Init
void SUD_Init(void) {
    if (sud_init_cnt <= 0) {
        sud_version_ptr = sud_GetVersionStr();
        sud_init_cnt++;
    }
}
