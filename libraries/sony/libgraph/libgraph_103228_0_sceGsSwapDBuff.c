// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libgraph > libgraph_103228_0_sceGsSwapDBuff.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_103228.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

int sceGsPutDrawEnv(unsigned long *tag);

#if 0 /* merge_units */
#endif /* merge_units */
#undef sceGsSetDefClear /* merge_units */

extern void sceGsPutDispEnv(void *);

#if 0 /* merge_units */

extern int sceGsPutDrawEnv(void *);

#endif /* merge_units */
#define sceGsPutDrawEnv(a0) (sceGsPutDrawEnv((unsigned long *)(a0))) /* merge_units */

/* Swaps the two screen pictures: the one just drawn is shown, and drawing moves to the other. The game runs it once a
   frame, so the player never sees a half-drawn picture.
   In: `db`, the settings for the pair; `field`, which of the two to show (odd or even). Out: 0 when done, -1 on
   failure.
   Name: Sony's, from Syphon Filter's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_103228.c sceGsSwapDBuff
int sceGsSwapDBuff(char *db, int field)  {
    int odd = field & 1;
    int r;
    /* Show one picture, and send the drawing settings for the other. The pair's record holds each picture's display
       settings (40 bytes each: picture 0 at byte 0, picture 1 at byte 0x28) and its drawing settings (picture 0 at byte
       0x50, picture 1 at byte 0x140). */
    sceGsPutDispEnv(db + odd * 0x28);
    if (odd) r = sceGsPutDrawEnv(db + 0x140);
    else r = sceGsPutDrawEnv(db + 0x50);
    return r;
}

#undef sceGsPutDrawEnv /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef sceGsGetGParam /* merge_units */
