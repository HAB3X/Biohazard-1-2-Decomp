/* FILE 1 JP/US ONLY | online > lobby > rooms and floors > list_scroll_f1.c */
/* NETWK.BIN: a paged list's scrolling.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
#include "common.h"
#include "menu_ver.h"
#include "netwk_lobby_screens.h"
#include "lobby_rooms_and_floors_f1_decls.h"

/* The state of one paged list. */
typedef struct {
    u8 unk0;                    /* 0x00: set while the list is open (cleared on cancel) */
    s8 step;                    /* 0x01: 0 set up, 1 scrolling */
    u8 unk2;                    /* 0x02: also cleared on cancel; what else uses it is not known yet */
    u8 unk3;
    s8 page;                    /* 0x04: which kind of page; picks how many rows fit */
    u8 unk5;
    s8 top;                     /* 0x06: the first row shown */
    s8 lineHeight;              /* 0x07: despite the name, the scrolling speed: hundredths of a row a frame */
    s8 rows;                    /* 0x08: rows in the whole list */
    s8 shown;                   /* 0x09: rows that fit on screen */
    u8 unkA[0x14 - 0xA];
    s16 offset;                 /* 0x14: pixels scrolled within a row */
    s16 last;                   /* 0x16: the last top row */
} PagedList;

/* PagedList_Scroll: scrolls a long list on a lobby screen, one frame at a time.

   What the player sees: holding up or down slides the list a row at a time; holding left or right slides it twice as
   fast; the cancel button closes the list with a sound. When the game runs it: once a frame while the list is up.
   In: source, the screen's notes (its row count is read from them); list, this list's notes. Step 0 (first frame)
   sets the list to its top and works out how many rows there are and how many fit. Step 1, every frame: the button
   held adds to or takes from offset, the part of a row scrolled so far, counted in hundredths of a row: 6 a frame
   for up and down (lineHeight), 12 for left and right. When offset passes 100 either way, the top row moves by one
   and offset starts again, so a row takes about 17 frames, about half a second at 30 a second (about 9 frames, a
   third of a second, with left or right). The list cannot go past its first or last row. The lobby's menu screen
   (func_005BF800) calls it. Out: always 1.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 PagedList_Scroll(u8 *source, PagedList *list) {
    switch (list->step) {
    case 0:
        list->offset = 0;
        list->step++;
        list->top = 0;
        list->lineHeight = 6;
        list->rows = source[0x5BF4];    /* the caller's row count, kept 23,540 bytes into the screen's notes */
        list->shown = D_0023B814[list->page];
        list->last = list->rows - list->shown - 1;
        break;
    case 1:
        /* Cancel: close the list with a sound. */
        if (input_pressed(PAD_BACK) != 0) {
            list->unk0 = 0;
            list->step = 0;
            list->unk2 = 0;
            request_bank12_sound_by_event(2);
            break;
        }
        /* Up, down, left, right held (each test takes the button or the stick that way). */
        if (test_requested_held_menu_input_mask(0x10001) != 0) {
            list->offset += list->lineHeight;
            if (list->top == 0 && list->offset > 0) {
                list->offset = 0;
            }
        } else if (test_requested_held_menu_input_mask(0x20002) != 0) {
            list->offset -= list->lineHeight;
            if (list->top > list->rows - list->shown - 1 && list->offset < 0) {
                list->offset = 0;
            }
        } else if (test_requested_held_menu_input_mask(0x40004) != 0) {
            list->offset += (s16)(list->lineHeight * 2);
            if (list->top == 0 && list->offset > 0) {
                list->offset = 0;
            }
        } else if (test_requested_held_menu_input_mask(0x80008) != 0) {
            list->offset -= (s16)(list->lineHeight * 2);
            if (list->top > list->rows - list->shown - 1 && list->offset < 0) {
                list->offset = 0;
            }
        }
        /* A whole row slid past: move the top row by one, within the list. */
        if (list->offset < -100) {
            list->top++;
            if (list->rows - list->shown < list->top) {
                list->top = list->top - 1;
            }
            list->offset = 0;
        } else if (list->offset > 100) {
            list->top--;
            if (list->top < 0) {
                list->top = 0;
            }
            list->offset = 0;
        }
        break;
    }
    return 1;
}
