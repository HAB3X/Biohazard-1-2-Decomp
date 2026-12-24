// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libdma > func_0019A628.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_0019A628.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_005CAB10 dch
#define D_006001B0 isclr
#define func_0019A5C8 memclr
#define func_0019A628 sceDmaReset
#define func_0019A708 sceDmaPutEnv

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
typedef struct DmaChan {
    volatile int chcr;
    int pad0[3];
    int madr;
    int pad1[3];
    int qwc;
    int pad2[3];
    int tadr;
} DmaChan;
extern void func_0019A5C8(void *p, int n);
extern DmaChan *D_005CAB10[10];
extern int D_006001B0[10];
extern int func_0019A708(DmaEnv *env);


/* Resets the console's fast memory copiers (DMA: hardware that moves blocks of data to the graphics and sound chips
   without the processor doing the work). The body is Sony's sceDmaReset; this copy belongs to the network settings
   screens.
   In: `mode`, 1 to switch the copiers on afterwards. Out: 1 when they were switched on before, 0 when not.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_0019A628.c func_0019A628
int func_0019A628(int mode) {
    DmaEnv env;
    int old;
    int i;
    /* Step 1. Remember whether the copiers were on. */
    old = (*((volatile int *)0x1000E000)) & 1;
    /* Step 2. Clear the settings of each of the ten channels that the library's table marks. */
    for (i = 0; i < 10; i++) {
        if (D_006001B0[i] != 0) {
            int *ch = (int *)D_005CAB10[i];
            ch[0x00 / 4] = 0;
            ch[0x30 / 4] = 0;
            ch[0x10 / 4] = 0;
            ch[0x50 / 4] = 0;
            ch[0x40 / 4] = 0;
            ch[0x80 / 4] = 0;
        }
    }

    /* Step 3. Clear every "copy finished" mark and switch off their signals. */
    *((volatile int *)0x1000E010) = 0xFF1F;
    *((int *)((volatile int *)0x1000E010)) = (*((volatile int *)0x1000E010)) & 0xFF1F0000;
    /* Step 4. Load a blank set of general settings. */
    func_0019A5C8(&env, 0x14);
    func_0019A708(&env);
    /* Step 5. Switch the copiers on if asked. */
    if (mode == 1) {
        *((volatile int *)0x1000E000) = (*((volatile int *)0x1000E000)) | 1;
    }
    return old;
}
