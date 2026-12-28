/* FILE 2 ONLY | online > lobby > friends and mail > player_list_f2.c */
/* NETWK.BIN, File 2: the player list, up to 100 players met online (not the 50-row friend list), which the player can
   flag. PlayerList_MarkSeen records each player met (the chat calls it for each message); the player list screen copies
   the list for showing, lets the player flag entries and writes the flags back when it closes (PlayerList_Leave). The
   file also holds the opening of the friends page (FriendPage_Open, FriendPage_BuildRows, FriendRows_Build). A widget
   is one thing on a lobby screen with its own small task, run each frame in steps. Places are in pixels.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "capcom/lbnet_proto.h"
#include "netwk_f2_screens.h"
#include "netwk_f2_mail.h"
#include "keyboard_functions.h"
#include "engine_maths_decls.h"
#include "online_lobby_decls.h"
#include "gamedecl.h"
#include "cri/stdio_2.h"
#include "player_list_f2_decls.h"

/* one player of the player list (D_005FE6C0) and of the shown copy (gPlayerListShown) */
typedef struct {
#if defined(NETFRONT_REGIONAL)
    char name[0x14];                /* the US and PAL discs: the name, then the 16-byte player id */
    char id[0x14];
#define SEEN_ID(p) ((p)->id)
#else
    char name[0x20];                /* the player id (8 bytes), then the name at 0xC */
#define SEEN_ID(p) ((p)->name)
#endif
    u32 key;                        /* 0x20: D_0062E210 when the player was last seen */
    u32 flag;                       /* 0x24: bit 0 set by the player, bit 7 that it changed */
} F2SeenPlayer; /* 0x28 */

typedef struct {
    u8 state;                       /* 0x0 */
    u8 unk1[7];
    s16 shown;                      /* 0x8: entries copied */
    s16 count;                      /* 0xA */
    s16 sel;                        /* 0xC: the cursor's line */
    s16 top;                        /* 0xE: the first line shown */
} F2PlayerView;

extern F2SeenPlayer gPlayerListShown[100], D_005FE6C0[100];

int strncmp(const char *, const char *, unsigned int);
void Menu_MoveListCursor(s16 *, s16 *, u8, s32, s32);
void PlayerList_Build(F2PlayerView *);
void PlayerList_AddShown(F2PlayerView *d, F2SeenPlayer *e);

s32 count_nonempty_names(u8 *, s32);
void FriendRows_Build(u8 *owner, s32 kind);

/* Closes the player list screen: back to the plaza's first screen, and every flag the player changed goes back into the
   player list (D_005FE6C0, the up to 100 players met), matched by the player's ID (8 letters). A player's flag is the
   mark the player sets on this screen to hide that player's chat lines: ChatLog_AddMessage leaves out a line from a
   flagged player. Name: worked out from what it does.
   Runs when the player closes the player list.
   Games: File 2 only.
   Versions: Japanese. */
void PlayerList_Leave(NetF2Work *w) {
    s32 i;
    s32 j;
    F2SeenPlayer *f;
    F2SeenPlayer *e;
#if defined(NETFRONT_REGIONAL)
    char *id;
#endif
    u32 *flag;

    w->unk1 = 0;
    w->step = 0;
    w->step2 = 0;
    w->step3 = 0;
    w->step4 = 0;
    /* Each shown player whose flag changed (the "changed" mark, 0x80, added to the flag value): copy the flag (without
       that mark) to the same player in the list. */
    for (i = 0; i < 100; i++) {
        e = &gPlayerListShown[i];
        if (*(flag = &e->flag) & 0x80) {
#if defined(NETFRONT_REGIONAL)
            id = e->id;
#endif
            f = D_005FE6C0;
            for (j = 0; j < 100; j++, f++) {
                if (strncmp(SEEN_ID(f), F2_WEST(e->name, id), 8) == 0) {
                    f->flag = *flag & 0x7F;
                }
            }
        }
    }
}

/* Opens the player list screen: makes the shown copy of the list (from D_005FE6C0, the players met), flagged players
   (those whose chat the player hides) first and then the others seen, and builds the page. Runs once when the screen
   opens. Each new entry moves at most one place up (see
   PlayerList_AddShown), so an unflagged player can end up above a flagged one. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlayerList_BuildShown(F2PlayerView *d) {
    s32 i;

    d->count = 0;
    memset(gPlayerListShown, 0, sizeof(gPlayerListShown));
    d->shown = 0;
    for (i = 0; i < 100; i++) {
        if (D_005FE6C0[i].flag != 0) {
            PlayerList_AddShown(d, &D_005FE6C0[i]);
        }
    }
    for (i = 0; i < 100; i++) {
        if (D_005FE6C0[i].flag == 0 && D_005FE6C0[i].key != 0) {
            PlayerList_AddShown(d, &D_005FE6C0[i]);
        }
    }
    d->state++;
    PlayerList_Build(d);
}

/* The player list screen, each frame (PlayerList_UiDispatch): up and down move the cursor (7 lines shown), left or
   right flags or unflags the chosen player (a flagged player's chat lines are hidden), and cancel leaves. Out: 1 when
   the player leaves, else 0. D_00695434 is the shown copy (gPlayerListShown) seen through its flag field. Name: worked
   out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 PlayerList_Step(F2PlayerView *d) {
    s32 n;

    Menu_MoveListCursor(&d->top, &d->sel, d->count, 7, 2);
    /* Left or right (buttons 0x40004 and 0x80008: CTRL_LEFT 0x4 and CTRL_RIGHT 0x8, each with a second bit): turn the
       chosen player's flag over and mark it changed (0x80). */
    if (input_pressed(0x40004) != 0 || input_pressed(0x80008) != 0) {
        n = d->sel + d->top;
        if (gPlayerListShown[n].name[0] != 0) {
            D_00695434[n].flag ^= 1;
            /* Code note: the second update writes the row's sum out again instead of using n, as the original does;
               either other way rebuilds different code. */
            D_00695434[d->sel + d->top].flag |= 0x80;
            request_bank12_sound_by_event(0);
        }
    }
    /* Cancel: leave. */
    if (input_pressed(PAD_BACK) != 0) {
        request_bank12_sound_by_event(2);
        return 1;
    }
    return 0;
}

/* Adds a player to the end of the shown list, then moves it above the player before it when that one was seen later
   (each entry's key is the frame count when it was last seen, PlayerList_MarkSeen).
   Called while the player list is built.
   Name: worked out from what it does.

   @bug: the loop never moves its pointers on, so e goes up by one place at most and the list is not fully sorted.

   Games: File 2 only.
   Versions: Japanese. */
void PlayerList_AddShown(F2PlayerView *d, F2SeenPlayer *e) {
    F2SeenPlayer tmp;
    s32 i;
    s32 n;
    u32 *kp;
    F2SeenPlayer *prev;
    F2SeenPlayer *cur;

    if (d->count < 100) {
        memcpy(&gPlayerListShown[d->count], e, sizeof(F2SeenPlayer));
        d->count++;
        d->shown++;
        i = d->shown - 2;
        if (i >= 0) {
            n = d->shown - 1;
            cur = &gPlayerListShown[n];
            prev = &gPlayerListShown[n - 1];
            /* Code note: the key of the entry before cur is read 8 bytes back from cur, as the original does it. */
            kp = (u32 *)((u8 *)cur - 8);
            /* Swap with the entry above while that one was seen later. */
            do {
                if (!(e->key < *kp)) {
                    break;
                }
                memcpy(&tmp, prev, sizeof(F2SeenPlayer));
                memcpy(prev, e, sizeof(F2SeenPlayer));
                memcpy(cur, &tmp, sizeof(F2SeenPlayer));
            } while (--i >= 0);
        }
    }
}

/* A widget task of the player list page, used for two widgets at the cursor line's height (shown only when the list has
   players): channel 0 also draws the page's captions; channel 1 is a glowing bar whose picture scrolls. Runs every
   frame while the page is up. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlayerList_DrawCaptions(NetWidget *w) {
    F2PlayerView *d = w->unk10;

    switch (w->step) {
    case 0:
        /* Step 0: shown only with players listed; the bar (channel 1) gets its colour and scroll speed. Runs on into
           step 1. */
        w->step++;
        if (d->shown != 0) {
            w->drawn = 1;
        } else {
            w->drawn = 0;
        }
        if (w->channel != 0) {
            w->flags |= 0x400;
            w->colour = 0xFF804000;
            w->fadeSpeed = 1;
        }
    case 1:
        /* Step 1: follow the cursor's line (x 40). */
        w->x = 0x28;
        w->y = D_005E8138[d->sel];
        /* Channel 0: draw the captions, line by line to the list's last. */
        if (w->channel == 0) {
            NetListLine *l = D_005DC724[0];

            ui_draw_set_size(l->size);
            ui_draw_set_color((s8)l->unk2);
            for (;;) {
                ui_draw_set_size(l->size);
                ui_draw_set_color((s8)l->unk2);
                draw_lobby_text(l->x, l->y, l->align, l->text);
                if ((s8)l->unk0 != 0) {
                    break;
                }
                l++;
            }
        } else {
            /* Channel 1: scroll the bar's picture by its speed (0 to 63). */
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
        }
        break;
    }
}

/* A widget task of a row on the player list page: shows the row's mark from the first frame on. Name: worked out from
   what it does.
   Runs every frame for each row of the player list.
   Games: File 2 only.
   Versions: Japanese. */
void PlayerList_ShowRowMark(NetWidget *w) {
    s8 k = w->step;

    switch (k) {
    case 0:
        w->step = k + 1;
    case 1:
        w->drawn = 1;
        break;
    case 2:
        break;
    }
}

void PlayerList_DrawLine(NetWidget *);

/* Builds the player list page's widgets: its frame and title, a mark and a line for each of up to 7 players, the two
   widgets at the cursor line's height, the menu (when players are listed) and the room header. Runs when the page
   opens. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlayerList_Build(F2PlayerView *d) {
    NetWidget *w;
    s32 i;
    s32 n;

    clear_overlay_callback_pool();
    if ((w = (NetWidget *)allocate_first_free_overlay_callback()) != NULL) {
        w->inUse = 1;
        w->drawn = 1;
        w->pic = 0x13A;
        w->unk30 = 1;
        w->channel = 0;
        if ((w = (NetWidget *)allocate_first_free_overlay_callback()) != NULL) {
            w->inUse = 1;
            w->drawn = 1;
            w->pic = 0x13B;
            w->unk34 = -0x1A;
            n = d->shown;
            if (n > 7) {
                n = 7;
            }
            /* Each of the up to 7 lines: its mark at x 40 and the line's text widget. */
            for (i = 0; i < n; i++) {
                if ((w = (NetWidget *)allocate_first_free_overlay_callback()) == NULL) {
                    return;
                }
                w->inUse = 1;
                w->drawn = 1;
                w->pic = 0x6C;
                w->unk30 = 1;
                w->x = 0x28;
                w->y = D_005E8118[i];
                w->task = PlayerList_ShowRowMark;
                w->index = i;
                w->unk10 = d;
                if ((w = (NetWidget *)allocate_first_free_overlay_callback()) == NULL) {
                    return;
                }
                w->inUse = 1;
                w->unk30 = 1;
                w->task = PlayerList_DrawLine;
                w->index = i;
                w->unk10 = d;
            }
            /* The two widgets at the cursor's line, the menu and the header. */
            if ((w = (NetWidget *)allocate_first_free_overlay_callback()) != NULL) {
                w->inUse = 1;
                w->drawn = 0;
                w->pic = 0x6D;
                w->unk30 = 1;
                w->channel = 0;
                w->task = PlayerList_DrawCaptions;
                w->unk10 = d;
                if ((w = (NetWidget *)allocate_first_free_overlay_callback()) != NULL) {
                    w->inUse = 1;
                    w->drawn = 0;
                    w->pic = 0x6E;
                    w->unk30 = 1;
                    w->channel = 1;
                    w->task = PlayerList_DrawCaptions;
                    w->unk10 = d;
                    if (d->shown != 0) {
                        spawn_menu_widgets_from_table(0x22, 0, (s8 *)d, 2);
                    }
                    spawn_room_header_widget(0x24);
                    enable_special_black_overlay_pass();
                }
            }
        }
    }
}

/* A widget task: a mark beside the list's chosen line that glows in and out (a sine, 0x400 a frame, wrapped at
   0x8000, half of the full turn 0x10000: 32 frames, about a second, from clear to full and back). When the widget's
   unk9 is set the glow jumps to full (0x4000, where the sine is 1). The lobby's table of widget tasks names it.
   Name: worked out from what it does.
   Runs every frame while the player list is up.
   Games: File 2 only.
   Versions: Japanese. */
void PlayerList_DrawCursorMark(NetWidget *w) {
    F2PlayerView *d = w->unk10;
    f32 a;

    switch (w->step) {
    case 0:
        /* Step 0: set it up. Runs on into step 1. */
        w->step++;
        w->unk8 = 0x14;
        w->unk9 = 0;
        *(s8 *)&w->unkA = -1;
        w->fadeSpeed = 0;
        w->flags |= 0x80;
    case 1:
        /* Step 1: follow the cursor and glow; when asked (unk9), start again from full. */
        w->y = D_005E8128[d->sel];
        w->fadeSpeed = (u16)w->fadeSpeed + 0x400;
        w->fadeSpeed = (u16)w->fadeSpeed & 0x7FFF;
        if (w->unk9 != 0) {
            w->fadeSpeed = 0x4000;
            w->unk9 = 0;
        }
        a = 255.0f * flSin(kTwoPi * (f32)(s32)(u16)w->fadeSpeed / 65536.0f);
        w->colour &= 0xFFFFFF;
        w->colour |= (u32)a << 24;
        break;
    }
}

/* A widget task: draws one line of the shown player list: its number, the player's ID, name and the flag's caption
   (one of the two captions in D_005DC728, by whether the player is flagged; lit on the cursor's line). Runs every
   frame while the page is up. Name: worked out from what it does.

   @bug: with nothing shown, the line's x position takes an unset value.

   Games: File 2 only.
   Versions: Japanese. */
void PlayerList_DrawLine(NetWidget *w) {
    char buf[64];
    F2PlayerView *d;
    s16 x;
    s16 n;
    s16 len;

    w->unk30 = 0;
    d = w->unk10;
    n = d->top + w->index;
    w->x = 0x28;
    w->y = D_005E8118[w->index];
    w->drawn = 0;
    /* With players listed: the number at x + 38, the ID at x + 112, the name at x + 216 (16 letters), then the flag
       caption. */
    if (d->shown != 0) {
        NetListLine *l;

        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        sprintf(buf, f2_D_005F8C90, n + 1);
        draw_lobby_text(w->x + F2_WEST(0x26, 0x21), w->y + 7, 0, buf);
#if defined(NETFRONT_REGIONAL)
        /* the US and PAL discs show one text only */
        ui_draw_set_color(0x10);
        memset(buf, 0, 0x40);
        memcpy(buf, gPlayerListShown[n].id, 0x10);
        draw_lobby_text(w->x + 0x70, w->y + 7, 0, buf);
#else
        ui_draw_set_size(0x12);
        ui_draw_set_color(0x10);
        memset(buf, 0, 0x40);
        memcpy(buf, gPlayerListShown[n].name, 8);
        draw_lobby_text(w->x + 0x70, w->y + 7, 0, buf);
        ui_draw_set_color(0x11);
        memset(buf, 0, 0x40);
        memcpy(buf, gPlayerListShown[n].name + 0xC, 0x10);
        draw_lobby_text(w->x + 0xD8, w->y + 7, 0, buf);
#endif
        len = (s16)strlen(buf); /* Code note: the length gets its own named value, as in the original. */
        x = w->x + 0xDE + len * 9;
        if (d->sel == w->index) {
            ui_draw_set_color(0xF);
        } else {
            ui_draw_set_color(0);
        }
        l = D_005DC728[0]; /* Code note: the flag is added in a second step, as in the original. */
        l = l + (D_00695434[n].flag & 1);
        ui_draw_set_size(l->size);
        draw_lobby_text(l->x, w->y + 7, l->align, l->text);
    }
    /* Leave the widget's place just after the name (9 pixels a letter), 8 pixels down. */
    w->x = x;
    w->y += 8;
}

/* Writes a player's ID (8 letters) and name (16 letters) into a player list entry, clearing it first. Name: worked out
   from what it does.
   Called when a player is noted as seen.
   Games: File 2 only.
   Versions: Japanese. */
static inline void SeenName(F2SeenPlayer *e, char *id, char *name) {
#if defined(NETFRONT_REGIONAL)
    memset(e->name, 0, 0x14);
    memset(e->id, 0, 0x14);
    memcpy(e->name, id, 0x10);
    memcpy(e->id, name, 0x10);
#else
    memset(e->name, 0, 0xC);
    memset(e->name + 0xC, 0, 0x14);
    memcpy(e->name, id, 8);
    memcpy(e->name + 0xC, name, 0x10);
#endif
}

#pragma push
#pragma optimization_level 4
/* Records that a player was seen now (D_0062E210, the lobby's frame count, which the list orders by). Runs when a
   chat message comes in (ChatLog_AddMessage). A
   player already listed gets the new count; the answer says whether that player is flagged. A new player takes a free
   entry, or else replaces the unflagged player with the highest count (the one seen last). The player's own ID, or a
   call with skip set, changes nothing. Out: 1 when the player is listed and flagged, else 0. Name: worked out from what
   it does.

   Code note, match: the original was built at optimization level 4 for this function (the #pragma line);
   ours is too, so it rebuilds byte for byte.

   Games: File 2 only.
   Versions: Japanese. */
s32 PlayerList_MarkSeen(char *id, char *name, s32 skip) {
    s32 i;
    s32 pick;
    u32 latest;
    F2SeenPlayer *e;

    if (strncmp(D_0062FC0C, F2_WEST(id, name), 8) == 0) {
        return 0;
    }
    if (skip != 0) {
        return 0;
    }
    /* Already listed: note the time seen. */
    for (i = 0, e = D_005FE6C0; i < 100; i++, e++) {
        if (strncmp(SEEN_ID(e), F2_WEST(id, name), 8) == 0) {
            e->key = D_0062E210[0];
            return e->flag != 0;
        }
    }
    /* New: a free entry, else the unflagged entry seen last. */
    for (latest = 0, pick = 0, i = 0; i < 100; i++) {
        e = &D_005FE6C0[i];
        if (e->key == 0) {
            SeenName(&D_005FE6C0[i], id, name);
            D_005FE6C0[i].key = D_0062E210[0];
            D_005FE6C0[i].flag = 0;
            return 0;
        }
        if (e->flag == 0 && latest < e->key) {
            latest = e->key;
            pick = i + 1;
        }
    }
    if (pick != 0) {
        e = &D_005FE6C0[pick - 1];
        SeenName(&D_005FE6C0[pick - 1], id, name);
        D_005FE6C0[pick - 1].key = D_0062E210[0];
        D_005FE6C0[pick - 1].flag = 0;
    }
    return 0;
}
#pragma pop

/* Opens the player list screen (the plaza's second screen 10) at its first step, with its state cleared (0x18 bytes).
   Runs when the player picks the player list on the plaza or room list menu.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlayerList_Reset(NetF2Work *work) {
    work->unk1 = 0xA;
    memset(D_005FE640, 0, 0x18);
}

/* Runs one frame of the player list screen: step 0 builds it, step 1 runs it. Out: 1 when the player leaves, else 0.
   Runs every frame while the screen is up (from the room and the front end's second screen).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
s32 PlayerList_UiDispatch(void) {
    u8 *step = D_005FE640;

    switch (D_005FE640[0]) {
    case 0:
        PlayerList_BuildShown((F2PlayerView *)step);
        break;
    case 1:
        return PlayerList_Step((F2PlayerView *)step);
    }
    return 0;
}

/* Opens the friends page (the plaza's second screen 9) at its first step. Name: worked out from what it does.
   Runs when the player picks the friends page on the plaza menu.
   Games: File 2 only.
   Versions: Japanese. */
void FriendPage_Open(NetF2Work *work) {
    work->unk1 = 9;
    work->step = 0;
    work->step2 = 0;
    work->step3 = 0;
    work->step4 = 0;
}

/* Builds the friend list page: counts the friends saved (of 50), clears the screen's widgets, makes the rows
   (FriendRows_Build) and the menu with one entry per friend, and puts the friend check back to its first step
   (FriendCheck_Reset). Moves on to the friend picker; answers -1 (the page stays open). Name: worked out from what it
   does.
   Runs when the friends page opens (FriendPage_Run's first part).
   Games: File 2 only.
   Versions: Japanese. */
s32 FriendPage_BuildRows(NetF2Work *w, NetF2Dialog *d) {
    d->state++;
    d->step = 0;
    d->count = count_nonempty_names(tmp_friend_data, 0x32);
    clear_overlay_callback_pool();
    FriendRows_Build((u8 *)d, 0);
    spawn_menu_widgets_from_table(0x23, 0, d, d->count);
    FriendCheck_Reset();
    return -1;
}

/* Builds the widgets of a friend list or a list of message recipients, under header 0 or 1 (kind). Name: worked out
   from what it does.
   Called when the friends page opens and when a mail's recipients are picked from the friend list.
   Games: File 2 only.
   Versions: Japanese. */
void FriendRows_Build(u8 *owner, s32 kind) {
    WidgetDef *d;
    NetWidget *o;

    for (d = D_0024AB00[kind]; d->kind >= 0; d++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == 0) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = d->kind;
        o->task = d->fn;
        o->index = d->chan;
        o->unk10 = owner;
        o->x = D_005EBAC0[d->pos].x;
        o->y = D_005EBAC0[d->pos].y;
    }
    switch (kind) {
    case 0:
        spawn_room_header_widget(0x23);
        break;
    case 1:
        spawn_room_header_widget(9);
        break;
    }
    enable_special_black_overlay_pass();
}

/* How far down the screen each of the list's seven lines is: for a row's mark and texts, for the glow behind the chosen
   row, and for the cursor's captions. */
s16 D_005E8118[7] = { 120, 152, 184, 216, 248, 280, 312 };
s16 D_005E8128[7] = { 124, 156, 188, 220, 252, 284, 316 };
s16 D_005E8138[7] = { 120, 152, 184, 216, 248, 280, 312 };
