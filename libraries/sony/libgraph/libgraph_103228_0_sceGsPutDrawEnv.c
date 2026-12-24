// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libgraph > libgraph_103228_0_sceGsPutDrawEnv.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_103228.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int scePrintf(const char *, ...);

extern char D_0021A280[];

/* Sends a prepared set of drawing settings (where to draw, clipping, depth test) to the graphics chip. The game does
   this at every screen swap.
   In: `tag`, the settings, whose first number says how long they are. Out: 0 when sent on its way, -1 when the chip's
   data channel never came free.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_103228.c sceGsPutDrawEnv
int sceGsPutDrawEnv(unsigned long *tag)  {
    unsigned int i = 0;
    /* Step 1. Wait for the data channel to be free. After about 16 million looks, print a message and give up. */
    while (*(volatile int *)0x1000A000 & 0x100) {
        if (i++ > 0x1000000) {
            scePrintf(D_0021A280 /* "sceGsPutDrawEnv: DMA Ch.2 does not terminate\r\n" */);
            return -1;
        }
    }
    /* Step 2. Send the settings. An address in the processor's fast scratch memory is marked as such. */
    *(volatile int *)0x1000A020 = (int)(tag[0] & 0x7FFF) + 1;
    if (((unsigned int)tag & 0x70000000) == 0x70000000)
        *(volatile unsigned int *)0x1000A010 = ((unsigned int)tag & 0x0FFFFFFF) | 0x80000000;
    else
        *(volatile unsigned int *)0x1000A010 = (unsigned int)tag & 0x0FFFFFFF;
    *(volatile int *)0x1000A000 = 0x101;
    return 0;
}

#if 0 /* merge_units */
#endif /* merge_units */
#undef sceGsSetDefClear /* merge_units */
#if 0 /* merge_units */

extern int sceGsPutDrawEnv(void *);

#endif /* merge_units */
#define sceGsPutDrawEnv(a0) (sceGsPutDrawEnv((unsigned long *)(a0))) /* merge_units */
#undef sceGsPutDrawEnv /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef sceGsGetGParam /* merge_units */
