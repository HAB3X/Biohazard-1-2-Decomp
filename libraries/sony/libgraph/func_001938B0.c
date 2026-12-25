// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libgraph > func_001938B0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libdma/func_001938B0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int scePrintf(const char *fmt, ...);


extern char D_0021A560[];

/* Sends a picture from main memory into the graphics chip's own memory, where it can be used as a texture (the surface
   pattern of a model or a screen). The game uses it at start-up for the first pictures (init_boot_graphics_and_image)
   and when it clears the chip's memory (flPS2VramFullClear).
   In: `pkt`, the header made by sceGsSetDefLoadImage; `img`, the picture. Out: 0 when both were sent on their way, -1
   when the chip's data channel never came free.
   Name: Sony's, from Pro Evolution Soccer 6's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libdma/sceGsExecLoadImage.c sceGsExecLoadImage
int sceGsExecLoadImage(void *pkt, void *img) {
    unsigned int i = 0;
    /* Step 1. Wait for the data channel to the chip to be free. After about 16 million looks, print a message and give
       up. */
    while ((*((volatile int *)0x1000A000)) & 0x100) {
        if ((i++) > 0x1000000) {
            scePrintf(D_0021A560 /* "sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n" */);
            return -1;
        }
    }

    /* Step 2. Send the header: 6 pieces of 16 bytes. The processor has a small fast memory of its own (scratch
       memory, at addresses starting 0x7); an address there gets the mark that tells the copier to look there. */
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
            scePrintf(D_0021A560 /* "sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n" */);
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
