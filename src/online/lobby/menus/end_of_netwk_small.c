/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > end_of_netwk_small.c */
/* NETWK.BIN: small functions of the end of netwk. */
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "online_lobby_menus_decls.h"
#include "lobby_accounts_and_records_decls.h"
#include "end_of_netwk_small_decls.h"

/* do_nothing_a: does nothing. An empty step left in the game: File 1's joined room calls it for its stage 2
   (AutoRoom_RunFrame), so that stage does nothing. */
void do_nothing_a(void) {
}

/* init_auto_frontend_mode12: sends the lobby to its top menu (front end screen 12 in File 1, run by
   TopMenu_RunStepTask), starting from its first step, with the background picture put back to its start. Runs when
   the server's answer to the start-up request comes in good (FrontEnd_TakeStartAnswer).
   Name: from a fan's label list. */
void init_auto_frontend_mode12(void) {
    gNetFront.step = 0;
    gNetFront.step2 = 0;
    gNetFront.unk0 = 0xC;       /* the screen: 12, the top menu */
    gNetFront.step3 = 0;
    gNetFront.step4 = 0;
    NetFront_ResetBackground(&gNetFront);
}

/* do_nothing_b: does nothing. An empty function left in the game; the web pages' memory card save still calls it
   (SaveNetFileBr, at its step 0x6E, which shuts the box). */
void do_nothing_b(void) {
}

s32 FriendList_OpenScreen(void *w, s8 *step);

/* dispatch_contact_reconcile: brings the friend list up to date after an online game, one step at a time: 0 clear
   the screen, 1 look through the players of the game just played, 2 add the newly met ones to the list, 3 show a
   notice for 2 seconds, 4 save. The step and its notes are kept in a 0x20-byte block of the front end's work
   (gNetFront.unk8D0). Out: the step's own answer (1 when the save is done).
   Runs every frame of its step of the login's end (LoginFinish_RunStep), when the player comes back to the lobby.
   Name: from a fan's label list. */
s32 dispatch_contact_reconcile(void) {
    s8 *step = (s8 *)gNetFront.unk8D0;

    switch (*step) {
    case 0:
        return FriendList_OpenScreen(&gNetFront, step);
    case 1:
        return FriendList_ScanPlayers(&gNetFront, step);
    case 2:
        return FriendList_MergeFound(&gNetFront, step);
    case 3:
        return FriendList_ShowNotice(&gNetFront, step);
    case 4:
        return FriendList_SaveStep(&gNetFront, step);
    }
    return 0;
}

/* The first step of bringing the friend list (the list of players a player knows, with whether they are online) up to
   date: removes the old on-screen pieces, switches on the dark layer behind the lobby's windows and fades the screen in
   over 10 frames. In: w, the lobby's notes; step, the step number, moved on. Out: always 0. Runs once, from
   dispatch_contact_reconcile. */
s32 FriendList_OpenScreen(void *w, s8 *step) {
    clear_overlay_callback_pool();
    (*step)++;
    enable_special_black_overlay_pass();
    fade_screen_in(0, 0xA);
    return 0;
}

void Room_RequestLeave(void (*)());

/* leave_joined_room_after_fade: takes the player out of a lobby room. The steps (w->step3): 0 fade the screen out; 1
   when the fade is done, ask the server to let the player leave; 2 wait for the answer; 3 go back to the room
   search's "pick a room" step with 60 seconds for it, the small jobs on screen and the lobby's figures cleared,
   and fade in. Runs every frame of the joined room's stage 3 (AutoRoom_RunFrame), when the player leaves the room.
   Name: from a fan's label list. */
void leave_joined_room_after_fade(NetFrontWork *w) {
    switch (w->step3) {
    case 0:
        fade_screen_out(0, 0xA);
        w->step3++;
        break;
    case 1:
        if (is_fade_idle() != 0) {
            w->step3++;
            start_request_timeout();
            /* Ask to leave (request 0x18); the server's answer moves the step on (func_005D3450). */
            w->awaitedRequest = 0x18;
            NET_ROOMS_STEP(w);
            Room_RequestLeave(func_005D3450);
        }
        break;
    case 2:
        wait_request_or_leave();
        break;
    case 3:
#ifdef VERSION_F1_US
        gNetFront.step2 = 0;
        gNetFront.step = 1;
        gNetFront.unk970 = 0x708;
        gNetFront.step3 = 0;
#else
        gNetFront.step3 = 0;
        gNetFront.step = 1;
        gNetFront.step2 = 1;
        gNetFront.unk970 = 0x708;   /* the quick entry's timer: 1800 frames, a minute */
#endif
        gNetFront.step4 = 0;
        NetFront_ResetBackground(w);
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        fade_screen_in(0, 1);
        break;
    }
}
