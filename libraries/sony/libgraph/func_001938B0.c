// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libgraph > func_001938B0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libdma/func_001938B0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001938B0 sceGsExecLoadImage
#define func_0019DBD0 scePrintf

extern int func_0019DBD0(const char *fmt, ...);


extern char D_0021A560[];

/* Sends a picture from memory to the graphics chip's own memory (a texture upload). It waits for the chip's data
   channel to be free, sends the small header that says where the picture goes, then the picture itself. The message
   in it names it sceGsExecLoadImage. In: `pkt`, the header; `img`, the picture. Out: 0, or -1 when the channel never
   came free.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libdma/func_001938B0.c func_001938B0
int func_001938B0(void *pkt, void *img) {
    unsigned int i = 0;
    while ((*((volatile int *)0x1000A000)) & 0x100) {
        if ((i++) > 0x1000000) {
            func_0019DBD0(D_0021A560 /* "sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n" */);
            return -1;
        }
    }

    *((volatile int *)0x1000A020) = 6;
    if ((((unsigned int)pkt) & 0x70000000) == 0x70000000) {
        *((volatile int *)0x1000A010) = (((unsigned int)pkt) & 0x0FFFFFFF) | 0x80000000;
    } else {
        *((volatile int *)0x1000A010) = ((unsigned int)pkt) & 0x0FFFFFFF;
    }
    *((volatile int *)0x1000A000) = 0x101;
    while ((*((volatile int *)0x1000A000)) & 0x100) {
        if ((i++) > 0x1000000) {
            func_0019DBD0(D_0021A560 /* "sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n" */);
            return -1;
        }
    }

    *((volatile int *)0x1000A020) = (int)((*((long *)(((char *)pkt) + 0x50))) & 0x7FFF);
    if ((((unsigned int)img) & 0x70000000) == 0x70000000) {
        *((volatile int *)0x1000A010) = (((unsigned int)img) & 0x0FFFFFFF) | 0x80000000;
    } else {
        *((volatile int *)0x1000A010) = ((unsigned int)img) & 0x0FFFFFFF;
    }
    *((volatile int *)0x1000A000) = 0x101;
    return 0;
}
