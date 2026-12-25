// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 00346fc0.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00346fc0.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef signed char Sint8;
typedef signed int  Sint32;

typedef struct {
    Sint8  pad0[80];
    Sint32 f80;
    Sint32 f84;
    Sint32 f88;
    Sint32 f92;
} INF;

typedef struct {
    Sint8  pad0[168];
    void  *f168;
} SFX;

extern void SFX_GetTagInf(void *p, Sint32 *a, Sint32 *b);


/* Copies the extra tagged information of the present movie picture (where it is and how long, as SFX_GetTagInf gives
   them) into the picture details handed to the game. Runs while a movie plays, as each picture's details are filled in
   (mwsfsfx_CnvFrmInfToSfx). The details record's members are named by their place in bytes: f80 and f84 get the place
   and the length, and f88 and f92 (not known yet) are set to 0; f168 of the movie's record is its picture converter.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/00346fc0.c mwsfsfx_SetSfxInfTag
void mwsfsfx_SetSfxInfTag(SFX *sfx, Sint32 unused, INF *inf) {
    Sint32 a;
    Sint32 b;

    SFX_GetTagInf(sfx->f168, &a, &b);
    inf->f80 = a;
    inf->f84 = b;
    inf->f88 = 0;
    inf->f92 = 0;
}
