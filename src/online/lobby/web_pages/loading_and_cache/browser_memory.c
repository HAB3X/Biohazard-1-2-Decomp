/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > loading and cache > browser_memory.c */
/* NETWK.BIN: the memory of the lobby's built-in web browser (the screens that show the online service's pages, such as
   the account pages): its work area, its heap (a pool of memory it hands out in blocks as pages load), and its tables
   of fixed texts for menus, dialogs and error pages. The heap is a chain of up to 512 cells, each describing one block
   in use (its address and size), kept in address order; a new block goes in the first gap big enough.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "web_pages.h"
#include "collection_f2.h"
#include "browser_memory_decls.h"
#include "capcom/browser.h"

/* match: one compiler setting is turned off for this function (opt_propagation) so it reads the work area's
   place back from gBrowserWork each time, as the original does. */
#pragma push
#pragma opt_propagation off
/* Makes work the browser's work area: clears it and points the browser's other parts (its state, its address work, the
   account's edit copy) at their places inside it. Runs when the account pages or another browser screen opens
   (AccountPage_Run and others).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Browser_SetWorkArea(NetBrowserWork *work) {
    gBrowserWork = work;
    memset(gBrowserWork, 0, sizeof(NetBrowserWork));
    gBrowserAccount = gAccountTexts;
    gBrowserState = (BrowserState *)(gBrowserWork->urlWork + 4);
    gBrowserSub = (BrowserSub *)&gBrowserWork->urlWork[0x5CC];    /* 1,484 bytes into the address work */
    gPersonalDataEdit = (RegRecord *)gBrowserWork->personalEdit;
}

#pragma pop

/* Answers text idx of fixed-text table kind: 2 the error pages, 3 the menu labels, 4 the status bar, 5 the login
   dialog, 6 the connection errors, 7 the registration dialog, 8 the network error dialog. Any other kind answers 0.
   Runs when a browser dialog box draws its words (BrowserDlg_DrawMsgBox and others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005B6B90 (the code of BsStrtblGet)
char *BsStrtblGet(int kind, int idx) {
    switch (kind) {
    case 2:
        return gErrorPageHtml[idx];
    case 3:
        return gBrowserMenuLabels[idx];
    case 4:
        return gStatusBarLabels[idx];
    case 5:
        return gLoginDialogTexts[idx];
    case 6:
        return gConnectionErrorTexts[idx];
    case 7:
        return gRegisterDialogTexts[idx];
    case 8:
        return gNetErrorDialogTexts[idx];
    }
    return 0;
}

/* Sets up the browser's heap over the first 0x1A000 bytes (104 KB) of its work area and clears them. Two marker cells
   bound it: the first (16 bytes ending where the heap starts) and the last (at its end, cell 511); new blocks go
   between them. Runs when the browser's web connection starts (HttpTaskInitialize).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Browser_InitHeap(void) {
    memset(gBrowserWork->cells, 0, sizeof(gBrowserWork->cells));
    /* The start marker: a 16-byte block that ends where the heap starts. */
    gBrowserWork->cells[0].used = 0x10;
    gBrowserWork->cells[0].id = (s32)((u8 *)gBrowserWork - 0x10);
    gBrowserWork->cells[0].next = &gBrowserWork->cells[511];
    /* The end marker, at the heap's end; it links to nothing. */
    gBrowserWork->cells[511].used = 1;
    gBrowserWork->cells[511].id = (s32)((u8 *)gBrowserWork + 0x1A000);
    gBrowserWork->cells[511].next = 0;
    memset(gBrowserWork, 0, 0x1A000);
}

/* Answers the first of the 512 cells not in use, for a new block; 0 when all are in use.
   Name: worked out from what it does.

   Code note: it is private to this file (static), so BsMemAlloc rebuilds the original. BsMemAlloc calls it each time
   the browser needs memory for a new block.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static NetMemCell *BrowserHeap_FindFreeCell(void) {
    s32 i;
    NetBrowserWork *w = gBrowserWork;

    for (i = 0; i < 512; i++) {
        if (w->cells[i].used == 0) {
            return &w->cells[i];
        }
    }
    return 0;
}

/* Answers the heap cell of the block at address id, following the chain from the start; 0 when no block starts there.
   Runs when a block is resized (BsMemRealloc).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
NetMemCell *_inet_mem_get_this_cell(s32 id) {
    NetMemCell *c = gBrowserWork->cells;
    NetMemCell *end = &gBrowserWork->cells[511];

    do {
        if (c->id == id) {
            return c;
        }
        c = c->next;
    } while (c != end);
    return 0;
}

/* Hands out a block of size bytes from the browser's heap: answers its address, or 0 when size is 0, no gap is big
   enough or no cell is free. The size is rounded up to whole 16 bytes (a size already a multiple of 16 still gets 16
   more). Runs when the browser needs memory (BsMemRealloc, HttpTaskInitialize).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 BsMemAlloc(u32 size) {
    NetMemCell *c;
    NetMemCell *end;
    NetMemCell *next;
    NetMemCell *n;

    if (size == 0) {
        return 0;
    }
    /* Round up to the next multiple of 16 (always at least one byte more). */
    size += 0x10 - (size & 0xF);
    c = gBrowserWork->cells;
    end = &gBrowserWork->cells[511];
    for (;;) {
        next = c->next;
        /* Is the gap between this block's end and the next block big enough? */
        if (size <= (u32)(next->id - (c->id + c->used))) {
            n = BrowserHeap_FindFreeCell();
            if (n == 0) {
                return 0;
            }
            n->used = size;
            n->id = c->id + c->used;
            n->next = c->next;
            c->next = n;
            return n->id;
        }
        /* Reached the end marker without a gap: no room. */
        if (next == end) {
            return 0;
        }
        c = next;
    }
}

/* Gives back the block at address id: its cell is cleared and taken out of the chain. Does nothing when no block starts
   there. Runs when the browser lets go of memory (BsMemRealloc, the picture pool's pool_find_free_slot).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsMemFree(s32 id) {
    NetMemCell *prev = gBrowserWork->cells;
    NetMemCell *c = prev;
    NetMemCell *end = &gBrowserWork->cells[511];

    while (1) {
        if (c->next == end) {
            break;
        }
        c = prev->next;
        if (c->id == id) {
            c->used = 0;
            c->id = 0;
            prev->next = c->next;
            c->next = 0;
            break;
        }
        prev = c;
    }
}
