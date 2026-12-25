// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > network settings > settings_list_steps.c */
/* The list of connection settings a player picks from before going online, with its proxy pages: the one function
   that runs it, frame by frame. run_settings_screens (settings_menu_steps.c) calls it. Part of NETWK.BIN, the
   program the disc loads for the online lobby.
   For programmers: this is its own file because it was built with compiler 3.0b38 (or b22) at level 4, unlike
   settings_menu_steps.c beside it (3.0.3) and the rest of the overlay (3.0b52 -O3). The original writes `slt $at`
   before `lui $at`, which 3.0.3 never does, and matches only at level 4.
   Games: Both games.
   Versions: Japanese (File 1's European disc has no online play, so it will not have this file). */
#include "common.h"
#include "ctrl.h" /* match: gMenuPad as the Ctrl struct it is (ctrl.h says why) */
#include "ctrl_bits.h"
#include "netwk_yn.h"
#include "capcom/yn.h"
#include "collection_f2.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "settings_menu_steps_externs.h"
#include "settings_list_steps_externs.h"

#define W gNetSettingsWork

/* Yn_NetcnfMenuMove: the list of connection settings, one frame at a time. ("Yn" is the Capcom programmer's tag on
   all of this network settings code; "Netcnf" is Sony's short name for "network configuration".)

   What the player sees. Before going online the player picks how this PlayStation 2 connects to the internet. The
   list has a row "make new settings", a row "proxy settings", then one row for each connection setting found on the
   memory card. From it the player can open the proxy pages (a proxy is a go-between computer some connections must
   use), type an address on the on-screen keyboard, set a port number digit by digit, and answer small yes/no
   questions.

   When the game runs it. Once every frame (one picture the game draws) while the list is up: run_settings_screens
   calls it from its step 5 (settings_menu_steps.c).

   How it works. The list is a row of numbered steps. W->step remembers the step, so the next frame carries on
   where this one stopped. W is gNetSettingsWork, the block of memory where these screens keep their notes. The steps
   (NetListStep, in netwk_yn.h):

      0 START         clear the notes; runs straight on into step 1
      1 LIST          the list: move, pick a row, cancel, or ask for an entry's details  -> 19, 2, 18 or 13
      2 PROXY_OPEN    open the proxy pages behind a message                             -> 13, then 6
      3 FIND_CARDS    look for memory cards in both slots                               -> 4 or 15
      4 PICK_SLOT     the player picks a memory card slot                               -> 5 or 14
      5 CHECK_CARD    check the game's file on that card                                -> 13, 15 or 16
      6 PROXY_USE     the choice "use a proxy / do not"                                 -> 7, 8 or 14
      7 PROXY_FIELDS  the proxy's two addresses and two port numbers                    -> 11, 12, 6, 8 or 14
      8 ASK_SAVE      the question "save the proxy settings?"                           -> 10 or 6
      9 SAVING        the save to the memory card is running                            -> 10 or 13
     10 SAVED         the message "saved"; a button press reads the list again
     11 KEYBOARD      the on-screen keyboard is up                                      -> the step before
     12 NUMBER        a port number is being changed, one digit at a time               -> the step before
     13 MESSAGE       a message; a button press goes to the step in W->backStep
     14 ASK_ABANDON   a yes/no question after cancel on a proxy page                    -> reads the list again, or back
     15 ERROR         an error message; a button press reads the list again
     16 ASK_FORMAT    the question "format the memory card?"                            -> 17 or 2
     17 FORMATTING    the format is running                                             -> 13
     18 USE_ENTRY     check the chosen setting and, if it is good, use it               -> done, 13 or 15
     19 ASK_GUIDE     the question "start the setup guide?"                             -> done or 1
   Nothing in this function chooses steps 3 and 9 (a step that would have led to 9 jumps to 10 at once).

   The buttons. gMenuPad.pressed holds the buttons that went down this frame, one bit (an on/off switch inside the
   number) for each; "& CTRL_..." tests one of them. The sounds: request_net_menu_sound_0a is "confirm",
   request_network_menu_sound_event_one is "back", request_net_menu_sound_2b is "cursor", request_net_menu_sound_2a
   is "change page", request_network_menu_sound_event_three is "refused" and eft26_e is "message".

   The messages. W->msg is the number of the message box on screen; 0 is none. The words are on the disc, so a
   number without a name below is one whose words we have not read.

   What comes out. 0: the list stays up, call again next frame. 1: the player chose a setting and it is ready to
   use. 2: the player asked for the disc's setup guide. -1: the player pressed cancel on the list (the caller then
   asks "leave?"). -2: the memory card changed, or the proxy pages closed: the caller reads the list again.
   Name: worked out from what it does.

   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. File 2 has one more check in step 18 (it refuses a dial-up setting); File 1 does not. File 1's
   European disc has no online play, so it will not have this function. */
s32 Yn_NetcnfMenuMove(void) {
    s32 i;
    s32 r;
    s8 old;
    ObYnWork *w;

    /* On the proxy pages and their messages (steps 6 to 8, 12 and 13), watch the memory card. If it was pulled
       out, show the "card removed" error (step 15) with the message sound. */
    if ((W->step >= NETLIST_STEP_PROXY_USE && W->step <= NETLIST_STEP_ASK_SAVE) ||
        (W->step >= NETLIST_STEP_NUMBER && W->step <= NETLIST_STEP_MESSAGE)) {
        if (is_card_slot_lost() != 0) {
            W->step = NETLIST_STEP_ERROR;
            W->msg = NETSET_MSG_CARD_REMOVED;
            eft26_e();
        }
    }
    w = W;
    switch (w->step) {
    case NETLIST_STEP_START:
        /* Step 0, the first frame. Move on to step 1 and wipe the list's notes: the 15 bytes after the row cursor
           (the row cursor itself, W->listDetail, is kept). */
        W->step++;
        i = 1;
        do {
            (&W->listDetail)[i] = 0;
            i++;
        } while (i < 16);
        /* Start the memory card check from the beginning and fetch the saved proxy settings. */
        reset_card_screen(&W->cardCheck);
        yn_proxy_wk_load();
        /* No break: step 1 runs in this same frame. */
    case NETLIST_STEP_LIST:
        /* Step 1: the list is on screen. W->listDetail is the row the cursor is on: 0 is "make new settings", 1 is
           "proxy settings", 2 and up are the settings from the memory card.
           First say what to draw: the list's pictures (1), its row of button names (set 2 on the top two rows, set
           4 on a setting), its text (screen 1) and its help line (line 1; wording 0, 1 or 2 by row, with every
           setting sharing wording 2). What unk4C is for is not known; the list always has 1 there. */
        W->drawnParts = 1;
        W->buttonSet = !(W->listDetail >= 2) ? 2 : 4;
        W->unk4C = 1;
        W->screen = YN_SCREEN_LIST;
        W->help = YN_HELP_LIST;
        r = W->listDetail;
        if (r >= 2) {
            r = 2;
        }
        W->helpVariant = r;
        /* The memory card was pulled out: tell the caller to read the list again. */
        if (is_card_slot_lost() != 0) {
            return -2;
        }
        /* Cancel: tell the caller, which asks "leave?". */
        if (gMenuPad.pressed & CTRL_MENU_CANCEL) {
            return -1;
        }
        /* Confirm: act on the row under the cursor, with the confirm sound. */
        if (gMenuPad.pressed & CTRL_CONFIRM) {
            switch (W->listDetail) {
            case 0:
                /* "Make new settings": ask first (step 19), with the cursor on the first answer, No. */
                W->step = NETLIST_STEP_ASK_GUIDE;
                W->msg = NETSET_MSG_ASK_GUIDE;
                W->answer = 0;
                break;
            case 1:
                /* "Proxy settings": open the proxy pages (step 2). */
                W->step = NETLIST_STEP_PROXY_OPEN;
                break;
            default:
                /* A setting from the card: check it and use it (step 18). */
                W->step = NETLIST_STEP_USE_ENTRY;
                break;
            }
            request_net_menu_sound_0a();
            break;
        }
        if (gMenuPad.pressed & NETLIST_PAD_DETAILS) {
            /* The details button on a setting: show that setting's details as a message (step 13) and come back
               here when it closes. */
            if (W->listDetail >= 2) {
                W->backStep = W->step;
                W->step = NETLIST_STEP_MESSAGE;
                W->msg = YN_MSG_ENTRY_DETAILS;
                request_net_menu_sound_0a();
            }
        } else if (gMenuPad.pressed & (CTRL_MENU_UP | CTRL_MENU_DOWN)) {
            /* Up or down. While the cursor is among the settings, two more numbers follow it: W->cursor (which
               setting, counted from 0) and W->listTop (the first setting shown, for when there are more than fit).
               Each moves one place and stops at its end. */
            if (W->listDetail >= 2) {
                if (W->cursor > 0 && (gMenuPad.pressed & CTRL_MENU_UP)) {
                    W->cursor--;
                }
                if (W->cursor < W->entryCount - 1 && (gMenuPad.pressed & CTRL_MENU_DOWN)) {
                    W->cursor++;
                }
                /* Scroll up when the cursor went above the first setting shown. */
                if (W->cursor - W->listTop < 0 && W->listTop > 0 && (gMenuPad.pressed & CTRL_MENU_UP)) {
                    W->listTop--;
                }
                /* Scroll down once the cursor is on the third setting or lower. */
                if (W->cursor >= 2) {
                    if (W->listTop < W->entryCount - 2 && (gMenuPad.pressed & CTRL_MENU_DOWN)) {
                        W->listTop++;
                    }
                }
            }
            /* Then the row cursor itself, with the cursor sound. It stops at the top row and at the last setting. */
            if (W->listDetail > 0 && (gMenuPad.pressed & CTRL_MENU_UP)) {
                W->listDetail--;
                request_net_menu_sound_2b();
            }
            if (W->listDetail < W->entryCount + 1 && (gMenuPad.pressed & CTRL_MENU_DOWN)) {
                W->listDetail++;
                request_net_menu_sound_2b();
            }
        }
        break;
    case NETLIST_STEP_PROXY_OPEN:
        /* Step 2: the player picked "proxy settings". Wipe the list's notes again, but keep where the list was (the
           row cursor, the setting cursor and the first setting shown: bytes 0, 3 and 4). */
        W->step++;
        i = 0;
        do {
            if (i != 0 && i != 3 && i != 4) {
                (&W->listDetail)[i] = 0;
            }
            i++;
        } while (i < 16);
        /* Show message 0x17 (step 13); when the player closes it, the "use a proxy?" page (step 6) follows. The
           step++ above is overwritten here. Fetch the saved proxy settings for the pages to show. */
        W->step = NETLIST_STEP_MESSAGE;
        W->backStep = NETLIST_STEP_PROXY_USE;
        W->msg = 0x17;
        yn_proxy_wk_load();
        break;
    case NETLIST_STEP_FIND_CARDS:
        /* Step 3 (nothing here chooses it): look for memory cards. Draw the slot page meanwhile: pictures 3,
           button names set 2, text screen 0x15, help line 0x1E. */
        w->drawnParts = 3;
        W->buttonSet = 2;
        W->unk4C = 0x13;
        W->screen = 0x15;
        W->help = 0x1E;
        W->helpVariant = 0;
        /* The card check takes several frames and answers below 0 until it has looked at both slots. */
        if (yn_mc_device_check_all(&W->cardCheck) >= 0) {
            /* Note which slots hold a card: one bit for slot 1 and one for slot 2, from the check's two results
               (the bytes at 0x10DA and 0x10DB are cardCheck.okSlots and cardCheck.slots3). */
            W->cardSlots |= ((((u8 *)W)[0x10DA] | ((u8 *)W)[0x10DB]) >> 1) & 3;
            if (W->cardSlots != 0) {
                /* At least one card: go on to the slot choice (step 4) with the cursor (unk11) on the first slot
                   that holds a card, else slot 1. */
                W->step++;
                for (i = 0; i < 2; i++) {
                    if (W->cardSlots & (1 << i)) {
                        break;
                    }
                }
                if (i == 2) {
                    i = 0;
                }
                W->unk11 = i;
            } else {
                /* No card in either slot: the "no memory card" error (step 15), with the message sound. */
                W->step = NETLIST_STEP_ERROR;
                W->msg = NETSET_MSG_NO_CARD;
                eft26_e();
            }
        }
        break;
    case NETLIST_STEP_PICK_SLOT:
        /* Step 4: the player picks a memory card slot. unk11 is the slot the cursor is on (0 or 1). */
        if (gMenuPad.pressed & CTRL_MENU_CANCEL) {
            /* Cancel: ask the leave question (step 14). */
            go_to_settings_screen(NETLIST_STEP_ASK_ABANDON);
        } else if (gMenuPad.pressed & CTRL_CONFIRM) {
            /* Confirm: use this slot and start checking the game's file on its card (step 5). */
            W->step++;
            request_net_menu_sound_0a();
            yn_mc_set_current((u8 *)W + 0x10D8, W->unk11);
            yn_mc_gmfile_current_set((u8 *)W + 0x10D8);
        } else if (gMenuPad.pressed & (CTRL_MENU_UP | CTRL_MENU_DOWN)) {
            /* Up or down: step to the other slot, but only onto a slot that holds a card. "% 2" keeps the
               remainder after dividing by 2, so the slot number wraps between 0 and 1. The cursor sound plays only
               when the cursor moved.
               match: two reads, not `i = old = W->unk11` */
            i = W->unk11;
            old = W->unk11;
            do {
                if (gMenuPad.pressed & CTRL_MENU_UP) {
                    i--;
                }
                if (gMenuPad.pressed & CTRL_MENU_DOWN) {
                    i++;
                }
                i = (i + 2) % 2;
            } while (!(W->cardSlots & (1 << i)) && i != W->unk11);
            if (old != i) {
                request_net_menu_sound_2b();
            }
            W->unk11 = i;
        }
        break;
    case NETLIST_STEP_CHECK_CARD:
        /* Step 5: the game's file on the chosen card is being checked. The check answers -2 while it is still
           working; any other answer ends the wait with the message sound. */
        if ((r = Yn_McGmfileCheck((u8 *)W + 0x10D8)) != -2) {
            eft26_e();
            switch (r) {
            case -1:
                /* Answer -1: message 0x17, then the "use a proxy?" page (step 6). */
                W->step = NETLIST_STEP_MESSAGE;
                W->backStep = NETLIST_STEP_PROXY_USE;
                W->msg = 0x17;
                break;
            case -7:
                /* Answer -7: error message 0x2C (step 15). */
                W->step = NETLIST_STEP_ERROR;
                W->msg = 0x2C;
                break;
            case -5:
                /* Answer -5: the card is not formatted. Ask whether to format it (step 16), cursor on No. The
                   message sound plays a second time. */
                W->step = NETLIST_STEP_ASK_FORMAT;
                W->msg = NETSET_MSG_ASK_FORMAT;
                W->answer = 0;
                eft26_e();
                break;
            default:
                /* Any other answer: error message 0x22 (step 15). */
                W->step = NETLIST_STEP_ERROR;
                W->msg = 0x22;
                break;
            }
        }
        break;
    case NETLIST_STEP_PROXY_USE:
        /* Step 6: the first proxy page, with two rows: "use a proxy" and "do not". Draw it: pictures 15, button
           names set 2, the proxy choice's text and help line. */
        W->drawnParts = 15;
        W->buttonSet = 2;
        W->unk4C = 0x13;
        W->screen = YN_SCREEN_PROXY_USE;
        W->help = YN_HELP_PROXY_USE;
        W->helpVariant = 0;
        if (gMenuPad.pressed & CTRL_MENU_CANCEL) {
            /* Cancel: ask the leave question (step 14). */
            go_to_settings_screen(NETLIST_STEP_ASK_ABANDON);
        } else if (gMenuPad.pressed & CTRL_CONFIRM) {
            /* Confirm: take the row under the cursor. Row 0 is "use" (proxyUse 1), row 1 is "do not" (0). */
            W->proxyUse = 1 - W->proxyCursor;
            request_net_menu_sound_0a();
        } else if (gMenuPad.pressed & CTRL_MENU_RIGHT) {
            /* Right: the next page, with the change-page sound. With a proxy in use that is the address page (step
               7). Without one there is nothing more to fill in, so ask "save?" (step 8). Either way W->backStep
               notes where to come back to. */
            request_net_menu_sound_2a();
            if (W->proxyUse != 0) {
                W->step = NETLIST_STEP_PROXY_FIELDS;
                W->backStep = W->step;
            } else {
                W->backStep = W->step;
                W->step = NETLIST_STEP_ASK_SAVE;
                W->msg = YN_MSG_PROXY_CONFIRM;
            }
        } else if (gMenuPad.pressed & (CTRL_MENU_UP | CTRL_MENU_DOWN)) {
            /* Up or down: the cursor goes to the other row (two rows, so it wraps), with the cursor sound. */
            if (gMenuPad.pressed & CTRL_MENU_UP) {
                W->proxyCursor--;
            }
            if (gMenuPad.pressed & CTRL_MENU_DOWN) {
                W->proxyCursor++;
            }
            W->proxyCursor = (W->proxyCursor + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case NETLIST_STEP_PROXY_FIELDS:
        /* Step 7: the second proxy page, with four rows: the proxy's address for web pages (HTTP), its port number
           (a port is a numbered door on that computer), then the address and port for secure pages (HTTPS). Draw
           it; the help line follows the row the cursor (W->menuCursor) is on. */
        W->drawnParts = 16;
        W->buttonSet = 2;
        W->unk4C = 0x13;
        W->screen = YN_SCREEN_PROXY_FIELDS;
        W->help = YN_HELP_PROXY_HOST;
        W->helpVariant = W->menuCursor;
        if (gMenuPad.pressed & CTRL_MENU_CANCEL) {
            /* Cancel: ask the leave question (step 14). */
            go_to_settings_screen(NETLIST_STEP_ASK_ABANDON);
        } else if (gMenuPad.pressed & CTRL_CONFIRM) {
            /* Confirm: change the row under the cursor. An address opens the on-screen keyboard (step 11) on that
               address's text; a port opens the number editor (step 12) on that port's number. The four are kept in
               the notes at 0xED8 (HTTP address), 0xED4 (HTTP port), 0xFD8 (HTTPS address) and 0xED6 (HTTPS port). */
            request_net_menu_sound_0a();
            switch (W->menuCursor) {
            case 0:
                W->step = NETLIST_STEP_KEYBOARD;
                yn_keyboard_init(1, (char *)W + 0xED8);
                break;
            case 1:
                W->step = NETLIST_STEP_NUMBER;
                yn_port_init((u16 *)((u8 *)W + 0xED4));
                break;
            case 2:
                W->step = NETLIST_STEP_KEYBOARD;
                yn_keyboard_init(1, (char *)W + 0xFD8);
                break;
            case 3:
                W->step = NETLIST_STEP_NUMBER;
                yn_port_init((u16 *)((u8 *)W + 0xED6));
                break;
            }
        } else if (gMenuPad.pressed & CTRL_MENU_LEFT) {
            /* Left: back to the first proxy page (step 6), with the change-page sound. */
            W->step = NETLIST_STEP_PROXY_USE;
            request_net_menu_sound_2a();
        } else if (gMenuPad.pressed & CTRL_MENU_RIGHT) {
            /* Right: finished. Without an HTTP address or port the game refuses, with the refused sound. With
               both, it asks "save?" (step 8). */
            if (W->proxyHttp == 0 || W->proxyHttpPort == 0) {
                request_network_menu_sound_event_three();
            } else {
                W->step = NETLIST_STEP_ASK_SAVE;
                W->msg = YN_MSG_PROXY_CONFIRM;
                request_net_menu_sound_2a();
            }
        } else if (gMenuPad.pressed & (CTRL_MENU_UP | CTRL_MENU_DOWN)) {
            /* Up or down: move the cursor through the four rows, wrapping at the ends, with the cursor sound. */
            if (gMenuPad.pressed & CTRL_MENU_UP) {
                W->menuCursor--;
            }
            if (gMenuPad.pressed & CTRL_MENU_DOWN) {
                W->menuCursor++;
            }
            W->menuCursor = (W->menuCursor + 4) % 4;
            request_net_menu_sound_2b();
        }
        break;
    case NETLIST_STEP_ASK_SAVE:
        /* Step 8: the question "save the proxy settings?" with two answers: the first (W->answer 0) is No, the
           second (1) is Yes. */
        if (gMenuPad.pressed & CTRL_MENU_CANCEL) {
            /* Cancel: take the question away and go back to the first proxy page, with the back sound. */
            W->step = NETLIST_STEP_PROXY_USE;
            W->msg = YN_MSG_NONE;
            request_network_menu_sound_event_one();
        } else if (gMenuPad.pressed & CTRL_CONFIRM) {
            if (W->answer != 0) {
                /* Yes: save the proxy settings and show "saved" (step 10), with the confirm sound. The step++ is
                   overwritten, so step 9 is skipped. */
                W->step++;
                request_net_menu_sound_0a();
                W->step = NETLIST_STEP_SAVED;
                W->msg = YN_MSG_PROXY_SAVED;
                yn_proxy_wk_save();
            } else {
                /* No: the same as cancel. */
                W->step = NETLIST_STEP_PROXY_USE;
                W->msg = YN_MSG_NONE;
                request_network_menu_sound_event_one();
            }
        } else if (gMenuPad.pressed & (CTRL_MENU_UP | CTRL_MENU_DOWN)) {
            /* Up or down: the cursor goes to the other answer, with the cursor sound. */
            if (gMenuPad.pressed & CTRL_MENU_UP) {
                W->answer--;
            }
            if (gMenuPad.pressed & CTRL_MENU_DOWN) {
                W->answer++;
            }
            W->answer = (W->answer + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case NETLIST_STEP_SAVING:
        /* Step 9 (nothing here chooses it): the game's file is being saved to the memory card. The save answers -2
           while it is still working; any other answer ends the wait with the message sound. */
        if ((r = yn_mc_gmfile_save((u8 *)W + 0x10D8)) != -2) {
            eft26_e();
            switch (r) {
            case -1:
                /* Answer -1: message 0x13 in step 10, where a button press reads the list again. */
                W->step = NETLIST_STEP_SAVED;
                W->msg = 0x13;
                break;
            /* Every other answer shows a message in step 13: 0x14 for -3 and -7, 0x1F for -6, 9 for -5 and 0x22
               for anything else. */
            case -3:
            case -7:
                W->step = NETLIST_STEP_MESSAGE;
                W->msg = 0x14;
                break;
            case -6:
                W->step = NETLIST_STEP_MESSAGE;
                W->msg = 0x1F;
                break;
            case -5:
                W->step = NETLIST_STEP_MESSAGE;
                W->msg = 9;
                break;
            default:
                W->step = NETLIST_STEP_MESSAGE;
                W->msg = 0x22;
                break;
            }
        }
        break;
    case NETLIST_STEP_SAVED:
        /* Step 10: the "saved" message is up. Confirm closes it with the confirm sound, puts the list back to step
           0 and tells the caller to read the list again. */
        if (gMenuPad.pressed & CTRL_CONFIRM) {
            W->step = NETLIST_STEP_START;
            W->msg = YN_MSG_NONE;
            request_net_menu_sound_0a();
            return -2;
        }
        break;
    case NETLIST_STEP_KEYBOARD:
        /* Step 11: the on-screen keyboard is up. run_soft_keyboard runs it for a frame and answers 0 until the
           player has finished typing; then go back to the page it was opened from. */
        if (run_soft_keyboard() != 0) {
            W->step = W->backStep;
        }
        break;
    case NETLIST_STEP_NUMBER:
        /* Step 12: a port number is being changed. One digit is picked out at a time: W->numStep is that digit's
           place (1 for the units, 10 for the tens, up to 10000) and W->numDigitPos counts the same place from the
           right for the drawing. W->numTarget is the address of the number itself. */
        W->numEditing = 2;      /* tells the drawing code a number is being changed */
        if (gMenuPad.pressed & CTRL_MENU_CANCEL) {
            /* Cancel: put the number back as it was, go back to the page, with the back sound. */
            W->step = W->backStep;
            *W->numTarget = W->numBackup;
            W->numDigitPos = 0;
            request_network_menu_sound_event_one();
        } else if (gMenuPad.pressed & CTRL_CONFIRM) {
            /* Confirm: keep the new number and go back to the page, with the confirm sound. */
            W->step = W->backStep;
            W->numDigitPos = 0;
            request_net_menu_sound_0a();
        } else if (gMenuPad.pressed & (CTRL_MENU_LEFT | CTRL_MENU_RIGHT)) {
            /* Left or right: pick another digit, with the cursor sound. Left goes to the next larger place and
               stops at the ten-thousands; right goes to the next smaller and stops at the units. */
            if (gMenuPad.pressed & CTRL_MENU_LEFT) {
                if (W->numStep != 10000) {
                    W->numStep *= 10;
                    W->numDigitPos++;
                }
            }
            if (gMenuPad.pressed & CTRL_MENU_RIGHT) {
                if (W->numStep != 1) {
                    W->numStep /= 10;
                    W->numDigitPos--;
                }
            }
            request_net_menu_sound_2b();
        } else {
            /* Up or down, pressed or held (W->unk30 has the buttons that repeat while held): change the picked
               digit by one, wrapping between 0 and 9.
               match: the pad (pressed or repeating) written out at each test, and the number read from *numTarget
               each time: with locals for them the registers differ */
            if ((gMenuPad.pressed | W->unk30) & (CTRL_MENU_UP | CTRL_MENU_DOWN)) {
                /* Split the number into the picked digit and the rest of the number without it. */
                u16 step = W->numStep;
                u32 digit = *W->numTarget / step % 10;
                s32 base = *W->numTarget - step * digit;

                /* Up takes one off the digit (+9 then the remainder after dividing by 10) and down adds one (+11).
                   A port number cannot go above 65535, so keep stepping until the whole number fits. */
                do {
                    if ((gMenuPad.pressed | W->unk30) & CTRL_MENU_UP) {
                        digit = (digit + 9) % 10;
                    }
                    if ((gMenuPad.pressed | W->unk30) & CTRL_MENU_DOWN) {
                        digit = (digit + 11) % 10;
                    }
                } while ((u32)(base + digit * step) >= 0x10000);
                *W->numTarget = base + digit * step;
                request_net_menu_sound_2b();
            }
        }
        break;
    case NETLIST_STEP_MESSAGE:
        /* Step 13: a message is up. Confirm or cancel closes it with the confirm sound and goes to the step noted
           in W->backStep. */
        if ((gMenuPad.pressed & CTRL_CONFIRM) || (gMenuPad.pressed & CTRL_MENU_CANCEL)) {
            W->step = W->backStep;
            W->msg = YN_MSG_NONE;
            request_net_menu_sound_0a();
        }
        break;
    case NETLIST_STEP_ASK_ABANDON:
        /* Step 14: the yes/no question shown after cancel on a proxy page or the slot page (go_to_settings_screen
           puts it up as message 1). */
        if (gMenuPad.pressed & CTRL_MENU_CANCEL) {
            /* Cancel: back to the page, with the back sound. */
            W->step = W->backStep;
            W->msg = YN_MSG_NONE;
            request_network_menu_sound_event_one();
        } else if (gMenuPad.pressed & CTRL_CONFIRM) {
            if (W->answer != 0) {
                /* Yes: drop the changes. Put the list back to step 0 and tell the caller to read it again. */
                W->step = NETLIST_STEP_START;
                request_net_menu_sound_0a();
                W->msg = YN_MSG_NONE;
                return -2;
            } else {
                /* No: the same as cancel. */
                W->step = W->backStep;
                W->msg = YN_MSG_NONE;
                request_network_menu_sound_event_one();
            }
        } else if (gMenuPad.pressed & (CTRL_MENU_UP | CTRL_MENU_DOWN)) {
            /* Up or down: the cursor goes to the other answer, with the cursor sound. */
            if (gMenuPad.pressed & CTRL_MENU_UP) {
                W->answer--;
            }
            if (gMenuPad.pressed & CTRL_MENU_DOWN) {
                W->answer++;
            }
            W->answer = (W->answer + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case NETLIST_STEP_ERROR:
        /* Step 15: an error message is up. Confirm closes it with the confirm sound, puts the list back to step 0
           and tells the caller to read the list again. */
        if (gMenuPad.pressed & CTRL_CONFIRM) {
            W->step = NETLIST_STEP_START;
            W->msg = YN_MSG_NONE;
            request_net_menu_sound_0a();
            return -2;
        }
        break;
    case NETLIST_STEP_ASK_FORMAT:
        /* Step 16: the question "format the memory card?" (formatting wipes a card so it can be used). */
        if (gMenuPad.pressed & CTRL_MENU_CANCEL) {
            /* Cancel: back to opening the proxy pages (step 2), with the back sound. */
            W->step = NETLIST_STEP_PROXY_OPEN;
            W->msg = YN_MSG_NONE;
            request_network_menu_sound_event_one();
        } else if (gMenuPad.pressed & CTRL_CONFIRM) {
            if (W->answer != 0) {
                /* Yes: show the "formatting" message, start the card check afresh and format (step 17). */
                W->step = NETLIST_STEP_FORMATTING;
                W->msg = NETSET_MSG_FORMATTING;
                request_net_menu_sound_0a();
                reset_card_screen(&W->cardCheck);
            } else {
                /* No: the same as cancel. */
                W->step = NETLIST_STEP_PROXY_OPEN;
                W->msg = YN_MSG_NONE;
                request_network_menu_sound_event_one();
            }
        } else if (gMenuPad.pressed & (CTRL_MENU_UP | CTRL_MENU_DOWN)) {
            /* Up or down: the cursor goes to the other answer, with the cursor sound. */
            if (gMenuPad.pressed & CTRL_MENU_UP) {
                W->answer--;
            }
            if (gMenuPad.pressed & CTRL_MENU_DOWN) {
                W->answer++;
            }
            W->answer = (W->answer + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case NETLIST_STEP_FORMATTING:
        /* Step 17: the memory card is being formatted. Yn_McFormat answers -2 while it is still working. Either
           other answer shows a message (step 13) with the message sound and starts the card check afresh. */
        switch (Yn_McFormat((u8 *)W + 0x10D8)) {
        case -2:
            break;
        case -1:
            /* Answer -1: message 12, then the card's file is checked again (step 5). */
            W->step = NETLIST_STEP_MESSAGE;
            W->backStep = NETLIST_STEP_CHECK_CARD;
            W->msg = 12;
            reset_card_screen(&W->cardCheck);
            eft26_e();
            break;
        default:
            /* Any other answer: message 13, then back to opening the proxy pages (step 2). */
            W->step = NETLIST_STEP_MESSAGE;
            W->backStep = NETLIST_STEP_PROXY_OPEN;
            W->msg = 13;
            reset_card_screen(&W->cardCheck);
            eft26_e();
            break;
        }
        break;
    case NETLIST_STEP_USE_ENTRY:
        /* Step 18: the player picked a setting from the card. Check it; each failed check shows a message with
           the message sound and goes back to the list (through step 13) or to the error step (15).
           First copy the setting's name into the notes (at 0x1ACB4). yn_netcnf_search_usr_name finds the name in
           the settings read from the card (W->unk1180); each setting's data is 0x1340 bytes, starting at 0xAF00. */
        yn_strcpy((char *)W + 0x1ACB4,
                  yn_netcnf_search_usr_name((YnNetcnf *)W->unk1180, (char *)W + W->cursor * 0x1340 + 0xAF00));
        {
            char *name = (char *)W + 0x1ACB4;

            /* A setting without a name cannot be used. */
            if (name == NULL || *name == 0) {
                W->step = NETLIST_STEP_MESSAGE;
                W->backStep = NETLIST_STEP_LIST;
                W->msg = YN_MSG_NO_NAME;
                eft26_e();
                break;
            }
        }
#ifdef VERSION_F2
        /* File 2 only: refuse a dial-up setting (one that phones the internet provider through a modem). That is
           an entry of state 1 whose settings have a telephone number, interface type 2 and PPPoE 0xFF.
           match: the offset and the work pointer as locals of their own, added offset first */
        if (W->entries[W->cursor].state == 1) {
            s32 off = W->cursor * 0x1340;

            w = W;
            if (HAS_PHONE((u8 *)(off + (s32)w)) != 0 && IFC_TYPE((u8 *)(off + (s32)w)) == 2 &&
                PPPOE((u8 *)(off + (s32)w)) == 0xFF) {
                W->step = NETLIST_STEP_MESSAGE;
                W->backStep = NETLIST_STEP_LIST;
                W->msg = YN_MSG_DIAL_UP;
                eft26_e();
                break;
            }
        }
#endif
        if (W->entries[W->cursor].id < 0) {
            /* The setting names no network device (id -1 is empty): "device not found", back to the list. */
            W->step = NETLIST_STEP_MESSAGE;
            W->backStep = NETLIST_STEP_LIST;
            W->msg = YN_MSG_DEVICE_ABSENT;
            eft26_e();
        } else if (yn_hard_type_check(W->entries[W->cursor].id) < 0) {
            /* Its network device (adaptor or modem) is not plugged in: the same message. */
            W->step = NETLIST_STEP_MESSAGE;
            W->backStep = NETLIST_STEP_LIST;
            W->msg = YN_MSG_DEVICE_ABSENT;
            eft26_e();
        } else if (yn_netcnf_magicno_check((YnNetcnf *)W->unk1180) != 0) {
            /* The settings file is damaged or was made on another console: the error step. */
            W->step = NETLIST_STEP_ERROR;
            W->msg = YN_MSG_FILE_ERROR;
            eft26_e();
        } else {
            /* All good. Note (W->changed = 1) when the proxy settings or this setting differ from the ones saved
               last time; the caller passes that on. */
            if (yn_netcnf_pastproxy_check((u8 *)&W->proxyUse, D_0035F920) < 0) {
                W->changed = 1;
            }
            if (yn_netcnf_pastdata_check(
                    (YnConfig *)D_0035EF00, (YnCombo *)&W->entries[W->cursor], 1) < 0) {
                W->changed = 1;
            }
            /* Keep a copy of the setting, make it the one in use, and tell the caller a setting was chosen. */
            yn_backup_allwork((NetcnfData *)W->entries[W->cursor].config);
            yn_setup_allwork((NetcnfData *)W->entries[W->cursor].config);
            return 1;
        }
        break;
    case NETLIST_STEP_ASK_GUIDE:
        /* Step 19: the question "start the setup guide?" after picking "make new settings". */
        if (gMenuPad.pressed & CTRL_MENU_CANCEL) {
            /* Cancel: back to the list, with the back sound. */
            W->step = NETLIST_STEP_LIST;
            W->msg = YN_MSG_NONE;
            request_network_menu_sound_event_one();
        } else if (gMenuPad.pressed & CTRL_CONFIRM) {
            if (W->answer != 0) {
                /* Yes: tell the caller, which leaves the game for the disc's guide. */
                W->step = NETLIST_STEP_START;
                W->msg = YN_MSG_NONE;
                request_net_menu_sound_0a();
                return 2;
            } else {
                /* No: the same as cancel. */
                W->step = NETLIST_STEP_LIST;
                W->msg = YN_MSG_NONE;
                request_network_menu_sound_event_one();
            }
        } else if (gMenuPad.pressed & (CTRL_MENU_UP | CTRL_MENU_DOWN)) {
            /* Up or down: the cursor goes to the other answer, with the cursor sound. */
            if (gMenuPad.pressed & CTRL_MENU_UP) {
                W->answer--;
            }
            if (gMenuPad.pressed & CTRL_MENU_DOWN) {
                W->answer++;
            }
            W->answer = (W->answer + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    }
    /* Nothing final happened this frame: the list stays up. */
    return 0;
}
