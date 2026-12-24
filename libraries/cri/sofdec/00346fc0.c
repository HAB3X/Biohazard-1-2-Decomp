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


/* Copies the extra tagged information of the present movie picture (where it is and how long) into the picture
   details handed to the game.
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
