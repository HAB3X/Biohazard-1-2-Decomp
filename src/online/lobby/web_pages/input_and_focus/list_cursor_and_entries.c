/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > input and focus > list_cursor_and_entries.c */
/* NETWK.BIN: the cursor of a web page's list of choices, the entries of that list, and the <CSV> blocks (quoted texts
   separated by commas, which the server puts in its account pages) that fill it. From Monster Hunter's decomp
   (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt):
   src/lobby/f/lb_z68.c. Html_Csv is shaped after Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_parse.c.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "capcom/lobby_f.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "keyboard.h"
#include "netwk_browser.h"
#include "online_lobby_network_settings_decls.h"
#include "capcom/html.h"
#include "list_cursor_and_entries_decls.h"



/* Moves a page dialog's chosen line (BrowserSub.dlgCursor) back or on from the pad, the stick or the arrow keys,
   keeps it between 1 and the line count (arg0) and plays the cursor sound when it moved. Runs every frame while a
   two-line box is up (BsCsMove05_CapRegist, and File 2's leave dialog on the portal's top page).

   The stick here is the left stick, the one that moves the pointer (its direction stickDir: 0 up, 4 right, 8 down,
   12 left, in 16 steps). Directions 1 to 7 (the right half) move on; 8 to 15 (from straight down round the left side)
   move back; straight up (0) does nothing.

   @bug File 1 takes the tilt of the right stick (stick2Tilt) with the left stick's direction, so the stick moves the
   cursor only while the right stick is pushed, and then by the way the left stick points. File 2 takes the left
   stick's own tilt (stickTilt).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void List_MoveCursor(u8 arg0) {
    u32 pad;
    int key;
    u8 *cur;
    u8 flag;
    u8 old;
    NetBrowserWork *base;

#ifdef VERSION_F1_US    /* US File 1 reads the two pointers the other way round */
    cur = &gBrowserSub->dlgCursor;
    base = gBrowserWork;
    pad = base->padPressed;
#else

    base = gBrowserWork;
    pad = base->padPressed;
    cur = &gBrowserSub->dlgCursor;
#endif
    old = *cur;

    /* Back: left or up on the pad, the stick pushed down or to the left (directions 8 to 15), or the left or up arrow
       key. */
    if ((pad & BROWSER_PAD_LEFT) || (pad & BROWSER_PAD_UP)
        /* File 2 tests the left stick's own tilt (stickTilt); File 1 the right stick's (see the @bug). */
#ifdef VERSION_F2 /* File 2 tests the byte before the direction (0x4F8A8) */
        || ((flag = base->stickTilt) && base->stickDir >= 8 && base->stickDir <= 15)
#else
        || ((flag = base->stick2Tilt) && base->stickDir >= 8 && base->stickDir <= 15)
#endif
        || (key = lpSKey->usbKey) == USB_KEY_LEFT || key == USB_KEY_UP) {
        (*cur)--;
    /* On: right or down on the pad, the stick pushed to the right (directions 1 to 7), or the right or down arrow
       key. */
    } else if ((pad & BROWSER_PAD_RIGHT) || (pad & BROWSER_PAD_DOWN)
               || (flag && base->stickDir > 0 && base->stickDir <= 7) || key == USB_KEY_RIGHT
               || key == USB_KEY_DOWN) {
        (*cur)++;
    }
    cur = &gBrowserSub->dlgCursor;
    /* Keep it inside the list; a move makes the cursor sound. */
    if (*cur <= 0) {
        *cur = 1;
    } else if (arg0 < *cur) {
        *cur = arg0;
    }
    if (old != gBrowserSub->dlgCursor) {
        play_cursor_sound();
    }
}

/* Reads lobby server entry n's name (12 letters at most) and text (244 bytes at most) from a comma-separated record
   ("id,name,value"), then sets the entry's value from the digit after them: '0' gives 3, '1' 1, '2' 2, anything else
   0. What each value shows the player is not known yet. Html_Csv runs it for each server of the server list page.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void parse_list_entry_fields(u8 n, u8 *src) {
    int i;
    ListName *e;
    ListState *st;
    ListName *out;
    int j;
    u8 c;

    /* The entry's value: D_0068BB70 is the word just after the first entry's name and text, and each entry takes 260
       bytes (0x104), so this is entry n's value (LbsRow.value in capcom/browser.h). */
    st = (ListState *)((u8 *)D_0068BB70 + n * 0x104);
    st->state = 0;
    i = 0;
    e = (ListName *)((u8 *)gAccountList + n * 0x104);
    /* The name, up to the first comma; a longer one is skipped to the comma. */
    while (i < 0xC) {
        c = src[i];
        if (c == ',') {
            break;
        }
        if (c == 0) {
            return;
        }
        e->name[i] = c;
        i++;
    }
    if (src[i] != ',') {
        while (i < 0x100) {
            c = src[i];
            if (c == ',') {
                break;
            }
            if (c == 0) {
                return;
            }
            i++;
        }
    }
    i++;
    j = 0;
    out = e; /* Code note: the two bytes of a two-byte letter are stored through two copies of the place, as the
                original does */
    /* The text, up to the next comma, two-byte letters kept whole. */
    while (i < 0x100 && j < 0xF4) {
        c = src[i];
        if (gParserCharClass[c] & 1) {
            out->text[j] = c;
            e->text[j + 1] = src[i + 1];
            i += 2;
            j += 2;
        } else if (c == 0) {
            return;
        } else if (c == ',') {
            break;
        } else {
            e->text[j] = c;
            i++;
            j++;
        }
    }
    /* The state digit, after the comma. */
    i++;
    c = src[i];
    if (c == '0') {
        st->state = 3;
    } else if (c == '1') {
        st->state = 1;
    } else if (c == '2') {
        st->state = 2;
    } else {
        st->state = 0;
    }
}

/* Reads the quoted texts of a page's <CSV> block (the reader is on "<CSV>") into the account form's store, by the
   block's kind: the session's or the account's result and addresses; the result and up to 10 lobby servers (each also
   split into its fields); a result with its error text; the menu's two texts (once, when the page's keyword 0x63,
   PAGE_KW_CSV_ARM, set it up) or its list of up to 10 rows; the portal's result. The numbers passed are
   AccountForm_SetText's kinds, which its comment lists (6 the result, 11 the error's text, 1 the user id, 2 the
   connection id ...). The menu rows' third text goes to kind 19, which keeps nothing. Runs when the page reader meets
   <CSV> in a page from the server.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 Html_Csv (mh2-decomp, CC0): the same blocks in the same order
void Html_Csv(u8 kind) {
    char buf[784];
    u8 entries;
    s32 idx;
    s32 line;
    u8 lines;

    gHtml->cur += 5;
    switch (kind) {
    case CSV_KIND_SESSION:
        /* The session: result and three addresses. */
        set_csv_block_kind(kind);
        if (Html_ReadQuotedText(buf, 0x100) != 0) {
            break;
        }
        AccountForm_SetText(6, 0, buf);
        if (Html_ReadQuotedText(buf, 0x100) != 0) {
            break;
        }
        AccountForm_SetText(2, 0, buf);
        if (Html_ReadQuotedText(buf, 0x100) != 0) {
            break;
        }
        AccountForm_SetText(4, 0, buf);
        if (Html_ReadQuotedText(buf, 0x100) != 0) {
            break;
        }
        AccountForm_SetText(5, 0, buf);
        break;
    case CSV_KIND_ACCOUNT:
        /* The account: result and four addresses. */
        set_csv_block_kind(kind);
        if (Html_ReadQuotedText(buf, 0x100) != 0) {
            break;
        }
        AccountForm_SetText(6, 0, buf);
        if (Html_ReadQuotedText(buf, 0x100) != 0) {
            break;
        }
        AccountForm_SetText(1, 0, buf);
        if (Html_ReadQuotedText(buf, 0x100) != 0) {
            break;
        }
        AccountForm_SetText(2, 0, buf);
        if (Html_ReadQuotedText(buf, 0x100) != 0) {
            break;
        }
        AccountForm_SetText(4, 0, buf);
        if (Html_ReadQuotedText(buf, 0x100) != 0) {
            break;
        }
        AccountForm_SetText(5, 0, buf);
        break;
    case CSV_KIND_SERVERS:
        /* The list: result, then (when it is "OK") up to 10 entries of six texts each; else the error text. */
        memset(gAccountList, 0, 0xA28);
        set_csv_block_kind(kind);
        if (Html_ReadQuotedText(buf, 0x100) != 0) {
            break;
        }
        AccountForm_SetText(6, 0, buf);
        if (strncmp(buf, gStrOk, 2) == 0) {
            entries = 0;
            while (Html_ReadQuotedText(buf, 0x100) == 0 && entries < 10) {
                entries++;
                idx = entries - 1;
                AccountForm_SetText(7, idx, buf);
                if (Html_ReadQuotedText(buf, 0x100) != 0) {
                    break;
                }
                AccountForm_SetText(12, idx, buf);
                if (Html_ReadQuotedText(buf, 0x100) != 0) {
                    break;
                }
                AccountForm_SetText(13, idx, buf);
                if (Html_ReadQuotedText(buf, 0x100) != 0) {
                    break;
                }
                AccountForm_SetText(8, idx, buf);
                parse_list_entry_fields(idx, (u8 *)buf);
                if (Html_ReadQuotedText(buf, 0x100) != 0) {
                    break;
                }
                AccountForm_SetText(9, idx, buf);
                if (Html_ReadQuotedText(buf, 0x100) != 0) {
                    break;
                }
                AccountForm_SetText(10, idx, buf);
            }
            gAccountCount = entries;
        } else {
            if (Html_ReadQuotedText(buf, 0x100) != 0) {
                break;
            }
            AccountForm_SetText(11, 0, buf);
        }
        break;
    case CSV_KIND_RESULT:
        /* A result, with the error text when it is not "OK". */
        set_csv_block_kind(kind);
        if (Html_ReadQuotedText(buf, 0x100) != 0) {
            break;
        }
        AccountForm_SetText(6, 0, buf);
        if (strncmp(buf, gStrOk, 2) == 0) {
            break;
        }
        if (Html_ReadQuotedText(buf, 0x100) != 0) {
            break;
        }
        AccountForm_SetText(11, 0, buf);
        break;
    case CSV_KIND_MENU:
        /* The menu: its two texts once, else its list (a count, then up to 10 rows of three texts). */
        if (gHtml->csvArmed != 0) {
            gHtml->csvArmed = 0;
            set_csv_block_kind(kind);
            if (Html_ReadQuotedText(buf, 0x100) != 0) {
                break;
            }
            AccountForm_SetText(14, 0, buf);
            if (Html_ReadQuotedText(buf, 0x100) != 0) {
                break;
            }
            AccountForm_SetText(15, 0, buf);
            return;
        }
        set_csv_block_kind(kind + 1);
        if (Html_ReadQuotedText(buf, 0x100) != 0) {
            break;
        }
        AccountForm_SetText(16, 0, buf);
        if (strncmp(buf, gStr00, 2) == 0) {
            break;
        }
        lines = 0;
        while (Html_ReadQuotedText(buf, 0x100) == 0 && lines < 10) {
            lines++;
            line = lines - 1;
            AccountForm_SetText(17, line, buf);
            if (Html_ReadQuotedText(buf, 0x100) != 0) {
                break;
            }
            AccountForm_SetText(18, line, buf);
            if (Html_ReadQuotedText(buf, 0x100) != 0) {
                break;
            }
            AccountForm_SetText(19, line, buf);
        }
        break;
    case CSV_KIND_PORTAL:
        /* The portal: result and error text. */
        if (Html_ReadQuotedText(buf, 0x100) != 0) {
            break;
        }
        AccountForm_SetText(6, 0, buf);
        if (Html_ReadQuotedText(buf, 0x100) != 0) {
            break;
        }
        AccountForm_SetText(11, 0, buf);
        break;
    }
    gHtml->csvKind = CSV_KIND_NONE;
}
