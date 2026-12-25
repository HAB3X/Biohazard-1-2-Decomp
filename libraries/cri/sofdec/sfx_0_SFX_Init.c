// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_SFX_Init.c */
/* CRI SFX: setting up the library.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

extern int sfx_init_cnt;
extern int sfxcnv_forcesplit;
extern char *volatile sfx_version_ptr;
char *sfx_GetVersionStr(void);
void sfx_InitLibWork(void);
void SFXSUD_Init(void);

/* Starts the picture converter library once: its shared record and its extra-data, depth and see-through parts.
   Later calls do nothing.
   Name: CRI's, from Monster Hunter's symbol list. Runs when the game starts the movie library (MWSFSFX_Init).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_Init
void SFX_Init(void) {
    int *initialised = &sfx_init_cnt;
    if (*initialised > 0) {
        return;
    }
    sfx_version_ptr = sfx_GetVersionStr();
    sfx_InitLibWork();
    SFXSUD_Init();
    SFXZ_Init();
    SFXA_Init();
    sfxcnv_forcesplit = 0;
    (*initialised)++;
}
