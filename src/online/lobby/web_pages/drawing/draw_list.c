/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > drawing > draw_list.c */
/* NETWK.BIN: the list of what is drawn this frame.

   Mostly from Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_urls.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/lobby_globals.h"
#include "capcom/nethttp.h"
#include "netwk_browser.h"
#include "draw_list_decls.h"

extern void (*gDrawCallbacks[])(void);

/* TransReset: empties the list of things the lobby's web page viewer draws each frame (room for 128 drawing
   functions: each draws one layer of the screen, such as the page, the bars or the pointer). It runs at the start of
   each frame in the browser's normal mode (BsNormalMode) and when the browser starts (Browser_Start); the frame's
   steps then fill the list again.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void TransReset(void) {
    s32 i;

    gDrawCallbackCount = 0;
    gDrawCallbackSpare = 0;
    for (i = 127; i >= 0; i--) {
        gDrawCallbacks[i] = 0;
    }
}

/* TransSet: adds a drawing function to that list, unless it is already on it or the list is full (128). The frame's
   steps call it once a frame for each layer to draw (MoveAndTransSet, the leave step BsQuit01_Push1, File 2's
   Browser_SetupDialog); run_browser_draw_callbacks later runs the list in order.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void TransSet(void (*fn)(void)) {
    s32 i;

    for (i = 0; i < gDrawCallbackCount; i++) {
        if (gDrawCallbacks[i] == fn) {
            return;
        }
    }
    if (gDrawCallbackCount != 0x80) {
        gDrawCallbacks[gDrawCallbackCount] = fn;
        gDrawCallbackCount++;
    }
}
