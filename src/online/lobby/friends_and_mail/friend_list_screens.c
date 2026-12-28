/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > friends and mail > friend_list_screens.c */
/* NETWK.BIN: the friend list screens: their widgets and cursor, and the helpers that search and count the saved
   names. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "engine_maths_decls.h"
#include "online_lobby_friends_and_mail_decls.h"

/* The task (the code a widget runs every frame) of a mail list row's mark. w[3] is the row. While the list has that
   row (the row is below the list's count, D_0062EBB0) the mark is shown, as picture 0x7A (File 2 0x82) when that
   mail's first byte is 0 and picture 0x7B (0x83) when it is not; the mail rows (D_0062EBB4) are 0x9D bytes each. The
   fan label calls it the unread mark; which picture is which state is not yet checked on screen. Step 2 frees the
   widget. The mail list's table of widget tasks (lobby_ptr_tables_f2.c) names it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void update_unread_marker(s8 *w) {
    switch (w[4]) {
    case 0:
        /* First frame: go on to step 1 at once. */
        w[4]++;
        /* fallthrough */
    case 1:
        if (D_0062EBB0[0] > w[3]) {
            w[1] = 1;
            if (D_0062EBB4[w[3] * F2_WEST(0x9D, 0xA5)] == 0) {
                *(s16 *)(w + 0x22) = BY_GAME(0x7A, 0x82);
            } else {
                *(s16 *)(w + 0x22) = BY_GAME(0x7B, 0x83);
            }
        } else {
            w[1] = 0;
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

s32 find_empty_name_slot(ObSlot30 *, u8);

/* Puts a player in a friend list of 50 rows. name is the player's ID (8 letters, kept in the row's name field) and
   comment their display name (kept in the row's comment field, 16 letters): the callers pass the ID and the name.
   Answers 0 if the ID was already there (only its display name is written again), 1 if a free row was taken (its
   count, unk18, starts at 0), -1 if the list is full.
   Called when the player adds a friend (the member page, a mail's sender, the friends found by a search).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 FriendList_PutName(NetFriendRow *list, char *name, char *comment) {
    s32 i;
    s32 isNew;

    if ((i = find_first_name_row((NetListName *)list, 0x32, name)) != -1) {
        isNew = 0;
    } else if ((i = find_empty_name_slot((ObSlot30 *)list, 0x32)) != -1) {
        isNew = 1;
        strcpy(list[i].name, name);
        list[i].unk18 = 0;
    } else {
        return -1;
    }
    strncpy(list[i].comment, comment, 0x10);
    return isNew;
}

/* Adds one to the count kept with the friend whose ID is name (the row's unk18; what it counts is not yet worked out,
   and -1 there stops it counting); returns 1 if the friend is in the list, else -1.
   Called when the player adds friends from the member page opened in a room (the room's member screen, front end
   screen 0xE; File 2 0xC), and when found friends are merged in (FriendList_MergeFound).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 FriendList_CountName(NetFriendRow *list, char *name) {
    s32 i = find_first_name_row((NetListName *)list, 0x32, name);

    if (i != -1) {
        if (list[i].unk18 != -1) {
            list[i].unk18++;
        }
        return 1;
    }
    return -1;
}

/* Returns 0 when the player ID name is already on the member page's list (D_006A7330: the up to 50 players who have
   a line in the chat window) or is the player's own (D_0062FC0C), otherwise 1. Called for each chat line when that
   list is filled (MemberList_FillFromChat), so each player is listed once.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 FriendList_IsNewName(char *name) {
    s32 i;

    for (i = 0; i < 50; i++) {
        if (strncmp((char *)&D_006A7330[i] + F2_WEST(0, 0x10), name, F2_WEST(8, 0x10)) == 0) {
            return 0;
        }
        if (strcmp(D_0062FC0C, name) == 0) {
            return 0;
        }
    }
    return 1;
}

/* Counts the rows in use from the start of a list; it stops at the first unused row.
   Called when a friend or member list is built or drawn.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 count_nonempty_names(ObSlot30 *p, u8 n) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < n; i++) {
        if (p[i].used == 0) {
            break;
        }
        count++;
    }
    return count;
}

/* Returns the first row whose name matches the first 8 characters of the given name, or -1.
   Called whenever the game looks a name up in the friend list.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 find_first_name_row(NetListName *list, u8 count, char *name) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (list[i].name[NET_KEY_OFS] != 0 && strncmp((char *)list[i].name + NET_KEY_OFS, name, NET_KEY_LEN) == 0) {
            return i;
        }
    }
    return -1;
}

/* Returns the first unused row of the list, or -1 when every row is in use.
   Called when a name is added to a list.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 find_empty_name_slot(ObSlot30 *p, u8 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        if (p[i].used == 0) {
            return i;
        }
    }
    return -1;
}

/* Looks through the member page's list (D_006A7330, 50 rows) at each player's state (unk18: 0 not a friend, 1
   marked by the player to add, 2 a friend under the same name, 3 a friend under another name). Returns 1 when any is
   marked to add, else 2 when any is a friend under another name, else 0.
   Called when the player presses cancel on the member page (MemberPage_AddFriends): 1 asks "add them?", 2 adds
   them at once, 0 ends the page.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 classify_pending_names(void) {
    s32 i;
    s32 found;

    for (found = 0, i = 0; i < 50; i++) {
        if (D_006A7330[i].unk18 == 1) {
            return 1;
        }
        if (D_006A7330[i].unk18 == 3) {
            found = 1;
        }
    }
    return found ? 2 : 0;
}

void show_friend_row();
void draw_friend_list_heading();

/* Builds the friend list screen's widgets (things drawn on the screen, each with its own small task run every frame):
   its frame, a row picture and a name line for each friend shown (up to 7; the page's count of players, byte 0x8D5
   of the lobby's work), the two caption widgets and, with players listed, the menu; then the room header and the
   black backdrop. Every widget gets 1 in its unk30 (what reads it is not yet worked out). Runs when the member page
   opens (MemberList_FillFromChat). Name: worked out from what it does.

   How the games differ: the pictures are numbered 4 higher in File 2 (0x6B to 0x6E and 0x64 for File 1's 0x67 to 0x6A
   and 0x60), and the menu's work sits one byte later.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void spawn_friend_list_widgets(NetFrontWork *w) {
    NetWidget *o;
    s32 i;
    s32 n;

    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = BY_GAME(0x67, 0x6B);
    o->unk30 = 1;
    o->channel = 0;
    n = (s8)w->unk8D0[5];
    if (n > 7) {
        n = 7;
    }
    /* Each friend shown: its row picture (x 40, y from the table of row heights D_005E9C30) and its line. */
    for (i = 0; i < n; i++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = BY_GAME(0x68, 0x6C);
        o->unk30 = 1;
        o->x = 0x28;
        o->y = D_005E9C30[i];
        o->task = (void *)show_friend_row;
        o->index = i;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = BY_GAME(0x60, 0x64);
        o->unk30 = 1;
        o->task = (void *)UserList_DrawLine;
        o->index = i;
    }
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 0;
    o->pic = BY_GAME(0x69, 0x6D);
    o->unk30 = 1;
    o->channel = 0;
    /* The captions (channel 0) and the shine over the chosen row (channel 1), both drawn by draw_friend_list_heading.
       */
    o->task = (void *)draw_friend_list_heading;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 0;
    o->pic = BY_GAME(0x6A, 0x6E);
    o->unk30 = 1;
    o->channel = 1;
    o->task = (void *)draw_friend_list_heading;
    if ((s8)w->unk8D0[5] != 0) {
        spawn_menu_widgets_from_table(0xA, 0, (u8 *)&w->unk8D0[BY_GAME(8, 9)], 2);
    }
    spawn_room_header_widget(0xC);
    enable_special_black_overlay_pass();
}


/* Widget task: the member page's pulsing cursor beside the chosen row: hidden when the chosen player is already a
   friend (state, unk18, over 1), shown otherwise; its see-through amount follows a sine wave, a 0x400 step a frame
   of a 0x8000 half turn (so 32 frames, about a second, from clear to full and back). When the widget's unk9 is set
   the pulse jumps to full (0x4000, a quarter turn, where the sine is 1). Runs every frame while the page is up; the
   lobby's tables of widget tasks name it. Name: worked out from what it does.

   How the games differ: File 1 stops after setting up (step 0) and starts pulsing the next frame; File 2 goes straight
   on to step 1.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void animate_friend_cursor(NetWidget *w) {
    s32 n;
    s32 k;
    f32 s;

    switch (w->step) {
    case 0:
        w->step++;
        w->unk8 = 0x14;
        w->unk9 = 0;
        *(s8 *)&w->unkA = -1;
        w->fadeSpeed = 0;
        w->flags |= 0x80;
#ifndef VERSION_F2
        break;
#endif
    case 1:
        /* Step 1: shown or hidden, placed on the chosen row, then the pulse. */
        n = find_empty_name_slot((ObSlot30 *)tmp_friend_data, 0x32);
        k = (s8)D_0062EB07[0] + D_0062EB06[0];
        if ((u32)D_006A7330[k].unk18 > 1) {
            w->drawn = 0;
        } else if (n == -1) {
            w->drawn = 1;
        /* @bug: n is a free row (0 to 49) or -1 for a full list, and -1 was shown above; 50 - n is never 0, so this
           test never hides the cursor. */
        } else if (0x32 - n == 0) {
            w->drawn = 0;
        } else {
            w->drawn = 1;
        }
        /* Code note: the row is read through the lobby's work (gNetFront) as the original does, so the rebuilt code
           matches. */
        w->y = D_005E9C40[((NetListedView *)gNetFront)->choice];
        *(u16 *)&w->fadeSpeed += 0x400;
        *(u16 *)&w->fadeSpeed &= 0x7FFF;
        if (w->unk9 != 0) {
            w->fadeSpeed = 0x4000;
            w->unk9 = 0;
        }
        s = flSin(kTwoPi * (s32)*(u16 *)&w->fadeSpeed / 65536.0f);
        w->colour &= 0xFFFFFF;
        w->colour |= (u32)(255.0f * s) << 24;
        break;
    }
}

/* Widget task: draws the member page's captions (channel 0): the count of players listed (D_0062EB05, byte 0x8D5 of
   the lobby's work) with the page number when there is one (D_0062EB14, byte 0x8E4), the number of friends saved (of
   50), and the fixed lines after them, each line built with a text pattern (D_005FA808, D_005FA818, D_005FA828). Its
   second widget (channel 1) is the shine over the chosen row (D_0062EB06, byte 0x8D6), in the colour 0xFF804000,
   fading in a loop of 64 frames (about 2 seconds). Runs every frame while the page is up. Name: worked out from what
   it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void draw_friend_list_heading(NetWidget *w) {
    char buf[128];
    NetListLine *line;
    s32 page;

    switch (w->step) {
    case 0:
        /* Step 0: shown only when there are names; the shine gets its colour. Then straight on to step 1. */
        w->step++;
        if ((s8)D_0062EB05[0] != 0) {
            w->drawn = 1;
        } else {
            w->drawn = 0;
        }
        if (w->channel != 0) {
            w->flags |= 0x400;
            w->colour = 0xFF804000;
            w->fadeSpeed = 1;
        }
        /* fallthrough */
    case 1:
        w->x = 0x28;
        w->y = D_005E9C50[D_0062EB06[0]];
        if (w->channel == 0) {
            line = D_005DDFD0[0];
            ui_draw_set_size(line[0].size);
            ui_draw_set_color((s8)line[0].unk2);
            if ((page = D_0062EB14[0]) != 0) {
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
                /* the US and PAL discs' page line has two words fewer */
                sprintf(buf, D_005FA808, line[0].text, (s8)D_0062EB05[0], (s16)page, line[3].text);
#else
                sprintf(buf, D_005FA808, line[0].text, (s8)D_0062EB05[0], line[1].text, line[2].text, (s16)page,
                        line[3].text);
#endif
            } else {
                sprintf(buf, D_005FA818, line[0].text, (s8)D_0062EB05[0], line[1].text, D_005DE1D4[0][0]);
            }
            draw_lobby_text(line[0].x, line[0].y, line[0].align, buf);
            ui_draw_set_size(line[4].size);
            ui_draw_set_color((s8)line[4].unk2);
            sprintf(buf, D_005FA828, line[4].text, count_nonempty_names((ObSlot30 *)tmp_friend_data, 0x32),
                    line[5].text);
            draw_lobby_text(line[4].x, line[4].y, line[4].align, buf);
            for (line += 6;; line++) {
                ui_draw_set_size(line->size);
                ui_draw_set_color((s8)line->unk2);
                draw_lobby_text(line->x, line->y, line->align, line->text);
                if ((s8)line->unk0 != 0) {
                    break;
                }
            }
        } else {
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
        }
        break;
    }
}

/* The task (the code a widget runs every frame) of a member page row's picture, set when spawn_friend_list_widgets
   makes the rows. Step 0 goes straight on to step 1; step 1 keeps the picture shown, every frame while the page is
   up; step 2 does nothing.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void show_friend_row(u8 *o) {
    s8 k = o[4];

    switch (k) {
    case 0:
        o[4] = k + 1;
        /* fallthrough */
    case 1:
        o[1] = 1;
        break;
    case 2:
        break;
    }
}

/* Texts this file uses. */
char D_005FA808[] = "%s%4d%s%s%2d%s";
char D_005FA818[] = "%s%4d%s    %s";
char D_005FA828[] = "%s%2d%s";
