/* FILE 1 JP/US ONLY | online > lobby > rooms and floors > room_steps_f1.c */
/* NETWK.BIN, File 1: steps of the lobby's room screens: entering a room, asking the server for its lists, the quick
   entry's choice of room, and deleting a saved friend. File 2 has the same steps in its room_steps_f2.c, with other
   data. Timers count frames.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
#include "common.h"
#include "capcom/types_4.h"
#include "collection_f2.h"
#include "keyboard_functions.h"
#include "netwk_f2_screens.h"
#include "netwk_message_boxes.h"
#include "lobby_accounts_and_records_decls.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "shared_decls.h"
#include "lobby_rooms_and_floors_f1_decls.h"
#include "options.h"
#include "room_steps_f1_decls.h"

void cnLBS_Read_RoomMemberList(u8, void (*)());
void Lobby_AskRoomTimeLeft(u16, void (*)());
void LobbyReq_RoomPlayers(u16, void (*)());
void cnLBS_Read_MatchEntryJoinUser(u16, void (*)());
void cnLBS_Read_RoomJoinInfo(u16, void (*)());

/* Opens the room screen (screen 4) for the chosen room (gLobbyFloor) and asks the server for five of its lists: the
   members, the players, the time left, who has entered its match, and its join information; each answer has its own
   callback. Runs once when the player enters a room.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Room_EnterScreen(void) {
    s32 id;

    /* Screen 4 from its first step, with a fresh background. */
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFront[0] = 4;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    Lb_mix_init_member();
    NetFront_ResetBackground((u8 *)gNetFront);
    /* Reset the room's own state: the two match entry counts, the time left, and turn the caption lines on; three
       work numbers are set to 1, 60 and 20 (their use is not known yet). */
    D_0062E684[0] = 0;
    D_0062E682[0] = 0;
    D_0062EB7D[0] = 1;
    D_0062EB84[0] = 0x3C;
    D_0062EB88[0] = 0x14;
    D_0062E680[0] = 1;
    gRoomRestTime[0] = 0;
    D_0062EB7F[0] = 0;
    /* The five requests. */
    id = gLobbyFloor[0];
    cnLBS_Read_RoomMemberList(id, handle_room_member_slots_answer);
    LobbyReq_RoomPlayers(id, handle_room_user_count_answer);
    Lobby_AskRoomTimeLeft(id, func_005B3DB0);
    cnLBS_Read_MatchEntryJoinUser(id, handle_match_entry_answer);
    cnLBS_Read_RoomJoinInfo(id, handle_room_join_info_answer);
}

/* Goes to the room screen's second part (step 2) and asks the server again for four of the room's lists: the members,
   the players, the time left and who has entered its match. Runs when the room screen needs fresh lists.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Room_RequestLists(void) {
    s32 id;

    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep[0] = 2;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    /* The same resets as Room_EnterScreen: the two match entry counts, the time left, the caption lines on, and the
       three work numbers 1, 60 and 20 (their use is not known yet). */
    D_0062E684[0] = 0;
    D_0062E682[0] = 0;
    D_0062EB7D[0] = 1;
    D_0062EB84[0] = 0x3C;
    D_0062EB88[0] = 0x14;
    D_0062E680[0] = 1;
    gRoomRestTime[0] = 0;
    D_0062EB7F[0] = 0;
    /* The four requests. */
    id = gLobbyFloor[0];
    cnLBS_Read_RoomMemberList(id, RoomMembers_TakeAllRooms);
    LobbyReq_RoomPlayers(id, RoomMembers_TakeAnswer);
    Lobby_AskRoomTimeLeft(id, handle_room_count_answer);
    cnLBS_Read_MatchEntryJoinUser(id, MatchEntry_TakeJoinAnswer);
}

/* The quick entry's choice of room, made for the player. First a waiting room (status 3) that fits on three counts:
   - its scenario (kept in the room's settings, bits 20 to 23) is the one the game's options hold;
   - where its players read the game files fits this console: a "hard disk only" room (0x20000) only when the files
     come from the hard disk (the setting PlazaList_CheckEntry also reads: 2), a "disc only" room (0x10000) only
     when they do not;
   - none of its members has the player's chosen entry: the room's settings keep one 4-bit number per member (up to
     three), and a room where one equals the chosen entry's id (w->unkC, the character picked) is skipped.
   Else an empty room (status 1), in which it makes its own room. With neither, it counts down its frames left (set
   by the step before) and gives up when they run out (step 4, a notice). Runs every frame while quick entry looks for
   a room (dispatch_auto_room_search).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void QuickEntry_PickRoom(NetFrontWork *w) {
    s32 i;
    s32 j;
    s32 found;
    u32 bits;
    NetPlazaInfo *r;

    D_0062EAFC[0] = 0;
    w->unk456 = 1;
    /* First pass: a waiting room that fits. */
    for (i = 0; i < D_0062DCC2[0]; i++) {
        r = &PlazaInfo[i];
        if (r->status != 3) {
            continue;
        }
        if (gOptions.unkB5 != ((u32)(r->prop & 0xF00000) >> 20)) {
            continue;
        }
        if (r->prop & 0x20000) {
            if (gOptions.unk10[1] != 2) {
                continue;
            }
        } else if ((r->prop & 0x10000) && gOptions.unk10[1] == 2) {
            continue;
        }
        /* Skip a room where one of the members already has this value. */
        bits = r->prop & 0xFFF;
        /* Code note: the member count is read through the table, not through r, as the original does. */
        for (j = 0, found = 0; j < PlazaInfo[i].joined; j++) {
            if ((bits & 0xF) == w->unkC) {
                found = 1;
                break;
            }
            bits >>= 4;
        }
        if (found) {
            continue;
        }
        /* Found: join it (step 2). */
        gLobbyFloor[0] = r->number;
        w->step2 = 2;
        w->step3 = 0;
        w->unk456 = 0;
        return;
    }
    for (i = 0; i < D_0062DCC2[0]; i++) {
        /* Second pass: any open room (step 3). */
        if (PlazaInfo[i].status == 1) {
            gLobbyFloor[0] = PlazaInfo[i].number;
            w->step2 = 3;
            w->step3 = 0;
            w->unk456 = 0;
            return;
        }
    }
    /* Nothing yet: one try fewer; out of tries, step 4. */
    if (--w->unk970 < 0) {
        w->step2 = 4;
        w->step3 = 0;
        w->step4 = 0;
        w->unk456 = 0;
    }
}

typedef struct {
    s8 screen;                      /* 0x00 */
    s8 step;                        /* 0x01 */
    s8 sub;                         /* 0x02 */
    s8 part;                        /* 0x03 */
    s8 unk4;
    s8 count;                       /* 0x05 */
    s8 cursor;                      /* 0x06 */
    s8 top;                         /* 0x07 */
    u8 unk8[0x10];
    s32 wait;                       /* 0x18 */
} SavedMemberMenu;

/* The friend list's "delete this friend?" question. On yes it removes the friend from the list of 50 (the rows after it
   move up), leaves the room's match, saves the network file to the memory card, enters the match again, and moves the
   cursor back onto the list; then "deleted" (message -0x7D) for 76 frames (about two and a half seconds). Runs every
   frame while the question is up (dispatch_saved_member_list). The front end's work holds the yes/no cursor, the
   "box answered" mark and the friend's id and name shown in the box.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void SavedMembers_StepDelete(u8 *w, SavedMemberMenu *m) {
    s32 r;
    s32 pos;
    s32 next;

    switch (m->sub) {
    case 0:
        /* Step 0: open the yes/no box with the cursor on "no", and copy the friend's id (8 letters) and name (16)
           into the box's text; wait 16 frames (about half a second). */
        m->sub++;
        w[0x43C] = 1;
        m->wait = 0x10;
        create_modal_with_payload(0x3C, &w[0x43C], &tmp_friend_data[m->top + m->cursor]);
        memset(w + 0xE6C, 0, 0x9D);
        strncpy((char *)w + 0xE6D, tmp_friend_data[m->top + m->cursor].id, 8);
        strncpy((char *)w + 0xE75, tmp_friend_data[m->top + m->cursor].name, 0x10);
        break;
    case 1:
        if (--m->wait <= 0) {
            m->sub++;
        }
        break;
    case 2:
        /* Step 2: cancel goes back to the list; confirm takes the answer; left and right move the cursor. */
        if (input_cancel_pressed() != 0) {
            request_bank12_sound_by_event(2);
            w[0x456] = 1;
            m->step = 1;
            m->sub = 0;
            m->wait = 6;
            request_modal_close_by_id_or_all_marker(0x3C);
        } else if (input_confirm_pressed() != 0) {
            m->sub++;
            w[0x43F] = 1;
            m->wait = 8;
            request_bank12_sound_by_event(1);
        } else {
            Cursor_NavRepeat((s8 *)&w[0x43C], 1, 3);
        }
        break;
    case 3:
        /* Step 3: after 8 frames close the box; yes goes on to step 4, no to the closing step. */
        m->wait--;
        if (m->wait < 0) {
            m->wait = 6;
            request_modal_close_by_id_or_all_marker(0x3C);
            if ((s8)w[0x43C] == 0) {
                m->sub = 4;
            } else {
                m->sub = 6;
                m->part = 2;
                w[0x456] = 1;
            }
        }
        break;
    case 4:
        /* Step 4: remove the row: the rows after it move up one and the last row is cleared. */
        /* Code note: the row and the one after it are kept in two locals, as the original's code needs. */
        pos = m->top + m->cursor;
        next = pos + 1;
        memcpy(&tmp_friend_data[pos], &tmp_friend_data[next], (0x32 - next) * 0x30);
        memset(&D_005FF530, 0, 0x30);
        m->sub++;
        w[0x456] = 0;
        copy_temp_friends_to_cnfile();
        break;
    case 5:
        /* Step 5: leave the match, save, and enter the match again; a failure puts the old list back. */
        switch (m->part) {
        case 0:
            m->part++;
            MatchEntry_Reset(w, m);
        case 1: {
            r = MatchEntry_Cancel(w, m);
            if (r != 0) {
                if (r < 0) {
                    FriendData_CopyToTemp();
                    m->step = 1;
                    m->sub = 0;
                    m->part = 0;
                    w[0x456] = 1;
                } else {
                    m->part++;
                }
            }
            break;
        }
        case 2: {
            if ((r = SaveNetFile_ForLobby()) != 0) {
                MatchEntry_Reset(w, m);
                if (r < 0) {
                    m->part = 10;
                    FriendData_CopyToTemp();
                } else {
                    m->part = 3;
                    restore_friends_from_temp();
                }
            }
            break;
        }
        case 3:
        case 10:
            if (MatchEntry_Enter(w, m) != 0) {
                m->part++;
            }
            break;
        case 4:
            m->sub = 6;
            m->part = 0;
            w[0x456] = 1;
            break;
        case 11:
            m->step = 1;
            m->sub = 0;
            m->part = 0;
            w[0x456] = 1;
            break;
        }
        break;
    case 6:
        /* Step 6: one friend fewer: keep the cursor and the first row shown inside the list, then the message. */
        switch (m->part) {
        case 0:
            m->part++;
            m->count--;
            if (m->count <= 0) {
                m->count = 0;
                m->top = 0;
                m->cursor = 0;
                w[0x443] = 1;
            } else {
                pos = m->cursor + m->top * 8;
                if (pos < 8) {
                    m->top = 0;
                    if (m->cursor >= m->count) {
                        m->cursor = m->count - 1;
                    }
                } else if (m->count - 8 < pos) {
                    m->top--;
                    if (m->top < 0) {
                        m->top = 0;
                    }
                }
            }
            m->wait = 0x4C;
            create_predefined_modal_text_callback(-0x7D);
            break;
        case 1:
            if (--m->wait <= 0) {
                m->part++;
                m->wait = 6;
                request_modal_close_by_id_or_all_marker(0x4C);
            }
            break;
        case 2:
            if (--m->wait <= 0) {
                m->step = 1;
                m->sub = 0;
            }
            break;
        }
        break;
    }
}
