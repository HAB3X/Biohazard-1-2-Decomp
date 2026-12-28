/* FILE 1 JP/US ONLY | online > lobby > rooms and floors > room_list_and_entry_widgets_f1.c */
/* NETWK.BIN (the online program), File 1: widgets (the small moving pictures and texts the lobby's screens are made of)
   for the lobby's screens: those built from a screen's table, the member list's, and the arrow that blinks while a
   message waits. Each widget has a task that runs every frame (at 30 a second) while its screen is up.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release (it has no online play). */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "room_list_and_entry_widgets_f1_decls.h"

/* Builds the widgets of front end screen kind from its table (each row: picture, place, task), then adds the screen's
   heading (heading kind 0xD) and turns on the dark layer behind the lobby's windows. Runs when such a screen opens
   (func_005A9A20).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Screen_BuildKindWidgets(s8 kind) {
    NetRowDef *d;
    NetWidget *o;

    clear_overlay_callback_pool();
    /* One widget for each row of the screen's table, until the row with no picture (below 0); stop when no widget is
       free. */
    for (d = D_0023B7D0[kind]; d->unk0 >= 0; d++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == 0) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = d->unk0;
        o->task = (void *)d->unk8;
        o->index = d->unk5;
        o->x = D_005E9710[d->unk2].a;
        o->y = D_005E9710[d->unk2].b;
    }
    spawn_room_header_widget(0xD);
    enable_special_black_overlay_pass();
}

void BlinkArrow_Run(u8 *);

/* Starts the blinking arrow widget (BlinkArrow_Run) with picture 0x39. Runs when the member list or a joined room's
   screen opens.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_005AB360(void) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != NULL) {
        t[0] = 1;
        t[1] = 1;
        *(s16 *)(t + 0x22) = 0x39;
        *(s32 *)(t + 0x30) = 1;
        t[2] = 0;
        *(void (**)(u8 *))(t + 0xC) = BlinkArrow_Run;
    }
}

/* The arrow that tells the player a message is waiting: while the front end's "message waiting" mark is set it flips
   between pictures 0x39 and 0x3A every 13 frames (the count runs from 12 down past 0; under half a second), and plays
   sound 3 once when the mark came with the front end's "play the sound" mark (which it then clears). Without the
   mark it shows picture 0x39. Runs every frame while the member list or a joined room's screen is up
   (func_005AB360 starts it).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void BlinkArrow_Run(u8 *obj) {
    s8 *w = (s8 *)obj;
    s8 *f = (s8 *)gNetFront;

    switch (w[4]) {
    case 0:
        /* Step 0: no message yet. When one comes, start blinking and play the sound when asked. */
        if (f[0x981] != 0) {
            w[4] = 1;
            w[8] = 0xC;
            w[9] = 0;
            if (f[0x983] != 0) {
                request_bank12_sound_by_event(3);
                f[0x983] = 0;
            }
        } else {
            *(s16 *)(w + 0x22) = 0x39;
        }
        break;
    case 1:
        /* Step 1: blinking. Stop when the message is gone; else flip the picture every 13 frames. */
        if (f[0x981] == 0) {
            w[4] = 0;
            *(s16 *)(w + 0x22) = 0x39;
        } else if (--w[8] < 0) {
            w[9] ^= 1;
            w[8] = 0xC;
            *(s16 *)(w + 0x22) = w[9] + 0x39;
        }
        break;
    }
}

void MemberList_DrawWidgets(NetWidget *o);

/* Builds the member list screen's widgets: its three text widgets, the menu, a caption, the blinking arrow, the header
   and the chat row markers. Runs when the member list opens on a floor of the lobby.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MemberList_BuildWidgets(u8 *w) {
    NetWidget *o;
    s32 i;

    for (i = 0; i < F1_US(3, 2); i++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == 0) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = D_005E97B0[i].a;
        o->unk34 = D_005E97B0[i].b;
        o->unk30 = D_005E97B0[i].c;
        o->channel = i;
        o->task = MemberList_DrawWidgets;
    }
    spawn_menu_widgets_from_table(1, 0, w + NFU(0x8D6), F1_US(3, 2));
    Caption_Spawn(4, 2, w + NFU(0x8D6));
    func_005AB360();
    spawn_room_header_widget(5);
    alloc_chat_row_marker_cbs(0);
    enable_special_black_overlay_pass();
}

/* The member list's widgets, each frame. Widget 0 writes the floor's line (its number and name) and how many of the
   player's received mails are unread out of all of them, then the chat rows. Widget 1 is the chat window's arrow,
   hidden while the chat has the cursor. Widget 2 draws nothing. Step 2 frees the widget. Runs every frame while the
   member list is up (MemberList_BuildWidgets made them).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MemberList_DrawWidgets(NetWidget *o) {
    char buf[80];
    NetListLine *line;
    s32 count;
    s32 marked;
    u8 kind;
    s32 i;

    switch (o->step) {
    case 0:
        /* Step 0 runs on into step 1, the drawing step. */
        o->step++;
        /* fallthrough */
    case 1:
        kind = o->channel;
        /* Widget 0: the floor's line, then "unread of all", counting the unread mark of each kept mail. */
        if (kind == 0) {
            line = D_005DDFC0[0];
            ui_draw_set_size(line[0].size);
            ui_draw_set_color((s8)line[0].unk2);
            sprintf(buf, D_005FA380, D_0062DB5E[0], line[0].text);
            draw_lobby_text(line[0].x, line[0].y, line[0].align, buf);
            ui_draw_set_size(line[1].size);
            ui_draw_set_color((s8)line[1].unk2);
            count = D_0062EBB0[0];
            for (i = 0, marked = 0; i < count; i++) {
                if (((u8 *)gNetFront)[i * 0x9D + 0x984] != 0) {
                    marked++;
                }
            }
            sprintf(buf, D_005FA388, marked, i);
            draw_lobby_text(line[1].x, line[1].y, line[1].align, buf);
            ChatWindow_DrawRows(0);
        } else if ((u8)(s32)kind == 1) {
            /* Widget 1: the chat window's arrow (picture 0x35). */
            if (gChatFocus[0] != 0) {
                o->drawn = 0;
            } else {
                o->drawn = 1;
                o->pic = 0x35;
            }
        }
        break;
    case 2:
        /* Step 2: the screen is closing: free the widget. */
        release_overlay_callback_record(o);
        break;
    }
}

/* The widgets of the two kinds of screen Screen_BuildKindWidgets can build: picture, place (a row of D_005E9710), a
   byte not known yet, the widget's own number, and its task. Picture -1 ends each list. */
NetRowDef D_005E95F0[21] = {
    { 0x79, 0, 0, 0, { 0, 0 }, 0 },
    { 0x25, 0, 0, 0, { 0, 0 }, 0 },
    { 0x68, 1, 0, 0, { 0, 0 }, 0 },
    { 0x68, 2, 0, 0, { 0, 0 }, 0 },
    { 0x68, 3, 0, 0, { 0, 0 }, 0 },
    { 0x68, 4, 0, 0, { 0, 0 }, 0 },
    { 0x68, 5, 0, 0, { 0, 0 }, 0 },
    { 0x68, 6, 0, 0, { 0, 0 }, 0 },
    { 0x68, 7, 0, 0, { 0, 0 }, 0 },
    { 0x68, 8, 0, 0, { 0, 0 }, 0 },
    { 0x69, 0, 0, 0, { 0, 0 }, (s32)update_friend_selection_frame },
    { 0x69, 0, 0, 1, { 0, 0 }, (s32)update_friend_selection_frame },
    { 0x7A, 9, 0, 0, { 0, 0 }, (s32)update_unread_marker },
    { 0x7A, 10, 0, 1, { 0, 0 }, (s32)update_unread_marker },
    { 0x7A, 11, 0, 2, { 0, 0 }, (s32)update_unread_marker },
    { 0x7A, 12, 0, 3, { 0, 0 }, (s32)update_unread_marker },
    { 0x7A, 13, 0, 4, { 0, 0 }, (s32)update_unread_marker },
    { 0x7A, 14, 0, 5, { 0, 0 }, (s32)update_unread_marker },
    { 0x7A, 15, 0, 6, { 0, 0 }, (s32)update_unread_marker },
    { 0x7A, 16, 0, 7, { 0, 0 }, (s32)update_unread_marker },
    { -1, 0, 0, 0, { 0, 0 }, 0 },
};

NetRowDef D_005E96F0[2] = {
    { 0x7C, 0, 0, 0, { 0, 0 }, (s32)draw_message_browser_resource },
    { -1, 0, 0, 0, { 0, 0 }, 0 },
};
