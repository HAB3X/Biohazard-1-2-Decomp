// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libgraph > func_001938B0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libdma/func_001938B0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_001938B0 sceGsExecLoadImage
#define func_0019DBD0 scePrintf

extern int func_0019DBD0(const char *fmt, ...);


extern char D_0021A560[];

/* Sends a picture from main memory into the graphics chip's own memory, where it can be used as a texture (the surface
   pattern of a model or a screen). The body is Sony's sceGsExecLoadImage; this copy belongs to the network settings
   screens.
   In: `pkt`, the header made by sceGsSetDefLoadImage; `img`, the picture. Out: 0 when both were sent on their way, -1
   when the chip's data channel never came free.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libdma/func_001938B0.c func_001938B0
int func_001938B0(void *pkt, void *img) {
    unsigned int i = 0;
    /* Step 1. Wait for the data channel to the chip to be free. After about 16 million looks, print a message and give
       up. */
    while ((*((volatile int *)0x1000A000)) & 0x100) {
        if ((i++) > 0x1000000) {
            func_0019DBD0(D_0021A560 /* "sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n" */);
            return -1;
        }
    }

    /* Step 2. Send the header: 6 units of 16 bytes. An address in the processor's fast scratch memory is marked as
       such. */
    *((volatile int *)0x1000A020) = 6;
    if ((((unsigned int)pkt) & 0x70000000) == 0x70000000) {
        *((volatile int *)0x1000A010) = (((unsigned int)pkt) & 0x0FFFFFFF) | 0x80000000;
    } else {
        *((volatile int *)0x1000A010) = ((unsigned int)pkt) & 0x0FFFFFFF;
    }
    *((volatile int *)0x1000A000) = 0x101;
    /* Step 3. Wait for the header to go. */
    while ((*((volatile int *)0x1000A000)) & 0x100) {
        if ((i++) > 0x1000000) {
            func_0019DBD0(D_0021A560 /* "sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n" */);
            return -1;
        }
    }

    /* Step 4. Send the picture. Its length was written in the header. This does not wait for it to finish. */
    *((volatile int *)0x1000A020) = (int)((*((long *)(((char *)pkt) + 0x50))) & 0x7FFF);
    if ((((unsigned int)img) & 0x70000000) == 0x70000000) {
        *((volatile int *)0x1000A010) = (((unsigned int)img) & 0x0FFFFFFF) | 0x80000000;
    } else {
        *((volatile int *)0x1000A010) = ((unsigned int)img) & 0x0FFFFFFF;
    }
    *((volatile int *)0x1000A000) = 0x101;
    return 0;
}
