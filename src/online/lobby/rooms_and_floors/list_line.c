/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > rooms and floors > list_line.c */
/* NETWK.BIN: one line of a numbered list on a lobby screen.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "collection_f2.h"
#include "sce.h"
#include "netwk_ranking.h"
#include "list_line_decls.h"

/* UserList_DrawLine: draws one line of the friend list on a lobby screen.

   What the player sees: a small mark, the line's number, the friend's ID (8 letters), the friend's handle (the name
   they chose, up to 16 letters), and a word for the friend's state; the line under the cursor has its state word in
   a highlight colour. When the game runs it: once a frame for each line on screen, while the friend list is up
   (spawn_friend_list_widgets starts one per line). In: w, the line (one of the lobby's "widgets", small screen objects
   the lobby runs every frame).
   Name: worked out from what it does.

   @bug: when the list has no entries, the line's place across the screen is set from a value that was never worked
   out, so it is whatever was in memory. No text is drawn then, but if the line's small mark is on, it is drawn at
   that unknown place.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void UserList_DrawLine(NetWidget *w) {
    char buf[64];
    s16 x;
    s8 *mark;
    s32 n;
    s16 len;

    /* Which friend this line shows: the first one on screen plus the line's number. Its row is 40 dots in from the
       left, at the height the row table gives. */
    w->unk30 = 0;
    n = (s16)(D_0062EB07[0] + w->index);
    w->x = 0x28;
    w->y = D_005E9C30[w->index];
    /* The small mark: none when the friend has no mark kind, else its picture, shown only when the player's saved
       profile has its mode on. */
    mark = &D_006A72F0[n];
    if (*mark == 0) {
        w->drawn = 0;
    } else if (read_profile_signed_mode_byte()) {
        w->drawn = 1;
        w->pic = *mark + BY_GAME(0x5F, 0x63);
    } else {
        w->drawn = 0;
    }
    /* The texts, only while the list has entries. */
    if (D_0062EB05[0] != 0) {
        NetListLine *l;

        /* The line's number (counting from 1), 18 dots high, 56 dots in from the row's left edge. */
        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        sprintf(buf, D_005FA830, n + 1);
        draw_lobby_text(w->x + 0x38, w->y + 7, 0, buf);
        ui_draw_set_size(0x12);
        /* The friend's ID, 112 dots in. */
        ui_draw_set_color(0x10);
        memset(buf, 0, 0x40);
        memcpy(buf, D_006A7330[n].name, 8);
        draw_lobby_text(w->x + 0x70, w->y + 7, 0, buf);
        /* The friend's handle, 216 dots in. */
        ui_draw_set_color(0x11);
        memset(buf, 0, 0x40);
        memcpy(buf, D_006A7330[n].second, 0x10);
        draw_lobby_text(w->x + 0xD8, w->y + 7, 0, buf);
        len = (s16)strlen(buf);
        x = w->x + 0xDE + len * 9;    /* just past the handle, at 9 dots a letter */
        /* The state word: highlighted on the line under the cursor. Its size, place and text come from the state
           words' list. */
        if (D_0062EB06[0] == w->index) {
            ui_draw_set_color(0xF);
        } else {
            ui_draw_set_color(0);
        }
        l = D_005DDFD4[0];
        l = l + D_006A7330[n].state;   /* Code note: added in two steps to rebuild the original's instructions. */
        ui_draw_set_size(l->size);
        draw_lobby_text(l->x, w->y + 7, l->align, l->text);
    }
    /* The widget's own picture (the mark) goes just past the handle and 8 dots lower. */
    w->x = x;
    w->y += 8;
}
