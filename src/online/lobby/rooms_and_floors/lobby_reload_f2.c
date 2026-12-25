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
    u8 unk0[0x2E6C];
    char id[8];                     /* 0x2E6C */
} F2RoomAt;
typedef struct {
    u8 unk0[0x44C];
    s8 unk44C;                      /* 0x44C: the room picked */
    u8 unk44D[0x900 - 0x44D];
    s8 unk900;                      /* 0x900: the room shown */
    u8 unk901[0x3D0C - 0x901];
    char own[8];                    /* 0x3D0C: our room's name */
} F2ChoiceWork;

s32 Browser_IsDialogIdle(void);

/* Moves the room's member list to the next or the previous member with the page buttons: 0x800 (CTRL_MENU_PREV_PAGE in
   the menus) looks one way, 0x400 (CTRL_MENU_NEXT_PAGE) the other, with a click sound when another member is found.
   Answers 1 when another member is now shown, else 0. Each member's record is 0x3A8 bytes, with an 8-letter ID. Runs
   every frame while the room's member screen is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 MemberList_ShiftShown(F2ChoiceWork *w) {
    s32 r = 0;
    s8 old;
    s32 n;

    /* 0x800: look for the next listed member one way (0). */
    if (input_pressed(0x800) != 0) {
        old = w->unk900;
        n = (u8)RoomSlot_FindNextListed(old, 0);
        if ((u8)old != n) {
            w->unk900 = n;
            r = 1;
            request_bank12_sound_by_event(0);
        } else {
            /* match: the room offset first, then the work */
            s32 off = w->unk900 * 0x3A8;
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
        /* 0x400: the same, the other way (1). */
        old = w->unk900;
        n = (u8)RoomSlot_FindNextListed(old, 1);
        if ((u8)old != n) {
            w->unk900 = n;
            r = 1;
            request_bank12_sound_by_event(0);
        } else {
            /* match: the room offset first, then the work */
            s32 off = w->unk900 * 0x3A8;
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

/* Loads the lobby's web page (the KDDI CRS top page, D_005FA930) in the web browser again, one step a frame, and starts
   the front end again once it has loaded. Runs from File 2's lobby frame.

   Step map (D_00696DD0): 0 clear the widgets and the fade; 1 start the browser at the page's address; 2 run the browser
   until it answers; 3 start the front end again; 4 wait for a disconnect to finish, then go to screen 9.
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
        /* Step 1: start the browser at the page's address, in work memory 0x2FF000 bytes in. */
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
        /* Step 2: run the browser. 1 done (to step 4 when nothing is left to load, else 3); -1 a network error (error
           -123, disconnect); -100 try again (step 1). */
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
        /* Step 4: wait for the disconnect to finish, then go to screen 9. */
    default:
        if (InetDisconnect_Poll() != 0) {
            go_to_screen_9();
        }
        break;
    }
}
