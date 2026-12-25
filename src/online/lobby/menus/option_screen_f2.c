/* FILE 2 ONLY | online > lobby > menus > option_screen_f2.c */
/* NETWK.BIN, File 2: some of the lobby's widgets (small tasks that draw one part of a screen each frame; step 0 sets
   one up, step 1 runs every frame after), and the option screen's choices passed on when a game starts. Places are
   pixels of the 640-wide layout.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "collection_f2.h"
#include "online_game_session_decls.h"
#include "netwk_ranking.h"
#include "option_screen_f2_decls.h"

s32 PlazaTable_GetTrailingByte(NetWidget *);

/* The drawing job of an area marker (a task the lobby runs every frame for an on-screen piece): it colours the marker
   by the area row the player has chosen, from a table of ten colours. A table of the lobby's screen pieces lists it
   (lobby_ptr_tables_f2.c), so it runs every frame while that screen is up.
   Name: worked out from what it does.

   @bug: a row number above 10 is cut down to 10, but the table has only ten colours (0 to 9), so row 10 reads the
   word after the table.

   Games: File 2 only.
   Versions: Japanese. */
void set_area_marker_colour(NetWidget *w) {
    F2PickColors c = D_005E89A0;
    s8 *area = gLobbySelection.b;
    s32 n;

    switch (w->step) {
    case 0:
        w->step++;
        w->drawn = 1;
        w->flags |= 0x80;
    case 1:
        n = area[7];
        if ((u32)n > 0xA) {
            n = 0xA;
        }
        w->colour = c.color[n];
        break;
    }
}

/* Copies the option screen's choices into the game's start settings (gBootInfo): three on/off choices into its switches
   (the switches worth 2, 8 and 1 in its flags) and five more choices as bytes, then hands the last two choices to a
   keeper function of NETAQ.BIN (the online game's program; func_007D4EC0 there). Which option each one is is not known
   yet. Runs when an online game starts from the lobby (start_game_from_lobby).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void apply_option_flags(void) {
    BootInfo *o = &gBootInfo;

    if (D_0062E28F[0] != 0) {
        o->flags |= 2;
    } else {
        o->flags &= ~2;
    }
    if (D_0062E292[0] != 0) {
        o->flags |= 8;
    } else {
        o->flags &= ~8;
    }
    if (D_0062E293[0] != 0) {
        o->flags |= 1;
    } else {
        o->flags &= ~1;
    }
    o->unk24 = D_0062E291[0];
    o->unk27 = D_0062E297[0];
    o->unk23 = D_0062E296[0];
    o->unk25 = D_0062E295[0];
    o->unk26 = D_0062E294[0];
    func_007D4EC0(D_0062E298[0], D_0062E299[0]);
}

/* Widget task: a scroll bar at x 599 on a 304-pixel track from y 72. Its length is the share of the list's lines shown
   (all of it when they all fit) and its top follows the first line shown, moved smoothly between lines by how far the
   list has scrolled (in hundredths of a line). A table of the lobby's screen pieces lists it, so it runs every frame
   while that list is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Lobby_RunScrollBar(NetWidget *w) {
    f32 r;
    s32 n;
    s16 step;
    s16 h;

    switch (w->step) {
    case 0:
        w->step++;
        w->x = 0x257;
        w->y = 0x30;
        w->flags |= 0x200;
        w->unk3C = 0x10;
        w->unk3E = 0x90;
    case 1:
        /* Every frame: the bar's length and its place. */
        if (gLobbySelection.m.unk9 <= gLobbySelection.m.unkA) {
            r = 1.0f;
        } else {
            r = (f32)gLobbySelection.m.unkA / (f32)gLobbySelection.m.unk9;
        }
        n = gLobbySelection.m.unk9 - gLobbySelection.m.unkA;
        h = 304.0f * r;
        if (n <= 0) {
            step = 0;
        } else {
            step = (0x130 - h) / (s16)n;
        }
        w->y = (f32)(step * gLobbySelection.m.unk7 + 0x48) - gLobbySelection.m.unk14 / 100.0f * step;
        w->unk3E = h;
        break;
    }
}

/* Widget task: writes the area's number (gLobbySelection.b[4] + 1) at the top right (x 530, y 24), in one of two forms
   chosen by the last byte of the area's entry in the plaza table (PlazaTable_GetTrailingByte answers it). A table of
   the lobby's screen pieces lists it, so it runs every frame while that screen is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Widget_DrawAreaNumber(NetWidget *w) {
    char buf[128];
    s8 *area = gLobbySelection.b;

    switch (w->step) {
    case 0:
        w->step++;
        w->drawn = 1;
        w->unk34 = -0x1A;
    case 1:
        if (PlazaTable_GetTrailingByte(w) != 0) {
            sprintf(buf, f2_D_005F94B8, area[4] + 1);
        } else {
            sprintf(buf, f2_D_005F94C0, area[4] + 1);
        }
        ui_draw_set_color(0);
        ui_draw_set_size(0x14);
        draw_lobby_text(0x212, 0x18, 2, buf);
        break;
    }
}
