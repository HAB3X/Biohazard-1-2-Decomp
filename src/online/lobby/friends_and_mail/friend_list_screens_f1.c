/* FILE 1 JP/US ONLY | online > lobby > friends and mail > friend_list_screens_f1.c */
/* NETWK.BIN, File 1: the drawing of the mail screens (the mail list, a mail being read or written) and of the friend
   list's saved friends page, with their cursor widgets. A widget is one record in the lobby's pool of on-screen
   helpers; its callback runs every frame while it is up.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "engine_drawing_decls.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "friend_list_screens_f1_decls.h"

/* Makes the widget that draws the mail screens' texts every frame (MailList_DrawTexts); chan picks which texts (0 the
   mail list, 1 a mail being read, 2 a mail being written). "cb" in the fan label: callback, the code a widget runs.
   Runs when a mail screen opens (func_005A9A20); from then on the player sees that screen's texts.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void alloc_message_browser_text_cb(s32 chan) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != NULL) {
        t[0] = 1;
        t[1] = 0;
        t[3] = chan;
        *(void (**)(NetWidget *))(t + 0xC) = MailList_DrawTexts;
    }
}

/* Draws the mail list's fixed pictures and texts, from the game's list of them (D_005DDD1C: each item's place, size,
   colour and text). Runs every frame while the mail list is up; the lobby's table of drawing tasks names it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void draw_message_browser_resource(void) {
    draw_text_items(D_005DDD1C[0]);
}

/* Widget callback that draws the mail screens' texts, by the widget's kind: 0 the mail list (each mail's sender id and
   name, the chosen one larger and lit; "no mail" when the list is empty) with the count of unread mails; 1 the mail
   being read and 2 the mail being written (sender id and name, then the body in up to four lines of 48 letters, 22
   pixels apart). Places are in pixels of the 640-wide layout: "no mail" at x 221, y 224 (0xDD, 0xE0); the unread
   count at x 456 and 510, y 64 (0x1C8, 0x1FE, 0x40). The numbers given to ui_draw_set_color are entries in the lobby
   text's colour list (0 the usual, 0xF the lit row, 0x15 the captions, 0xD the sender). Runs every frame while a mail
   screen is up.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MailList_DrawTexts(NetWidget *o) {
    char buf[128];
    char wide[32];
#ifdef VERSION_F1_US    /* match: US File 1 keeps these two in each other's registers */
    s32 k;
    NetLobbySel *sel = gLobbySelection;
#else
    NetLobbySel *sel = gLobbySelection;
    s32 k;
#endif
    NetMailView *w = (NetMailView *)gNetFront;
    NetMailView *m;
    s16 *y;
    s16 *x;
    s32 on;
    s32 c;
    s32 n;
    s32 i;

    switch (o->index) {
    case 0:
        /* Kind 0: the mail list. */
        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        if (w->count == 0) {
            draw_lobby_text(F1_US(0xDD, 0x113), 0xE0, 0, D_005DE224[0][0]);
        } else {
            for (k = 0; k < w->count; k++) {
                /* The chosen mail larger (size 18) and lit; the others size 16. */
                if (sel->unk6 == k) {
                    on = 1;
                    ui_draw_set_size(0x12);
                    ui_draw_set_color(0xF);
                } else {
                    on = 0;
                    ui_draw_set_size(0x10);
                    ui_draw_set_color(0);
                }
                /* Code note: the mail k is reached by moving the whole view on k lines; writing line[k] gives the
                   same mail but does not rebuild the original byte for byte. */
                m = (NetMailView *)((u8 *)w + k * sizeof(NetMailLine));
                y = &D_005E9790[on][k];
                x = D_0023B7D8[on];
                draw_lobby_text(x[0], *y, 0, m->line[0].id);
                draw_lobby_text(x[1], *y, 0, m->line[0].name);
            }
        }
        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        /* The count of unread mails at the top right. */
        draw_lobby_text(0x1C8, 0x40, 0, D_005DE2F8[0][0]);
        c = w->count;
        for (i = 0, n = 0; i < c; i++) {
            if (w->line[i].unread != 0) {
                n++;
            }
        }
        sprintf(buf, D_005FA340, n);
        draw_lobby_text(0x1FE, 0x40, 0, buf);
        draw_text_items(D_005DDD18[0]);
        break;
    case 1:
        /* Kind 1: the mail being read: sender id (in two-byte letters) and name, then the body. */
        ui_draw_set_size(0x14);
        ui_draw_set_color(0x15);
        draw_lobby_text(D_005E9770[0][0], D_005E9770[0][1], 0, D_005DE230[0][0]);
        ui_draw_set_color(0xD);
        Text_WidenToDoubleByte(w->open.id, wide);
        draw_lobby_text(D_005E9770[0][0] + 0x3C, D_005E9770[0][1], 0, wide);
        ui_draw_set_color(0x15);
        draw_lobby_text(D_005E9770[1][0], D_005E9770[1][1], 0, D_005DE238[0][0]);
        ui_draw_set_color(0xD);
        draw_lobby_text(D_005E9770[1][0] + 0x3C, D_005E9770[1][1], 0, w->open.name);
        ui_draw_set_size(0x14);
        ui_draw_set_color(0);
        n = strlen(w->open.text);
        /* The body, 48 letters a line, until the text runs out. */
        for (i = 0; i < 4; i++) {
            memset(buf, 0, sizeof(buf));
            if (n <= 0) {
                break;
            }
            if (n < 0x30) {
                strncpy(buf, &w->open.text[i * 0x30], n);
            } else {
                strncpy(buf, &w->open.text[i * 0x30], 0x30);
            }
            n -= 0x30;
            draw_lobby_text(D_005E9770[2][0], D_005E9770[2][1] + 22.0f * i, 0, buf);
        }
        break;
    case 2:
        /* Kind 2: the mail being written, laid out the same way. */
        ui_draw_set_size(0x14);
        ui_draw_set_color(0x15);
        draw_lobby_text(D_005E9780[0][0], D_005E9780[0][1], 0, D_005DE230[0][0]);
        ui_draw_set_color(0xD);
        Text_WidenToDoubleByte(w->sent.id, wide);
        draw_lobby_text(D_005E9780[0][0] + 0x3C, D_005E9780[0][1], 0, wide);
        ui_draw_set_color(0x15);
        draw_lobby_text(D_005E9780[1][0], D_005E9780[1][1], 0, D_005DE238[0][0]);
        ui_draw_set_color(0xD);
        strlen(w->sent.name);
        draw_lobby_text(D_005E9780[1][0] + 0x3C, D_005E9780[1][1], 0, w->sent.name);
        ui_draw_set_size(0x14);
        ui_draw_set_color(0);
        n = strlen(w->sent.text);
        for (i = 0; i < 4; i++) {
            memset(buf, 0, sizeof(buf));
            if (n <= 0) {
                break;
            }
            if (n < 0x30) {
                strncpy(buf, &w->sent.text[i * 0x30], n);
            } else {
                strncpy(buf, &w->sent.text[i * 0x30], 0x30);
            }
            n -= 0x30;
            draw_lobby_text(D_005E9780[2][0], D_005E9780[2][1] + 22.0f * i, 0, buf);
        }
        break;
    }
}

/* Draws a mail's screen: the sender (in two-byte letters), the subject, then the body in up to four lines of 48
   letters, 22 pixels apart. When the lobby's byte D_0062EB0C (byte 0x8DC of its work) is set, the body is instead a
   text with tags (codes inside the text that change colour or size), drawn by
   draw_tagged_text_default_font from x 70, y 136. The captions sit at the places in the table D_005E9C00, the values
   0x34 (52) pixels to their right. No call to it and no table naming it was found in the code; it may be unused.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MailView_Draw(void) {
    char buf[128];
    u8 *w = (u8 *)gNetFront;
    s32 i;
    s32 n;

    ui_draw_set_size(0x14);
    ui_draw_set_color(0);
    ui_draw_set_size(0x10);
    draw_lobby_text(D_005E9C00[0][0], D_005E9C00[0][1], 0, D_005DE234[0][0]);
    ui_draw_set_size(0x12);
    ui_draw_set_color(0x10);
#ifdef VERSION_F1_US    /* US File 1 shows only who the mail is to, with no id line and no second label */
    draw_lobby_text(D_005E9C00[1][0], D_005E9C00[1][1] + 2, 0, (char *)gNetFront + NFU(0xF12));
#else
    Text_WidenToDoubleByte(D_0062F13A, buf);
    draw_lobby_text(D_005E9C00[0][0] + 0x34, D_005E9C00[0][1] + 2, 0, buf);
    ui_draw_set_color(0);
    ui_draw_set_size(0x10);
    draw_lobby_text(D_005E9C00[1][0], D_005E9C00[1][1], 0, D_005DE23C[0][0]);
    ui_draw_set_color(0x11);
    ui_draw_set_size(0x12);
    strlen(D_0062F142);
    draw_lobby_text(D_005E9C00[1][0] + 0x34, D_005E9C00[1][1] + 2, 0, D_0062F142);
#endif
    ui_draw_set_color(0);
    ui_draw_set_size(0x10);
    draw_lobby_text(D_005E9C00[3][0], D_005E9C00[3][1], 0, D_005DE240[0][0]);
    /* A plain body: four lines of 48 letters until the text runs out. */
    if (D_0062EB0C[0] == 0) {
        ui_draw_set_color(0);
        ui_draw_set_size(0x14);
        n = strlen((char *)w + NFU(0xF26));
        for (i = 0; i < 4; i++) {
            memset(buf, 0, 0x80);
            if (n <= 0) {
                break;
            }
            if (n < 0x30) {
                strncpy(buf, (char *)w + i * 0x30 + NFU(0xF26), n);
            } else {
                strncpy(buf, (char *)w + i * 0x30 + NFU(0xF26), 0x30);
            }
            n -= 0x30;
            draw_lobby_text(D_005E9C00[2][0], D_005E9C00[2][1] + 22.0f * i, 0, buf);
        }
    } else {
        /* A tagged body: the tagged text drawer lays it out. */
        draw_tagged_text_default_font(70.0f, 136.0f, 0.0f, w + F1_US(0xFB0, 0x1008));
    }
}

/* Draws the friend list's saved friends page: its title with the number of friends (list[5], byte 5 of the lobby's
   selection), then up to seven rows of number, ID (8 letters), name (16 letters) and the count kept with each friend
   (unk18; what it counts is not yet worked out), from the first row shown (list[7]), the chosen row's number lit; a
   "no friends" line when there are none. The texts are built with the patterns D_005FA7D8 (title), D_005FA7E0 (row
   number) and D_005FA7E8 (the count and its word). No call to it and no table naming it was found in the code; it
   may be unused.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void FriendList_DrawSaved(void) {
    u8 *title = D_005DDD14[0];
    char buf[128];
    s32 i;
    s8 *list = (s8 *)gLobbySelection;
    s16 *y;

    draw_text_items(title);
    sprintf(buf, D_005FA7D8, *(char **)(title + 0x38), list[5], *(char **)(title + 0x44));
    draw_text_item(title + 0x30, buf);
    ui_draw_set_size(0x12);
    ui_draw_set_color(0);
    /* No saved friends: one line and stop. */
    if (list[5] == 0) {
        draw_lobby_text(F1_US(0xF8, 0xEF), 0xC8, 0, D_005DE1FC[0][0]);
        return;
    }
    /* Seven rows from the first one shown. */
    for (i = 0; i < 7; i++) {
        if (list[5] >= 7 || i < list[5]) {
#ifdef VERSION_F1_US    /* US File 1 lists the second text only, with no id column */
            ui_draw_set_color(0x11);
            memset(buf, 0, 0x40);
            strncpy(buf, ((NetFriendRow *)tmp_friend_data)[i + list[7]].comment, 0x10);
            y = &D_005E9C10[i];
            draw_lobby_text(0x98, *y, 0, buf);
#else
            ui_draw_set_color(0x10);
            memset(buf, 0, 0x40);
            strncpy(buf, ((NetFriendRow *)tmp_friend_data)[i + list[7]].name, NET_ID_LEN);
            y = &D_005E9C10[i];
            draw_lobby_text(0x70, *y, 0, buf);
            ui_draw_set_color(0x11);
            memset(buf, 0, 0x40);
            strncpy(buf, ((NetFriendRow *)tmp_friend_data)[i + list[7]].comment, 0x10);
            draw_lobby_text(0xD8, *y, 0, buf);
#endif
            if (D_0062EB06[0] == i) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
            sprintf(buf, D_005FA7E0, i + 1 + list[7]);
            draw_lobby_text(F1_US(0x40, 0x49), *y, 0, buf);
            sprintf(buf, D_005FA7E8, ((NetFriendRow *)tmp_friend_data)[i + list[7]].unk18, (s8 *)D_005DE200[0][0]);
            draw_lobby_text(F1_US(0x1F2, 0x1B8), *y, 0, buf);
        }
    }
}

/* Widget callback that places the friend list's cursor widgets: widget 0 the arrow and widget 1 the shine at the chosen
   row (the shine fades in a 64-step cycle), widgets 2 and up a mark at each row's place except the chosen one; all
   hidden when the list is empty. D_0062EB05 is the number of friends listed and D_0062EB06 the chosen row (bytes 5
   and 6 of the lobby's selection); the tables D_005E9C20 and D_005E9C1C hold each row's height on screen. No call to
   it and no table naming it was found in the code; it may be unused.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_005B9290(NetWidget *w) {
    if (*(s8 *)D_0062EB05 != 0) {
        switch (w->index) {
        case 0:
            /* The arrow, beside the chosen row. */
            w->y = D_005E9C20[D_0062EB06[0]];
            w->drawn = 1;
            break;
        case 1:
            /* The shine: its colour and fade speed once, then it fades over the chosen row. */
            if (w->step == 0) {
                w->flags |= 0x400;
                w->colour = 0xFF804000;
                w->fadeSpeed = 1;
                w->step++;
            }
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
            w->y = D_005E9C20[D_0062EB06[0]];
            w->drawn = 1;
            break;
        default:
            /* A row mark: shown for each row there is, but not on the chosen one. */
            w->y = D_005E9C1C[w->index];
            if (w->index - 2 == D_0062EB06[0]) {
                w->drawn = 0;
            } else {
                w->drawn = 1;
            }
            if (w->index - 2 >= *(s8 *)D_0062EB05) {
                w->drawn = 0;
            }
            break;
        }
        w->x = 0x28;
        w->unk42 = 0;
    } else {
        w->drawn = 0;
    }
}

/* Widget callback that lights a widget when the lobby's selection matches it: widget 0 when the selection's bytes 0
   and 1 hold 3 and 1, widget 2 when bytes 0 to 2 hold 4, 2 and 1 (which menu entries those are is not yet worked
   out). The first frame gives it a fixed colour (0x32003CFF). No call to it and no table naming it was found in the
   code; it may be unused.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void FriendWidget_Light(s8 *w) {
    s8 *sel = (s8 *)gLobbySelection;
    s32 n;

    if (w[4] == 0) {
        *(s32 *)(w + 0x2C) = 0x32003CFF;
        w[4]++;
    }
    w[1] = 0;
    n = w[3];
    if (n == 0) {
        if (sel[0] == 3 && sel[1] == 1) {
            w[1] = 1;
        }
    } else if ((s8)n == 2) {
        if (sel[0] == 4 && sel[1] == 2 && sel[2] == 1) {
            w[1] = 1;
        }
    }
}

/* Widget callback that places the cursor frame (picture 0x69) at x 40 beside the chosen row of the mail list (heights
   from D_005E9760) and, for the second widget (its number, w[3], not 0), gives it the next picture (0x6A), the colour
   0xFF804000 and a shine that fades in a loop of 64 frames (about 2 seconds); hidden when the list is empty
   (D_0062EBB0, the mail count, is 0). The widget's bytes it sets: 0x22 the picture, 0x24 its flags, 0x26 and 0x28 its
   x and y, 0x2C its colour, 0x3A the fade speed, 0x40 the fade, 0x42 to 0x46 the shine's sizes. Runs every frame
   while the mail list is up; the lobby's table of widget tasks names it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void update_friend_selection_frame(s8 *w) {
    if (w[4] == 0) {
        w[4]++;
        if (w[3] != 0) {
            *(u16 *)(w + 0x24) |= 0x400;
            *(s32 *)(w + 0x2C) = 0xFF804000;
            *(s16 *)(w + 0x3A) = 1;
        }
    }
    if (D_0062EBB0[0] == 0) {
        w[1] = 0;
    } else {
        w[1] = 1;
        *(s16 *)(w + 0x22) = 0x69;
        *(s16 *)(w + 0x26) = 0x28;
        *(s16 *)(w + 0x28) = D_005E9760[D_0062EB06[0]];
    }
    if (w[3] != 0) {
        *(u16 *)(w + 0x22) += 1;
        *(s16 *)(w + 0x42) = 0;
        *(s16 *)(w + 0x44) = 0x40;
        *(s16 *)(w + 0x46) = 0x40;
        *(s16 *)(w + 0x40) = *(s16 *)(w + 0x40) - *(s16 *)(w + 0x3A);
        *(s16 *)(w + 0x40) &= 0x3F;
    }
}

/* A text this file uses. */
char D_005FA7D8[] = "%s%2d%s";
