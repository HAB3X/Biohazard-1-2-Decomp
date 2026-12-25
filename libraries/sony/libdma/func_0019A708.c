// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libdma > func_0019A708.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_0019A708.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef struct {
    unsigned char mfd;
    unsigned char sts;
    unsigned char std;
    unsigned char rcyc;
    unsigned short cde;
    unsigned short cpc;
    unsigned short sqwc;
    unsigned short tqwc;
    void *rbadr;
    int rbsize;
} DmaEnv;
extern unsigned char ststbl[16];
extern unsigned char stdtbl[16];
extern unsigned char mfdtbl[16];
extern DmaEnv sceDmaCurrentEnv;


/* Applies a set of general settings to the fast memory copiers: which channels feed which, and how copies share time
   with the processor. DMA is the console's fast memory copier: hardware that moves blocks of data to or from a chip
   while the processor gets on with other work. It has ten channels, one copying line for each chip it serves.
   sceDmaReset calls it at start-up with a blank set. In: `env`, the settings. Out: 0 when applied; -1 to -4 naming the
   first setting that was out of range.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/sceDmaPutEnv.c sceDmaPutEnv
int sceDmaPutEnv(DmaEnv *env) {
    /* Step 1. Read the hardware's current values. */
    int ctrl = *((volatile int *)0x1000E000);
    int pcr = *((volatile int *)0x1000E020);
    int sqwc = *((volatile int *)0x1000E030);
    int rbor = *((volatile int *)0x1000E050);
    int rbsr = *((volatile int *)0x1000E040);
    /* Step 2. Check the four numbered choices are in range. */
    if (env->mfd >= 10) {
        return -1;
    }
    if (env->sts >= 10) {
        return -2;
    }
    if (env->std >= 10) {
        return -3;
    }
    if (env->rcyc >= 7) {
        return -4;
    }
    /* Step 3. Each choice is a small number. Three small tables in the library (ststbl, stdtbl, mfdtbl) turn it into
       the number the hardware wants; each result goes into its place in the copiers' control value, the one number
       that holds their main switches. */
    ctrl = (ctrl & 0xFFFFFFCF) | (ststbl[env->mfd] << 4);
    ctrl = (ctrl & 0xFFFFFF3F) | (stdtbl[env->sts] << 6);
    ctrl = (ctrl & 0xFFFFFFF3) | (mfdtbl[env->std] << 2);
    if (env->rcyc != 0) {
        ctrl |= 2;
        ctrl = (ctrl & 0xFFFFFCFF) | ((env->rcyc - 1) << 8);
    } else {
        ctrl &= 0xFFFFFFFD;
    }
    /* Step 4. Build the other four values from the settings. */
    pcr = (env->cde << 16) | env->cpc;
    sqwc = (env->tqwc << 16) | env->sqwc;
    rbor = (int)env->rbadr;
    rbsr = env->rbsize;
    /* Step 5. Write all five to the hardware and keep a copy of the settings. */
    *((volatile int *)0x1000E000) = ctrl;
    *((volatile int *)0x1000E020) = pcr;
    *((volatile int *)0x1000E030) = sqwc;
    *((volatile int *)0x1000E050) = rbor;
    *((volatile int *)0x1000E040) = rbsr;
    sceDmaCurrentEnv = *env;
    return 0;
}
