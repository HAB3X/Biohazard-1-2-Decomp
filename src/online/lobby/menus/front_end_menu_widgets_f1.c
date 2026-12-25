/* FILE 1 JP/US ONLY | online > lobby > menus > front_end_menu_widgets_f1.c */
/* The lobby's main menu: making its on-screen pieces, and a few small captions. Part of NETWK.BIN, the program the
   disc loads for the online lobby.
   Games: File 1 JP/US only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

void Screen_MakeKindWidgets(s32, s32);

/* FrontMenu_NextState: moves the lobby's main menu (front end screen 10) on to its next step and builds the
   on-screen pieces of the next page. In: a0, handed on unused; o, the menu's step notes (its first byte is the step,
   the second the step's sub-step, the fifth the page now shown; the seventh, a counter, is cleared). Out: always 1.
   Runs when the player picks a choice that opens the menu's next page (step 2 of func_005BF800); the new page's
   pieces appear.
   Name: worked out from what it does.
   Games: File 1 JP/US only.
   Versions: Japanese. */
s32 FrontMenu_NextState(s32 a0, u8 *o) {
    ((s8 *)o)[0]++;
    o[1] = 0;
    o[6] = 0;
    Screen_MakeKindWidgets(a0, ((s8 *)o)[4] + 1);
    return 1;
}

typedef struct { u8 unk0[0x26]; s16 unk26; s16 unk28; } ObWidgetPos;

/* func_005C0490: writes the text "NO RECORD" in letters 24 pixels high just above an on-screen piece, for an empty
   row of a ranking. In: a, not used; p, the piece, whose place across and down the text follows. Runs every frame
   for each empty row while a ranking line is on screen (Lobby_RunRankingLine).
   Games: File 1 JP/US only.
   Versions: Japanese. */
void func_005C0490(void *a, ObWidgetPos *p) {
    ui_draw_set_color(0);
    ui_draw_set_size(0x18);
    draw_lobby_text(p->unk26, (s16)(p->unk28 - 0x18), 0, D_005FAB20);
}

/* func_005C0E70: writes the text "NO RECORD" in letters 24 pixels high just above a piece of the full ranking list,
   for a row with no record. In: row, slot and view, not used; w, the piece. Runs every frame for each empty row while
   the full ranking list is on screen (func_005C04F0).
   Games: File 1 JP/US only.
   Versions: Japanese. */
void func_005C0E70(void *row, NetWidget *w, s32 slot, s8 view) {
    ui_draw_set_color(0);
    ui_draw_set_size(0x18);
    draw_lobby_text(w->x, (s16)(w->y - 0x18), 0, D_005FAB20);
}

/* func_005C1060: hides an on-screen piece and writes the two headings "SCENARIO MODE" and "FREE MODE" at set places
   on the screen (250, 84 and 270, 244 pixels across and down). In: w, the piece. A page of the main menu lists it as
   one of its pieces' drawing jobs (lobby_ptr_tables_f1.c), so it runs every frame while that page is up.
   Games: File 1 JP/US only.
   Versions: Japanese. */
void func_005C1060(u8 *w) {
    w[1] = 0;
    ui_draw_set_size(0x18);
    ui_draw_set_color(0);
    draw_lobby_text(0xFA, 0x54, 0, D_005FAB50);
    ui_draw_set_size(0x18);
    ui_draw_set_color(0);
    draw_lobby_text(0x10E, 0xF4, 0, D_005FAB60);
}

/* FrontEnd_GoToScreen10: sends the lobby to its main menu (front end screen 10, run by FrontMenu_Run), starting from
   its first step. In: o, the front end's work; it sets the screen number to 10 and clears the sub-screen and the four
   step counters. Runs when the player opens the main menu from the top menu (TopMenu_Run) or the plaza menu
   (PlazaMenu_RunSteps).
   Name: worked out from what it does.
   Games: File 1 JP/US only.
   Versions: Japanese. */
void FrontEnd_GoToScreen10(u8 *o) {
    o[0] = 0xA;
    o[1] = 0;
    o[0x11] = 0;
    o[0x10] = 0;
    o[0xF] = 0;
    o[0xE] = 0;
}

/* Screen_MakeKindWidgets: builds the on-screen pieces of one kind of lobby screen.

   In: an unused value; kind, which page of the main menu. It removes the old pieces, then goes down that page's list
   of pieces (12 bytes an entry, ending with a negative number) and makes a piece for each entry. An entry's place
   number picks its spot across and down from the table of spots. A place number of 128 or more is not a spot: 128 is
   taken off and the rest is kept in the piece, which places itself. Then it adds the page's heading (heading 22 plus
   the kind) and switches on the dark layer behind the pieces.
   Runs when the main menu opens (FrontMenu_FirstStep) or moves to its next page (FrontMenu_NextState).
   Name: worked out from what it does.

   Games: File 1 JP/US only.
   Versions: Japanese. */
void Screen_MakeKindWidgets(s32 unused, s32 kind) {
    u8 *entry;
    u8 *w;
    s32 place;

    clear_overlay_callback_pool();
    for (entry = D_005E9F60[kind]; *(s16 *)entry >= 0; entry += 0xC) {
        w = alloc_menu_widget_obj(entry);
        if (w == 0) {
            return;
        }
        w[2] = kind;
        place = *(s16 *)(entry + 2);
        if ((place & 0x80) == 0) {
            *(s16 *)(w + 0x26) = D_005E9F78[place][0];
            *(s16 *)(w + 0x28) = D_005E9F78[*(s16 *)(entry + 2)][1];
        } else {
            w[0x38] = place & 0x7F;
        }
    }
    if (kind == 0) {
        spawn_room_header_widget(0x16);
    } else {
        spawn_room_header_widget(kind + 0x16);
    }
    enable_special_black_overlay_pass();
}
