// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > drawing > dialog_boxes.c */
/* NETWK.BIN: the browser's small dialog boxes: their window, their texts and their buttons.

   DlgBox_Draw calls one of these each frame by the box's state (BDLG_BOX_*). Each draws the window, the button pieces,
   the texts from the string tables (kind 7: registration, kind 8: leaving) and the chosen button: File 1 draws it lit
   or dark as the box's glow pulses; File 2 draws it only while the glow rises, so it blinks.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_draw.c, whose BrowserDlg_DrawMsgBox, _DrawYesNo,
   _DrawOk and _DrawPortalTop have the same shape. File 1 centres some texts by the length of another text of the table;
   File 2 measures the text it draws. Page_TileImage, which tiles a page picture, sits here too, as in the game.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "common.h"
#include "netwk_ver.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "online_lobby_web_pages_drawing_decls.h"
#include "dialog_boxes_decls.h"

#ifdef VERSION_F2
#define OK_MEASURED_TEXT 3
#define OK_MEASURED_LABEL 4
#else
/* @bug: File 1 centres the OK box's texts by the lengths of texts 0 and 1, not of the texts it draws */
#define OK_MEASURED_TEXT 0
#define OK_MEASURED_LABEL 1
#endif

/* Draws the message box of the network save and of the kept login. Runs every frame while that box is up (DlgBox_Draw).
   It first asks (box kind 4, the login question, or 6, clear the kept login, while the dialog is in its choice step,
   with the chosen line lit), then, in the save step, shows how the memory card save went: a line of string table 5,
   or a whole message page. Kind 5 asks yes or no. gDlgQuestion remembers which of the two login questions was asked
   last. Places are in pixels; text lines are 20 pixels apart. Name: from Monster Hunter 2's decomp.

   The save's result (errorKind) is the memory card save screen's message number, turned into a smaller number by
   mc_bs_chg; this box turns it back and shows that message page again: page 29 for kinds 0 to 30, 49 for 40, 50 for
   41, 44 for -10, 35 for -21, 114 for -23 (after the second question, 40 and 41 show lines 7 and 9 of string table 5
   instead). In the login box, a kind not in that list draws nothing.

   @bug in the clear-login box (kind 6), a save result outside kinds 0 to 30 picks no text: the text number is never
   set, and the box draws on with whatever number it happens to hold.

   How the games differ: File 2's texts are lists of lines, drawn centred; File 1 draws one text line.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00728EF0
void BrowserDlg_DrawMsgBox(BrowserObj *dlgObj) {
    s8 msg;
    s8 row = 8;
    s32 highlight = 0;
    s8 useMsgPage = 0;

    /* Choose the text (msg), whether a line is lit, and which row the lit line starts at, by the box's kind and
       step. */
    switch (gBrowserWork->dlgBoxKind) {
    case BDLG_KIND_YES_NO:
        msg = 3;
        highlight = 1;
        row = 10;
        break;
    case BDLG_KIND_MESSAGE:
        /* The kept-login question: while asking, text 0; after the save, the message page for the result (see
           above). */
        switch (gBrowserSub->dlgMode) {
        case BDLG_MODE_CHOICE:
            msg = 0;
            highlight = 1;
            gDlgQuestion = 1;
            row = 7;
            break;
        case BDLG_MODE_SAVE_LOGIN:
            switch (gDlgQuestion) {
            case 1:
                switch ((s8)gBrowserWork->errorKind) {
                case 0:
                case 1:
                case 2:
                case 10:
                case 20:
                case 21:
                case 22:
                case 23:
                case 30:
                    useMsgPage = 1;
                    msg = 29;
                    break;
                case 40:
                    useMsgPage = 1;
                    msg = 49;
                    break;
                case 41:
                    useMsgPage = 1;
                    msg = 50;
                    break;
                case -10:
                    useMsgPage = 1;
                    msg = 44;
                    break;
                case -21:
                    useMsgPage = 1;
                    msg = 35;
                    break;
                case -23:
                    useMsgPage = 1;
                    msg = 114;
                    break;
                default:
                    return;
                }
                highlight = 0;
                break;
            case 2:
                switch ((s8)gBrowserWork->errorKind) {
                case 0:
                case 1:
                case 2:
                case 10:
                case 20:
                case 21:
                case 22:
                case 23:
                case 30:
                    useMsgPage = 1;
                    msg = 29;
                    break;
                case 40:
                    msg = 7;
                    break;
                case 41:
                    msg = 9;
                    break;
                case -10:
                    useMsgPage = 1;
                    msg = 44;
                    break;
                case -21:
                    useMsgPage = 1;
                    msg = 35;
                    break;
                case -23:
                    useMsgPage = 1;
                    msg = 114;
                    break;
                default:
                    return;
                }
                highlight = 0;
                break;
            }
            break;
        }
        break;
    case BDLG_KIND_CLEAR_LOGIN:
        /* Clearing the kept login: text 4 while asking; after the save, message page 29 for kinds 0 to 30 (any other
           kind: see the @bug). */
        switch (gBrowserSub->dlgMode) {
        case BDLG_MODE_CHOICE:
            msg = 4;
            highlight = 1;
            gDlgQuestion = 2;
            break;
        case BDLG_MODE_SAVE_LOGIN:
            switch ((s8)gBrowserWork->errorKind) {
            case 0:
            case 1:
            case 2:
            case 10:
            case 20:
            case 21:
            case 22:
            case 23:
            case 30:
                useMsgPage = 1;
                msg = 29;
                break;
            }
            highlight = 0;
            break;
        }
        row = 11;
        break;
    default:
        return;
    }
    /* The window (40 pixels taller at the top), then the lit line (green, partly see-through) on the cursor's row. */
    drawDialogMenu(dlgObj->x, dlgObj->y - 40.0f, dlgObj->x + dlgObj->w, dlgObj->y + dlgObj->h);
    if (highlight != 0) {
        Draw_RectClipped(0x6000FF00, 90.0f + dlgObj->x, dlgObj->y + (f32)((row + gBrowserSub->dlgCursor - 2) * 20),
                         10.0f + (420.0f + dlgObj->x), dlgObj->y + (f32)((row + gBrowserSub->dlgCursor - 1) * 20));
    }
    /* One text, or a whole message page. */
    if (!useMsgPage) {
#ifdef VERSION_F2
        /* File 2's message texts are lists of lines */
        MsgText_DrawCentred((char **)BsStrtblGet(5, msg), dlgObj->y);
#else
        Page_DrawTextLine(0, -1, 0, 20, 20.0f + dlgObj->x, dlgObj->y, BsStrtblGet(5, msg));
#endif
    } else {
        Font_DoNothing();
        Font_SetHalfType(1);
#ifdef VERSION_F2
        MsgPage_DrawShifted(msg, -20);
#else
        draw_message_box_text(msg);
#endif
        Font_EndText();
    }
}

/* Draws the registration's yes/no box: its question (text 0 of string table 7) and the two buttons, Yes and No (texts 1
   and 2), 84 by 32 pixels each, with the chosen one lit. Runs every frame while it is up. Name: from Monster Hunter 2's
   decomp. Texts are centred by their length at 10 pixels a byte.

   How the games differ: File 1 draws the chosen button lit or dark as the box's glow pulses; File 2 draws it only while
   the glow rises, so it blinks.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BrowserDlg_DrawYesNo(BrowserObj *dlgObj) {
    s16 buttonX;
    u32 color;
    f32 textX;

    drawDialogMenu(dlgObj->x, dlgObj->y, dlgObj->x + dlgObj->w, dlgObj->y + dlgObj->h);
    Prim_DrawSprite(-1, PageTex_Get(0), 49.0f + dlgObj->x, 145.0f + dlgObj->y, 84, 32, 42, 0, 128, 32);
    Prim_DrawSprite(-1, PageTex_Get(0), 157.0f + dlgObj->x, 145.0f + dlgObj->y, 84, 32, 42, 0, 128, 32);
    textX = dlgObj->x + (dlgObj->w - (f32)(strlen(BsStrtblGet(7, 0)) * 20 / 2)) / 2.0f;
    Page_DrawTextLine(0, -1, 0, 20, textX, 85.0f + dlgObj->y, BsStrtblGet(7, 0));
    textX = 49.0f + dlgObj->x + (f32)((84 - strlen(BsStrtblGet(7, 1)) * 20 / 2) / 2);
    Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (145.0f + dlgObj->y), BsStrtblGet(7, 1));
    textX = 157.0f + dlgObj->x + (f32)((84 - strlen(BsStrtblGet(7, 2)) * 20 / 2) / 2);
    Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (145.0f + dlgObj->y), BsStrtblGet(7, 2));
    switch (gBrowserSub->dlgCursor) {
    case 1:
        buttonX = 49.0f + dlgObj->x;
        break;
    case 2:
        buttonX = 157.0f + dlgObj->x;
        break;
    }
#ifdef VERSION_F2
    if (dlgObj->glowDir == GLOW_RISING) {
        Prim_DrawSprite(0xFF808080, PageTex_Get(0), buttonX, 145.0f + dlgObj->y, 84, 32, 42, 32, 128, 64);
        Font_DoNothing();
    }
#else
    if (dlgObj->glowDir == GLOW_RISING) {
        color = 0xFF808080;
    } else {
        color = 0xFF0A0A0A;
    }
    Prim_DrawSprite(color, PageTex_Get(0), buttonX, 145.0f + dlgObj->y, 84, 32, 42, 32, 128, 64);
    Font_DoNothing();
#endif
}

/* Draws the registration's one-button box: its text (text 3 of string table 7) and the OK button (text 4). Runs every
   frame while it is up. Name: from Monster Hunter 2's decomp.

   How the games differ: File 1 lights the button by the glow and centres the two texts by the lengths of texts 0 and 1
   (the @bug at the top); File 2 blinks it and measures the texts it draws.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BrowserDlg_DrawOk(BrowserObj *dlgObj) {
    s16 buttonX;
    u32 color;
    f32 textX;

    drawDialogMenu(dlgObj->x, dlgObj->y, dlgObj->x + dlgObj->w, dlgObj->y + dlgObj->h);
    Prim_DrawSprite(-1, PageTex_Get(0), dlgObj->x + (dlgObj->w - 84.0f) / 2.0f, 145.0f + dlgObj->y, 84, 32, 42, 0, 128,
                    32);
    textX = dlgObj->x + (dlgObj->w - (f32)(strlen(BsStrtblGet(7, OK_MEASURED_TEXT)) * 20 / 2)) / 2.0f;
    Page_DrawTextLine(0, -1, 0, 20, textX, 85.0f + dlgObj->y, BsStrtblGet(7, 3));
    textX = dlgObj->x + (dlgObj->w - (f32)(strlen(BsStrtblGet(7, OK_MEASURED_LABEL)) * 20 / 2)) / 2.0f;
    Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (145.0f + dlgObj->y), BsStrtblGet(7, 4));
    switch (gBrowserSub->dlgCursor) {
    case 1:
        buttonX = dlgObj->x + (dlgObj->w - 84.0f) / 2.0f;
        break;
    }
#ifdef VERSION_F2
    if (dlgObj->glowDir == GLOW_RISING) {
        Prim_DrawSprite(0xFF808080, PageTex_Get(0), buttonX, 145.0f + dlgObj->y, 84, 32, 42, 32, 128, 64);
        Font_DoNothing();
    }
#else
    if (dlgObj->glowDir == GLOW_RISING) {
        color = 0xFF808080;
    } else {
        color = 0xFF0A0A0A;
    }
    Prim_DrawSprite(color, PageTex_Get(0), buttonX, 145.0f + dlgObj->y, 84, 32, 42, 32, 128, 64);
    Font_DoNothing();
#endif
}

/* Draws a yes/no box of the registration that asks text 5 (dialog kind 9) or text 6 (kind 10) of string table 7, with
   the buttons of texts 1 and 2. Runs every frame while it is up. Name: worked out from what it does.

   How the games differ: as BrowserDlg_DrawYesNo (File 1 lights the button by the glow, File 2 blinks it).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BrowserDlg_DrawQuestion(BrowserObj *dlgObj) {
    s16 buttonX;
    u32 color;
    f32 textX;

    drawDialogMenu(dlgObj->x, dlgObj->y, dlgObj->x + dlgObj->w, dlgObj->y + dlgObj->h);
    Prim_DrawSprite(-1, PageTex_Get(0), 49.0f + dlgObj->x, 165.0f + dlgObj->y, 84, 32, 42, 0, 128, 32);
    Prim_DrawSprite(-1, PageTex_Get(0), 157.0f + dlgObj->x, 165.0f + dlgObj->y, 84, 32, 42, 0, 128, 32);
    switch (gBrowserWork->dlgBoxKind) {
    case 9:
        Page_DrawTextLine(0, -1, 0, 20, dlgObj->x + (dlgObj->w - 240.0f) / 2.0f, 65.0f + dlgObj->y, BsStrtblGet(7, 5));
        break;
    case 10:
        Page_DrawTextLine(0, -1, 0, 20, dlgObj->x + (dlgObj->w - 240.0f) / 2.0f, 35.0f + dlgObj->y, BsStrtblGet(7, 6));
        break;
    }
    textX = 49.0f + dlgObj->x + (f32)((84 - strlen(BsStrtblGet(7, 1)) * 20 / 2) / 2);
    Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (165.0f + dlgObj->y), BsStrtblGet(7, 1));
    textX = 157.0f + dlgObj->x + (f32)((84 - strlen(BsStrtblGet(7, 2)) * 20 / 2) / 2);
    Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (165.0f + dlgObj->y), BsStrtblGet(7, 2));
    switch (gBrowserSub->dlgCursor) {
    case 1:
        buttonX = 49.0f + dlgObj->x;
        break;
    case 2:
        buttonX = 157.0f + dlgObj->x;
        break;
    }
#ifdef VERSION_F2
    if (dlgObj->glowDir == GLOW_RISING) {
        Prim_DrawSprite(0xFF808080, PageTex_Get(0), buttonX, 165.0f + dlgObj->y, 84, 31, 42, 32, 128, 64);
        Font_DoNothing();
    }
#else
    if (dlgObj->glowDir == GLOW_RISING) {
        color = 0xFF808080;
    } else {
        color = 0xFF0A0A0A;
    }
    Prim_DrawSprite(color, PageTex_Get(0), buttonX, 165.0f + dlgObj->y, 84, 31, 42, 32, 128, 64);
    Font_DoNothing();
#endif
}

#ifdef VERSION_F2
/* Draws the leave dialog. Runs every frame while it is up. On the portal's top page, after the browser has ended its
   session for a reason other than a network error, it asks with two buttons (texts 2 to 4 of string table 8); otherwise
   it shows the leaving text with one button, as File 1's. Name: from Monster Hunter 2's decomp.

   How the games differ: File 1's copy (below) has only the one-button box.

   Games: File 2 only.
   Versions: Japanese. */
void BrowserDlg_DrawPortalTop(BrowserObj *dlgObj) {
    s16 buttonX;
    f32 textX;

    if ((s8)gBrowserWork->endReason > 0 && gBrowserWork->netError == 0
        && strcmp(gBrowserState->url, gUrlPortalTop) == 0) {
        drawDialogMenu(dlgObj->x, dlgObj->y, dlgObj->x + dlgObj->w, dlgObj->y + dlgObj->h);
        Prim_DrawSprite(-1, PageTex_Get(0), 80.0f + dlgObj->x, 165.0f + dlgObj->y, 84, 32, 42, 0, 128, 32);
        Prim_DrawSprite(-1, PageTex_Get(0), 216.0f + dlgObj->x, 165.0f + dlgObj->y, 84, 32, 42, 0, 128, 32);
        Page_DrawTextLine(0, -1, 0, 20, 40.0f + dlgObj->x, 80.0f + dlgObj->y, BsStrtblGet(8, 2));
        textX = 80.0f + dlgObj->x + (f32)((84 - strlen(BsStrtblGet(8, 3)) * 20 / 2) / 2);
        Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (165.0f + dlgObj->y), BsStrtblGet(8, 3));
        textX = 216.0f + dlgObj->x + (f32)((84 - strlen(BsStrtblGet(8, 4)) * 20 / 2) / 2);
        Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (165.0f + dlgObj->y), BsStrtblGet(8, 4));
        switch (gBrowserSub->dlgCursor) {
        case 1:
            buttonX = 80.0f + dlgObj->x;
            break;
        case 2:
            buttonX = 216.0f + dlgObj->x;
            break;
        }
        if (dlgObj->glowDir == GLOW_RISING) {
            Prim_DrawSprite(0xFF808080, PageTex_Get(0), buttonX, 165.0f + dlgObj->y, 84, 32, 42, 32, 128, 64);
            Font_DoNothing();
        }
    } else {
        drawDialogMenu(dlgObj->x, dlgObj->y, dlgObj->x + dlgObj->w, dlgObj->y + dlgObj->h);
        Prim_DrawSprite(-1, PageTex_Get(0), 138.0f + dlgObj->x, 185.0f + dlgObj->y, 84, 32, 42, 0, 128, 32);
        Page_DrawTextLine(0, -1, 0, 20, 40.0f + dlgObj->x, 85.0f + dlgObj->y, BsStrtblGet(8, 0));
        textX = 138.0f + dlgObj->x + (f32)((84 - strlen(BsStrtblGet(8, 1)) * 20 / 2) / 2);
        Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (185.0f + dlgObj->y), BsStrtblGet(8, 1));
        switch (gBrowserSub->dlgCursor) {
        case 1:
            buttonX = 138.0f + dlgObj->x;
            break;
        }
        if (dlgObj->glowDir == GLOW_RISING) {
            Prim_DrawSprite(0xFF808080, PageTex_Get(0), buttonX, 185.0f + dlgObj->y, 84, 31, 42, 32, 128, 64);
            Font_DoNothing();
        }
    }
}
#else
/* Draws the leave dialog: the leaving text (text 0 of string table 8) and one button (text 1). Runs every frame while
   it is up. Name: from Monster Hunter 2's decomp. @bug: the button's label is centred by the length of registration
   text 1 (table 7), not of its own text.

   How the games differ: File 2's copy (above) can also ask with two buttons.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void BrowserDlg_DrawPortalTop(BrowserObj *dlgObj) {
    s16 buttonX;
    u32 color;
    f32 textX;

    drawDialogMenu(dlgObj->x, dlgObj->y, dlgObj->x + dlgObj->w, dlgObj->y + dlgObj->h);
    Prim_DrawSprite(-1, PageTex_Get(0), 138.0f + dlgObj->x, 185.0f + dlgObj->y, 84, 32, 42, 0, 128, 32);
    Page_DrawTextLine(0, -1, 0, 20, 40.0f + dlgObj->x, 85.0f + dlgObj->y, BsStrtblGet(8, 0));
    textX = 138.0f + dlgObj->x + (f32)((84 - strlen(BsStrtblGet(F1_US(7, 8), 1)) * 20 / 2) / 2);
    Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (185.0f + dlgObj->y), BsStrtblGet(8, 1));
    switch (gBrowserSub->dlgCursor) {
    case 1:
        buttonX = 138.0f + dlgObj->x;
        break;
    }
    if (dlgObj->glowDir == GLOW_RISING) {
        color = 0xFF808080;
    } else {
        color = 0xFF0A0A0A;
    }
    Prim_DrawSprite(color, PageTex_Get(0), buttonX, 185.0f + dlgObj->y, 84, F1_US(32, 31), 42, 32, 128, 64);
    Font_DoNothing();
}
#endif

/* A page texture's width and height in pixels, as Page_TileImage reads them (Code note: read as whole numbers that
   cannot be below 0, then turned into numbers with a fraction, as the original does). */
#define TEX_W(n) ((f32)(u32)gBrowserWork->texWidth[n])
#define TEX_H(n) ((f32)(u32)gBrowserWork->texHeight[n])
/* match: Page_TileImage rebuilds the original only with the compiler's level 4 settings. */
#pragma optimization_level 4
/* Tiles a page picture (texture slot texSlot) over a page object's rectangle, from its top left corner, row by row, as
   the background of a table or cell (Page_DrawObjBack). Runs every frame such a page is drawn. The tiles of the last
   column and row are cut to the rectangle; each tile reads one texel (picture dot) more than it draws, at its right and
   bottom edges. Places are in pixels. Name: from Monster Hunter 2's decomp. @bug: the count that should stop it after
   512 tiles is a byte (0 to 255), so the test never passes and there is no limit.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072A0E0
void Page_TileImage(BrowserObj *pageObj, u8 texSlot) {
    f32 overhang;
    f32 x;
    u8 tileCount;
    f32 y;
    f32 w;
    f32 h;
    f32 cutRight;
    f32 srcW;
    f32 cutBottom;
    f32 srcH;

    tileCount = 0;
    cutBottom = 0.0f;
    y = pageObj->y - gBrowserState->y;
    /* Each row: how far its tiles pass the rectangle's bottom. */
    for (;;) {
        overhang = (y + TEX_H(texSlot)) - (pageObj->h + (pageObj->y - gBrowserState->y));
        if (overhang > 0.0f) {
            cutBottom = overhang;
            if (cutBottom == 0.0f) {
                return;
            }
        }
        cutRight = 0.0f;
        /* Each tile of the row: how far it passes the right edge; cut it to fit, and draw. */
        x = pageObj->x - gBrowserState->x;
        for (;;) {
            overhang = (x + TEX_W(texSlot)) - (pageObj->w + (pageObj->x - gBrowserState->x));
            if (overhang > 0.0f) {
                cutRight = overhang;
                if (cutRight == 0.0f) {
                    break;
                }
            }
            w = TEX_W(texSlot);
            h = TEX_H(texSlot);
            srcW = TEX_W(texSlot);
            srcH = TEX_H(texSlot);
            if ((cutRight == 0.0f || cutRight == 1.0f) && (cutBottom == 0.0f || cutBottom == 1.0f)) {
                srcW += 1.0f;
                srcH += 1.0f;
            } else if ((cutRight != 0.0f || cutRight == 1.0f) && (cutBottom == 0.0f || cutBottom == 1.0f)) {
                w -= cutRight;
                srcW += 1.0f - cutRight;
                srcH += 1.0f;
            } else if ((cutRight == 0.0f || cutRight == 1.0f) && cutBottom != 0.0f && cutBottom != 1.0f) {
                srcW += 1.0f;
                h -= cutBottom;
                srcH += 1.0f - cutBottom;
            } else {
                w -= cutRight;
                h -= cutBottom;
                srcW += 1.0f - cutRight;
                srcH += 1.0f - cutBottom;
            }
            Prim_DrawSprite(-1, gBrowserWork->texHandle[texSlot], x, y, w, h, 0, 0, srcW, srcH);
            tileCount++;
            if (tileCount > 512) {
                return;
            }
            if (cutRight > 0.0f) {
                break;
            }
            x += TEX_W(texSlot);
        }
        if (cutBottom > 0.0f) {
            return;
        }
        y += TEX_H(texSlot);
    }
}
#pragma optimization_level reset
