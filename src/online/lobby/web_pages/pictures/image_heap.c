/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > pictures > image_heap.c */
/* NETWK.BIN: the heap pictures are unpacked in: setting it up, and zlib's calls to it.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "libc/string_3.h"
#include "netwk_browser.h"
#include "image_heap_decls.h"

void pool_free(void *opaque, void *p);
#define IMG_HEAP_CELLS 64
#define IMG_HEAP_LAST_CELL 63

extern NetMemCell gImageHeapCells[IMG_HEAP_CELLS];     /* the image heap's cells: used, address, next */

/* zcalloc: gets memory for unpacking a picture. The lobby's web pages have packed pictures; the unpacking code (the
   zlib library) asks for its working memory through this, and it comes from the web page viewer's own block of
   memory, not the console's. In: opaque, the block's notes; items and size, how many pieces and how big.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH1-SYM lobby 0x005ED6E0
void *zcalloc(void *opaque, u32 items, u32 size) {
    return _zlib_calloc(opaque, items, size);
}

/* zcfree: gives memory got with zcalloc back to that block. In: opaque, the block's notes; p, the memory.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void zcfree(void *opaque, void *p) {
    pool_free(opaque, p);
}

/* Img_InitHeap: empties the block of memory pictures are unpacked in (64 KB) and makes it one free piece again.

   The block is tracked by a list of up to 64 "cells", each saying where a used piece starts and how long it is. An
   empty block needs two marker cells: the first marks 16 bytes just before the block as used, the last marks the
   block's end, and the first points to the last. Everything between is free. Runs when the browser's picture memory
   is set up (ImageHeap_Init) and before and after each PNG picture is unpacked (load_png_texture, _png_free_all).
   Name: from Monster Hunter 2's decomp.

   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void Img_InitHeap(void) {
    memset(gImageHeapCells, 0, sizeof(gImageHeapCells));
    gImageHeapCells[IMG_HEAP_LAST_CELL].next = NULL;
    gImageHeapCells[0].used = 0x10;
    gImageHeapCells[0].next = &gImageHeapCells[IMG_HEAP_LAST_CELL];
    gImageHeapCells[IMG_HEAP_LAST_CELL].used = 1;
    gImageHeapCells[0].id = (s32)(gBrowserWork->imgHeap - 0x10);
    gImageHeapCells[IMG_HEAP_LAST_CELL].id = (s32)(gBrowserWork->imgHeap + sizeof(gBrowserWork->imgHeap));
    memset(gBrowserWork->imgHeap, 0, sizeof(gBrowserWork->imgHeap));
}
