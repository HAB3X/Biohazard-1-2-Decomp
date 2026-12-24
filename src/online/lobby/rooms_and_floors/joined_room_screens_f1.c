/* FILE 1 JP/US ONLY | online > lobby > rooms and floors > joined_room_screens_f1.c */
/* NETWK.BIN, File 1: the joined room's hand-over screens, its summary and its detail page. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "lobby_rooms_and_floors_f1_decls.h"
#include "joined_room_screens_decls.h"
#include "online_game_session_decls.h"

/* The room list's menu (4 entries when the room list has a fourth, else 3): joining checks the room has a free place,
   "turn" swaps the member and detail views and the cancel button jumps to the back entry.
   File 1 JP/US only. */
void RoomListMenu_Run(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    s32 n;

    if (w->unk94E != 0) {
        cursor_nav_byte(&l->choice, 3, 3);
        if (input_pressed(0x20) != 0) {
            switch (l->choice) {
            case 0:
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
                w->step3 = 0;
                w->step4 ^= 1;
                l->unk8D8 = l->choice;
                w->unk962 = 0;
                memcpy((void *)(gScreenWorkMem[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                break;
            }
            request_bank12_sound_by_event(1);
            w->countdown = 1;
        } else if (input_pressed(0x10) != 0 && l->choice != 2) {
            request_bank12_sound_by_event(2);
            l->choice = 2;
            w->unk962 = 0;
        }
    } else {
        cursor_nav_byte(&l->choice, 2, 3);
        if (input_pressed(0x20) != 0) {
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
                memcpy((void *)(gScreenWorkMem[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                break;
            }
        } else if (input_pressed(0x10) != 0 && l->choice != 1) {
            request_bank12_sound_by_event(2);
            l->choice = 1;
            w->unk962 = 0;
        }
    }
}

/* Starts front end screen 4: clears its steps, resets the member list and the cursors.
   File 1 JP/US only. */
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

/* Runs the hand-over screen the front end's second byte names: 0 its phases, 1 the member page, 2 the user search; then
   Room_SendMatchData when its timer is set. Does nothing while FrontEnd_HandleRequests says so.
   File 1 JP/US only. */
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

/* dispatch_handoff_phases: the screen between the online lobby and the start of a game, one frame at a time.

   What the player sees: after everyone in a room is ready, the lobby "hands over" to the game: the players'
   records are fetched and shown on a page with a small menu, then a short message, then the game starts.
   When the game runs it: once a frame while that screen is up.
   How it works: the screen's notes (o, the lobby front end's work record) keep a step number, and each step has
   its own function:
     0  Room_RequestTiming       ask the server for its timing value and clear the player records
     1  Annex_RequestLists       ask the server for the member list and the player count
     2  Room_FillOwnRecord       find ourselves among the four members; fill in our name and match data
     3  Handoff_RunMemberScreen  the page that shows a member's record, with its menu
     4  func_005B3B30            show the closing message (number 0x14) for 76 frames, then leave the room
                                 (not named yet)
   Each function moves the step on itself.
   In: o, the notes. Out: nothing.

   Games: File 1 JP/US only.
   Versions: Japanese. */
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

/* Asks the server for two lists (Annex_RequestMemberList and Annex_RequestPlayerCount), waits for the answers and
   moves on.
   File 1 JP/US only. */
void Annex_RequestLists(s8 *w) {
    switch (w[0xF]) {
    case 0:
        start_request_timeout();
        Annex_RequestMemberList(handle_room_member_names_answer);
        Annex_RequestPlayerCount(AnnexCount_OnResult);
        w[0xF]++;
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        w[0xE]++;
        w[0xF] = 0;
        break;
    }
}

/* Steps the shown member with the page buttons through the listed members; returns 1 when the member shown changed or
   is not the one picked.
   File 1 JP/US only. */
s32 MemberView_Step(NetListedView *w) {
    s32 moved = 0;
    s8 cur;
    s32 i;

    if (input_pressed(0x800) != 0) {
        cur = w->cur;
        i = (u8)RoomSlot_FindNextListed(cur, 0);
        if ((u8)cur != i) {
            w->cur = i;
            moved = 1;
            request_bank12_sound_by_event(0);
        } else if (w->rec[w->cur].name[0] == 0) {
            w->cur = RoomSlot_FindNextListed(w->cur, 0);
            moved = 1;
        } else if (strcmp(w->picked.name, w->rec[w->cur].name) != 0) {
            moved = 1;
        }
    } else if (input_pressed(0x400) != 0) {
        cur = w->cur;
        i = (u8)RoomSlot_FindNextListed(cur, 1);
        if ((u8)cur != i) {
            w->cur = i;
            moved = 1;
            request_bank12_sound_by_event(0);
        } else if (w->rec[w->cur].name[0] == 0) {
            w->cur = RoomSlot_FindNextListed(w->cur, 1);
            moved = 1;
        } else if (strcmp(w->picked.name, w->rec[w->cur].name) != 0) {
            moved = 1;
        }
    }
    if (w->picked.name[0] == 0) {
        w->cur = RoomSlot_FindNextListed(w->cur, 0);
    }
    w->unk448 = w->cur;
    return moved;
}

/* The room menu (member view): its text, the 4 or 3 entry menu and the cursors.
   File 1 JP/US only. */
void build_joined_room_summary(NetFrontWork *w) {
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
    o->pic = 0x33;
    o->unk30 = 1;
    o->channel = 0;
    o->task = (void *)MemberList_DrawTexts;
    func_005AB360();
    if ((menu = (NetWidget *)allocate_first_free_overlay_callback()) == NULL) {
        return;
    }
    menu->inUse = 1;
    menu->drawn = 1;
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

/* The room menu (detail view): as build_joined_room_summary with the two detail pages.
   File 1 JP/US only. */
void build_joined_room_detail_panels_and_menu(NetFrontWork *w) {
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

/* The match details page: its text, the two panels and the 3 entry menu.
   File 1 JP/US only. */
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

/* Shows the picture of the character the shown member picked, at a place that depends on the character, at the bottom
   of the room detail page.
   File 1 JP/US only. */
void select_preview_icon(s8 *w) {
    NetMiniData *info = (NetMiniData *)(gScreenWorkMem[0] + BY_GAME(0xDD6C0, 0xC9180));
    s32 kind;
    s32 side;
    s16 x;
    s16 width;

    switch (w[4]) {
    case 0:
        w[4]++;
        w[1] = 1;
        w[3] = 0;
    case 1:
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

/* Sets the front end's second byte to 2 and clears its four step bytes.
   File 1 JP/US only. */
void reset_frontend_phases_and_set_mode_two(u8 *o) {
    o[1] = 2;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

/* Sets the front end's second byte to 1 and clears its four step bytes.
   File 1 JP/US only. */
void set_screen_page_1(u8 *o) {
    o[1] = 1;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

/* Places a mark beside slot w[2], and for slot 1 sizes its scroll bar, nine entries to a page.
   File 1 JP/US only. */
void MemberMark_Place(u8 *w) {
    s32 count;
    s32 over;
    f32 length;
    f32 step;

    *(s16 *)(w + 0x26) = D_0023B7E8[w[2]][0];
    *(s16 *)(w + 0x28) = D_0023B7E8[w[2]][1];
    if (w[2] != 0) {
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

/* The room detail page's text: the page title with the room's number, the heading, the two name lines with the
   names beside them, the entry line with the scenario and level (or the character's other name), and up to five
   lines of the shown member's results. File 2's RoomDetail_DrawText is its twin (in menu_screens_f2.c).
   File 1 JP/US only. */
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
        o->step++;
        o->drawn = 0;
    case 1:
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
        release_overlay_callback_record(o);
        break;
    }
}
