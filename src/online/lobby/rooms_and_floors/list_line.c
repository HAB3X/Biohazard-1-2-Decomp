/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > rooms and floors > list_line.c */
/* NETWK.BIN: one line of a numbered list on a lobby screen.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "collection_f2.h"
#include "sce.h"
#include "netwk_ranking.h"
#include "list_line_decls.h"

/* a listed entry (0x30 bytes) */

/* Widget task: the line's mark, then its number, name, second string and state caption. */
/* UserList_DrawLine: draws one line of a numbered list of players on a lobby screen.

   What the player sees: a small mark, the line's number, a player's name, a second text, and a word for the player's
   state; the line under the cursor has its state in a highlight colour. When the game runs it: once a frame for each
   line on screen. In: w, the line (one of the lobby's "widgets").

   @bug: when the list is hidden, the line's place across the screen is set from a value that was never worked out,
   so it is whatever was in memory. Nothing is drawn then, so the player sees no fault.

   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void UserList_DrawLine(NetWidget *w) {
    char buf[64];
    s16 x;
    s8 *mark;
    s32 n;
    s16 len;

    w->unk30 = 0;
    n = (s16)(D_0062EB07[0] + w->unk3);
    w->x = 0x28;
    w->y = D_005E9C30[w->unk3];
    mark = &D_006A72F0[n];
    if (*mark == 0) {
        w->drawn = 0;
    } else if (read_profile_signed_mode_byte()) {
        w->drawn = 1;
        w->pic = *mark + BY_GAME(0x5F, 0x63);
    } else {
        w->drawn = 0;
    }
    if (D_0062EB05[0] != 0) {
        NetListLine *l;

        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        sprintf(buf, D_005FA830, n + 1);
        draw_lobby_text(w->x + 0x38, w->y + 7, 0, buf);
        ui_draw_set_size(0x12);
        ui_draw_set_color(0x10);
        memset(buf, 0, 0x40);
        memcpy(buf, D_006A7330[n].name, 8);
        draw_lobby_text(w->x + 0x70, w->y + 7, 0, buf);
        ui_draw_set_color(0x11);
        memset(buf, 0, 0x40);
        memcpy(buf, D_006A7330[n].second, 0x10);
        draw_lobby_text(w->x + 0xD8, w->y + 7, 0, buf);
        len = (s16)strlen(buf); /* match: the length is its own local */
        x = w->x + 0xDE + len * 9;
        if (D_0062EB06[0] == w->unk3) {
            ui_draw_set_color(0xF);
        } else {
            ui_draw_set_color(0);
        }
        l = D_005DDFD4[0]; /* match: the caption's offset is added in a second step */
        l = l + D_006A7330[n].state;
        ui_draw_set_size(l->size);
        draw_lobby_text(l->x, w->y + 7, l->align, l->text);
    }
    w->x = x;
    w->y += 8;
}
