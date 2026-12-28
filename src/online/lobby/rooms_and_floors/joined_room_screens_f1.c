/* FILE 1 JP/US ONLY | online > lobby > rooms and floors > joined_room_screens_f1.c */
/* NETWK.BIN, File 1: the screens of a room the player has joined in the online lobby: the room's menu (join the game,
   turn between the member view and the detail view, back), the hand-over screen between the lobby and the start of a
   game, and the room's summary and detail pages. A widget is one thing on a lobby screen (a box, a line of text, a
   mark) with its own small task, run each frame in steps. Pad bits: 0x20 confirm, 0x10 cancel. Sounds (bank 12): 0 the
   cursor moved, 1 confirm, 2 cancel, 5 a refusal.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release (it has no online play). */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "lobby_rooms_and_floors_f1_decls.h"
#include "joined_room_screens_decls.h"
#include "online_game_session_decls.h"

/* The joined room's menu. Runs every frame while the room's page is up (the joined room's screen, front end screen 4).
   Name: worked out from what it does. With four entries (the work's "four entries" mark, unk94E, set): 0 join the
   game, 1 nothing, 2 the next step of the room's screen (back out of the menu), 3 turn between the member and detail
   views. With three: 0 refused, 1 the next step, 2 turn the view. Join first compares a count the room keeps
   (unk452) with the floor's number from a table (by the floor's order); below it, the refusal sound plays and
   nothing happens. Cancel moves the cursor to the "next step" entry (2 of four, 1 of three).
   Choosing clears a mark of the screen (unk962), and join also sets the work's request mark (unk443) and clears
   unk450; what they mark is not named yet.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void RoomListMenu_Run(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    s32 n;

    /* The four-entry menu. */
    if (w->unk94E != 0) {
        cursor_nav_byte(&l->choice, 3, 3);
        if (input_pressed(PAD_OK) != 0) {
            switch (l->choice) {
            case 0:
                /* Join: refused when the room has no free place; else go to step 4. */
                n = cnLbc_CheckInFloorOrder(2) - 1;
                if (w->unk452 < D_0062960A[n].v) {
                    request_bank12_sound_by_event(5);
                    return;
                }
                w->step3 = 4;
                w->unk962 = 0;
                w->unk450 = 0;
                w->unk962 = 0;
                w->unk443 = 1;
                break;
            case 2:
                w->step3++;
                w->unk450 = 0;
                w->unk962 = 0;
                break;
            case 1:
                return;
            case 3:
                /* Turn the view, and keep the shown member's details for the other view. */
                w->step3 = 0;
                w->step4 ^= 1;
                l->unk8D8 = l->choice;
                w->unk962 = 0;
                memcpy((void *)(gScreenWorkMem[0] + BY_GAME(US_F1(0xDD740, 0xDD6C0), 0xC9180)), l->rec[l->cur].info,
                       F1_US(0xD0, 0xD4));
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                break;
            }
            request_bank12_sound_by_event(1);
            w->countdown = 1;
        } else if (input_pressed(PAD_BACK) != 0 && l->choice != 2) {
            /* Cancel: the cursor to the "next step" entry. */
            request_bank12_sound_by_event(2);
            l->choice = 2;
            w->unk962 = 0;
        }
    } else {
        /* The three-entry menu (no join). */
        cursor_nav_byte(&l->choice, 2, 3);
        if (input_pressed(PAD_OK) != 0) {
            switch (l->choice) {
            case 0:
                request_bank12_sound_by_event(5);
                break;
            case 1:
                w->step3++;
                w->unk450 = 0;
                request_bank12_sound_by_event(1);
                w->countdown = 1;
                w->unk962 = 0;
                break;
            case 2:
                w->step3 = 0;
                w->step4 ^= 1;
                l->unk8D8 = l->choice;
                memcpy((void *)(gScreenWorkMem[0] + BY_GAME(US_F1(0xDD740, 0xDD6C0), 0xC9180)), l->rec[l->cur].info,
                       F1_US(0xD0, 0xD4));
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                break;
            }
        } else if (input_pressed(PAD_BACK) != 0 && l->choice != 1) {
            request_bank12_sound_by_event(2);
            l->choice = 1;
            w->unk962 = 0;
        }
    }
}

/* Opens front end screen 4 (the joined room's screen): clears its sub-screen and steps and the member list, resets the
   background, and sets five values of the front end's work: three of the room's values (unk452 and unk454 to 0,
   unk450 to 1) and two marks, both cleared (unk94D, not named yet, and the "four entries" mark unk94E). Runs once when
   the
   player enters a room. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void init_joined_room_frontend_plain(void) {
    D_0062E231[0] = 0;
    gNetFrontStep[0] = 0;
    gNetFront[0] = 4;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    Lb_mix_init_member();
    NetFront_ResetBackground((u8 *)gNetFront);
    D_0062E682[0] = 0;
    D_0062E680[0] = 1;
    D_0062E684[0] = 0;
    D_0062EB7D[0] = 0;
    D_0062EB7E[0] = 0;
}

void dispatch_handoff_phases(u8 *);

/* Runs the hand-over screen each frame: the sub-screen the front end is on (0 its phases, 1 the member page, 2 the user
   search), then sends the match data while its countdown (the work's unk43A) is not 0. FrontEnd_RunFrame runs it
   every frame while File 1's front end screen 14 is up. Does nothing while
   FrontEnd_HandleRequests is busy with the server. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void dispatch_handoff_frontend(u8 *w) {
    if (FrontEnd_HandleRequests(w) == 0) {
        switch (*(s8 *)(w + 1)) {
        case 0:
            dispatch_handoff_phases(w);
            break;
        case 1:
            run_member_page(w);
            break;
        case 2:
            service_member_lookup_modal(w);
            break;
        }
        if (*(s16 *)(w + 0x43A) != 0) {
            Room_SendMatchData((struct NetFrontWork *)w);
        }
    }
}

void Annex_RequestLists();

/* The screen between the online lobby and the start of a game, one frame at a time. Runs every frame while that screen
   is up: after everyone in a room is ready, the players' records are fetched and shown on a page with a small menu,
   then a short message, then the game starts. Name: worked out from what it does.
     Steps (o->step), each its own function, which moves the step on itself:
     0  Room_RequestTiming       ask the server for its timing value and clear the player records
     1  Annex_RequestLists       ask the server for the member list and the player count
     2  Room_FillOwnRecord       find ourselves among the four members; fill in our name and match data
     3  Handoff_RunMemberScreen  the page that shows a member's record, with its menu
     4  func_005B3B30            show the closing message (message 20) for 77 frames (about 2.5 seconds), then leave
                                 the room
   In: o, the lobby front end's work.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void dispatch_handoff_phases(u8 *o) {
    switch (((struct NetFrontWork *)o)->step) {
    case 0:
        Room_RequestTiming(o);
        break;
    case 1:
        Annex_RequestLists(o);
        break;
    case 2:
        Room_FillOwnRecord(o);
        break;
    case 3:
        Handoff_RunMemberScreen(o);
        break;
    case 4:
        func_005B3B30(o);
        break;
    }
}

void Annex_RequestMemberList(void (*)());
void Annex_RequestPlayerCount(void (*)());

/* Asks the server for the room's member list and player count, waits for both answers and moves the hand-over screen
   on. Runs every frame of the hand-over screen's step 1. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Annex_RequestLists(s8 *w) {
    switch (w[0xF]) {
    case 0:
        /* Sub-step 0: start the answer's time limit and send both requests. */
        start_request_timeout();
        Annex_RequestMemberList(handle_room_member_names_answer);
        Annex_RequestPlayerCount(AnnexCount_OnResult);
        w[0xF]++;
        break;
    case 1:
        /* Sub-step 1: wait (or leave when the time runs out). */
        wait_request_or_leave();
        break;
    case 2:
        /* Sub-step 2: both answers came: on to the next step. */
        w[0xE]++;
        w[0xF] = 0;
        break;
    }
}
#ifdef VERSION_F1_US
#define SHOWN_NAME unk288
#else
#define SHOWN_NAME name
#endif

/* Moves the shown member with the page buttons on the room's pages: the previous-page button (0x800) to the member
   before, the next-page button (0x400) to the member after, wrapping round the room's four places. Runs every frame
   while a member's page is up. Out: 1 when the member shown changed or is not the one last
   picked, so the page is drawn again; else 0. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 MemberView_Step(NetListedView *w) {
    s32 moved = 0;
    s8 cur;
    s32 i;

    /* The previous-page button: the member before (with the cursor sound); an empty or changed entry also counts as a
       change. */
    if (input_pressed(0x800) != 0) {
        cur = w->cur;
        i = (u8)RoomSlot_FindNextListed(cur, 0);
        if ((u8)cur != i) {
            w->cur = i;
            moved = 1;
            request_bank12_sound_by_event(0);
        } else if (w->rec[w->cur].SHOWN_NAME[0] == 0) {
            w->cur = RoomSlot_FindNextListed(w->cur, 0);
            moved = 1;
        } else if (strcmp(w->picked.SHOWN_NAME, w->rec[w->cur].SHOWN_NAME) != 0) {
            moved = 1;
        }
    } else if (input_pressed(0x400) != 0) {
        /* The next-page button: the member after. */
        cur = w->cur;
        i = (u8)RoomSlot_FindNextListed(cur, 1);
        if ((u8)cur != i) {
            w->cur = i;
            moved = 1;
            request_bank12_sound_by_event(0);
        } else if (w->rec[w->cur].SHOWN_NAME[0] == 0) {
            w->cur = RoomSlot_FindNextListed(w->cur, 1);
            moved = 1;
        } else if (strcmp(w->picked.SHOWN_NAME, w->rec[w->cur].SHOWN_NAME) != 0) {
            moved = 1;
        }
    }
    /* No member picked yet: take the first listed one. */
    if (w->picked.SHOWN_NAME[0] == 0) {
        w->cur = RoomSlot_FindNextListed(w->cur, 0);
    }
    w->unk448 = w->cur;
    return moved;
}

/* Builds the joined room's page in its member view: the member list's text (on picture 51, the list's frame), the
   menu (four entries when the player can join, else three) with its caption, the chosen member's picture (picture
   53), the room's time left and the chat row marks; func_005AB360 (not named yet) runs after the first widget. Runs
   when the room's page opens or turns to this view. It first sets the work's unk43D to -1 (what it marks is not
   named yet). Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void build_joined_room_summary(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;
    NetWidget *menu;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    /* Remove the last screen's widgets, then add each new one. */
    clear_overlay_callback_pool();
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x33;
    o->unk30 = 1;
    o->channel = 0;
    o->task = (void *)MemberList_DrawTexts;
    func_005AB360();
    /* The menu's frame and caption: picture 81 for four entries, 82 for three. */
    if ((menu = (NetWidget *)allocate_first_free_overlay_callback()) == NULL) {
        return;
    }
    menu->inUse = 1;
    menu->drawn = 1;
    /* The menu's entries; the cursor starts on the second entry of four, or the first of three. */
    if (w->unk94E != 0) {
        menu->pic = 0x51;
        Caption_Spawn(9, 2, &l->choice);
    } else {
        menu->pic = 0x52;
        Caption_Spawn(0xA, 2, &l->choice);
    }
    menu->unk30 = 1;
    if (w->unk94E != 0) {
        l->choice = 1;
        spawn_menu_widgets_from_table(0xE, 0, (u8 *)&l->choice, 4);
    } else {
        l->choice = 0;
        spawn_menu_widgets_from_table(0xD, 0, (u8 *)&l->choice, 3);
    }
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x35;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->task = (void *)Widget_PickPicture;
    o->index = 0;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->task = (void *)draw_room_time_or_short_time_warning;
    alloc_chat_row_marker_cbs(0);
    enable_special_black_overlay_pass();
}

void MemberMark_Place();

/* Builds the joined room's page in its detail view: like build_joined_room_summary, with the member list's second text
   (channel 1), the two marks beside the detail panels and the detail view's menu (pictures 99 to 102), but with no
   member picture and no chat row marks. Runs when the page turns to this view. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void build_joined_room_detail_panels_and_menu(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;
    NetWidget *menu;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    /* Remove the last screen's widgets, then add each new one. */
    clear_overlay_callback_pool();
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x63;
    o->unk30 = 1;
    o->channel = 1;
    o->task = (void *)MemberList_DrawTexts;
    func_005AB360();
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x65;
    o->unk30 = 1;
    o->channel = 0;
    o->task = (void *)MemberMark_Place;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x66;
    o->unk30 = 1;
    o->channel = 1;
    o->task = (void *)MemberMark_Place;
    /* The menu's frame and caption (four or three entries). */
    if ((menu = (NetWidget *)allocate_first_free_overlay_callback()) == NULL) {
        return;
    }
    menu->inUse = 1;
    menu->drawn = 1;
    if (w->unk94E != 0) {
        menu->pic = 0x51;
        Caption_Spawn(7, 2, &l->choice);
    } else {
        menu->pic = 0x52;
        Caption_Spawn(8, 2, &l->choice);
    }
    menu->unk30 = 1;
    if (w->unk94E != 0) {
        l->choice = 1;
        spawn_menu_widgets_from_table(0x1E, 0, (u8 *)&l->choice, 4);
    } else {
        l->choice = 0;
        spawn_menu_widgets_from_table(0x1D, 0, (u8 *)&l->choice, 3);
    }
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x64;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->task = (void *)draw_room_time_or_short_time_warning;
    enable_special_black_overlay_pass();
}

/* Builds the match details page of the hand-over screen: the member list's text, the two panels' marks and the
   three-entry menu. The player sees the match's members and their records before the game starts. Runs when that
   page opens. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MatchDetails_Build(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;
    NetWidget *menu;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    clear_overlay_callback_pool();
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x63;
    o->unk30 = 1;
    o->channel = 1;
    o->task = (void *)MemberList_DrawTexts;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x65;
    o->unk30 = 1;
    o->channel = 0;
    o->task = (void *)MemberMark_Place;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x66;
    o->unk30 = 1;
    o->channel = 1;
    o->task = (void *)MemberMark_Place;
    if ((menu = (NetWidget *)allocate_first_free_overlay_callback()) == NULL) {
        return;
    }
    menu->inUse = 1;
    menu->drawn = 1;
    menu->pic = 0x52;
    Caption_Spawn(0xD, 2, &l->choice);
    menu->unk30 = 1;
    l->choice = 0;
    spawn_menu_widgets_from_table(0x1C, 0, (u8 *)&l->choice, 3);
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x64;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    enable_special_black_overlay_pass();
}

/* A widget task: shows the picture for the room's entry at the bottom of the room's detail page. Runs every frame
   while that page is up. When the entry is a scenario (info->kind 0: RoomDetail_DrawText then shows info->id as the
   scenario and info->sub as its level), the scenario and level pick the picture (from a table, three per scenario)
   and its place across (in dots; 229 down); otherwise picture 184 at 49 across. The x places by scenario: 53 for
   scenarios 0, 1, 4, 5 and 6; scenario 2: 49, or 58 at level 0; scenario 3: 68, or 42 at level 0; scenario 7: 58,
   or 53 at level 0 (to centre each picture, whose widths differ). Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void select_preview_icon(s8 *w) {
    NetMiniData *info = (NetMiniData *)(gScreenWorkMem[0] + BY_GAME(US_F1(0xDD740, 0xDD6C0), 0xC9180));
    s32 kind;
    s32 side;
    s16 x;
    s16 width;

    switch (w[4]) {
    case 0:
        /* Step 0: show it, with its number among the widgets cleared; runs on into step 1. */
        w[4]++;
        w[1] = 1;
        w[3] = 0;
    case 1:
        /* Step 1: each frame, the picture and place for the room's entry. */
        if (info->kind == 0) {
            kind = info->id;
            side = info->sub;
            width = D_005E9AD0[side + kind * 3];
            switch (kind) {
            case 0: case 1: case 4: case 5: case 6:
                *(s16 *)(w + 0x26) = 0x35;
                break;
            case 2:
                if (side != 0) {
                    *(s16 *)(w + 0x26) = 0x31;
                } else {
                    *(s16 *)(w + 0x26) = 0x3A;
                }
                break;
            case 3:
                if (side != 0) {
                    *(s16 *)(w + 0x26) = 0x44;
                } else {
                    *(s16 *)(w + 0x26) = 0x2A;
                }
                break;
            case 7:
                if (side != 0) {
                    *(s16 *)(w + 0x26) = 0x3A;
                } else {
                    *(s16 *)(w + 0x26) = 0x35;
                }
                break;
            }
        } else {
            *(s16 *)(w + 0x26) = 0x31;
            width = 0xB8;
        }
        *(s16 *)(w + 0x28) = 0xE5;
        *(s16 *)(w + 0x22) = width;
        break;
    }
}

/* Switches the front end to its sub-screen 2 (the user search) and clears its four step counters. Name: worked out from
   what it does.
   Runs when the player picks the user search on the pop-up menu.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void reset_frontend_phases_and_set_mode_two(u8 *o) {
    o[1] = 2;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

/* Switches the front end to its sub-screen 1 (the member page) and clears its four step counters. Name: worked out from
   what it does.
   Runs when the player picks the member page on the pop-up menu.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void set_screen_page_1(u8 *o) {
    o[1] = 1;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

/* A widget task: places the mark beside panel w[2] of the room's detail page (a table gives each place, in screen
   dots). For panel 1 it is also the member list's scroll bar: 160 dots tall in all, its sliding part (the "thumb") as
   long as the share of members shown (nine at a time, at least 2 dots), placed by how far the list has scrolled (the
   number of the first member shown). Name: worked out from
   what it does.
   Runs every frame while the room's detail page is up.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MemberMark_Place(u8 *w) {
    s32 count;
    s32 over;
    f32 length;
    f32 step;

    *(s16 *)(w + 0x26) = D_0023B7E8[w[2]][0];
    *(s16 *)(w + 0x28) = D_0023B7E8[w[2]][1];
    /* Panel 1: the scroll bar's thumb, its length and its place (from y 144). */
    if (w[2] != 0) {
        /* Drawn at its own size (mark 0x200), with the bar's width from a kept value. */
        *(u16 *)(w + 0x24) |= 0x200;
        *(s16 *)(w + 0x3C) = D_0023B7F0;
        count = gMemberLineCount[0];
        length = (s32)(160.0f * (count < 10 ? 1.0f : 9.0f / count));
        over = count - 9;
        if (over <= 0) {
            step = 0.0f;
        } else {
            step = (160.0f - length) / over;
        }
        *(s16 *)(w + 0x28) = (s16)(step * D_0062EBAE[0]) + 0x90;
        *(s16 *)(w + 0x3E) = length;
        if (*(s16 *)(w + 0x3E) < 2) {
            *(s16 *)(w + 0x3E) = 2;
        }
    }
}

/* A widget task: draws the text of the room's detail page each frame: the title with the room's player count, the
   heading, the two name lines with the names beside them, the entry line with the scenario and level (or the
   character's other name), up to five lines of the shown member's results, and the chat rows. Places are in dots.
   The texts come from the lobby's text tables; the two names are the player's own ID and handle (the name they
   chose).
   Name: worked out from what it does (File 2's RoomDetail_DrawText in menu_screens_f2.c is its twin).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void RoomDetail_DrawText(NetWidget *o) {
    char buf[128];
    NetListLine *line;
    NetMiniData *info;
    s32 length;
    s32 i;
    NetPlayerRec *rec;
    char *name;
    s32 k;

    switch (o->step) {
    case 0:
        /* Step 0: start (drawn off); runs on into step 1. */
        o->step++;
        o->drawn = 0;
    case 1:
        /* Step 1: draw the page's text. */
        line = D_005DDFCC[0];
        ui_draw_set_size(line[0].size);
        ui_draw_set_color((s8)line[0].unk2);
        sprintf(buf, D_005FA620, (u16)gAnnexPlayerCount[0], line[0].text);
        draw_lobby_text(line[0].x, line[0].y, line[0].align, buf);
        ui_draw_set_size(line[2].size);
        ui_draw_set_color((s8)line[2].unk2);
        draw_lobby_text(line[2].x, line[2].y + 1, line[2].align, *D_005DE2DC[0]);
        ui_draw_set_size(0x14);
        ui_draw_set_color(0);
        draw_lobby_text(0x50, 0xC8, 0, *D_005DE248[0]);
        ui_draw_set_color(0x10);
        draw_lobby_text(0x78, 0xC8, 0, D_00631CF4);
        ui_draw_set_color(0);
        draw_lobby_text(0xC4, 0xC8, 0, *D_005DE24C[0]);
        ui_draw_set_color(0x11);
        draw_lobby_text(0xEC, 0xC8, 0, D_00631CFC);
        /* The entry line: a scenario and its level, or the name of the character the member picked. */
        info = (NetMiniData *)(gScreenWorkMem[0] + NET_MEM_SHOWN_INFO);
        ui_draw_set_color(0);
        sprintf(buf, D_005FA630, *D_005DE260[0]);
        draw_lobby_text(line[5].x, 0xC8, 0, buf);
        ui_draw_set_color(0x15);
        length = strlen(buf);
        if (info->kind == 0) {
            sprintf(buf, D_005FA610, get_scenario_name(info->id), D_005DE358[info->sub]);
            draw_lobby_text(line[5].x + line[5].size / 2 * length, 0xC8, 0, buf);
        } else {
            if ((k = lookup_id_to_index(info->id)) >= 0) {
                if ((name = get_alternate_character_name(k)) != NULL) {
                    draw_lobby_text(line[5].x + line[5].size / 2 * length, 0xC8, 0, name);
                }
            }
        }
        ui_draw_set_size(0x10);
        /* Up to five lines of the member's results, 20 pixels apart. */
        rec = (NetPlayerRec *)(gScreenWorkMem[0] + NET_MEM_SHOWN_REC);
        if (rec->unk3 != 0) {
            for (i = 0; i < 5; i++) {
                get_result_text_line((AQRESULT *)rec->unk20, D_0023C1C8 + i, buf);
                if (buf[0] != 0) {
                    draw_lobby_text(0xE8, i * 20 + 0xE8, 0, buf);
                }
            }
        }
        ChatWindow_DrawRows(1);
        break;
    case 2:
        /* Step 2: free the widget. */
        release_overlay_callback_record(o);
        break;
    }
}

/* The picture numbers for an entry of the room's list, three (one a side) for each of its nine kinds. */
s16 D_005E9AD0[27] = {
    165, 166, 165, 167, 168, 167, 169, 170, 169, 171, 172, 171,
    173, 174, 173, 175, 176, 177, 178, 179, 180, 181, 182, 183,
    184, 184, 184,
};
