/* FILE 2 ONLY | online > lobby > friends and mail > user_search_f2.c */
/* NETWK.BIN, File 2: the user search, opened from the plaza menu and from the received mail screen: the player types up
   to three ids, the server says where each user is (with their message), and the player can join a user found in
   another lobby. The steps run every frame (60 a second here) while the search is up; timers count frames.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "menu_ver.h"
#include "netwk_f2.h"
#include "netwk_widget.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "capcom/lbnet_proto.h"
#include "netwk_f2_screens.h"
#include "netwk_f2_mail.h"
#include "keyboard_functions.h"
#include "netwk_message_boxes.h"
#include "lobby_rooms_and_floors_f2_decls.h"
#include "user_search_f2_decls.h"

void UserSearch_GetPlace(u8 *, u16 *, u16 *, u8 *);

s32 cursor_nav_byte(void *, s32, s32);
s32 f2_func_005CFBF0(NetF2Work *w, u8 *step);
s32 UserSearch_TakeNameIds(NetF2Work *w, u8 *step);
s32 JoinFound_Run(s32 unused, NetF2Dialog *dlg);
void JoinFound_StepCheckEntry();
void UserSearch_StepStartSearch(NetF2Work *, NetF2Dialog *);
void UserSearch_StepKeepFailure(NetF2Work *, NetF2Dialog *);

s32 MsgDialog_ShowResult();
s32 MsgDialog_TakeResult();
s32 LobbyChoice_TakeEntry();
s32 Lobby_LeaveForChosen();
s32 name_entry_kbd_menu3();

/* Opens the user search from the plaza menu: puts it back to its first step and makes it the screen's page (2). Runs
   when the player picks the search on the plaza menu.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void UserSearch_OpenFromMenu(NetF2Work *work) {
    UserSearch_Open();
    work->unk1 = 2;
    work->step = 0;
    work->step2 = 0;
    work->step3 = 0;
    work->step4 = 0;
}

/* Takes the server's answer to a search that comes without a message (request 0x24): on success (state 2) it keeps
   where the user is, else marks a failure (state 1). The state goes in the work's request result (D_0062EE34, byte
   0x1044) and the place in the bytes after it (from D_0062EE38: level, area, floor and kind). Answers are ignored on
   the connection-lost screens (screen 6) or when not waited for. Runs when the answer comes in, for the friend check
   (FriendCheck_Run).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void UserSearch_TakeResults(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 0x24) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            D_0062EE34[0] = 2;
            UserSearch_CopyPlace((u8 *)D_0062EE38, D_0062EE3A, D_0062EE3C, D_0062EE3F);
        } else {
            D_0062EE34[0] = 1;
        }
    }
}

/* Runs the user search inside the friends page's dialog (FriendPage_Run, part 5, when the player picks "search" for a
   friend); when the search ends, that dialog goes back to its first state. The received mail screen has its own
   (Mailbox_StepUserSearch). Runs every frame while it is up; answers -1 (the screen goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 UserSearch_RunInDialog(NetF2Work *work, NetF2Dialog *d) {
    if (UserSearch_Step(work) != 0) {
        d->state = 0;
        d->step = 0;
    }
    return -1;
}

/* Takes the server's answer to a user search (request 0x1E): on success (state 2) where the user is, then it asks for
   their place message; on a failure (state 1) it asks for the server's own message. The state goes in the work's
   request result (D_0062EE34, byte 0x1044), the place in the bytes after it (from D_0062EE38) and the place message
   in D_0062EE40. Answers are ignored on the connection-lost screens (screen 6) or when not waited for. Runs when the
   answer comes in, for the user search's steps (UserSearch_StepAsk).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void UserSearch_TakeAnswer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 0x1E) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            D_0062EE34[0] = 2;
            UserSearch_GetPlace((u8 *)D_0062EE38, D_0062EE3A, D_0062EE3C, D_0062EE3F);
            cnLBS_Get_SerchUserPlaceMessage(D_0062EE40);
        } else {
            D_0062EE34[0] = 1;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* Puts the user search back to its first step (clears its 24 bytes of state). Runs when the search opens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void UserSearch_Open(void) {
    memset(f2_D_005FE688, 0, 0x18);
}

#pragma push
#pragma opt_propagation off /* match: keeps the step pointer in a register */
/* Runs one frame of the user search, by its state: 0 the opening (f2_func_005CFBF0), 1 the menu, 2 the search, 3 an
   id's name entry, 4 joining a found user. Answers 1 when the search is over, else 0. Runs every frame while the search
   is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 UserSearch_Step(NetF2Work *w) {
    u8 *step = f2_D_005FE688;
    s32 r = 0;

    switch (step[0]) {
    case 0:
        r = f2_func_005CFBF0(w, step);
        break;
    case 1:
        r = UserSearch_StepMenu((NetF2Work *)w, (NetF2Dialog *)step);
        break;
    case 2:
        r = UserSearch_RunSearch(w, (NetF2Dialog *)step);
        break;
    case 3:
        r = UserSearch_TakeNameIds(w, step);
        break;
    case 4:
        r = JoinFound_Run((s32)w, (NetF2Dialog *)step);
        break;
    }
    return r;
}
#pragma pop

/* The search menu: three ids and "send". Confirm on an id edits it; confirm on "send" starts the search (sound 5 when
   no id is set); cancel leaves; and on a user found in another lobby the join button (button 0x200, not yet tied to
   a named button) asks to go there, except on the room screen (front end screen 4), where it does nothing. Confirm is
   CTRL_CONFIRM (0x20) and cancel CTRL_MENU_CANCEL (0x10).
   Runs every frame while the menu is up; answers 1 when the player leaves, else 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 UserSearch_StepMenu(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        /* Step 0: move the cursor; confirm, cancel or join. */
        cursor_nav_byte(&d->sel, 3, 2);
        if (input_pressed(PAD_OK) != 0) {
            if (d->sel == 3 && MsgTarget_AnySet(w) == 0) {
                request_bank12_sound_by_event(5);
            } else {
                d->step++;
                d->sub = 0;
                d->unk14 = 1;
                d->timer = 8;
                request_bank12_sound_by_event(1);
            }
        } else if (input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            return 1;
        } else if (d->sel < 3 && input_pressed(0x200) != 0 && (s8)w->unk0 != 4) {
            if (UserSearch_IsJoinable(w, d) == 0) {
                request_bank12_sound_by_event(5);
            } else {
                d->state = 4;
                d->step = 0;
                d->sub = 0;
            }
        }
        break;
    case 1:
        /* Step 1: after 8 frames, "send" starts the search; an id opens its name entry. */
        if (--d->timer <= 0) {
            if (d->sel == 3) {
                d->state++;
                d->step = 0;
                d->sub = 0;
            } else {
                d->state = 3;
                d->step = 0;
                d->sub = 0;
                MsgTarget_Reset(w);
                strcpy(D_006AE3E1, w->target[d->sel].id);
                strcpy(D_006AE3E9, w->target[d->sel].name);
            }
        }
        break;
    }
    return 0;
}

/* Answers 1 when the chosen result was found in a plaza (kind 3) other than the one the player is in (another class,
   area or floor; the class is the lobby level), so the player can join them there; else 0. UserSearch_StepMenu asks
   it when the player presses the join button.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 UserSearch_IsJoinable(NetF2Work *w, NetF2Dialog *d) {
    s32 n = d->sel;
    s32 r = 0;

    if (d->u.mark[n] > 0) {
        if (w->entry[n].kind == 3 && (w->entry[n].cls != ClassInfo_by39[0] || w->entry[n].area != gLobbyArea[0] ||
                                      w->entry[n].floor != gLobbyFloor[0])) {
            r = 1;
        }
    }
    return r;
}

/* The search: looks for the ids one after another, by the dialog's step: 0 start, 1 ask the server, 2 keep where the
   user is, 3 keep the failure. Runs every frame while the search goes on; answers 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 UserSearch_RunSearch(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        UserSearch_StepStartSearch(w, d);
        break;
    case 1:
        UserSearch_StepAsk(w, d);
        break;
    case 2:
        UserSearch_StepKeepPlace(w, d);
        break;
    case 3:
        UserSearch_StepKeepFailure(w, d);
        break;
    }
    return 0;
}

/* Empties the results, shows the "searching" box (message 0x64) and waits 16 frames, then asks the server. Runs as the
   search's first step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void UserSearch_StepStartSearch(NetF2Work *w, NetF2Dialog *d) {
    switch (d->sub) {
    case 0:
        w->unk13F0 = 0;
        d->sub++;
        d->timer = 0x10;
        create_predefined_modal_text_callback(0x64);
        memset(w->entry, 0, sizeof(w->entry));
        break;
    case 1:
        if (--d->timer < 0) {
            d->step++;
            d->sub = 0;
        }
        break;
    }
}

/* Keeps the server's failure text as the result of the id just searched, then goes on to the next id. Runs when the
   server could not find a user.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void UserSearch_StepKeepFailure(NetF2Work *w, NetF2Dialog *d) {
    memcpy(w->entry[w->unk13F0].name, w->message, 0x81);
    w->unk13F0++;
    d->step = 1;
    d->sub = 0;
}

/* Makes the user search list's widgets (its rows) from the screen's table of parts D_0024AB0C (by kind), each at its
   place, with the list's heading (room header widget 0x12) and the dark backing. Runs when the search list opens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void List_BuildSearchRows(u8 *owner, s8 kind) {
    WidgetDef *d;
    NetWidget *o;

    clear_overlay_callback_pool();
    for (d = D_0024AB0C[kind]; d->kind >= 0; d++) {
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
        o->x = f2_D_005EBF80[d->pos].x;
        o->y = f2_D_005EBF80[d->pos].y;
    }
    spawn_room_header_widget(0x12);
    enable_special_black_overlay_pass();
}

/* Goes to a found user, by the dialog's step: 0 put up the "go there?" question (LobbyChoice_TakeEntry), 1 the player
   answers it (name_entry_kbd_menu3), 2 the entry check, 3 and 4 the result message, 5 leaving for the chosen plaza.
   Runs every frame while it goes on; answers 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 JoinFound_Run(s32 unused, NetF2Dialog *dlg) {
    switch (dlg->step) {
    case 0:
        LobbyChoice_TakeEntry();
        break;
    case 1:
        name_entry_kbd_menu3();
        break;
    case 2:
        JoinFound_StepCheckEntry();
        break;
    case 3:
        MsgDialog_TakeResult();
        break;
    case 4:
        MsgDialog_ShowResult();
        break;
    case 5:
        Lobby_LeaveForChosen();
        break;
    }
    return 0;
}

/* After the wait, checks whether anything bars entry to the found user's plaza (Lobby_FindBlocker); enters it when
   nothing does, else keeps the reason for the result message (in the work's request result, unk1044: the number
   Lobby_FindBlocker gives, plus 2). Runs as the join's step 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void JoinFound_StepCheckEntry(NetF2Work *work, NetF2Dialog *dlg) {
    s32 result;

    dlg->timer--;
    if (dlg->timer <= 0) {
        dlg->step++;
        result = Lobby_FindBlocker();
        if (result == 0) {
            Lobby_EnterChosenClass(work);
            return;
        }
        work->unk1044 = result + 2;
    }
}
