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
   Name: CRI's, from Monster Hunter's symbol list. Runs once, when the picture converter starts (SFX_Init).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c SFXA_Init
void SFXA_Init(void) {
    sfxalp_InitLibWork();
}

/* Would shut the see-through part down; nothing to do.
   Name: CRI's, from Monster Hunter's symbol list. Runs when the picture converter shuts down (SFX_Finish).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c SFXA_Finish
void SFXA_Finish(void) {
}

/* Takes a free see-through record with its starting settings. Out: the record, or 0 when none is free.
   Name: CRI's, from Monster Hunter's symbol list. Runs when a movie opens and the movie player makes its picture
   converter (SFX_Create).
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

/* Frees a see-through record.
   Code note: the record's in-use word is `volatile` (written to memory every time), which leaves the same order of
   machine steps after the test as the original program (see sfx.c, sfx_SearchFreeHn).
   Name: CRI's, from Monster Hunter's symbol list. Runs when a movie closes; only machine code not yet turned into C
   calls it.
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
   Name: CRI's, from Monster Hunter's symbol list. Runs when a movie that is see-through by brightness needs its table
   (sfxcnv_MakeAlpLumiTbl), before its pictures are copied.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c SFXA_MakeAlpLumiTbl
void SFXA_MakeAlpLumiTbl(SfxaHn *hn, int unused, CftEntry *table) {
    SfxaPrm *prm = &hn->prm;

    CFT_MakeArgb8888AlpLumiTbl(prm->mode, prm->lo, prm->hi, table);
    hn->changed = 0;
}

/* Says whether the brightness settings have changed since the table was built.
   Name: CRI's, from Monster Hunter's symbol list. The converter asks it before it copies each picture
   (sfxcnv_IsNeedUpdateTbl).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c SFXA_IsNeedUpdateLumiTbl
int SFXA_IsNeedUpdateLumiTbl(SfxaHn *hn) {
    return hn->changed;
}

/* Sets how see-through follows brightness: the two brightness limits and which way round.
   Name: CRI's, from Monster Hunter's symbol list. Nothing in the game calls it.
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
   Name: CRI's, from Monster Hunter's symbol list. Nothing in the game calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c SFXA_GetLumiPrm
void SFXA_GetLumiPrm(SfxaHn *hn, int *lo, int *hi, int *mode) {
    SfxaPrm *prm = &hn->prm;

    *mode = prm->mode;
    *lo = prm->lo;
    *hi = prm->hi;
}
