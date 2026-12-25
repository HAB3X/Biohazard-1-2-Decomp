/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > drawing > work_objects.c */
/* NETWK.BIN: the lobby browser's work objects: the things on its screen (dialog boxes, backgrounds, the pointer) that
   each step and draw themselves every frame. The work area holds 512 slots of 0x80 bytes (NetBsWork). Free slots form a
   chain (each holds the address of the next); a slot taken for a layer (one level of the screen, drawn in order) joins
   that layer's list at the front or the back. Each frame a layer's objects step (task) and draw (trans). The browser's
   other files see an object as a BrowserObj, which names the first 0x70 bytes of a slot.

   Mostly from Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_urls.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/lobby_globals.h"
#include "capcom/nethttp.h"
#include "netwk_browser.h"
#include "collection_f2.h"


/* Links all 512 slots into the free chain, first to last. Runs when the browser starts (Browser_Start) and when it
   starts again after a failed page (Browser_LeaveRetry).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BrowserWork_InitFreeList(void) {
    NetBsWork *w;
    s32 i;

    gBrowserWork->freeWorks = gBrowserWork->works;
    w = gBrowserWork->works;
    for (i = 0; i < 511; i++, w++) {
        w->next = w + 1;
    }
}

/* Takes the first slot off the free chain and answers it; 0 when none is left. PageObj_Alloc calls it each time the
   browser makes a screen part or a page object.
   Name: worked out from what it does.
   Code note: it is kept private to this file (static) so PageObj_Alloc rebuilds the original.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static NetBsWork *BrowserWork_TakeFree(void) {
    NetBsWork **head = &gBrowserWork->freeWorks;
    NetBsWork *w = *head;

    if (w != 0) {
        *head = w->next;
    }
    return w;
}

/* Clears slot w and puts it back at the front of the free chain. PageObj_Free calls it when a screen part or page
   object is given back (a part closing, or the page being cleared).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PageObj_ReturnToPool(NetBsWork *w) {
    memset(w, 0, sizeof(NetBsWork));
    w->next = gBrowserWork->freeWorks;
    gBrowserWork->freeWorks = w;
}

/* Takes a free slot for a new object on layer and puts it on that layer's list: at the front, or at the end when atTail
   is not 0. Answers the object, or 0 when no slot is free. Runs when a dialog box, a background or another browser part
   is made (DlgBox_Create, DlgBackImg_Create and others).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
BrowserObj *PageObj_Alloc(s32 layer, s32 atTail) {
    NetBsWork *w = BrowserWork_TakeFree();
    NetBsWork *old;

    if (w == 0) {
        return 0;
    }
    w->layer = layer;
    /* At the front: the old first object comes after it; an empty list's last object is this one. */
    if (atTail == 0) {
        old = gBrowserWork->layers[layer];
        w->next = old;
        gBrowserWork->layers[layer] = w;
        w->prev = 0;
        if (old == 0) {
            gBrowserWork->tails[layer] = w;
        } else {
            old->prev = w;
        }
    } else {
        /* At the end: the old last object comes before it. */
        old = gBrowserWork->tails[layer];
        w->prev = old;
        gBrowserWork->tails[layer] = w;
        w->next = 0;
        if (old == 0) {
            gBrowserWork->layers[layer] = w;
        } else {
            old->next = w;
        }
    }
    return (BrowserObj *)w;
}

/* Takes object obj off its layer's list, joining its neighbours up, and gives its slot back to the free chain. Runs
   when a browser part closes (DlgBox_Draw, DlgBackImg_Draw and others, when they end).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PageObj_Free(BrowserObj *obj) {
    NetBsWork *w = (NetBsWork *)obj;
    NetBsWork *prev = w->prev;

    /* The first in its list: the next one becomes the first. */
    if (prev == 0) {
        NetBsWork *next = w->next;

        gBrowserWork->layers[w->layer] = next;
        if (next == 0) {
            gBrowserWork->tails[w->layer] = 0;
        } else {
            next->prev = 0;
        }
    } else if (w->next == 0) {
        /* The last: the one before becomes the last. */
        gBrowserWork->tails[w->layer] = prev;
        prev->next = 0;
    } else {
        /* In the middle: link the ones before and after to each other. */
        prev->next = w->next;
        w->next->prev = w->prev;
    }
    PageObj_ReturnToPool(w);
}

/* Runs one step (its task) of every active object on layer, front to back. Runs every frame from the browser's steps
   (Browser_SetupDialog, BsQuit01_Push1 and others).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsWorkMove(s32 layer) {
    NetBsWork *w = gBrowserWork->layers[layer];

    while (w != 0) {
        NetBsWork *next = w->next;

        if (w->active != 0) {
            w->task(w);
        }
        w = next;
    }
}

/* Draws (its trans) every object on layer that is set to show, front to back. Runs every frame when the browser draws
   (BsBgImgTrans, BsCursorTrans and others).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PageObj_DrawLayer(s32 layer) {
    NetBsWork *w = gBrowserWork->layers[layer];

    while (w != 0) {
        NetBsWork *next = w->next;

        if (w->drawn != 0) {
            w->trans(w);
        }
        w = next;
    }
}
