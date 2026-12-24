/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > end_of_netwk_small.c */
/* NETWK.BIN: small functions of the end of netwk.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "online_lobby_menus_decls.h"
#include "lobby_accounts_and_records_decls.h"
#include "end_of_netwk_small_decls.h"

/* do_nothing_a: does nothing. An empty function left in the game.
   Games: File 1 JP/US only.
   Versions: Japanese. */
void do_nothing_a(void) {
}

/* init_auto_frontend_mode12: sends the lobby to its screen 12, starting from that screen's first step, with the
   background reset.
   Games: File 1 JP/US only.
   Versions: Japanese. */
void init_auto_frontend_mode12(void) {
    gNetFront.step = 0;
    gNetFront.step2 = 0;
    gNetFront.unk0 = 0xC;
    gNetFront.step3 = 0;
    gNetFront.step4 = 0;
    NetFront_ResetBackground(&gNetFront);
}

/* do_nothing_b: does nothing. An empty function left in the game.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void do_nothing_b(void) {
}

s32 presence_list_reset(void *w, s8 *step);

/* dispatch_contact_reconcile: brings the friend list up to date, one step at a time: 0 clear the screen, 1 look
   through the players met, 2 add the ones found to the list, 3 show a notice for a second, 4 save. Out: the step's
   own answer.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
s32 dispatch_contact_reconcile(void) {
    s8 *step = (s8 *)gNetFront.unk8D0;

    switch (*step) {
    case 0:
        return presence_list_reset(&gNetFront, step);
    case 1:
        return FriendList_ScanPlayers(&gNetFront, step);
    case 2:
        return FriendList_MergeFound(&gNetFront, step);
    case 3:
        return show_notice_one_second(&gNetFront, step);
    case 4:
        return FriendList_SaveStep(&gNetFront, step);
    }
    return 0;
}

/* presence_list_reset: the first step of bringing the friend list up to date: removes the old on-screen pieces,
   switches on the dark layer and fades the screen in. In: w, the lobby's notes; step, the step number, moved on.
   Out: always 0.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
s32 presence_list_reset(void *w, s8 *step) {
    clear_overlay_callback_pool();
    (*step)++;
    enable_special_black_overlay_pass();
    fade_screen_in(0, 0xA);
    return 0;
}

void Room_RequestLeave(void (*)());

/* leave_joined_room_after_fade: takes the player out of a lobby room. The steps (w->step3): 0 fade the screen out; 1
   when the fade is done, ask the server to let the player leave; 2 wait for the answer; 3 go back to the lobby's
   list of rooms, with the room's pieces and player pictures cleared, and fade in.
   Games: File 1 JP/US only.
   Versions: Japanese. */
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
            w->awaitedRequest = 0x18;
            Room_RequestLeave(func_005D3450);
        }
        break;
    case 2:
        wait_request_or_leave();
        break;
    case 3:
        gNetFront.step3 = 0;
        gNetFront.step = 1;
        gNetFront.step2 = 1;
        gNetFront.unk970 = 0x708;
        gNetFront.step4 = 0;
        NetFront_ResetBackground(w);
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        fade_screen_in(0, 1);
        break;
    }
}
