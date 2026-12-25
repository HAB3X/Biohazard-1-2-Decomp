/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > drawing > page_layers.c */
/* NETWK.BIN: the page's two layers: the background picture, and the page's objects.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_ak.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"

/* BsBgImgTrans: draws the back layer of the lobby's web page viewer: the page's background picture. Runs once a
   frame while a page is up: MoveAndTransSet (queueing_the_passes.c) puts it first on the frame's draw list, and the
   leave step (BsQuit01_Push1) does too.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsBgImgTrans(void) {
    PageObj_DrawLayer(0);
}

/* DlgBackImg_Create: makes the page viewer's background piece, the object that shows the web page's background
   picture behind the page. The viewer calls it once when it builds its frame (Page_CreateFrame, with mode 1); other
   modes do nothing, as in Monster Hunter's code, which has more of them. The piece starts hidden, at the page's top
   left, and the viewer's background state becomes "waiting for the picture to load" (BDLG_BACK_FIND); its update and
   draw (the two jobs it runs each frame) show the picture once it has loaded.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgBackImg_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = (BrowserObj *)PageObj_Alloc(0, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgBackImg_Update;
            obj->draw = DlgBackImg_Draw;
            obj->x = 0.0f;
            obj->y = 0.0f;
            obj->unk4C = 0;     /* unk4C, unk50, unkE and unk10: words nothing reads; every create clears them */
            obj->unk50 = 0;
            obj->w = 0.0f;
            obj->h = 0.0f;
            obj->state = BOBJ_STATE_HIDDEN;
            obj->glowDir = 0;
            obj->blink = 0;
            obj->glow = 0;
            obj->unkE = 0;
            obj->unk10 = 0;
            obj->field = 0;
            gBrowserWork->dlgBackImgState = BDLG_BACK_FIND;
        }
        break;
    }
}

/* BsPageObjTrans: draws the second layer: the things on the page (text, pictures, links). Runs once a frame while a
   page is up: MoveAndTransSet (queueing_the_passes.c) puts it on the frame's draw list, and the leave step
   (BsQuit01_Push1) does too.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsPageObjTrans(void) {
    PageObj_DrawLayer(1);
}

/* DlgPage_Create: makes the page viewer's page piece, the object that draws the page's text, pictures and links. The
   viewer calls it once when it builds its frame (Page_CreateFrame, with mode 1); other modes do nothing. The piece
   starts shown, and the viewer's page state becomes "shown" (BDLG_PAGE_SHOWN).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgPage_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = (BrowserObj *)PageObj_Alloc(1, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgPage_Update;
            obj->draw = DlgPage_Draw;
            obj->x = 0.0f;
            obj->y = 0.0f;
            obj->unk4C = 0;     /* unk4C, unk50, unkE and unk10: words nothing reads; every create clears them */
            obj->unk50 = 0;
            obj->w = 0.0f;
            obj->h = 0.0f;
            obj->state = BOBJ_STATE_SHOWN;
            obj->glowDir = 0;
            obj->blink = 0;
            obj->glow = 0;
            obj->unkE = 0;
            obj->unk10 = 0;
            gBrowserWork->dlgPageState = BDLG_PAGE_SHOWN;
        }
        break;
    }
}

/* DlgPage_Update: each frame, keeps the page's piece shown, or frees it (BOBJ_STATE_FREE) when the viewer has asked for
   the page to go. In: obj, the piece.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgPage_Update(BrowserObj *obj) {
    switch (gBrowserWork->dlgPageState) {
    case BDLG_PAGE_SHOWN:
        obj->state = BOBJ_STATE_SHOWN;
        break;
    case BDLG_PAGE_CLOSE:
        obj->state = BOBJ_STATE_FREE;     /* its draw frees it */
        break;
    }
}
