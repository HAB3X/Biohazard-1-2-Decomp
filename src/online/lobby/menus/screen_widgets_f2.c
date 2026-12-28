/* FILE 2 ONLY | online > lobby > menus > screen_widgets_f2.c */
/* NETWK.BIN, File 2: the small on-screen pieces (widgets) of the lobby screens: message boxes, the yes/no cursor, the
   clock, text lines and the tables a screen's widgets are built from. A widget is one record in a pool of on-screen
   helpers; each has a callback, a function the screen runs every frame (30 a second) while the widget is up.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "netwk_f2.h"
#include "netwk_widget.h"
#include "netwk_list_scroll.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "capcom/types_4.h"
#include "netwk_f2_screens.h"
#include "netwk_message_boxes.h"
#include "online_lobby_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "cri/stdio_2.h"
#include "screen_widgets_f2_decls.h"

void Screen_BuildWidgets(void *unused, s32 kind);
typedef struct { u8 unk0[0x430]; s8 step; s8 timer; } TwinMsgBox;
s32 Widget_ChannelMatches(NetWidget *);
void clock_widget_cb(void);
void frames_to_clock_time(u32 frames, u32 *hours, u32 *minutes, u32 *seconds);
NetWidget *alloc_menu_widget_obj(WidgetDef *);

void func_005511B0();

/* Widget callback that draws one text line: the plaza list's title, "AREA select" (in Japanese), 28 dots high at 48
   across and 20 down, in the plain colour. The plaza list (PlazaList_Build) starts it; it runs every frame while the
   list is up. It also gives the widget its own colour, solid black (0xFF000000), and marks it to be drawn in that
   colour (mark 0x80) rather than its picture's own.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void TextLine_Draw(NetWidget *widget) {
    ui_draw_set_color(0);
    ui_draw_set_size(0x1C);
    draw_lobby_text(0x30, 0x14, 0, D_005EC1E8);
    widget->flags |= 0x80;
    widget->colour = 0xFF000000;
}

/* Shows the server's message in a box until the player closes it. The server's own text is used first (the newer
   copy the front end keeps, then the older one); with neither, a fixed message (number -112). The pop-up menu's
   "notice" item starts it (run_chosen_popup_item); it runs every frame while the box is up and ends the task when
   the box has closed. Times are frames at 30 a second; a count run until it drops below 0 lasts one frame more.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ServerMessageBox_Run(u8 *w) {
    TwinMsgBox *m = (TwinMsgBox *)w;

    switch (m->step) {
    case 0:
        /* Step 0: open the box with the best text there is and wait 17 frames (about half a second). */
        m->step++;
        m->timer = 0x10;
        if ((s8)w[F2_WEST(0x66B0, 0x5194)] != 0) {
            create_modal_for_tagged_text(0x14, w + F2_WEST(0x66B0, 0x5194));
        } else if ((s8)w[F2_WEST(0x4E3C, 0x4096)] != 0) {
            create_modal_for_tagged_text(0x14, w + F2_WEST(0x4E3C, 0x4096));
        } else {
            create_predefined_modal_text_callback(-0x70);
        }
        break;
    case 1:
        /* Step 1: the wait, so a held button does not close the box at once. */
        m->timer--;
        if (m->timer < 0) {
            m->step++;
        }
        break;
    case 2:
        /* Step 2: wait for the menu's close button or cancel; draw the button help line. */
        if (input_pressed(0x8010) != 0) {
            m->step++;
            m->timer = 8;
            request_modal_close_by_id_or_all_marker(0x4C);
            request_bank12_sound_by_event(2);
        }
        ui_draw_set_size(0x14);
        ui_draw_set_color(0x15);
        draw_lobby_text(F2_WEST(0xDC, 0xE1), 0x160, 2, *D_005DCDE4[0]);
        break;
    case 3:
        /* Step 3: a 9-frame wait (8 down to below 0) for the box to close, then end the task. */
        m->timer--;
        if (m->timer < 0) {
            clear_task_busy_flag(w);
        }
        break;
    }
}

/* Takes the server's answer to the plaza settings request: when the plaza table changed, it clears three marks of
   the lobby and sets the first (what reads them is not traced yet) and asks the server for its message again. The
   login steps (LobbyLogin_RunStep) give it as the answer's handler, so it runs when the answer comes in.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaSettings_TakeChanged(NetResult res) {
#if defined(NETFRONT_REGIONAL)
    /* the US and PAL discs do not compare the tables first */
    memset(f2_D_006354A0, 0, 0xC);
    f2_D_006354A0[0] = 1;
    cnLBS_Get_ServerMessage(gNetFrontServerMessage);
#else
    if (PlazaTable_IsChanged() != 0) {
        memset(f2_D_006354A0, 0, 0xC);
        f2_D_006354A0[0] = 1;
        cnLBS_Get_ServerMessage(gNetFrontServerMessage);
    }
#endif
}

/* Widget callback for one of the two cursor pictures of a yes/no box: it sits beside the answer chosen (the box's
   answer picks the place from two tables, by box kind). The second picture (the one marked to blink) glows green
   over it, fading in and out. create_two_modal_choice_cursor_callbacks starts both; they run every frame while the
   box is up, and remove themselves when their screen changes or a mark of the lobby's front end says the box is
   closing.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_yes_no_cursor(NetWidget *w) {
    s8 *page = w->unk10;

    /* Gone when its screen is no longer up. */
    if (Widget_ChannelMatches(w) != 0) {
        release_overlay_callback_record(w);
        return;
    }
    switch (w->step) {
    case 0:
        /* Step 0: the blinking picture gets its own image area (mark 0x400), solid green and its fade speed; runs
           on into step 1. */
        w->step++;
        if ((u8)w->unk38 != 0) {
            w->flags |= 0x400;
            w->colour = 0xFF00FF00;
            w->fadeSpeed = 1;
        }
    case 1:
        /* Step 1: show it; runs on into step 2. */
        w->step++;
        w->drawn = 1;
    case 2:
        /* Step 2, every frame: move beside the chosen answer; the blinking one shows the 64-by-64-dot part of its image
           from the top left, and fades by its speed (64 steps a cycle, about 2 seconds at one step a frame). */
        w->x = D_005DE070[w->index][page[0]];
        w->y = D_005DE090[w->index][page[0]];
        if ((u8)w->unk38 != 0) {
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
        }
        if (f2_D_0062E230[0] != 0) {
            release_overlay_callback_record(w);
        }
        break;
    }
}

/* Starts the clock widget (clock_widget_cb) in a free widget record. The plaza list and the plaza menu start it as
   they open (PlazaList_Build, PlazaMenu_Build).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void spawn_clock_widget(void) {
    NetWidget *widget;

    widget = (NetWidget *)allocate_first_free_overlay_callback();
    if (widget != NULL) {
        widget->inUse = 1;
        widget->task = clock_widget_cb;
    }
}

/* Widget callback that draws the clock at the bottom left of the screen (48 across, 404 down, 16 dots high) as
   hours:minutes:seconds, two digits each, from a frame count the lobby keeps (the friend list stamps entries with it
   too). Runs every frame while the clock is up.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void clock_widget_cb(void) {
    s32 h, m, s;
    char text[128];

    frames_to_clock_time(D_0062E210[0], (u32 *)&h, (u32 *)&m, (u32 *)&s);
    ui_draw_set_size(0x10);
    ui_draw_set_color(0);
    sprintf(text, (char *)f2_D_005F1370, h, m, s);
    draw_lobby_text(0x30, 0x194, 2, text);
}

/* Sets a list widget up for its kind of list (w->page): how many rows it has and how many show at once, from two
   tables, with the view at the top. Despite its name, lineHeight is the scrolling speed: 6 hundredths of a row a
   frame, as PagedList_Scroll uses the same notes. The lobby's menu screens call it as they open
   (FrontMenu_FirstStep) and when the cursor moves to another list (FrontMenu_MoveCursor).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ListWidget_Setup(s32 unused, ListScroll *w) {
    w->top = 0;
    w->lineHeight = 6;
    /* Code note: the two tables are declared as single numbers so the build reaches them the way the original does. */
    w->rows = *(&D_24AA30 + w->page);
    w->shown = *(&D_24AA2C + w->page);
    w->last = (w->rows - (s8)w->shown) - 1;
    w->offset = 0;
}

/* Makes a screen's widgets from the screens' widget lists (one list per screen kind), then its heading (heading
   kind + 22) and the dark backing. A widget's place is a number into the place table; a number with its top mark
   (128) added is instead kept in the widget itself (its own note, for it to use). The lobby's menu screens call it
   as they open (FrontMenu_FirstStep) and when the cursor moves to another list (FrontMenu_MoveCursor).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Screen_BuildWidgets(void *unused, s32 kind) {
    WidgetDef *entry;
    NetWidget *w;
    s32 place;

    /* Clear the old screen's widgets. */
    clear_overlay_callback_pool();
    /* One widget per entry, up to the end mark (a kind below 0); stop when the pool is full. */
    for (entry = D_005E8B98[kind]; entry->kind >= 0; entry++) {
        w = alloc_menu_widget_obj(entry);
        if (w == 0) {
            return;
        }
        w->channel = kind;
        place = entry->pos;
        if ((place & 0x80) == 0) {
            w->x = D_005E8BA8[place].x;
            w->y = D_005E8BA8[entry->pos].y;
        } else {
            w->unk38 = place & 0x7F;
        }
    }
    spawn_room_header_widget(kind + 0x16);
    enable_special_black_overlay_pass();
}

/* Draws the "NO RECORD" line 24 dots above the widget, 24 dots high. The ranking list's line (func_005B8390) calls it
   for a row with no record; it does not use the row, its slot or the view. Despite its name, it draws no title.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Widget_DrawTitle(void *row, NetWidget *w, s32 slot, s8 view) {
    ui_draw_set_color(0);
    ui_draw_set_size(0x18);
    draw_lobby_text(w->x, (s16)(w->y - 0x18), 0, f2_D_005F94A8);
}

/* Moves the widget's drawing 26 dots up from its place. The lobby's widget tables give it as a widget's task.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Widget_SetOffset(NetWidget *widget) {
    widget->unk30 = 0;
    widget->unk34 = -0x1A;
}

/* Widget callback that draws a list of text items (draw_text_items: each item is a text with its size, colour and
   place) chosen by the widget's number. The lobby's widget tables give it as a widget's task; it runs every frame
   while the widget is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Widget_DrawDisplayList(NetWidget *w) {
    draw_text_items(D_005DC3AC[w->index]);
}

/* Starts a widget that draws the mail screens' texts for target (func_005CDE80 draws them: the received list, the
   mail being read or written, its targets). channel is kept as the widget's number, which picks which texts. The
   mail screens call it as they build their lists.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void ui_alloc_render_record(s32 target, s8 channel) {
    NetWidget *widget;

    widget = (NetWidget *)allocate_first_free_overlay_callback();
    if (widget != NULL) {
        widget->inUse = 1;
        widget->drawn = 0;
        widget->index = channel;
        widget->task = func_005CDE80;
        widget->unk10 = (void *)target;
    }
}

/* Resets a widget's look: no fade, its own colour solid white (every colour at full, written -1), and the mark that
   it is drawn in its own colour (0x80) on; unk9 is cleared. The room slots' widgets (RoomSlots_DrawCount,
   RoomSlots_DrawSlot) call it.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void ui_task_anim_reset(NetWidget *widget) {
    widget->fadeSpeed = 0;
    widget->colour = -1;
    widget->flags |= 0x80;
    widget->unk9 = 0;
}

/* Makes the two cursor widgets of a yes/no box (draw_yes_no_cursor): the plain picture and the blinking one, both 26
   dots up from their place. Owner 2 uses the other pair of pictures (127 and 128 instead of 123 and 124). The game's
   yes/no boxes call it as they open (create_modal_with_choice_cursor, create_modal_with_payload,
   spawn_message_widget_with_data). It first clears the box's answer mark.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void create_two_modal_choice_cursor_callbacks(s32 owner, s32 kind, s32 obj) {
    NetWidget *w;
    u32 ownerSide; /* Code note: its own local, to rebuild the original's instructions. */
    u8 k;

    D_0062E66F[0] = 0;
    /* The first picture. */
    w = (NetWidget *)allocate_first_free_overlay_callback();
    if (w != NULL) {
        w->inUse = 1;
        w->unk30 = 0;
        w->unk34 = -0x1A;
        ownerSide = (s8)owner;
        if ((s8)owner == 2) {
            w->pic = 0x7F;
        } else {
            w->pic = 0x7B;
        }
        k = kind;
        w->channel = kind;
        w->index = owner;
        w->unk10 = (void *)obj;
        w->task = draw_yes_no_cursor;
        /* The second, blinking picture. */
        w = (NetWidget *)allocate_first_free_overlay_callback();
        if (w != NULL) {
            w->inUse = 1;
            w->unk30 = 0;
            w->unk34 = -0x1A;
            if (ownerSide == 2) {
                w->pic = 0x80;
            } else {
                w->pic = 0x7C;
            }
            w->channel = k;
            w->index = owner;
            w->unk38 = 1;
            w->unk10 = (void *)obj;
            w->task = draw_yes_no_cursor;
        }
    }
}

/* Makes a message box widget with its yes/no cursor; func_005511B0 runs it every frame (it draws the box's text and
   ends when the box is closed). Boxes 134 and 136 (0x86, 0x88) use the box picture 142 and cursor set 1, box 175
   (0xAF) cursor set 2; the others box picture 141 and set 0. The friend page's "delete?" question
   (FriendPage_StepDelete) calls it.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void spawn_message_widget_with_data(s32 id, s32 arg, void *data) {
    NetWidget *w;
    u8 k;

    /* Clear the answer and close marks and note that a box is open. */
    D_0062E66F[0] = 0;
    gModalCloseId[0] = -1;
    D_0062E66E[0] = 1;
    w = (NetWidget *)allocate_first_free_overlay_callback();
    if (w != NULL) {
        w->inUse = 1;
        w->unk30 = 0;
        w->unk34 = -0x1A;
        w->channel = id;
        w->task = func_005511B0;
        k = (s8)id;
        if (k == 0x86 || k == 0x88) {
            w->pic = 0x8E;
        } else {
            w->pic = 0x8D;
        }
        w->unk10 = data;
        if (k == 0x86 || k == 0x88) {
            create_two_modal_choice_cursor_callbacks(1, id, arg);
        } else if (k == 0xAF) {
            create_two_modal_choice_cursor_callbacks(2, id, arg);
        } else {
            create_two_modal_choice_cursor_callbacks(0, id, arg);
        }
    }
}

/* Splits a time in frames, at 30 a second, into hours (99 at most), minutes and seconds: 108,000 frames an hour, 1,800
   a minute. From 10,799,970 frames on (99 hours, 59 minutes and 59 seconds, 30 frames short of 100 hours) it answers
   99:59:59. The clock widget uses it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void frames_to_clock_time(u32 frames, u32 *hours, u32 *minutes, u32 *seconds) {
    u32 h;
    u32 m;
    u32 s;

    /* 99:59:59 or more: the clock stops at its top. */
    if (frames >= 0xA4CB62) {
        m = 0x3B;
        h = 0x63;
        s = m;
    } else {
        m = frames;
        h = frames / 108000;
        m -= h * 108000;
        if (h > 99) {
            h = 99;
        }
        m /= 1800;
        s = frames / 30 % 60;
    }
    *hours = h;
    *minutes = m;
    *seconds = s;
}
