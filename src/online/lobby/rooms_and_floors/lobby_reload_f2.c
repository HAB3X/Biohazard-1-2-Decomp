/* FILE 2 ONLY | online > lobby > rooms and floors > lobby_reload_f2.c */
/* NETWK.BIN (the online program), File 2: which member of a room's list is shown (moved with the page buttons), and
   loading the lobby's web page again.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_f2.h"
#include "options.h"
#include "collection_f2.h"
#include "keyboard_functions.h"
#include "netwk_f2_screens.h"
#include "lobby_accounts_and_records_decls.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "cri/string_2.h"
#include "lobby_rooms_and_floors_f2_decls.h"
#include "lobby_reload_f2_decls.h"

typedef struct {
    u8 unk0[F2_WEST(0x2E6C, 0x30AC)];
    char id[8];                     /* 0x2E6C */
} F2RoomAt;
typedef struct {
    u8 unk0[0x44C];
    s8 unk44C;                      /* 0x44C: the member picked (0 to 3, the room's four places) */
    u8 unk44D[F2_WEST(0x900, 0x908) - 0x44D];
    s8 unk900;                      /* 0x900: the member whose details are shown (0 to 3) */
    u8 unk901[F2_WEST(0x3D0C - 0x901, 0x3F6C - 0x909)];
    char own[8];                    /* 0x3D0C: the player's own ID */
} F2ChoiceWork;

s32 Browser_IsDialogIdle(void);

/* Moves the room's member details to the next or the previous member with the page buttons: the previous-page button
   goes back to the member before, the next-page button on to the member after (wrapping round the room's four
   places), with a click sound when another member is found. Members with no ID, and the player's own place, are
   skipped. Answers 1 when another member is now shown, else 0. Each member's record is 936 bytes, with an 8-letter ID.
   Runs every frame while the room's member screen is up (RoomMembers_RunScreen).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 MemberList_ShiftShown(F2ChoiceWork *w) {
    s32 r = 0;
    s8 old;
    s32 n;

    /* The previous-page button: look for the member before (direction 0). */
    if (input_pressed(0x800) != 0) {
        old = w->unk900;
        n = (u8)RoomSlot_FindNextListed(old, 0);
        if ((u8)old != n) {
            w->unk900 = n;
            r = 1;
            request_bank12_sound_by_event(0);
        } else {
            /* Code note: worked out before the work's place, as the original does. */
            s32 off = w->unk900 * F2_WEST(0x3A8, 0x3B0);
            /* No other listed member: the shown place still counts as a change when it is empty (look again) or is not
               the player's own. */
            F2RoomAt *room = (F2RoomAt *)(off + (s32)w);

            if (room->id[0] == 0) {
                w->unk900 = RoomSlot_FindNextListed(w->unk900, 0);
                r = 1;
            } else if (strcmp(w->own, room->id) != 0) {
                r = 1;
            }
            if (w->unk900 == (u8)old) {
                r = 0;
            }
        }
    } else if (input_pressed(0x400) != 0) {
        /* The next-page button: the same, looking for the member after (direction 1). */
        old = w->unk900;
        n = (u8)RoomSlot_FindNextListed(old, 1);
        if ((u8)old != n) {
            w->unk900 = n;
            r = 1;
            request_bank12_sound_by_event(0);
        } else {
            s32 off = w->unk900 * F2_WEST(0x3A8, 0x3B0);   /* Code note: as above. */
            F2RoomAt *room = (F2RoomAt *)(off + (s32)w);

            if (room->id[0] == 0) {
                w->unk900 = RoomSlot_FindNextListed(w->unk900, 1);
                r = 1;
            } else if (strcmp(w->own, room->id) != 0) {
                r = 1;
            }
            if (w->unk900 == (u8)old) {
                r = 0;
            }
        }
    }
    /* Without the player's own ID, move on to a listed member; the member picked follows the one shown. */
    if (w->own[0] == 0) {
        w->unk900 = RoomSlot_FindNextListed(w->unk900, 0);
    }
    w->unk44C = w->unk900;
    return r;
}

/* Loads the lobby's web page again in the built-in web browser, one step a frame, and starts the front end again once
   it has loaded. The page is the top page of KDDI's service (KDDI ran the game's servers in Japan): the address
   https://www01.kddi-mmbb.jp/00000010/CRS-top.jsp. Runs every frame from File 2's lobby frame while the lobby's
   screen is 10; the player sees the page load again.

   Step map (its own step counter): 0 clear the widgets and the fade; 1 start the browser at the page's address; 2 run
   the browser until it answers; 3 start the front end again; 4 wait for a disconnect to finish, then go to the lobby's
   screen 9 (the account page's way out).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void LobbyPage_Reload(void) {
    s8 *step = D_00696DD0;

    switch (*step) {
    case 0:
        /* Step 0: clear the widgets and the fade. */
        (*step)++;
        clear_overlay_callback_pool();
        FrontEnd_ClearFade();
        D_0062E237[0] = 0;
        break;
    case 1:
        /* Step 1: start the browser at the page's address, its work area 3,068 KB into the work memory. The browser's
           mode is cleared (0). */
        (*step)++;
        FlushCache(0);
        memset(gBrowserStartUrl, 0, 0x100);
        Browser_SetWorkArea(gOptions.workMemory + 0x2FF000);
        D_0024AEF8 = 0;
        gBrowserTopMode = 0;
        strcpy((char *)gBrowserStartUrl, D_005FA930);
        Browser_Start(0);
        break;
    case 2:
        /* Step 2: run the browser. 1 done (to step 4 when nothing is left to load, else 3, with the browser's mode set
           to 1, "still has work"); -1 a network error (error -123, disconnect); -100 try again (step 1). */
        switch (Browser_RunFrame()) {
        case 0:
            break;
        case 1:
            if (Browser_IsDialogIdle() != 0) {
                Screen_GfxReset();
                *step = 4;
                D_0024AEF8 = 0;
            } else {
                (*step)++;
                D_0024AEF8 = 1;
            }
            break;
        case 2:
            break;
        case -1:
            Screen_GfxReset();
            D_0024AEF8 = 0;
            D_0024B4A0 = -0x7B;
            InetDisconnect_Start();
            break;
        case -100:
            Screen_GfxReset();
            *step = 1;
            break;
        }
        break;
    case 3:
        /* Step 3: set the lobby's pictures up again and restart the front end. */
        (*step)++;
        Screen_GfxReset();
        register_lobby_texture_slots(0);
        FrontEnd_Restart();
        break;
    case 4:
        /* Step 4: wait for the disconnect to finish, then go to the account page's way out (screen 9). */
    default:
        if (InetDisconnect_Poll() != 0) {
            go_to_screen_9();
        }
        break;
    }
}
