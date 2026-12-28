// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > drawing > bars_menu_and_pointer.c */
/* NETWK.BIN: the built-in web browser's screen parts round the page: the scroll bars (right and bottom), the status
   line, the menu, the soft keyboard (the keyboard drawn on screen, for typing with the controller), the pointer and the
   dialog box. Each part is an object: a _Create function makes it and gives it an _Update step (run each frame: it
   follows the part's state, shown, pressed or hidden) and a _Draw step. The objects are kept in layers drawn in order
   (2 the bars and status line, 3 the menu, 4 the keyboard, 6 the dialog box, 8 the pointer); the Bs...Trans functions
   draw one layer. Start at DlgVScroll_Create; the draw steps of the scroll bars, status line and dialog box, and the
   box's _Update, are in windows_and_scroll_bars.c. Page_CreateFrame (frame.c) runs every _Create when the browser
   builds its window.

   Places and sizes are in screen pixels (the screen is 640 by 448). Each _Create also clears four fields of the
   object the game never uses (unk4C, unk50, unkE, unk10: only ever cleared).

   Each part's state, set by the browser and followed by its _Update: hidden, shown, pressed (a scroll bar's arrow),
   or closing (the object's state becomes 99, BOBJ_STATE_FREE, and its draw step frees it).

   BsDialogTrans and BsCursorTrans are from Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_dialogs.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "engine_text_decls.h"
#include "cri/string_2.h"
#include "netwk_f2_screens.h"
#include "bars_menu_and_pointer_externs.h"
#include "netwk_ver.h"

u32 strlen(const char *);
s32 SoftKeyboard_move(u8 *, s32, s32);

/* Draws layer 2's objects: the scroll bars and the status line. Runs once a frame while a lobby web page is up:
   MoveAndTransSet (queueing_the_passes.c) puts it on the frame's draw list, and the leave step (BsQuit01_Push1) does
   too.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsHScrlBarTrans(void) {
    PageObj_DrawLayer(BLAYER_BARS);
}

/* Makes the scroll bar at the page's right edge (mode 1): 16 by 380 pixels, 624 pixels across less the right margin,
   below the top margin. It starts shown.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgVScroll_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = PageObj_Alloc(BLAYER_BARS, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgVScroll_Update;
            obj->draw = DlgVScroll_Draw;
            obj->x = 0x270 - gBrowserState->marginRight;
            obj->y = gBrowserState->marginTop;
            obj->unk4C = 0;
            obj->unk50 = 0;
            obj->w = 16.0f;
            obj->h = 380.0f;
            obj->state = 0;
            obj->glowDir = 0;
            obj->blink = 0;
            obj->glow = 0;
            obj->unkE = 0;
            obj->unk10 = 0;
            obj->timer = 0;
            gBrowserWork->dlgVScrollState = 2;
        }
        break;
    }
}

/* The right scroll bar's step, each frame: its look follows the bar's state (dlgVScrollState). 1 hidden; 2 shown;
   3 the up arrow pressed and 4 the down arrow pressed, each shown pressed for 4 frames and then back to shown;
   5 closing (the object's state 99: its draw frees it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgVScroll_Update(BrowserObj *obj) {
    switch (gBrowserWork->dlgVScrollState) {
    case 1:
        obj->state = 0;
        break;
    case 2:
        obj->state = 1;
        break;
    case 3:
        obj->state = 2;
        if (obj->timer++ > 2) {
            obj->timer = 0;
            gBrowserWork->dlgVScrollState = 2;
        }
        break;
    case 4:
        obj->state = 3;
        if (obj->timer++ > 2) {
            obj->timer = 0;
            gBrowserWork->dlgVScrollState = 2;
        }
        break;
    case 5:
        obj->state = 0x63;
        break;
    }
}

/* Draws layer 2's objects, as BsHScrlBarTrans does. The names of the three (BsHScrlBarTrans, this, BsTitleBarTrans)
   speak of one bar each, but each draws the whole bars layer, and all three are queued every frame, so the layer is
   drawn three times. Runs once a frame while a lobby web page is up: MoveAndTransSet (queueing_the_passes.c) puts it on
   the frame's draw list, and the leave step (BsQuit01_Push1) does too.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsVScrlBarTrans(void) {
    PageObj_DrawLayer(BLAYER_BARS);
}

/* Makes the scroll bar at the page's bottom edge (mode 1): 584 by 16 pixels, from the left margin, 412 pixels down
   less the bottom margin. It starts shown.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgHScroll_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = PageObj_Alloc(BLAYER_BARS, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgHScroll_Update;
            obj->draw = DlgHScroll_Draw;
            obj->x = gBrowserState->marginLeft;
            obj->y = 0x19C - gBrowserState->marginBottom;
            obj->unk4C = 0;
            obj->unk50 = 0;
            obj->w = 584.0f;
            obj->h = 16.0f;
            obj->state = 0;
            obj->glowDir = 0;
            obj->blink = 0;
            obj->glow = 0;
            obj->unkE = 0;
            obj->unk10 = 0;
            obj->timer = 0;
            gBrowserWork->dlgHScrollState = 2;
        }
        break;
    }
}

/* The bottom scroll bar's step, each frame: its look follows the bar's state (dlgHScrollState). 1 hidden; 2 shown;
   3 the left arrow pressed and 4 the right arrow pressed, each shown pressed for 4 frames and then back to shown;
   5 closing (the object's state 99: its draw frees it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgHScroll_Update(BrowserObj *obj) {
    switch (gBrowserWork->dlgHScrollState) {
    case 1:
        obj->state = 0;
        break;
    case 2:
        obj->state = 1;
        break;
    case 3:
        obj->state = 2;
        if (obj->timer++ > 2) {
            obj->timer = 0;
            gBrowserWork->dlgHScrollState = 2;
        }
        break;
    case 4:
        obj->state = 3;
        if (obj->timer++ > 2) {
            obj->timer = 0;
            gBrowserWork->dlgHScrollState = 2;
        }
        break;
    case 5:
        obj->state = 0x63;
        break;
    }
}

/* Draws layer 2's objects, as BsHScrlBarTrans does. The name says title bar, but it draws the whole bars layer (see
   BsVScrlBarTrans). Runs once a frame while a lobby web page is up: MoveAndTransSet (queueing_the_passes.c) puts it on
   the frame's draw list, and the leave step (BsQuit01_Push1) does too.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsTitleBarTrans(void) {
    PageObj_DrawLayer(BLAYER_BARS);
}

/* Makes the status line under the bottom bar (mode 1): the strip that shows the page's title, its address, or the
   text of what the pointer is on. 20 pixels tall, as wide as the screen less its margins, 428 pixels down less the
   bottom margin. It starts showing the title.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgStatus_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = PageObj_Alloc(BLAYER_BARS, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgStatus_Update;
            obj->draw = DlgStatus_Draw;
            obj->x = gBrowserState->marginLeft;
            obj->y = 0x1AC - gBrowserState->marginBottom;
            obj->unk4C = 0;
            obj->unk50 = 0;
            obj->w = 0x280 - gBrowserState->marginLeft - gBrowserState->marginRight;
            obj->h = 20.0f;
            obj->state = 0;
            obj->glowDir = 0;
            obj->blink = 0;
            obj->glow = 0;
            obj->unkE = 0;
            obj->unk10 = 0;
            gBrowserWork->dlgStatusState = BDLG_STATUS_TITLE;
        }
        break;
    }
}

/* The status line's step, each frame: its look follows the line's state (dlgStatusState). 1 the page's title, 2 a
   label and the page's address, 3 the text of what the pointer is on (the object shows each as state 1 to 3);
   4 hidden; 5 closing (the object's state 99: its draw frees it).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgStatus_Update(BrowserObj *obj) {
    switch (gBrowserWork->dlgStatusState) {
    case 4:
        obj->state = 0;
        break;
    case 1:
        obj->state = 1;
        break;
    case 2:
        obj->state = 2;
        break;
    case 3:
        obj->state = 3;
        break;
    case 5:
        obj->state = 0x63;
        break;
    }
}

/* Draws layer 3's objects: the page's menu. Runs once a frame while a lobby web page is up: MoveAndTransSet
   (queueing_the_passes.c) puts it on the frame's draw list, and the leave step (BsQuit01_Push1) does too.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsToolMenuTrans(void) {
    PageObj_DrawLayer(BLAYER_MENU);
}

/* Makes the page's menu (mode 1): 200 by 150 pixels, its top left corner at 200, 150. It starts hidden.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgMenu_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = PageObj_Alloc(BLAYER_MENU, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgMenu_Update;
            obj->draw = DlgMenu_Draw;
            obj->x = 200.0f;
            obj->y = 150.0f;
            obj->unk4C = 0;
            obj->unk50 = 0;
            obj->w = 200.0f;
            obj->h = 150.0f;
            obj->state = 0;
            obj->glowDir = 0;
            obj->blink = 0;
            obj->glow = 0;
            obj->unkE = 0;
            obj->unk10 = 0;
            gBrowserWork->dlgMenuState = 0;
        }
        break;
    }
}

/* The menu's step, each frame: its look follows the menu's state (dlgMenuState). 0 hidden; 1 shown; 2 closing (the
   object's state 99: its draw frees it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgMenu_Update(BrowserObj *obj) {
    switch (gBrowserWork->dlgMenuState) {
    case 0:
        obj->state = 0;
        break;
    case 1:
        obj->state = 1;
        break;
    case 2:
        obj->state = 0x63;
        break;
    }
}

/* Opens the soft keyboard on a box's text, with room for the given number of letters (at most 255), in the keyboard
   layout the box asks for (its third value, named color here: 1 to 5, Page_Click picks it), and keeps a copy of the
   text as the keyboard's text (an empty one when the text is longer than 255). Runs when the player clicks a text or
   password box (Page_Click); the keyboard appears on screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Browser_OpenKeyboard(char *msg, s16 len, s32 color) {
    if ((u32)len > 0xFF) {
        len = 0xFF;
    }
    if (strlen(msg) > 0xFF) {
        strcpy(gBrowserWork->kbdText, gStrEmpty);
    } else {
        strcpy(gBrowserWork->kbdText, msg);
    }
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    SoftKeyboard_pos_set(66.0f, 0x12C);
#endif
    SoftKeyboard_set(0, color, len, msg);
}

/* A frame of the soft keyboard, for whatever form text is being typed: draws it (letters 22 by 22 pixels, the
   keyboard at 64, 300) and moves it on. When the player accepts, it closes the keyboard and returns the typed text.
   When the player cancels, it closes it and returns the text with its first letter set to -1 (no real letter has that
   value), so the caller can tell. While typing goes on it returns nothing (0).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
char *Browser_RunKeyboard(void) {
    s8 r;

    set_font_glyph_sizes(0x16, 0x16);
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    {
        /* the US and PAL discs pass two words of the main program's pad state as they are */
        extern s32 D_us_00300888, D_us_00300880;

        r = SoftKeyboard_move((u8 *)gBrowserWork->kbdText, D_us_00300888, D_us_00300880);
    }
#else
    r = SoftKeyboard_move((u8 *)gBrowserWork->kbdText, gCtrlCur[0], (s16)(gCtrl[0] % 0xFFFF));
#endif
    switch (r) {
    case 1:
        SoftKeyboard_exit();
        return gBrowserWork->kbdText;
    case -1:
        SoftKeyboard_exit();
        gBrowserWork->kbdText[0] = -1;
        return gBrowserWork->kbdText;
    case 0:
        SoftKeyboard_pos_set(F2_WEST(64.0f, 66.0f), 0x12C);
        DispSoftkeyboard(0);
        break;
    }
    return 0;
}

/* Draws layer 4's objects: the soft keyboard. Runs once a frame while a lobby web page is up: MoveAndTransSet
   (queueing_the_passes.c) puts it on the frame's draw list, and the leave step (BsQuit01_Push1) does too.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsSoftKbdTrans(void) {
    PageObj_DrawLayer(BLAYER_KEYBOARD);
}

/* Makes the soft keyboard's object (mode 1). It has no place or size of its own (0 by 0 at 0, 0: the keyboard code
   places itself); the object starts shown and the keyboard's state starts at 2, waiting (BDLG_INPUT_IDLE).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgInput_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = PageObj_Alloc(BLAYER_KEYBOARD, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgInput_Update;
            obj->draw = DlgInput_Draw;
            obj->x = 0.0f;
            obj->y = 0.0f;
            obj->unk4C = 0;
            obj->unk50 = 0;
            obj->w = 0.0f;
            obj->h = 0.0f;
            obj->state = 1;
            obj->glowDir = 0;
            obj->blink = 0;
            obj->glow = 0;
            obj->unkE = 0;
            obj->unk10 = 0;
            gBrowserWork->dlgInputState = 2;
        }
        break;
    }
}

/* The soft keyboard's step, each frame: its look follows the keyboard's state (dlgInputState). 1 open (shown);
   2 waiting (hidden); 3 closing (the object's state 99: its draw frees it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgInput_Update(BrowserObj *obj) {
    switch (gBrowserWork->dlgInputState) {
    case 2:
        obj->state = 0;
        break;
    case 1:
        obj->state = 1;
        break;
    case 3:
        obj->state = 0x63;
        break;
    }
}

/* Draws layer 8's objects: the pointer. Runs once a frame while a lobby web page is up: MoveAndTransSet
   (queueing_the_passes.c) puts it on the frame's draw list, and the leave step (BsQuit01_Push1) does too.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072ED80
// src: MH1 0x005E4C80
void BsCursorTrans(void) {
    PageObj_DrawLayer(BLAYER_POINTER);
}

/* Makes the pointer (mode 1): 20 by 20 pixels at 150, 100, shown. Its pulse step (glow) starts at 5; the draw sets it
   to 15 (40 in File 2) on its first frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgPointer_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = PageObj_Alloc(BLAYER_POINTER, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgPointer_Update;
            obj->draw = DlgPointer_Draw;
            obj->x = 150.0f;
            obj->y = 100.0f;
            obj->unk4C = 0;
            obj->unk50 = 0;
            obj->w = 20.0f;
            obj->h = 20.0f;
            obj->state = 0;
            obj->glowDir = 0;
            obj->blink = 0;
            obj->glow = 5;
            obj->unkE = 0;
            obj->unk10 = 0;
            gBrowserWork->dlgPointerState = 1;
            gBrowserWork->cursorOnLink = 0;
        }
        break;
    }
}

/* The pointer's step, each frame: its look follows the pointer's state (dlgPointerState). 1 shown; 2 hidden (a
   dialog has the pad); 3 closing (the object's state 99: its draw frees it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgPointer_Update(BrowserObj *obj) {
    switch (gBrowserWork->dlgPointerState) {
    case 2:
        obj->state = 0;
        break;
    case 1:
        obj->state = 1;
        break;
    case 3:
        obj->state = 0x63;
        break;
    }
}

/* page object number i (NetBrowserWork.pageObj holds them as words) */
#define PAGE_OBJ(i) ((BrowserObj *)gBrowserWork->pageObj[i])
/* object i again, through the address of its slot taken as a number (see DlgPointer_Draw's Code note) */
#define PAGE_OBJ_BY_SLOT(i) (*(BrowserObj **)((u32)&gBrowserWork->pageObj[i]))
#define POINTER_GLOW_STEP BY_GAME(15, 40)   /* how fast the frame's glow pulses (File 2's is faster) */
/* Draws the pointer, or the focus (the frame round the link or box the player will pick). Nothing on a plain page, nor
   while the browser's first page is asked for, read or fading in. When the page has no free pointer, the focused link's
   frame pulses; with nothing in focus the pointer is parked at the bottom left (twice the left margin across, 414
   pixels down). With a free pointer, the pointer is tested against the page's links and form boxes: the one under it
   is framed (with the other halves of a link split over two lines) and becomes the focus, and the pointer is drawn
   active. Runs every frame while the page is up (BsCursorTrans draws the pointer's layer).
   Code note: the object under test is read a second way (PAGE_OBJ_BY_SLOT) for the width and height tests; the
   original reads it so, and so do Page_Click and Page_PointAt.
   Name: worked out from what it does.

   How the games differ: the glow's step is 40 in File 2.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 src/lobby/browser_dialogs.c DlgPointer_Draw (mh2-decomp, CC0), with Outbreak's status bar test
void DlgPointer_Draw(BrowserObj *obj) {
    u16 i;
    s8 onTarget;
    s32 color;
    f32 x;
    f32 y;
    f32 pointerX;
    f32 pointerY;
    BrowserObj *target;

    /* Hidden: nothing; freed: give the object back. */
    switch (obj->state) {
    case BOBJ_STATE_HIDDEN:
        return;
    case BOBJ_STATE_SHOWN:
        break;
    case BOBJ_STATE_FREE:
        PageObj_Free(obj);
        gBrowserWork->freedObjs++;
        return;
    }
    /* Nothing to draw on a plain page or while the page loads. */
    if (gBrowserState->plain != 0) {
        return;
    }
    if (gBrowserState->initMode != 0) {
        switch (gBrowserState->page) {
        case PAGE_LOAD_REQUESTED:
        case PAGE_LOAD_PARSING:
            return;
        }
        if (gBrowserState->fade != 0) {
            return;
        }
    }
    /* No free pointer: the focus frame pulses (its brightness goes up and down by the glow step). */
    if ((gBrowserState->style & PAGE_STYLE_POINTER) == 0) {
        if (gBrowserWork->focus == 0) {
            gBrowserSub->cursorX = gBrowserState->marginLeft * 2;
            gBrowserSub->cursorY = 414;
        } else {
            if ((s8)gBrowserWork->cursorOnLink != 0) {
                obj->blink = 0;
                gBrowserWork->cursorOnLink = 0;
            }
            if (obj->blink <= 0) {
                obj->glow = POINTER_GLOW_STEP;
            }
            if (obj->blink >= 255) {
                obj->glow = -POINTER_GLOW_STEP;
            }
            obj->blink += obj->glow;
            if (gBrowserWork->dlgBoxKind != BDLG_KIND_NONE) {
                return;
            }
            Page_DrawFocus(obj);
        }
        return;
    }
    /* The pointer: active when over the status line's target, never off the page. */
    switch (gBrowserWork->dlgStatusState) {
    case BDLG_STATUS_TARGET:
        onTarget = 1;
        break;
    default:
        onTarget = 0;
        break;
    }
    if (gBrowserSub->cursorX > gBrowserState->marginLeft + PAGE_VIEW_W) {
        onTarget = 0;
    }
    if (gBrowserSub->cursorY > gBrowserState->marginTop + PAGE_VIEW_H) {
        onTarget = 0;
    }
    switch (gBrowserWork->dlgBoxKind) {
    case BDLG_KIND_NONE:
    case BDLG_KIND_LOADING:
        if (gBrowserWork->dlgMenuState == BDLG_MENU_HIDDEN && PAGE_OBJ(gBrowserSub->activeObj) != NULL
            && PAGE_OBJ(gBrowserSub->activeObj)->kind != PAGE_OBJ_SELECT
) {
            if ((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) {
                if (!(gBrowserSub->cursorY < 412 - gBrowserState->marginBottom)) {
                    break;
                }
            } else if (!(gBrowserSub->cursorY < 432 - gBrowserState->marginBottom)) {
                break;
            }
            /* Test each link and form box on the page; the first under the pointer is framed and becomes the focus. */
            for (i = 0; i < PAGE_OBJ_COUNT; i++) {
                if (PAGE_OBJ(i) == NULL) {
                    break;
                }
                if (!PAGE_OBJ(i)->active) {
                    continue;
                }
                switch (PAGE_OBJ(i)->kind) {
                case PAGE_OBJ_STRUCK:
                case PAGE_OBJ_UNDERLINED:
                    if ((u8)*PAGE_OBJ(i)->s1 == 0) {
                        continue;
                    }
                    goto check;
                case PAGE_OBJ_IMAGE:
                    if (PAGE_OBJ(i)->active == PAGE_IMG_MAP) {
                        goto check;
                    }
                    if (PAGE_OBJ(i)->active != PAGE_IMG_INPUT) {
                        continue;
                    }
                case PAGE_OBJ_LINK:
                case PAGE_OBJ_TEXT_INPUT:
                case PAGE_OBJ_PASSWORD:
                case PAGE_OBJ_SELECT:
                case PAGE_OBJ_SUBMIT:
                case PAGE_OBJ_RESET:
                case PAGE_OBJ_BUTTON:
                case PAGE_OBJ_RADIO:
                case PAGE_OBJ_CHECKBOX:
                check:
                    x = PAGE_OBJ(i)->x - (f32)gBrowserState->x;
                    pointerX = gBrowserSub->cursorX;
                    if (pointerX < x) {
                        continue;
                    }
                    target = PAGE_OBJ_BY_SLOT(i);
                    if (!(pointerX <= PAGE_OBJ_BY_SLOT(i)->w + x)) {
                        continue;
                    }
                    y = PAGE_OBJ(i)->y - (f32)gBrowserState->y;
                    pointerY = gBrowserSub->cursorY;
                    if (pointerY <= y) {
                        continue;
                    }
                    if (!(pointerY < target->h + y)) {
                        continue;
                    }
                    if ((s8)gBrowserWork->cursorOnLink != 0) {
                        obj->blink = 0;
                        gBrowserWork->cursorOnLink = 0;
                    }
                    if (obj->blink <= 0) {
                        obj->glow = POINTER_GLOW_STEP;
                    }
                    if (obj->blink >= 255) {
                        obj->glow = -POINTER_GLOW_STEP;
                    }
                    obj->blink += obj->glow;
                    color = obj->glow > 0 ? 0xFF808080 : 0xFF0A0A0A;
                    Page_DrawFrame(color, 3, PAGE_OBJ(i)->x - (f32)gBrowserState->x - 2.0f,
                                   PAGE_OBJ(i)->y - (f32)gBrowserState->y - 2.0f,
                                   2.0f + (PAGE_OBJ(i)->x + PAGE_OBJ(i)->w - (f32)gBrowserState->x),
                                   2.0f + (PAGE_OBJ(i)->y + PAGE_OBJ(i)->h - (f32)gBrowserState->y));
                    if (PAGE_OBJ(i)->kind == PAGE_OBJ_LINK) {
                        if (PAGE_OBJ(i - 1) != NULL && PAGE_OBJ(i - 1)->active &&
                            strcmp(PAGE_OBJ(i - 1)->s1, PAGE_OBJ(i)->s1) == 0) {
                            Page_DrawFrame(color, 3, PAGE_OBJ(i - 1)->x - (f32)gBrowserState->x - 2.0f,
                                           PAGE_OBJ(i - 1)->y - (f32)gBrowserState->y - 2.0f,
                                           2.0f + (PAGE_OBJ(i - 1)->x + PAGE_OBJ(i - 1)->w - (f32)gBrowserState->x),
                                           2.0f + (PAGE_OBJ(i - 1)->y + PAGE_OBJ(i - 1)->h - (f32)gBrowserState->y));
                        }
                        if (PAGE_OBJ(i + 1) != NULL && PAGE_OBJ(i + 1)->active &&
                            strcmp(PAGE_OBJ(i + 1)->s1, PAGE_OBJ(i)->s1) == 0) {
                            Page_DrawFrame(color, 3, PAGE_OBJ(i + 1)->x - (f32)gBrowserState->x - 2.0f,
                                           PAGE_OBJ(i + 1)->y - (f32)gBrowserState->y - 2.0f,
                                           2.0f + (PAGE_OBJ(i + 1)->x + PAGE_OBJ(i + 1)->w - (f32)gBrowserState->x),
                                           2.0f + (PAGE_OBJ(i + 1)->y + PAGE_OBJ(i + 1)->h - (f32)gBrowserState->y));
                        }
                    }
                    onTarget = 1;
                    gBrowserWork->focus = i;
                    goto done;
                default:
                    continue;
                }
            }
        }
        break;
    }
done:
    /* Draw the pointer, plain or active. */
    switch (onTarget) {
    case 0:
        Page_DrawMark(PAGE_WIDGET_POINTER, gBrowserSub->cursorX, gBrowserSub->cursorY);
        break;
    case 1:
        Page_DrawMark(PAGE_WIDGET_POINTER_ACTIVE, gBrowserSub->cursorX, gBrowserSub->cursorY);
        break;
    }
}

/* Draws layer 6's objects: the dialog box. MoveAndTransSet (queueing_the_passes.c) queues it every frame, and alone
   while the browser starts or the first page loads; the leave step (BsQuit01_Push1) and File 2's dialog set-up
   (Browser_SetupDialog) queue it too.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072F660
// src: MH1 0x005E54A0
void BsDialogTrans(void) {
    PageObj_DrawLayer(BLAYER_BOX);
}

/* Makes the dialog box (mode 1): 213 by 128 pixels, its top left corner at 213, 128. It starts with no box to show
   (box kind 1, BDLG_KIND_NONE).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void DlgBox_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = PageObj_Alloc(BLAYER_BOX, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgBox_Update;
            obj->draw = DlgBox_Draw;
            obj->x = 213.0f;
            obj->y = 128.0f;
            obj->unk4C = 0;
            obj->unk50 = 0;
            obj->w = 213.0f;
            obj->h = 128.0f;
            obj->state = 0;
            obj->glowDir = 1;
            obj->blink = 0;
            obj->glow = 0;
            obj->unkE = 0;
            obj->unk10 = 0;
            gBrowserWork->dlgBoxKind = 1;
        }
        break;
    }
}

/* the object the dialog is open for */
#define ACTIVE ((BrowserObj *)gBrowserWork->pageObj[gBrowserSub->activeObj])

/* Draws the soft keyboard's text box and, when the keyboard closes, takes what was typed: into the page's text or
   password box, or, for a sign-up field, into the record being edited (gPersonalDataEdit). With nothing being edited
   the text is an address to go to. Box 08 goes into box 00's field (the record keeps one field for both); box 03
   always takes 8 letters. At the end the page is marked as loading its images again (PAGE_LOAD_IMAGES), so the
   browser checks its pictures once more before the page counts as done. Runs every frame while the keyboard is up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 src/lobby/browser_draw.c DlgInput_Draw (mh2-decomp, CC0), with Outbreak's registration fields
void DlgInput_Draw(BrowserObj *obj) {
    char *text;
    s16 maxLen;
    s16 len;
    u16 i;

    switch (obj->state) {
    case BOBJ_STATE_HIDDEN:
        return;
    case BOBJ_STATE_SHOWN:
        break;
    case BOBJ_STATE_FREE:
        PageObj_Free(obj);
        gBrowserWork->freedObjs++;
        return;
    }
    Font_SetHalfType(1);
    /* Run the keyboard this frame; nothing more until it closes. */
    text = Browser_RunKeyboard();
    Font_EndText();
    if (text == NULL) {
        return;
    }
    /* Cancelled: back to the page. */
    if (gBrowserWork->kbdText[0] == -1) {
        gBrowserSub->activeObj = 0;
        gBrowserSub->dlgMode = BDLG_MODE_PAGE;
        gBrowserWork->dlgInputState = BDLG_INPUT_IDLE;
        gBrowserWork->dlgPointerState = BDLG_POINTER_SHOWN;
        gBrowserWork->dlgMenuState = BDLG_MENU_HIDDEN;
        gBrowserState->page = PAGE_LOAD_IMAGES;
        return;
    }
    /* No box picked: the text is an address; go there. */
    if (gBrowserSub->activeObj == 0) {
        SetNextURL(gBrowserWork->kbdText);
        gBrowserSub->activeObj = 0;
        gBrowserWork->dlgPointerState = BDLG_POINTER_SHOWN;
        gBrowserWork->dlgMenuState = BDLG_MENU_HIDDEN;
        if (gBrowserState->page == PAGE_LOAD_IMAGES) {
            gBrowserWork->dlgInputState = BDLG_INPUT_IDLE;
            To_ReqCancelWait(PAGE_LOAD_IMAGES);
            return;
        }
        Browser_ResetToModeOne();
    } else {
        /* Copy the text into the box, cut to the box's length. */
        maxLen = ACTIVE->sub;
        len = strlen(gBrowserWork->kbdText);
        if (ACTIVE->sub < len) {
            len = maxLen;
        }
        for (i = 0; i < len; i++) {
            *ACTIVE->s2 = gBrowserWork->kbdText[i];
            ACTIVE->s2++;
        }
        *ACTIVE->s2 = 0;
        ACTIVE->s2 -= len;
        /* A sign-up field: the box's two-digit number says which part of the record it fills. */
        if (ACTIVE->field == 4) {
            switch ((((u8 *)ACTIVE->s1)[1] - '0') + (((u8 *)ACTIVE->s1)[0] - '0') * 10) {
            case 0:
                memcpy(gPersonalDataEdit->box00, gBrowserWork->kbdText, len + 1);
                break;
            case 1:
                memcpy(gPersonalDataEdit->box01, gBrowserWork->kbdText, len + 1);
                break;
            case 2:
                switch (strlen(gBrowserWork->kbdText)) {
                case 1:
                    if (gBrowserWork->kbdText[0] == '0') {
                        *ACTIVE->s2 = 0;
                    } else {
                        gPersonalDataEdit->box02 = gBrowserWork->kbdText[0] - '0';
                    }
                    break;
                case 2:
                    gPersonalDataEdit->box02 = (gBrowserWork->kbdText[0] - '0') * 10 + (gBrowserWork->kbdText[1] - '0');
                    if (gPersonalDataEdit->box02 == 0) {
                        *ACTIVE->s2 = 0;
                    }
                    break;
                case 0:
                default:
                    gPersonalDataEdit->box02 = 0;
                    break;
                }
                break;
            case 3:
                memcpy(gPersonalDataEdit->box03, gBrowserWork->kbdText, 8);
                break;
            case 8:
                memcpy(gPersonalDataEdit->box00, gBrowserWork->kbdText, len + 1);
                break;
            case 5:
                memcpy(gPersonalDataEdit->box05, gBrowserWork->kbdText, len + 1);
                break;
            case 7:
                memcpy(gPersonalDataEdit->box07, gBrowserWork->kbdText, len + 1);
                break;
            }
        }
    }
    gBrowserSub->activeObj = 0;
    gBrowserSub->dlgMode = BDLG_MODE_PAGE;
    gBrowserWork->dlgPointerState = BDLG_POINTER_SHOWN;
    gBrowserWork->dlgInputState = BDLG_INPUT_IDLE;
    gBrowserState->page = PAGE_LOAD_IMAGES;
}
