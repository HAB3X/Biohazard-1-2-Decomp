// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libgraph > libgraph_103228_0_sceGsSyncV.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_103228.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef struct { short sceGsInterMode; short sceGsOutMode; short sceGsFFMode; short sceGsVersion; } sceGsGParam;

extern sceGsGParam *sceGsGetGParam(void);

#if 0 /* merge_units */
#endif /* merge_units */
#undef sceGsSetDefClear /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef sceGsPutDrawEnv /* merge_units */

typedef struct { short x0; short x2; int x4; int x8; } GsInfo3710;

#if 0 /* merge_units */

extern GsInfo3710 *sceGsGetGParam(void);

#endif /* merge_units */
#define sceGsGetGParam() ((GsInfo3710 *)sceGsGetGParam()) /* merge_units */

extern void VSync(void);

extern long VSync2(void);

/* Waits until the TV has finished the current picture. That is the safe moment to swap screens, and it holds the game
   to the TV's speed: 60 pictures a second for NTSC. The game calls it once a frame.
   In: `mode` is not used. Out: on an interlaced screen, which half-picture is showing (0 or 1); otherwise 1.
   Name: Sony's, from Syphon Filter's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_103228.c sceGsSyncV
int sceGsSyncV(int mode)  {
    GsInfo3710 *g = sceGsGetGParam();
    long v;
    /* The library's record (sceGsGetGParam): x8 holds the "picture finished" function sceGsSyncVCallback set (0 for
       none), x0 is 1 on an interlaced screen. No function set: wait by watching the chip, then read which half-picture
       is showing. */
    if (g->x8 == 0) {
        VSync();
        if (g->x0 != 1) return 1;
        return (int)((*(volatile unsigned long *)0x12001000 >> 13) & 1);
    }
    /* A function is set: wait with the console's help, which reports the same thing. */
    v = (VSync2() >> 13) & 1;
    if (g->x0 != 1) return 1;
    return (int)v;
}

#undef sceGsGetGParam /* merge_units */
