/* FILE 2 ONLY | online > lobby > friends and mail > friend_picker_f2.c */
/* The list of friends to pick from in the lobby. Part of NETWK.BIN, the program the disc loads for the online lobby.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "collection_f2.h"
#include "netwk_ranking.h"
#include "friend_picker_f2_decls.h"

/* FriendPicker_DrawRows: draws the lobby's list of friends.

   What the player sees: a heading with the number of friends, then up to seven rows. Each row has its number, the
   friend's id and name, a count (shown as 9999 at most) and a word for what the friend is doing; the row under the
   cursor has its number highlighted. An empty list shows one line saying so. When the game runs it: once a frame
   while the list is up. In: w, the list (one of the lobby's "widgets"); its notes say how many friends there are,
   which row is at the top and which is picked. The numbers in the calls are places on screen in dots and colour
   numbers.

   Games: File 2 only.
   Versions: Japanese. */
void FriendPicker_DrawRows(NetWidget *w) {
    s32 i;
    NetF2Dialog *d = w->unk10;
    u8 *l;
    char buf[128];

    l = D_005DC3A4[0];
    draw_text_items(l);
    sprintf(buf, D_005FD050, *(s32 *)(l + 0x44), d->count, *(s32 *)(l + 0x50));
    draw_text_item(l + 0x3C, buf);
    ui_draw_set_size(0x12);
    ui_draw_set_color(0);
    if (d->count == 0) {
        draw_lobby_text(0xF8, 0xC8, 0, *D_005DCD9C[0]);
        return;
    }
    for (i = 0; i < 7; i++) {
        if (d->count > 6 || i < d->count) {
            s32 n;
            s8 k;

            ui_draw_set_color(0x10);
            memset(buf, 0, 0x40);
            strncpy(buf, tmp_friend_data[i + d->top].id, 8);
            draw_lobby_text(0x70, D_005EBAE0[i], 0, buf);
            ui_draw_set_color(0x11);
            memset(buf, 0, 0x40);
            strncpy(buf, tmp_friend_data[i + d->top].name, 0x10);
            draw_lobby_text(0xD8, D_005EBAE0[i], 0, buf);
            if (d->sel == i) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
            sprintf(buf, D_005FD058, i + 1 + d->top);
            draw_lobby_text(0x40, D_005EBAE0[i], 0, buf);
            n = *(s32 *)&tmp_friend_data[i + d->top].name[16];
            if (n > 9999) {
                n = 9999;
            }
            sprintf(buf, f2_D_005FD060, n, *D_005DCDA0[0]);
            draw_lobby_text(0x194, D_005EBAE0[i], 0, buf);
            k = f2_D_006AE420[i + d->top].unk9;
            if (k < 0) {
                sprintf(buf, D_005FD068, D_005DCF50[0]);
                ui_draw_set_color(2);
            } else {
                sprintf(buf, D_005FD068, f2_D_005DCF40[k]);
                if (k == 2) {
                    ui_draw_set_color(7);
                } else {
                    ui_draw_set_color(0);
                }
            }
            draw_lobby_text(0x1F4, D_005EBAE0[i], 0, buf);
        }
    }
}
