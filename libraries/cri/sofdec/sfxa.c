// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxa.c */
/* CRI SFX, alpha part (SFXA): its handles and the alpha values made from brightness.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxa.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

typedef struct SfxaLib {
    int nhn;
    int maxhn;
    SfxaHn hn[8];
} SfxaLib;

SfxaLib sfxa_lib = {0};
SfxaHn *sfxalp_SearchFreeHn(void);
void sfxalp_InitHn(SfxaHn *hn);
void sfxalp_InitLibWork(void);

/* Starts the see-through part of the converter library.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c SFXA_Init
void SFXA_Init(void) {
    sfxalp_InitLibWork();
}

/* Would shut the see-through part down; nothing to do.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c SFXA_Finish
void SFXA_Finish(void) {
}

/* Takes a free see-through record with its starting settings. Out: the record, or 0 when none is free.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c SFXA_Create
SfxaHn *SFXA_Create(void) {
    SfxaHn *hn = sfxalp_SearchFreeHn();

    if (hn == 0) {
        return 0;
    }
    sfxalp_InitHn(hn);
    sfxa_lib.nhn++;
    hn->used = 1;
    return hn;
}

/* match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. the in-use word is `volatile int used` in the handle (cri/sfx_ob.h): its store keeps an empty delay
   slot after the test. See sfx.c sfx_SearchFreeHn. */
/* Frees a see-through record.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c SFXA_Destroy
void SFXA_Destroy(SfxaHn *hn) {
    if (hn != 0) {
        hn->used = 0;
        sfxa_lib.nhn--;
    }
}

/* Builds the colour table that makes points see-through by their brightness, from a see-through record's settings.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c SFXA_MakeAlpLumiTbl
void SFXA_MakeAlpLumiTbl(SfxaHn *hn, int unused, CftEntry *table) {
    SfxaPrm *prm = &hn->prm;

    CFT_MakeArgb8888AlpLumiTbl(prm->mode, prm->lo, prm->hi, table);
    hn->changed = 0;
}

/* Says whether the brightness settings have changed since the table was built.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c SFXA_IsNeedUpdateLumiTbl
int SFXA_IsNeedUpdateLumiTbl(SfxaHn *hn) {
    return hn->changed;
}

/* Sets how see-through follows brightness: the two brightness limits and which way round.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c SFXA_SetLumiPrm
void SFXA_SetLumiPrm(SfxaHn *hn, int lo, int hi, int mode) {
    SfxaPrm *prm = &hn->prm;

    prm->mode = mode;
    prm->lo = lo;
    prm->hi = hi;
    hn->changed = 1;
}

/* Gives how see-through follows brightness: the two brightness limits and which way round.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c SFXA_GetLumiPrm
void SFXA_GetLumiPrm(SfxaHn *hn, int *lo, int *hi, int *mode) {
    SfxaPrm *prm = &hn->prm;

    *mode = prm->mode;
    *lo = prm->lo;
    *hi = prm->hi;
}
