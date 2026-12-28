// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > drawing > adding_page_items.c */
/* NETWK.BIN: builds the lobby web page the player sees. The page reader (the HTML parser: HTML is the text form web
   pages come in) calls these functions for each thing it finds: texts, links, buttons, lists, pictures, tables and
   forms (the boxes and buttons the player fills in and sends). Each one becomes a page object through Draw_Cmd, with
   its place on the page and its words kept in the browser's text store (the command buffer). shapes.c draws the objects
   later.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_draw_cmds.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z104.c, src/lobby/f/lb_z117.c, src/lobby/f/lb_z128.c,
   src/lobby/f/lb_dd10.c, src/lobby/f/lb_dr2.c.

   The names are those projects'; a #define gives the one the game's symbol lists use.

   A web-page frame (HTML's frames) is a page shown inside part of another page. Many of these functions add nothing
   while the page reader reads such a page (gHtml->inFrame set), so only the outer page gets the object.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#define Draw_Cmd AppendWork
#define Draw_Title stockTitle
#define Page_Extend grow_page_size
#define Draw_Submit stockSendButton
#define Draw_Reset stockResetButton
#define Draw_PageButton stockSpButton
#define Draw_TextInput stockTextField
#define Draw_PasswordInput stockPassField
#define Draw_SelectBegin stockStartPulldown
#define Draw_Option stockMiddlePulldown
#define Draw_Radio stockRadioButton
#define Draw_Checkbox stockCheckBox
#define Draw_Cell draw_table_cell
#define Draw_FormBegin stockActionURL
#define Draw_Hidden stockHiddenField

#include "capcom/browser.h"
#include "netwk_browser.h"
#include "capcom/common_9.h"
#include "capcom/html.h"
#include "collection_f2.h"
#include "capcom/lobby_net.h"
#include "adding_page_items_decls.h"
#include "web_pages.h"

/* page object number i (NetBrowserWork.pageObj holds them as words) */
#define PAGE_OBJ(i) ((BrowserObj *)gBrowserWork->pageObj[i])

char *strcpy(char *dst, const char *src);
#define PAGE_TITLE_MAX 60
s32 strcmp(const char *a, const char *b);
void Page_SetMargins(u8 mode, s32 marginMode);
void stockTitle(u8 *text);

/* Starts a new, empty page: the page reader calls it when it starts reading a page that is not inside a web-page
   frame, and the old page's objects go.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072AC00
void Html_NewPage(void) {
    Page_New();
}

/* A page that moves on by itself (HTML's <META> refresh): keeps the address url and opens it after secs seconds (30
   frames each; 0 waits one second).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void stockMetaRefresh(s32 secs, char *url) {
    memset(gBrowserState->url, 0, sizeof(gBrowserState->url));
    strcpy(gBrowserState->url, url);
    if (secs == 0) {
        gBrowserWork->refreshTimer = 30;
    } else {
        gBrowserWork->refreshTimer = secs * 30;
    }
}

/* Sets the page's background colour (HTML's <BODY BGCOLOR>). A plain page (one of the game's data pages, shown black
   with no scroll bar or status bar; set_csv_block_kind marks it) always gets black.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void stockBgColor(u32 color) {
    if (gBrowserState->plain != 0) {
        gBrowserState->bgColor = 0xFF000000;
    } else {
        gBrowserState->bgColor = color | 0xFF000000;
    }
}

/* Keeps the page's base address (HTML's <BASE HREF>): links that give only part of an address are read from it.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005E10B0
void stockBaseURL(char *url) {
    memset(gBrowserState->baseUrl, 0, sizeof(gBrowserState->baseUrl));
    strcpy(gBrowserState->baseUrl, url);
    BsUrlBaseSet(gBrowserState->baseUrl);
}

/* Draw_Cmd's form values (kinds 6 and 7): src copied to the command buffer as
 * the object's s2, in a maxlen + 1 byte field (the rest skipped); the whole
 * command is dropped when the buffer can't take it. */
#define DRAW_VALUE(src)                                                                        \
    if (maxlen + (gBrowserWork->cmdPtr - gBrowserWork->cmdBuf) >= BROWSER_CMD_BUF_SIZE) {      \
        return;                                                                                \
    }                                                                                          \
    PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr;                                            \
    len = strlen((char *)(src));                                                               \
    for (j = 0; j < len; j++) {                                                                \
        *gBrowserWork->cmdPtr++ = (src)[j];                                                    \
    }                                                                                          \
    *gBrowserWork->cmdPtr++ = 0;                                                               \
    gBrowserWork->cmdPtr += maxlen - len;

/* The field of the registration record named by the object's name ("00" ..
 * "08"), cut to maxlen; the value given (DRAW_VALUE) when it is empty. */
#define DRAW_FIELD(f)                                                                          \
    len = strlen((char *)gPersonalDataEdit->f);                                                \
    if (len > 0) {                                                                             \
        PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr;                                        \
        if (maxlen < len) {                                                                    \
            len = maxlen;                                                                      \
        }                                                                                      \
        for (j = 0; j < len; j++) {                                                            \
            *gBrowserWork->cmdPtr++ = gPersonalDataEdit->f[j];                                 \
        }                                                                                      \
        *gBrowserWork->cmdPtr++ = 0;                                                           \
        gBrowserWork->cmdPtr += maxlen - len;                                                  \
        break;                                                                                 \
    }                                                                                          \
    goto dflt;

/* Adds one object to the page: a text, link, box, button, list, picture, table or form part (kind, one of PageObjKind).
   Every other function of this file comes here. It takes the first free page object (none free: the object is dropped),
   places it from (x, y) to (x2, y2) inside the page's margins, and copies its words (s1 to s3) into the text store. A
   word that does not fit in the store leaves the object's words empty.

   Step map:
     1. Only the portal's pages take objects. Find a free page object.
     2. Checks by kind: a log-in box with more than 16 letters is dropped; a picture's caption (s3) is cut to its
        width.
     3. Drop-down lists: the start takes the next list number; each option gets its list's number and its place in
        the list (tex); the end closes the list's start object (in place of a new object), gives it the chosen
        option's place and words (the first option's when none is chosen), and closes its options.
     4. Copy the words into the text store. A text or password box takes what it shows (its second word) from the
        kept log-in (field 1: the log-in id; 2: the password) or from the sign-up details (field 4: the box the
        object's two-digit name gives), in a space of maxlen + 1 letters (maxlen: the box's letter limit). Field 1
        also copies the page's own value, cut to 14 letters, into the account's user id, whatever the box shows.
     5. Fill in the object: kind, place, size, colour (texts and links get a palette slot by colour), letter size.
     6. Decide again which objects the pointer can reach (PageObj_Activate), and drop the focus when its object lies
        below the view.
   Name: from Monster Hunter 2's decomp; the symbol lists use AppendWork, from Monster Hunter 1's symbols.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Draw_Cmd(u8 kind, u8 sub, u16 x, u16 y, u16 x2, u16 y2, u32 color, u8 size, u8 field,
              u8 maxlen, u8 *s1, u8 *s2, u8 *s3) {
    u8 buf[256];
    u16 n;
    u16 len3;
    u8 ok;
    u8 grp;
    u8 cnt;
    u32 i;
    u32 j;
    u8 len;
    u8 num;
    BrowserObj *o;

    grp = 0;
    cnt = 1;
    ok = 1;
    /* 1. Only the portal's pages take objects. The other top modes add nothing: 1 the lobby's own pages, 2 the error
       page, 3 and 4 modes nothing in the code sets. */
    switch (gBrowserTopMode) {
    case BROWSER_TOP_PORTAL:
        break;
    case 1:
        return;
    case 2:
        return;
    case 3:
        return;
    case 4:
        return;
    default:
        return;
    }
    i = 0;
    /* Inside the page's margins. */
    x += gBrowserState->marginLeft;
    y += gBrowserState->marginTop;
    x2 += gBrowserState->marginLeft;
    y2 += gBrowserState->marginTop;
    /* Find the first free page object (none: drop this one). */
    for (;;) {
        if (kind == 0) {
            break;
        }
        if (i == PAGE_OBJ_COUNT) {
            return;
        }
        if (PAGE_OBJ(i)->active == 0) {
            break;
        }
        i++;
    }
    /* 2. Checks by kind. A log-in box (fields 1 to 3) holds at most 16 letters. */
    switch (kind) {
    case PAGE_OBJ_TEXT_INPUT:
    case PAGE_OBJ_PASSWORD:
        if (field > 0 && field < 4 && strlen((char *)s2) > 16) {
            return;
        }
        break;
    case PAGE_OBJ_IMAGE:
        /* A picture's caption: none when the picture is 16 pixels high or less; else cut to fit its width (8 pixels a
           letter). */
        if (sub == PAGE_IMG_IMAGE || sub == PAGE_IMG_MAP || sub == PAGE_IMG_INPUT) {
            len3 = strlen((char *)s3);
            memset(buf, 0, 255);
            if (y2 - y <= 16 || len3 <= 0) {
                buf[0] = 0;
                len3 = 0;
            } else if ((len3 + 1) * 16 / 2 >= x2 - x) {
                n = (x2 - x) / 8 - 1;
                if (n >= 255) {
                    n = 255;
                }
                memcpy(buf, s3, n);
                buf[n] = 0;
                len3 = strlen((char *)buf);
            } else {
                memcpy(buf, s3, len3 + 1);
            }
        }
        break;
    case PAGE_OBJ_SELECT:
        switch (sub) {
        case PAGE_SELECT_BEGIN:
            /* 3. A list's start: the number after the last list's. */
            for (j = 0; j < PAGE_OBJ_COUNT; j++) {
                if (PAGE_OBJ(j) == NULL || PAGE_OBJ(j)->active == 0) {
                    break;
                }
                if (PAGE_OBJ(j)->kind == PAGE_OBJ_SELECT) {
                    grp = PAGE_OBJ(j)->group;
                }
            }
            if (!grp) {
                PAGE_OBJ(i)->group = 1;
            } else {
                PAGE_OBJ(i)->group = grp + 1;
            }
            PAGE_OBJ(i)->tex = 0;
            PAGE_OBJ(i)->active = PAGE_SELECT_CLOSED;
            break;
        case PAGE_SELECT_OPTION:
            /* An option: its list's number, and its place in that list (counted from 1). */
            for (j = 0; j < PAGE_OBJ_COUNT; j++) {
                if (PAGE_OBJ(j) == NULL || PAGE_OBJ(j)->active == 0) {
                    break;
                }
                if (PAGE_OBJ(j)->kind == PAGE_OBJ_SELECT) {
                    grp = PAGE_OBJ(j)->group;
                }
            }
            for (j = 0; j < PAGE_OBJ_COUNT; j++) {
                if (PAGE_OBJ(j) == NULL || PAGE_OBJ(j)->active == 0) {
                    break;
                }
                if (PAGE_OBJ(j)->kind == PAGE_OBJ_SELECT && PAGE_OBJ(j)->group == grp &&
                    (PAGE_OBJ(j)->active & 0xFF) == PAGE_SELECT_OPTION_OPEN) {
                    cnt++;
                }
            }
            sub++;
            PAGE_OBJ(i)->group = grp;
            PAGE_OBJ(i)->tex = cnt;
            break;
        case PAGE_SELECT_END:
            /* The list's end: find its start; it is filled in below in place of a new object. */
            for (i = 0; i < PAGE_OBJ_COUNT; i++) {
                if (PAGE_OBJ(i)->kind == PAGE_OBJ_SELECT && PAGE_OBJ(i)->active == PAGE_SELECT_BEGIN) {
                    sub = PAGE_SELECT_CLOSED;
                    ok = 0;
                    break;
                }
            }
            if (i == PAGE_OBJ_COUNT) {
                return;
            }
            /* The chosen option gives its place and words to the list's start (else the first option). */
            for (j = 0; j < PAGE_OBJ_COUNT; j++) {
                if (PAGE_OBJ(j) == NULL || PAGE_OBJ(j)->active == 0) {
                    break;
                }
                if (PAGE_OBJ(j)->kind == PAGE_OBJ_SELECT &&
                    (PAGE_OBJ(j)->active & 0xFF) == PAGE_SELECT_OPTION_OPEN && PAGE_OBJ(j)->sub != 0) {
                    maxlen = PAGE_OBJ(j)->tex;
                    break;
                }
            }
            if (maxlen > 0) {
                PAGE_OBJ(i)->s1 = PAGE_OBJ(j)->s1;
            } else {
                for (j = 0; j < PAGE_OBJ_COUNT; j++) {
                    if (PAGE_OBJ(j)->kind == PAGE_OBJ_SELECT && PAGE_OBJ(j)->active == PAGE_SELECT_OPTION_OPEN &&
                        PAGE_OBJ(j)->tex == 1) {
                        PAGE_OBJ(i)->s1 = PAGE_OBJ(j)->s1;
                        maxlen = 1;
                        break;
                    }
                }
            }
            for (j = 0; j < PAGE_OBJ_COUNT; j++) {
                if (PAGE_OBJ(j) == NULL || PAGE_OBJ(j)->active == 0) {
                    break;
                }
                /* Close the list's options. */
                if (PAGE_OBJ(j)->kind == PAGE_OBJ_SELECT && (PAGE_OBJ(j)->active & 0xFF) == PAGE_SELECT_OPTION_OPEN) {
                    PAGE_OBJ(j)->active = PAGE_SELECT_OPTION_DONE;
                }
            }
            break;
        }
        break;
    }
    /* 4. Copy the first word (store full: leave the words empty and stop). */
    if (ok) {
        if ((gBrowserWork->cmdPtr - gBrowserWork->cmdBuf) == BROWSER_CMD_BUF_SIZE) {
            PAGE_OBJ(i)->s1 = (char *)gBrowserWork->cmdPtr - 1;
            PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr - 1;
            PAGE_OBJ(i)->s3 = (char *)gBrowserWork->cmdPtr - 1;
            return;
        }
        len = strlen((char *)s1);
        if (len + (gBrowserWork->cmdPtr - gBrowserWork->cmdBuf) >= BROWSER_CMD_BUF_SIZE) {
            PAGE_OBJ(i)->s1 = (char *)gBrowserWork->cmdPtr - 1;
            PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr - 1;
            PAGE_OBJ(i)->s3 = (char *)gBrowserWork->cmdPtr - 1;
            return;
        }
        if (len == 0) {
            PAGE_OBJ(i)->s1 = (char *)gBrowserWork->cmdPtr - 1;
        } else {
            PAGE_OBJ(i)->s1 = (char *)gBrowserWork->cmdPtr;
            for (j = 0; j < len; j++) {
                *gBrowserWork->cmdPtr++ = s1[j];
            }
            *gBrowserWork->cmdPtr++ = 0;
        }
        switch (kind) {
        case PAGE_OBJ_TEXT_INPUT:
        case PAGE_OBJ_PASSWORD:
            /* A text or password box: what it shows. 0 and 3: the page's own value. */
            switch (field) {
            case 0:
                DRAW_VALUE(s2)
                break;
            case 1:
                /* 1: shows the kept log-in id (else the page's value). Then the page's own value (s2), cut to 14
                   letters, becomes the account's user id, whatever the box shows. */
                if (strlen((char *)gBrowserState->loginId) != 0) {
                    if (maxlen + (gBrowserWork->cmdPtr - gBrowserWork->cmdBuf) >= BROWSER_CMD_BUF_SIZE) {
                        return;
                    }
                    PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr;
                    len = strlen((char *)gBrowserState->loginId);
                    for (j = 0; j < len; j++) {
                        *gBrowserWork->cmdPtr++ = gBrowserState->loginId[j];
                    }
                    *gBrowserWork->cmdPtr++ = 0;
                    gBrowserWork->cmdPtr += maxlen - len;
                } else {
                    DRAW_VALUE(s2)
                }
                num = strlen((char *)s2);
                if (num > 14) {
                    num = 14;
                }
                /* the MMBB data's user id */
                memset(((MmbbData *)gBrowserAccount)->userId, 0, sizeof(((MmbbData *)gBrowserAccount)->userId));
                memcpy(((MmbbData *)gBrowserAccount)->userId, s2, num);
                break;
            case 2:
                /* 2: the kept password (else the page's value). */
                len = strlen((char *)gBrowserState->password);
                if (len > 0) {
                    if (maxlen + (gBrowserWork->cmdPtr - gBrowserWork->cmdBuf) >= BROWSER_CMD_BUF_SIZE) {
                        return;
                    }
                    PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr;
                    for (j = 0; j < len; j++) {
                        *gBrowserWork->cmdPtr++ = gBrowserState->password[j];
                    }
                    *gBrowserWork->cmdPtr++ = 0;
                    gBrowserWork->cmdPtr += maxlen - len;
                } else {
                    DRAW_VALUE(s2)
                }
                break;
            case 3:
                DRAW_VALUE(s2)
                break;
            case 4:
                /* 4: the sign-up details box the object's two-digit name gives (empty: the page's value). */
                o = PAGE_OBJ(i);
                switch ((((u8 *)o->s1)[0] - '0') * 10 + (((u8 *)o->s1)[1] - '0')) {
                case 0:
                    DRAW_FIELD(box00)
                case 1:
                    DRAW_FIELD(box01)
                case 2:
                    /* Box 02 is a number: written as one or two digits. */
                    PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr;
                    if (gPersonalDataEdit->box02 / 10 != 0) {
                        num = 2;
                        *gBrowserWork->cmdPtr++ = gPersonalDataEdit->box02 / 10 + '0';
                        *gBrowserWork->cmdPtr++ = gPersonalDataEdit->box02 % 10 + '0';
                    } else if (gPersonalDataEdit->box02 != 0) {
                        num = 1;
                        *gBrowserWork->cmdPtr++ = gPersonalDataEdit->box02 % 10 + '0';
                    } else {
                        num = 0;
                    }
                    *gBrowserWork->cmdPtr++ = 0;
                    gBrowserWork->cmdPtr += maxlen - num;
                    break;
                case 3:
                    DRAW_FIELD(box03)
                case 8:
                    /* Box 08 shows box 00's text: the record keeps one field for both. */
                    DRAW_FIELD(box00)
                case 5:
                    DRAW_FIELD(box05)
                case 7:
                    DRAW_FIELD(box07)
                default:
                dflt:
                    DRAW_VALUE(s2)
                    break;
                }
                break;
            }
            break;
        /* Any other object: its second and third words (a picture's caption as cut above). */
        default:
            len = strlen((char *)s2);
            if (len + (gBrowserWork->cmdPtr - gBrowserWork->cmdBuf) >= BROWSER_CMD_BUF_SIZE) {
                PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr - 1;
                PAGE_OBJ(i)->s3 = (char *)gBrowserWork->cmdPtr - 1;
                return;
            }
            if (len == 0) {
                PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr - 1;
            } else {
                PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr;
                for (j = 0; j < len; j++) {
                    *gBrowserWork->cmdPtr++ = s2[j];
                }
                *gBrowserWork->cmdPtr++ = 0;
            }
            len = strlen((char *)s3);
            if (kind == PAGE_OBJ_IMAGE && (sub == PAGE_IMG_IMAGE || sub == PAGE_IMG_MAP || sub == PAGE_IMG_INPUT)) {
                len = len3;
            }
            if (len + (gBrowserWork->cmdPtr - gBrowserWork->cmdBuf) >= BROWSER_CMD_BUF_SIZE) {
                PAGE_OBJ(i)->s3 = (char *)gBrowserWork->cmdPtr - 1;
                return;
            }
            if (len == 0) {
                PAGE_OBJ(i)->s3 = (char *)gBrowserWork->cmdPtr - 1;
            } else {
                PAGE_OBJ(i)->s3 = (char *)gBrowserWork->cmdPtr;
                if (kind == PAGE_OBJ_IMAGE && (sub == PAGE_IMG_IMAGE || sub == PAGE_IMG_MAP || sub == PAGE_IMG_INPUT)) {
                    for (j = 0; j < len; j++) {
                        *gBrowserWork->cmdPtr++ = buf[j];
                    }
                } else {
                    for (j = 0; j < len; j++) {
                        *gBrowserWork->cmdPtr++ = s3[j];
                    }
                }
                *gBrowserWork->cmdPtr++ = 0;
            }
        }
    }
    /* 5. Fill in the object. */
    PAGE_OBJ(i)->active = sub;
    PAGE_OBJ(i)->kind = kind;
    PAGE_OBJ(i)->x = x;
    PAGE_OBJ(i)->y = y;
    PAGE_OBJ(i)->w = x2 - x;
    PAGE_OBJ(i)->h = y2 - y;
    PAGE_OBJ(i)->color = color;
    /* Texts and links get a palette slot (a set of colours) for their colour. The page's colour sets 0 to 15 sit in
       the font's slots 13 to 28, so the slot is the set's number + 13; other objects take slot 13 (white). */
    switch (kind) {
    case PAGE_OBJ_TEXT:
    case PAGE_OBJ_LINK:
    case PAGE_OBJ_STRUCK:
    case PAGE_OBJ_UNDERLINED:
        PAGE_OBJ(i)->palette = Browser_ColorSlot(color, field) + 13;
        break;
    default:
        PAGE_OBJ(i)->palette = 13;
        break;
    }
    PAGE_OBJ(i)->size = size;
    PAGE_OBJ(i)->field = field;
    PAGE_OBJ(i)->sub = maxlen;
    /* 6. Decide again which objects the pointer can reach. */
    for (j = 0; j < PAGE_OBJ_COUNT; j++) {
        if (PAGE_OBJ(j) == NULL || PAGE_OBJ(j)->active == 0 || PageObj_Activate(j, 0)) {
            break;
        }
    }
    gBrowserState->itemsReady = 1;
    if (gBrowserWork->focus == 0) {
        gBrowserState->itemsReady = 1;
        return;
    }
    /* The object in focus lies below the view (412 pixels down, less the page's bottom margin): drop the focus,
       back to the page's top. */
    if (gBrowserWork->focus > 0 &&
        PAGE_OBJ(gBrowserWork->focus)->y > (f32)(412 - gBrowserState->marginBottom)) {
        gBrowserWork->focus = 0;
        gBrowserState->y = 0;
    }
}

/* Adds the page's title at the bottom left of the screen (16, 428 pixels), cut to 60 letters (a longer title ends in
   " ..."). Runs when the page reader reaches </TITLE> (Disp_Title), and when a new page starts (Page_New).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072AD50
// src: MH1 0x005E1100
void Draw_Title(u8 *text) {
    if (strlen(text) > PAGE_TITLE_MAX) {
        text[PAGE_TITLE_MAX - 4] = ' ';
        text[PAGE_TITLE_MAX - 3] = '.';
        text[PAGE_TITLE_MAX - 2] = '.';
        text[PAGE_TITLE_MAX - 1] = '.';
        text[PAGE_TITLE_MAX] = 0;
    }
    Draw_Cmd(PAGE_OBJ_TITLE, 1, 16, 428, 0, 0, BROWSER_BLACK, 20, 0, 0, text, kEmptyString, kEmptyString);
}

/* Adds a run of text in the given colour and size. A lone space adds nothing: D_005F3490 holds " " and D_005F3498 a
   Japanese two-byte space.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072ADE0
// src: MH1 0x005E1190
void Draw_Text(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *text, u8 bold) {
    if (strcmp((const char *)text, (const char *)D_005F3490) == 0 ||
        strcmp((const char *)text, (const char *)D_005F3498) == 0) {
        return;
    }
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_TEXT, 1, x, y, right, bottom, color, size, bold, 0, text, kEmptyString, kEmptyString);
}

/* Adds a link: its text, and href, the address it opens.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072AEE0
// src: MH1 0x005E1290
void Draw_LinkText(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *href, u8 *text, u8 bold) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_LINK, 1, x, y, right, bottom, color, size, bold, 0, text, href, kEmptyString);
}

/* Adds a form's send button, with its label.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072AFB0
// src: MH1 0x005E1360
void Draw_Submit(u16 x, u16 y, u16 right, u16 bottom, u8 *src) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_SUBMIT, 1, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, src, kEmptyString, kEmptyString);
}

/* Adds a form's clear button, with its label.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072B050
// src: MH1 0x005E1400
void Draw_Reset(u16 x, u16 y, u16 right, u16 bottom, u8 *src) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_RESET, 1, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, src, kEmptyString, kEmptyString);
}

/* Adds a form's picture button (name, picture address, caption). Nothing for an empty box or on a data page (a page the
   game reads but does not show).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072B0F0
void Draw_InputImage(u16 x, u16 y, u16 right, u16 bottom, u8 *name, u8 *src, u8 *alt) {
    if (right - x <= 0 || bottom - y <= 0) {
        return;
    }
    if (Page_IsDataPage() == 0) {
        Page_Extend(right, bottom);
        Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_INPUT, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, name, src, alt);
    }
}

/* Adds a page button, with its label: the button the page reader puts at the bottom left of some portal pages (page
   kinds 1, 2 and 4), 20 pixels tall.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072B1E0
// src: MH1 0x005E1590
void Draw_PageButton(u16 x, u16 y, u16 right, u16 bottom, u8 *label) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_BUTTON, 1, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, label, kEmptyString, kEmptyString);
}

/* Adds a text box: its name, what it shows and its letter limit (maxlen, at most 255 letters). key is the box's
   number on the page (HTML's access key), which also marks the log-in boxes: numbers 1 to 3 take at most 16 letters.
   A value longer than the limit is not shown.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072B280
// src: MH1 0x005E1630
void Draw_TextInput(u16 x, u16 y, u16 right, u16 bottom, u8 *name, u8 *value, u16 maxlen, u8 key) {
    Page_Extend(right, bottom);
    if (key > 0 && key < 4 && maxlen > 16) {
        maxlen = 16;
    }
    if (maxlen < strlen(value)) {
        value = kEmptyString;
    }
    if (maxlen > 255) {
        maxlen = 255;
    }
    Draw_Cmd(PAGE_OBJ_TEXT_INPUT, 1, x, y, right, bottom, BROWSER_BLACK, 16, key, maxlen, name, value, kEmptyString);
}

/* Adds a password box, as Draw_TextInput does a text box.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072B3B0
// src: MH1 0x005E1760
void Draw_PasswordInput(u16 x, u16 y, u16 right, u16 bottom, u8 *name, u8 *value, u16 maxlen, u8 key) {
    Page_Extend(right, bottom);
    if (key > 0 && key < 4 && maxlen > 16) {
        maxlen = 16;
    }
    if (maxlen < strlen(value)) {
        value = kEmptyString;
    }
    if (maxlen > 255) {
        maxlen = 255;
    }
    Draw_Cmd(PAGE_OBJ_PASSWORD, 1, x, y, right, bottom, BROWSER_BLACK, 16, key, maxlen, name, value, kEmptyString);
}

/* Starts a drop-down list (its name).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072B4E0
// src: MH1 0x005E1890
void Draw_SelectBegin(u8 *action) {
    Draw_Cmd(PAGE_OBJ_SELECT, PAGE_SELECT_BEGIN, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, 0, kEmptyString, action,
            kEmptyString);
}

/* Adds one option of the open list: its text, its value and whether it is chosen.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072B540
// src: MH1 0x005E18F0
void Draw_Option(u8 *name, char *value, u8 selected) {
    Draw_Cmd(PAGE_OBJ_SELECT, PAGE_SELECT_OPTION, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, selected, name, (u8 *)value,
             kEmptyString);
}

/* Ends the open list and gives it its box on the page.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072B5A0
// src: MH1 0x005E1950
void Draw_SelectEnd(u16 x, u16 y, u16 right, u16 bottom) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_SELECT, PAGE_SELECT_END, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, kEmptyString, kEmptyString,
             kEmptyString);
}

/* Adds a straight line across the page.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072B640
// src: MH1 0x005E19F0
void Draw_Rule(u16 x, u16 y, u16 right, u16 bottom) {
    Draw_Cmd(PAGE_OBJ_RULE, 1, x, y, right, bottom, BROWSER_BLACK, 0, 0, 0, kEmptyString, kEmptyString, kEmptyString);
}

/* Adds an option button (only one of a group can be on), 20 by 20 pixels: on or off, name, value, access key.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072B6A0
// src: MH1 0x005E1A50
void Draw_Radio(u16 x, u16 y, u8 checked, u8 *name, u8 *value, u8 key) {
    Page_Extend(x + 20, y + 20);
    Draw_Cmd(PAGE_OBJ_RADIO, 1, x, y, x + 20, y + 20, BROWSER_BLACK, 0, key, checked, name, value, kEmptyString);
}

/* Adds a tick box, 20 by 20 pixels: ticked or not, name, value, access key.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072B770
// src: MH1 0x005E1B20
void Draw_Checkbox(u16 x, u16 y, u8 checked, u8 *name, u8 *value, u8 key) {
    Page_Extend(x + 20, y + 20);
    Draw_Cmd(PAGE_OBJ_CHECKBOX, 1, x, y, x + 20, y + 20, BROWSER_BLACK, 0, key, checked, name, value, kEmptyString);
}

/* Sets the page's background picture; an empty name gives none. Nothing on a data page.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void stockBgImage(u8 *name) {
    if (Page_IsDataPage() == 0) {
        if (*name == 0) {
            gBrowserWork->dlgBackImgState = 3;
        } else {
            gBrowserWork->dlgBackImgState = 1;
            Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_BODY_BACK, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, 0, kEmptyString, name,
                     kEmptyString);
        }
    }
}

/* Adds a picture (its address and caption). Nothing for an empty box or on a data page.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072B8F0
void Draw_Image(u16 x, u16 y, u16 right, u16 bottom, u8 *src, u8 *alt) {
    if (right - x <= 0 || bottom - y <= 0) {
        return;
    }
    if (Page_IsDataPage() == 0) {
        Page_Extend(right, bottom);
        Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_IMAGE, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, kEmptyString, src,
                 (u8 *) alt);
    }
}

/* Adds a picture with links on it, or one linked area of it (picture address, link, caption). key is the area's
   number on the page (HTML's access key); an area has 128 (0x80) added to it.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072B9E0
void Draw_ImageMap(u16 x, u16 y, u16 right, u16 bottom, u8 *src, u8 *href, u8 *alt, u8 key) {
    if (right - x <= 0 || bottom - y <= 0) {
        return;
    }
    if (Page_IsDataPage() == 0) {
        Page_Extend(right, bottom);
        Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_MAP, x, y, right, bottom, BROWSER_BLACK, 16, key, 0, href, src, alt);
    }
}

/* Adds a named place on the page (kept as "#name") that links can scroll to.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072BAE0
// src: MH1 0x005E1E70
void Draw_Anchor(u16 x, u16 y, u8 *name) {
    char buf[256];

    memset(buf, 0, sizeof(buf));
    sprintf(buf, gAnchorNameFormat, name);
    Draw_Cmd(PAGE_OBJ_ANCHOR, 1, x, y, 0, 0, BROWSER_BLACK, 0, 0, 0, (u8 *)buf, kEmptyString, kEmptyString);
}

/* Adds a table cell: its background picture, then its fill inside the border, then the border (colour bcolor).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072BB90
void Draw_Cell(u16 x, u16 y, u16 right, u16 bottom, u8 size, s32 color, u8 border, s32 bcolor, u8 *background) {
    Page_Extend(right, bottom);
    if (*background != 0) {
        Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_CELL_BACK, x, y, right, bottom, BROWSER_BLACK, size, 0, 0, kEmptyString,
                 background, kEmptyString);
    }
    Draw_Cmd(PAGE_OBJ_CELL, 1, x + border, y + border, right - border, bottom - border, color, size, border,
             PAGE_CELL_FILL, kEmptyString, kEmptyString, kEmptyString);
    Draw_Cmd(PAGE_OBJ_CELL, 1, x, y, right, bottom, bcolor, size, border, PAGE_CELL_BORDER, kEmptyString, kEmptyString,
             kEmptyString);
}

/* Adds a table: its background picture, then the table itself.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072BD20
// src: MH1 0x005E20B0
void Draw_Table(u16 x, u16 y, u16 right, u16 bottom, u8 size, u32 color, u8 border, u8 *background) {
    Page_Extend(right, bottom);
    if (*background != 0) {
        Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_CELL_BACK, x, y, right, bottom, BROWSER_BLACK, size, 0, 0, kEmptyString,
                 background, kEmptyString);
    }
    Draw_Cmd(PAGE_OBJ_TABLE, 1, x, y, right, bottom, color, size, border, 0, kEmptyString, kEmptyString, kEmptyString);
}

/* Adds crossed-out text (with href when it is a link).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072BE40
// src: MH1 0x005E21D0
void Draw_StruckText(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *text, u8 *href, u8 bold) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_STRUCK, 1, x, y, right, bottom, color, size, bold, 0, href, text, kEmptyString);
}

/* Adds underlined text (with href when it is a link).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072BF10
// src: MH1 0x005E22A0
void Draw_UnderlinedText(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *text, u8 *href, u8 bold) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_UNDERLINED, 1, x, y, right, bottom, color, size, bold, 0, href, text, kEmptyString);
}

/* Starts a form: the address it sends to (action) and whether it sends by POST (post 1: the answers go in the body
   of the request, not in the address).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072BFE0
// src: MH1 0x005E2370
void Draw_FormBegin(u8 *action, u8 post) {
    Draw_Cmd(PAGE_OBJ_FORM, 1, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, post, action, kEmptyString, kEmptyString);
}

/* Adds a form's hidden value (a name and value the form sends without showing).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072C040
// src: MH1 0x005E23D0
void Draw_Hidden(u8 *name, u8 *value) {
    Draw_Cmd(PAGE_OBJ_HIDDEN, 1, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, 0, name, value, kEmptyString);
}

/* Sets the kind of the page's data block (HTML's <CSV>: the data a portal page hands the game) and keeps the kind
   before it. Kinds 1 (the session), 2 (the account), 4 (the server list) and 5 (a result) are the game's data pages:
   they are shown plain, black with no scroll bar or status bar. The others (0 none, 3, 6 the menu, 7 the portal's
   result) are shown as normal pages.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void set_csv_block_kind(u8 kind) {
    switch (kind) {
    case 1:
    case 2:
    case 4:
    case 5:
        gBrowserState->plain = 1;
        break;
    case 0:
    case 3:
    case 6:
    case 7:
    default:
        gBrowserState->plain = 0;
        break;
    }
    gBrowserState->prevPageMode = gBrowserState->pageMode;
    gBrowserState->pageMode = kind;
}

/* Sets the page's look: its style marks (PAGE_STYLE_*), its message and its mode, then its margins. A page marked
   forceStyle8 always gets the back button style (PAGE_STYLE_BACK). Links and forms wait 30 frames (1 second) before
   they work.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0072C630
void Page_SetStyle(u16 flags, char *msg, u8 mode, s32 marginMode) {
    gBrowserState->style = flags;
    if (gBrowserState->forceStyle8 != 0) {
        if (((gBrowserState->style & PAGE_STYLE_BACK) >> 3) == 0) {
            gBrowserState->style += PAGE_STYLE_BACK;
        }
    }
    strcpy(gBrowserState->msg, msg);
    gBrowserState->styleMode = mode;
    gBrowserState->styleWait = 30;
    gBrowserState->styled = 1;
    Page_SetMargins(mode, marginMode);
}

/* Disp_Start_PullDown: Disp stands for draw.
   Starts a drop-down list (HTML's <SELECT>), with no option measured yet. The page reader reads each page twice: once
   to measure it, once to add its objects (the drawing pass). The list is added only on the drawing pass, and not inside
   a web-page frame.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00603780
void Disp_Start_PullDown(void) {
    gHtml->selectWidth = 0;
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        stockStartPulldown((u8 *)gHtml->select.name);
    }
}

/* Answers whether letter c is white space. gAttrCharClass gives each letter a number made of yes/no marks; the mark
   worth 2 is "white space".
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static inline s32 IsSpace(u8 c) {
    return gAttrCharClass[c] & 2;
}

/* Adds one option of a drop-down list: skips the white space at the start of its text, notes the longest text of the
   list, cuts the spaces and tabs at the end and, on the drawing pass outside a web-page frame, adds the option with
   its value and whether it is chosen, then clears that mark.
   Name: worked out from what it does.
   Code note: the two odd-looking tests below are written that way so the code matches the original byte for byte.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void add_dropdown_option_text(u8 *text) {
    u8 *end;
    u16 len;
    u8 c;

    /* Skip the white space at the start. */
    while (!(((c = *text) != 0) ^ 1) && IsSpace(c)) {
        text++;
    }
    len = strlen((char *)text);
    /* Cut the spaces and tabs at the end: each one becomes the text's end mark. */
    if (len != 0) {
        end = text + ((len & 0xFFFF) - 1);
        while (*end == 0x20 || *end == 9) {
            *end = 0;
            end--;
        }
    }
    len = strlen((char *)text);
    /* Note the longest option of the list. */
    if (gHtml->selectWidth < len) {
        gHtml->selectWidth = len;
    }
    /* Drawing pass, outside a web-page frame: add the option. */
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        stockMiddlePulldown(text, gHtml->option.value, gHtml->option.selected);
        gHtml->option.selected = 0;
    }
}

/* The end of the page's title (HTML's </TITLE>): the text read so far becomes the title, added on the drawing pass
   outside a web-page frame.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00604CC0
void Disp_Title(u8 *text) {
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        stockTitle(text);
    }
    gHtml->textLen = 0;
    *text = 0;
}

/* Puts a table's or cell's background picture on the stack (the list of the tables and cells open now, newest on top),
   on the drawing pass. The 16th and later ones share the last entry.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x006051F0
void pushTableImage(char *background) {
    if (gHtml->measure == HTML_PASS_DRAW) {
        memcpy(gHtml->bgStack[gHtml->bgDepth], background, sizeof(gHtml->bgStack[0]));
        if (gHtml->bgDepth < HTML_TABLE_DEPTH - 1) {
            gHtml->bgDepth++;
        }
    }
}

/* Takes the newest background picture off the stack of open tables and cells.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00605260
u8 *pullTableImage(void) {
    if (gHtml->bgDepth != 0) {
        gHtml->bgDepth--;
    }
    return (u8 *)gHtml->bgStack[gHtml->bgDepth];
}

/* Disp_TABLE_Line: Disp stands for draw.
   Adds the box of a table or cell as the page reader closes it, taking its background picture off the stack. Only on
   the drawing pass and outside a web-page frame.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00607C20
void Disp_TABLE_Line(HtmlCell *cell) {
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        u8 *background = pullTableImage();

        draw_table_cell(cell->x, cell->y, cell->x + cell->w, cell->y + cell->h, cell->depth, cell->bgColor,
                          cell->border, cell->borderColor, background);
    }
}
