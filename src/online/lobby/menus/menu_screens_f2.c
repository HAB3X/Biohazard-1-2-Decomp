/* FILE 2 ONLY | online > lobby > menus > menu_screens_f2.c */
/* NETWK.BIN, File 2: building the widgets of three lobby menu screens from their tables, with their captions and
   cursors, a widget task for the mail entries, the room detail page's text and two small screen starters. A widget is a
   record in the lobby's pool of on-screen helpers; its task runs every frame while it is up.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_list_scroll.h"
#include "netwk_f2.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "netwk_f2_screens.h"
#include "online_lobby_decls.h"
#include "online_lobby_menus_decls.h"
#include "menu_screens_f2_decls.h"
#include "player_list_f2_decls.h"
#include "online_game_session_decls.h"

/* One widget of a menu table, as F2MenuDef with the widget's channel. */
typedef struct {
    s32 pic;                        /* 0x00 */
    s32 unk4;                       /* 0x04 */
    s32 unk8;                       /* 0x08 */
    void *task;                     /* 0x0C */
    s32 unk10;                      /* 0x10: the widget's channel */
    s32 x;                          /* 0x14 */
    s32 y;                          /* 0x18 */
} F2MenuDef2; /* 0x1C */

extern F2MenuDef2 D_005E8610[12], D_005E8760[12];


/* Builds the room's summary page, the first view of File 2's room member screen: its 10 on-screen pieces from their
   table, then its heading picture, caption and menu. When the player made the room (the work's room-made mark), the
   heading is picture 0x55, caption 9 and the four-entry menu 0xE; else picture 0x56, caption 10 and the three-entry
   menu 0xD (pictures, captions and menus are numbered in the lobby's own lists). The menu's cursor starts on the
   entry last chosen. Runs once as the page opens (step 0 of RoomMembers_RunScreen).
   Games: File 2 only.
   Versions: Japanese. */
void func_005AF620(NetF2Work *w) {
    s32 i;
    NetWidget *t;

    w->unk43D = -1;
    w->menuCursor = w->unk901;
    clear_overlay_callback_pool();
    /* The table's widgets. */
    for (i = 0; i < 10; i++) {
        t = (NetWidget *)allocate_first_free_overlay_callback();
        if (t != NULL) {
            F2MenuDef *d = &D_005E8520[i];

            t->inUse = 1;
            t->drawn = 1;
            t->pic = d->pic;
            if (d->unk4 != 0) {
                t->unk34 = d->unk4;
            }
            t->unk30 = d->unk8;
            t->task = d->task;
            t->x = d->x;
            t->y = d->y;
        }
    }
    /* The caption and the cursor's menu, by unk976. */
    if ((t = (NetWidget *)allocate_first_free_overlay_callback()) != NULL) {
        t->inUse = 1;
        t->drawn = 1;
        if (w->unk976 != 0) {
            t->pic = 0x55;
            Caption_Spawn(9, 2, &w->menuCursor);
        } else {
            t->pic = 0x56;
            Caption_Spawn(0xA, 2, &w->menuCursor);
        }
        t->unk30 = 1;
        if (w->unk976 != 0) {
            spawn_menu_widgets_from_table(0xE, 0, &w->menuCursor, 4);
        } else {
            spawn_menu_widgets_from_table(0xD, 0, &w->menuCursor, 3);
        }
        enable_special_black_overlay_pass();
    }
}

/* Builds the member detail page, the second view of File 2's room member screen: its 12 on-screen pieces from their
   table (each with the view it belongs to), then its heading picture, caption and menu. When the player made the
   room, the heading is picture 0x55, caption 7 and the four-entry menu 0x1E; else picture 0x56, caption 8 and the
   three-entry menu 0x1D. The menu's cursor starts on the entry last chosen. Runs once as the page opens (step 0 of
   RoomMembers_RunScreen).
   Games: File 2 only.
   Versions: Japanese. */
void func_005AF780(NetF2Work *w) {
    s32 i;
    NetWidget *t;

    w->unk43D = -1;
    w->menuCursor = w->unk901;
    clear_overlay_callback_pool();
    for (i = 0; i < 12; i++) {
        t = (NetWidget *)allocate_first_free_overlay_callback();
        if (t != NULL) {
            F2MenuDef2 *d = &D_005E8610[i];

            t->inUse = 1;
            t->drawn = 1;
            t->pic = d->pic;
            if (d->unk4 != 0) {
                t->unk34 = d->unk4;
            }
            t->unk30 = d->unk8;
            t->task = d->task;
            t->channel = d->unk10;
            t->x = d->x;
            t->y = d->y;
        }
    }
    if ((t = (NetWidget *)allocate_first_free_overlay_callback()) != NULL) {
        t->inUse = 1;
        t->drawn = 1;
        if (w->unk976 != 0) {
            t->pic = 0x55;
            Caption_Spawn(7, 4, &w->menuCursor);
        } else {
            t->pic = 0x56;
            Caption_Spawn(8, 4, &w->menuCursor);
        }
        t->unk30 = 1;
        if (w->unk976 != 0) {
            spawn_menu_widgets_from_table(0x1E, 0, &w->menuCursor, 4);
        } else {
            spawn_menu_widgets_from_table(0x1D, 0, &w->menuCursor, 3);
        }
        enable_special_black_overlay_pass();
    }
}

/* The drawing job of one entry of a room screen's menu (pictures 0x105 to 0x10A): it greys the entry out when the
   screen is busy with an inner step or the entry belongs to the other view; otherwise every entry but 0x107 (always
   open) and the mail entry is greyed. The mail entry shows picture 0x109, or 0x10A while a kept mail is unread. A
   room screen's table lists it for each entry (lobby_ptr_tables_f2.c), so it runs every frame while the menu is up.

   Code note: the two ways into the unread count are written as one shared part, as the original has it.

   Games: File 2 only.
   Versions: Japanese. */
void func_005AF8F0(NetWidget *w) {
    s32 i;
    s32 n;

    if (gNetFrontStep4[0] != 0 || w->channel != 0) {
        w->flags |= 0x80;
        w->colour = 0xFF808080;
        if ((u16)w->pic == 0x109 || (u16)w->pic == 0x10A) {
            goto count;
        }
    } else {
        if ((u16)w->pic != 0x107 && (u16)w->pic != 0x109 && (u16)w->pic != 0x10A) {
            w->flags |= 0x80;
            w->colour = 0xFF808080;
        }
        if ((u16)w->pic == 0x109 || (u16)w->pic == 0x10A) {
        count:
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
    }
}

/* Builds the match details page of File 2's hand-over screen (the screen between the room and the game): its 12
   on-screen pieces from their table (the piece with picture 0x67 is numbered 1, its second copy), caption 13 and the
   three-entry menu 0x1C, with the cursor on the first entry. Runs once as that view opens
   (Handoff_RunMemberScreen).
   Games: File 2 only.
   Versions: Japanese. */
void func_005B00C0(NetF2Work *w) {
    s32 i;
    NetWidget *t;

    w->unk43D = -1;
    w->menuCursor = w->unk901;
    clear_overlay_callback_pool();
    for (i = 0; i < 12; i++) {
        t = (NetWidget *)allocate_first_free_overlay_callback();
        if (t != NULL) {
            F2MenuDef2 *d = &D_005E8760[i];

            t->inUse = 1;
            t->drawn = 1;
            t->pic = d->pic;
            if ((u16)t->pic == 0x67) {
                t->index = 1;
            }
            if (d->unk4 != 0) {
                t->unk34 = d->unk4;
            }
            t->unk30 = d->unk8;
            t->task = d->task;
            t->channel = d->unk10;
            t->x = d->x;
            t->y = d->y;
        }
    }
    Caption_Spawn(0xD, 4, &w->menuCursor);
    w->menuCursor = 0;
    spawn_menu_widgets_from_table(0x1C, 0, &w->menuCursor, 3);
    enable_special_black_overlay_pass();
}

/* The drawing job (a task the lobby runs every frame for an on-screen piece) that writes the room detail page's text:
   the page title with the number of players, the heading, the two name lines with the names beside them, the entry line
   with the scenario and level (or, for a character entry, the character's second name from the character list), and up
   to five lines of the shown member's results, then the chat rows. Runs every frame while the page is up; step 2
   removes it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomDetail_DrawText(NetWidget *w) {
    char buf[128];
    NetListLine *line;
    NetMiniData *info;
    s32 n;
    s32 i;
    NetPlayerRec *p;
    char *s;
    s32 k;

    switch (w->step) {
    case 0:
        /* Step 0: hidden at first; runs on into step 1. */
        w->step++;
        w->drawn = 0;
    case 1:
        /* Step 1, every frame: the texts. */
        line = D_005DC728[1];
        ui_draw_set_size(line[0].size);
        ui_draw_set_color((s8)line[0].unk2);
        sprintf(buf, f2_D_005F9088, (u16)gAnnexPlayerCount[0], line[0].text);
        draw_lobby_text(line[0].x, line[0].y, line[0].align, buf);
        ui_draw_set_size(line[1].size);
        ui_draw_set_color((s8)line[1].unk2);
        draw_lobby_text(line[1].x, line[1].y + 1, line[1].align, *D_005DE2D0[3]);
        ui_draw_set_size(0x14);
        ui_draw_set_color(0);
        draw_lobby_text(line[2].x, line[2].y, 0, line[2].text);
        ui_draw_set_color(0x10);
        draw_lobby_text(line[2].x + 0x24, line[2].y, 0, D_00631CF4);
        ui_draw_set_color(0);
        draw_lobby_text(line[3].x, line[3].y, 0, line[3].text);
        ui_draw_set_color(0x11);
        draw_lobby_text(line[3].x + 0x1E, line[3].y, 0, D_00631B04);
        /* The entry line: a scenario and its level, or a character's other name. */
        info = (NetMiniData *)(D_00313814[0] + NET_MEM_SHOWN_INFO);
        ui_draw_set_color(0);
        sprintf(buf, f2_D_005F9080, line[4].text);
        draw_lobby_text(line[4].x, line[4].y, 0, buf);
        ui_draw_set_color(0x15);
        n = strlen(buf);
        if (info->kind == 0) {
            sprintf(buf, f2_D_005F9098, get_scenario_name(info->id), D_005DE358[info->sub]);
            draw_lobby_text(line[4].x + line[4].size / 2 * n, line[4].y, 0, buf);
        } else {
            if ((k = lookup_id_to_index(info->id)) >= 0) {
                if ((s = get_alternate_character_name(k)) != NULL) {
                    draw_lobby_text(line[4].x + line[4].size / 2 * n, line[4].y, 0, s);
                }
            }
        }
        ui_draw_set_size(0x10);
        /* The member's results, five lines 20 dots apart. */
        p = (NetPlayerRec *)(D_00313814[0] + NET_MEM_SHOWN_REC);
        if (p->unk3 != 0) {
            for (i = 0; i < 5; i++) {
                get_result_text_line((AQRESULT *)p->unk20, D_0023C1C8 + i, buf);
                if (buf[0] != 0) {
                    draw_lobby_text(0xE8, i * 0x14 + 0xE8, 0, buf);
                }
            }
        }
        ChatWindow_DrawRowsF2(1);
        break;
    case 2:
        release_overlay_callback_record();
        break;
    }
}

/* Starts File 2's screen 10, a screen of two or three scrolling lists: sets its list (the scrolling box and its
   cursor) up and makes the on-screen pieces of its first list, which the player then sees. Runs as screen 10's first
   step (func_005BF800); answers 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 FrontMenu_FirstStep(void *work, s8 *step) {
    step[0]++;
    step[4] = 0;
    ListWidget_Setup((s32)work, (ListScroll *)step);
    Screen_BuildWidgets(work, 0);
    return 1;
}

/* Goes to screen 10, at its first step. Runs when the player picks the plaza menu's fifth entry (plaza_menu_f2.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MenuScreen_Open(NetF2Work *work) {
    work->unk0 = 0xA;
    work->unk1 = 0;
    work->step4 = 0;
    work->step3 = 0;
    work->step2 = 0;
    work->step = 0;
}
