// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libgraph > func_001938B0_f2.c */
/* Sony's graphics library (libgraph): sending a picture to video memory.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/overlays/ntgui2eu/sdk/libdma/func_001938B0.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define D2_CHCR (*(volatile int *)0x1000A000)
#define D2_MADR (*(volatile int *)0x1000A010)
#define D2_QWC (*(volatile int *)0x1000A020)
#define CHCR_STR 0x100

extern char D_00221160[];

int scePrintf(const char *fmt, ...);

/* Sends a picture from main memory into the graphics chip's own memory, where it can be used as a texture (the surface
   pattern of a model or a screen). The game uses it at start-up for the first pictures (init_boot_graphics_and_image)
   and when it clears the chip's memory (flPS2VramFullClear).
   In: `pkt`, the header made by sceGsSetDefLoadImage; `img`, the picture. Out: 0 when both were sent on their way, -1
   when the chip's data channel never came free.
   Name: Sony's, from Pro Evolution Soccer 6's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libdma/func_001938B0.c func_001938B0
int sceGsExecLoadImage(void *pkt, void *img) {
    unsigned int i = 0;

    /* Step 1. Wait for the data channel to the chip to be free. After about 16 million looks, print a message and give
       up. */
    while (D2_CHCR & CHCR_STR) {
        if (i++ > 0x1000000) {
            scePrintf(D_00221160 /* "sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n" */);
            return -1;
        }
    }

    /* Step 2. Send the header: 6 pieces of 16 bytes. The processor has a small fast memory of its own (scratch
       memory, at addresses starting 0x7); an address there gets the mark that tells the copier to look there. */
    D2_QWC = 6;
    if (((unsigned int)pkt & 0x70000000) == 0x70000000) {
        D2_MADR = ((unsigned int)pkt & 0x0FFFFFFF) | 0x80000000; /* scratchpad memory */
    } else {
        D2_MADR = (unsigned int)pkt & 0x0FFFFFFF;
    }
    D2_CHCR = 0x101;
    /* Step 3. Wait for the header to go. */
    while (D2_CHCR & CHCR_STR) {
        if (i++ > 0x1000000) {
            scePrintf(D_00221160 /* "sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n" */);
            return -1;
        }
    }

    /* Step 4. Send the picture. Its length is in the header's second label for the chip (GIF tag), as the count of
       16-byte pieces that follow. This does not wait for it to finish. */
    D2_QWC = (int)(*(long *)((char *)pkt + 0x50) & 0x7FFF); /* the packet's second GIF tag: its loop count */
    if (((unsigned int)img & 0x70000000) == 0x70000000) {
        D2_MADR = ((unsigned int)img & 0x0FFFFFFF) | 0x80000000;
    } else {
        D2_MADR = (unsigned int)img & 0x0FFFFFFF;
    }
    D2_CHCR = 0x101;
    return 0;
}
