/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_menu_f2.c */
/* NETWK.BIN, File 2: the menu shown inside a plaza: one row for each lobby to enter (six at most), then the received
   mail, friends, players, user search, the menu screen and personal data (PlazaMenu_TakeChoice), its widgets, and the
   friend marks. A widget is a record in the lobby's pool of on-screen helpers; its task runs every frame while it is
   up.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "collection_f2.h"
#include "netwk_f2_screens.h"
#include "engine_text_decls.h"
#include "online_lobby_decls.h"
#include "online_lobby_menus_decls.h"
#include "lobby_rooms_and_floors_f2_decls.h"
#include "plaza_menu_f2_decls.h"

void Panel_StartRow(s32, s32, s8 *);
void PlazaMenu_DrawLobbyTab();
s32 find_first_name_row(NetF2Friend *, s32, F2Mark *);
s32 FriendTimers_Find(F2Mark *, NetF2Friend *);
void PlazaMenu_DrawPlayerCounts(NetWidget *w);

/* Acts on the plaza menu's choice: row 0 asks the server to enter the first lobby (step 4); the other lobby rows open
   the automatic room choice (LobbyListScreen_Open, screen 14), which finds the player a room in that lobby for the
   scenario the row shows; the six rows after them open the mailbox, the friends page, the players page, the user
   search, the menu screen or the personal data. Runs when the player confirms a row.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaMenu_TakeChoice(NetF2Work *w) {
    s32 n;

    if (w->menuCursor == 0) {
        w->step = 4;
        w->step2 = 0;
        w->step3 = 0;
        return;
    }
    /* How many lobby rows there are (six at most). */
    n = gLobbyCount[0];
    if (n > 6) {
        n = 6;
    }
    if ((s8)w->menuCursor < n) {
        /* A lobby row: keep the row's scenario and the row (its lobby is the row + 1) for the room choice. */
        w->unk6 = gLobbyRowScenarios[(s8)w->menuCursor];
        w->picks = w->menuCursor;
        LobbyListScreen_Open(w);
    } else {
        /* Note the row chosen in a work byte (nothing in the C reads it back). */
        w->unk1046 = w->menuCursor;
        /* The rows after the lobbies. */
        switch (w->menuCursor - n) {
#if defined(NETFRONT_REGIONAL)
        /* the US and PAL menu has no mailbox and no menu screen */
        case 0:
            FriendPage_Open(w);
            break;
        case 1:
            PlayerList_Reset(w);
            break;
        case 2:
            UserSearch_OpenFromMenu(w);
            break;
        case 3:
            PersonalData_Open(w);
            break;
#else
        case 0:
            Mailbox_Open(w);
            break;
        case 1:
            FriendPage_Open(w);
            break;
        case 2:
            PlayerList_Reset(w);
            break;
        case 3:
            UserSearch_OpenFromMenu(w);
            break;
        case 4:
            MenuScreen_Open(w);
            break;
        case 5:
            PersonalData_Open(w);
            break;
#endif
        }
    }
}

/* Makes the plaza menu's widgets: three that share PlazaMenu_DrawPlayerCounts (number 0 draws the player counts and
   the chat rows, number 1 a picture, number 2 nothing), the caption line under the menu (caption table 14, table 15
   for the automatic room choice's own line, following the menu's cursor), two panels, two list cursors, the twelve
   tabs, the window's heading (heading kind 5), the clock and the dark backing. Runs when the plaza menu opens
   (PlazaMenu_StepEnter).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaMenu_Build(NetF2Work *w) {
    s32 i;
    NetWidget *t;

    for (i = 0; i < F2_WEST(3, 2); i++) {
        t = (NetWidget *)allocate_first_free_overlay_callback();
        if (t == NULL) {
            return;
        }
        t->inUse = 1;
        t->drawn = 1;
        t->pic = D_005E8150[i].pic;
        t->unk34 = D_005E8150[i].unk2;
        t->unk30 = D_005E8150[i].unk4;
        t->channel = i;
        t->task = PlazaMenu_DrawPlayerCounts;
    }
    Panel_StartRow(0xE, 0xF, &w->menuCursor);
    for (i = 0; i < 2; i++) {
        t = (NetWidget *)allocate_first_free_overlay_callback();
        if (t == NULL) {
            return;
        }
        t->inUse = 1;
        t->task = Panel_Setup;
        t->index = i;
    }
    t = (NetWidget *)allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->inUse = 1;
    t->index = 1;
    t->task = LobbyList_DrawCursor;
    t = (NetWidget *)allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->inUse = 1;
    t->task = LobbyList_DrawCursor;
    for (i = 0; i < F2_WEST(12, 10); i++) {
        t = (NetWidget *)allocate_first_free_overlay_callback();
        if (t == NULL) {
            return;
        }
        t->inUse = 1;
        t->task = PlazaMenu_DrawLobbyTab;
        t->index = i;
    }
    spawn_room_header_widget(5);
    spawn_clock_widget();
    enable_special_black_overlay_pass();
}

/* Widget task: widget 0 draws the plaza's two player counts (the two the server keeps for the plaza; what each counts
   is not known yet) and the chat rows; widget 1 shows picture 0x37 on the plaza menu (screen 2) and the automatic room
   choice (screen 14) while the chat line does not have the focus, else hides it; widget 2 does nothing. Runs every
   frame while the plaza menu is up; step 2 removes it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaMenu_DrawPlayerCounts(NetWidget *w) {
    char buf[92];
    s32 k;
    u16 score[2];

    switch (w->step) {
    case 0:
        /* Step 0 runs on into step 1, every frame. */
        w->step++;
    case 1:
        k = w->channel;
        if (k == 0) {
            NetListLine *l = D_005DC700[0];

            ui_draw_set_size(l->size);
            ui_draw_set_color((s8)l->unk2);
            PlazaList_ReadPlayerCounts(ClassInfo_by39[0], score);
#if defined(NETFRONT_REGIONAL)
            sprintf(buf, f2_D_005F8DF8, l[0].text, score[0], l[1].text, score[1]);
#else
            sprintf(buf, f2_D_005F8DF8, score[0], l[0].text, l[1].text, score[1], l[0].text);
#endif
            draw_lobby_text(l->x, l->y, l->align, buf);
            ChatWindow_DrawRowsF2(0);
        } else if ((u8)k == 1) {
            if (gChatFocus[0] == 0 && (gNetFront[0] == 2 || gNetFront[0] == 0xE)) {
                w->drawn = 1;
                w->pic = 0x37;
            } else {
                w->drawn = 0;
            }
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* Widget task of the menu's twelve tabs. Tabs 0 to 5 are the lobby rows: tab 0 shows the first lobby's player count,
   tabs 1 to 5 the row's scenario name. "???" is shown on a tab with no scenario, and also on the tab of the lobby the
   player is in. Once a room is chosen, the chosen lobby's tab moves down and gets another picture. Tab 6 shows whether
   there is unread mail (picture 0x10A, else 0x109); tabs 7 to 11 are only drawn. Places are in dots from the top left
   of the screen (0x146 is 326 down, 0x172 is 370 down); texts are 18 dots tall (size 0x12). Runs every frame while
   the plaza menu is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaMenu_DrawLobbyTab(NetWidget *w) {
    char buf[64];
    s32 i;
    s32 n;

    switch (w->step) {
    case 0:
        /* Step 0: its place and picture; runs on into step 1. */
        w->step++;
        w->inUse = 1;
        w->drawn = 1;
        w->x = f2_D_005E8170[w->index][0];
        w->y = f2_D_005E8172[w->index][0];
        w->pic = D_005E81D0[w->index];
    case 1:
        /* The mail tab: lit while a mail is unread. */
        if (w->index == 6) {
            for (i = 0, n = 0; i < D_0062EBB0[0]; i++) {
                if ((u8)((NetF2Work *)gNetFront)->line[i].unread != 0) {
                    n++;
                }
            }
            if (n != 0) {
                w->pic = 0x10A;
            } else {
                w->pic = 0x109;
            }
        }
        /* A lobby tab: open (with a scenario), chosen, or closed. */
        if (w->index < 6) {
            if (gLobbyRowScenarios[w->index] != 0xFF && gLobbyRowScenarios[w->index] != 0) {
                if (gLobbyFloor[0] != 0 && gLobbyArea[0] - 1 == w->index) {
                    w->x = D_005E8208[w->index] + 6;
                    w->y = 0x146;
                    w->pic = D_005E81F8[w->index];
                } else {
                    w->x = f2_D_005E8170[w->index][0];
                    w->y = f2_D_005E8172[w->index][0];
                    w->pic = D_005E81D0[w->index];
                    if (w->index == 0) {
                        /* Code note: the chosen room is read again through a pointer, as the original does. */
                        if (*(u8 *)&gLobbyFloor[0] != 0) {
                            w->drawn = 0;
                        } else {
                            w->drawn = 1;
                            ui_draw_set_size(0x12);
                            ui_draw_set_color(0);
                            sprintf(buf, f2_D_005F8E08, D_0062B672[0]);
                            draw_lobby_text(D_005E8218[w->index], 0x172, 0, buf);
                        }
                    } else {
                        ui_draw_set_size(0x12);
                        ui_draw_set_color(0);
                        if (gLobbyArea[0] - 1 != w->index) {
                            draw_lobby_text(D_005E8218[w->index], 0x172, 0,
                                            func_001C1EC0(gLobbyRowScenarios[w->index]));
                        } else {
                            draw_lobby_text(D_005E8218[w->index], 0x172, 0, f2_D_005F8E10);
                        }
                    }
                }
            } else {
                w->x = D_005E8208[w->index];
                w->y = 0x145;
                w->pic = D_005E81E8[w->index];
                if (w->index != 0) {
                    ui_draw_set_size(0x12);
                    ui_draw_set_color(0);
                    draw_lobby_text(D_005E8218[w->index], 0x172, 0, f2_D_005F8E10);
                }
            }
        }
        break;
    }
}

/* Moves the friend marks (50, each with its own frame count) to their friend's new place in the friend list, drops the
   marks of friends no longer there, and gives each new friend a mark. Runs when the friend list changes: after a
   friend is added from a mail or the member list, or deleted on the friends page.
   Name: worked out from what it does.

   @bug: (a mistake in the original game) the game freezes, looping for ever, when a new friend's place already holds
   a mark.

   Games: File 2 only.
   Versions: Japanese. */
void FriendMarks_Update(NetF2Friend *list) {
    s32 i;
    s32 j;
    NetF2Friend *f;

    /* Move or drop each mark. */
    for (i = 0; i < 50; i++) {
        F2Mark *t = &gFriendTimers[i];

        if (t->on != 0) {
            j = find_first_name_row(list, 50, t);
            if (j == -1) {
                memset(t, 0, sizeof(F2Mark));
            } else if (i != j) {
                memcpy(&gFriendTimers[j], t, sizeof(F2Mark));
                memset(t, 0, sizeof(F2Mark));
            }
        }
    }
    /* A mark for each friend that has none. */
    for (i = 0, f = list; i < 50; i++, f++) {
        if (f->id[0] != 0 && FriendTimers_Find(gFriendTimers, f) == -1) {
            F2Mark *t = &gFriendTimers[i];
            s8 *on = &t->on;

            if (*on != 0) {
                for (;;) {
                }
            }
            /* Turn the mark on and copy the friend's 8-byte id into it. */
            *on = 1;
            t->unk9 = 0;
            t->frames = 0;
            memcpy(t, f, 8);
        }
    }
}

/* Texts this file uses. */
char f2_D_005F8DF8[] = "%4d%s(%s%4d%s)";
char f2_D_005F8E08[] = "%4d\220l";   /* %4d人: a number of people */
