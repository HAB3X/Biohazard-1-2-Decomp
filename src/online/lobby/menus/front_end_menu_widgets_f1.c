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

/* FrontMenu_NextState: moves the lobby's main menu on to its next state and builds the on-screen pieces of the
   screen that comes next. In: a0, passed on; o, the menu's notes. Out: always 1.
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

/* func_005C0490: writes a caption (the text D_005FAB20) in 24-dot letters just above an on-screen piece. In: a, not
   used; p, the piece (its place is read from it). The name is its address.
   Games: File 1 JP/US only.
   Versions: Japanese. */
void func_005C0490(void *a, ObWidgetPos *p) {
    ui_draw_set_color(0);
    ui_draw_set_size(0x18);
    draw_lobby_text(p->unk26, (s16)(p->unk28 - 0x18), 0, D_005FAB20);
}

/* func_005C0E70: writes the same caption above a piece of the full ranking list, for a row with no record. In: row,
   slot and view, not used; w, the piece.
   Games: File 1 JP/US only.
   Versions: Japanese. */
void func_005C0E70(void *row, NetWidget *w, s32 slot, s8 view) {
    ui_draw_set_color(0);
    ui_draw_set_size(0x18);
    draw_lobby_text(w->x, (s16)(w->y - 0x18), 0, D_005FAB20);
}

/* func_005C1060: hides an on-screen piece and writes two fixed captions (D_005FAB50 and D_005FAB60) at set places on
   the screen. In: w, the piece.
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

/* FrontEnd_GoToScreen10: sends the lobby to its screen 10, starting from that screen's first step. In: o, the lobby
   screens' notes.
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

   In: an unused value; kind, which screen. It removes the old pieces, then goes down that screen's list (it ends
   with a negative number) and makes a piece for each entry, placed either from the table of places or by a position
   number. Then it adds the screen's heading (number 0x16 plus the kind) and switches on the dark layer behind the
   pieces.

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
