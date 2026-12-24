// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libgraph > libgraph_102EB8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_102EB8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef struct { char pad[6]; short x6; } GsInfo2EB8;

extern GsInfo2EB8 *sceGsGetGParam(void);

/* Writes a prepared set of display settings to the graphics chip, so the TV shows that picture. The game does this at
   every screen swap. In: `db`, the settings.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_102EB8.c sceGsPutDispEnv
void sceGsPutDispEnv(unsigned long *db)  {
    /* On version 1 of the graphics chip the settings go to the first display circuit; on later versions, to the second. */
    if (sceGsGetGParam()->x6 == 1) {
        *(volatile unsigned long *)0x12000000 = db[0];
        *(volatile unsigned long *)0x12000070 = db[2];
        *(volatile unsigned long *)0x12000080 = db[3];
        *(volatile unsigned long *)0x120000C0 = db[4];
    } else {
        *(volatile unsigned long *)0x12000000 = db[0];
        *(volatile unsigned long *)0x12000020 = db[1];
        *(volatile unsigned long *)0x12000090 = db[2];
        *(volatile unsigned long *)0x120000A0 = db[3];
        *(volatile unsigned long *)0x120000E0 = db[4];
    }
}

#if 0 /* merge_units */

extern unsigned long long *sceGsGetGParam(void);

#endif /* merge_units */
#define sceGsGetGParam() ((unsigned long long *)sceGsGetGParam()) /* merge_units */

/* Works out where the depth buffer can start in the graphics chip's memory: just after the screen pictures. In:
   `mode`, the colour format; `width`, `height`, the picture's size. Out: the start, in the chip's 8 KB pages
   (2,048 words each).
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_102EB8.c sceGszbufaddr
int sceGszbufaddr(short mode, short width, short height)  {
    unsigned long long *p=sceGsGetGParam();
    /* Count the blocks one picture takes: 64 dots across; down, 64 for 16-bit formats and 32 for the rest. */
    int x=(width+63)/64;
    int y;
    short count;
    if(mode&2)y=(height+63)/64;
    else y=(height+31)/32;
    /* An interlaced field-mode screen keeps one picture; any other keeps two. */
    if((*p&0x0000FFFF0000FFFFULL)==1) count=x*y;
    else count=x*y*2;
    return count;
}

#undef sceGsGetGParam /* merge_units */
#if 0 /* merge_units */

extern short sceGszbufaddr(short psm, short w, short h);

#endif /* merge_units */
#define sceGszbufaddr(a0, a1, a2) ((short)sceGszbufaddr((a0), (a1), (a2))) /* merge_units */
#undef sceGszbufaddr /* merge_units */
