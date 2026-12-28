/* FILE 2 ONLY | online > lobby > chat > chat_line_f2.c */
/* NETWK.BIN, File 2: the lobby's chat line (typing a chat message with the on-screen keyboard and sending it, and
   showing or hiding the chat window) and the chat log's row widgets. File 1's run_chat_line, in the shared
   online_results_and_rankings_short.c, keeps its text and flags elsewhere.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "capcom/lbnet_proto.h"
#include "netwk_f2_screens.h"
#include "actor_step.h"
#include "online_lobby_decls.h"
#include "online_lobby_chat_f2_decls.h"
#include "chat_line_f2_decls.h"

void Chat_Send(u8, char *, s32);

/* Sends the typed line as a chat message, to where the first byte of the lobby's work (gNetFront) says.
   run_chat_line calls it when the player sends a line.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline void SendChat(void) {
    Chat_Send(gNetFront[0], gChatText, (u16)strlen(gChatText));
}

/* Runs the lobby's chat line every frame on the lobby's screens (the plaza menu, a room's member list, the member
   screen). Typing a key opens the on-screen keyboard (softkbd_try_open sets the chat line's "open" byte,
   D_0062DE03, byte 0x13 of the lobby's work; D_0062DE04, byte 0x14, is the line's step). While it is open this
   returns 1 (the screen ignores the controller). Otherwise one button shows or hides the chat window and cancel hides
   it; it then returns 1 when cancel hid the window, else 1 while the window is shown and 0 when it is not.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 run_chat_line(void) {
    /* The keyboard is open (D_0062DE03 is 1; D_0062DE04 is its step: 0 not yet set up). */
    if (D_0062DE03[0] != 0) {
        if (D_0062DE04[0] == 0) {
            /* First frame: an empty line (128 bytes), the keyboard placed at x 76, y 280 on screen, at most 33 letters,
               and its opening sound. */
            D_0062DE04[0]++;
            memset(gChatText, 0, 0x80);
            SoftKeyboard_pos_set(76.0f, 0x118);
            SoftKeyboard_set(0, 0, 0x21, gChatText);
            request_bank1_sound_no_owner(0, 0x42);
        } else {
            /* The keyboard has gone: mark it closed. */
            if (!SoftKeyboard_alive_check()) {
                D_0062DE03[0] = 0;
                D_0062DE04[0] = 0;
                return 1;
            }
            /* Run the keyboard. It answers 0 every frame it stays open; on a chat line Enter also answers 0 but first
               copies the typed text into gChatText. So 0 with text: send it and close. 0 with nothing typed: neither
               send nor close (the keyboard stays up). 1: entered; send it unless it is blank (Chat_CanSend also
               masks banned words), then close. -1: cancelled; just close. */
            switch ((s8)SoftKeyboard_move(gChatText, gNetPad[0], gNetPadPressed[0] | gNetPadRepeat[0])) {
            case 0:
                if (strlen(gChatText) != 0) {
                    SendChat();
                    memset(gChatText, 0, 0x80);
                    D_0062DE03[0] = 0;
                    D_0062DE04[0] = 0;
                    SoftKeyboard_exit();
                }
                break;
            case 1:
                if (Chat_CanSend(gChatText) != 0 && strlen(gChatText) != 0) {
                    SendChat();
                }
                D_0062DE03[0] = 0;
                D_0062DE04[0] = 0;
                /* Case 1 runs on into case -1 to close the keyboard. */
                /* fallthrough */
            case -1:
                SoftKeyboard_exit();
                break;
            }
        }
        return 1;
    }
    /* No keyboard: the controller's button 0x100 (a button number not yet tied to a named button) shows or hides the
       chat window, with the confirm or cancel sound; with the window shown, the cancel button (0x10) hides it. */
    if (input_pressed(0x100) != 0) {
        gChatFocus[0] ^= 1;
        if (gChatFocus[0] == 0) {
            request_bank12_sound_by_event(2);
        } else {
            request_bank12_sound_by_event(1);
        }
    } else if (gChatFocus[0] != 0 && input_pressed(PAD_BACK) != 0) {
        gChatFocus[0] = 0;
        request_bank12_sound_by_event(2);
        return 1;
    }
    return gChatFocus[0];
}

/* Makes the chat log's row widgets (small objects that each draw one row's button picture, update_chat_row_markers)
   when a room's detail screen is built (RoomDetail_Build). side picks how many rows: 0 ten, 1 five, 2 eleven. It stops
   early when no widget slot is free.
   Runs once when that screen is built; from then on the player sees the row markers.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void ChatLog_SpawnLineObjs(s32 side) {
    NetWidget *w;
    s32 i;
    s32 n;

    switch (side) {
    case 0:
        n = 10;
        break;
    case 1:
        n = 5;
        break;
    case 2:
        n = 11;
        break;
    }
    for (i = 0; i < n; i++) {
        w = (NetWidget *)allocate_first_free_overlay_callback();
        if (w == 0) {
            break;
        }
        w->inUse = 1;
        w->drawn = 0;
        w->channel = side;
        w->index = i;
        w->task = update_chat_row_markers;
    }
}
