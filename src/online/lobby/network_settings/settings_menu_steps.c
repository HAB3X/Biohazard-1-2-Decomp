// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > network settings > settings_menu_steps.c */
/* The network settings screens, where a player picks how the PlayStation 2 connects to the internet before going
   online. This file holds the one function that runs them, frame by frame; the list itself is in
   settings_list_steps.c, reading the memory card in settings_list.c, and the drawing in settings_drawing.c.
   It is part of NETWK.BIN, the program the disc loads for the online lobby, and was built with an older compiler
   (3.0.3) than the rest.
   Games: Both games.
   Versions: Japanese (File 1's European disc has no online play, so it will not have this file). */
#include "common.h"
#include "capcom/render_state.h"
#include "ctrl.h"
#include "ctrl_bits.h"
#include "netwk_yn.h"
#include "capcom/yn.h"
#include "collection_f2.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "src/engine/memory_cards/save_work.h"
#include "settings_menu_steps_externs.h"

/* run_settings_screens: the network settings screens, one frame at a time.

   What the player sees. Before a player can go online, the game needs to know how this PlayStation 2 connects to
   the internet. Those connection settings are kept as files on the memory card. These screens let the player pick
   one of them: a "please wait" message while the card is read, then a list of the settings found on the card, and
   small message boxes when something is wrong (no memory card, a damaged file) or when the player is asked "do you
   want to leave?".

   When the game runs it. Once every frame (one picture the game draws) while these screens are up. The online menu
   calls it; set_yn_font starts it off by putting the step back to 0.

   How it works. The screens are a row of numbered steps. gNetSettingsStep remembers which step we are at, so that
   the next frame carries on where this one stopped. Each frame does one small piece of the current step and may
   move to another step. The steps (NetSettingsStep, in netwk_yn.h):

     0 SET_UP        get ready: clear our notes, load what the network needs, choose step 1 or 2
     1 READ_LIST     "please wait": read the settings files from the memory card       -> 5, 8 or 9
     2 OFFER_STORED  look for the settings used last time; no question, but it waits for  -> 6 or 8
                     the confirm button before using them
     3 START_GUIDE   leave the game and start the disc's guide for making new settings (never comes back)
     5 LIST          the list of settings: the player moves, picks or cancels          -> 6, 3, 7 or 1
     6 DONE          a setting was chosen: close the screens and tell the caller
     7 ASK_LEAVE     the question "leave?" with No and Yes                             -> 5, or leaves
     8 ERROR_LEAVE   an error message; any of the two buttons closes the screens
     9 ERROR_LIST    an error message; any of the two buttons goes back to the list    -> 5
   (There is no step 4 in the game.)

   The notes. gNetSettingsWork points at ("is the address of") a big block of memory where these screens keep
   everything they remember: the message on screen (msg, one of the NETSET_MSG_ / YN_MSG_ numbers; 0 is none), the
   answer the cursor is on (answer), which pictures and buttons to draw, and a frame counter (timer) that makes the
   cursor blink.

   What comes out. 0: the screens are still up, call again next frame. 1: a setting was chosen and it is the same as
   the one saved before. 2: a setting was chosen and it is a different one. -1: the player left without choosing, or
   an error closed the screens.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. The code is the same in both games, with no version switches. File 1's European disc has no
   online play, so it will not have this function. */
s32 run_settings_screens(void) {
    /* The on-screen keyboard counts as "not up" until something below says it is, so it is not drawn by mistake. */
    clear_keyboard_shown();
    switch (gNetSettingsStep) {
    case NETSET_STEP_SET_UP:
        /* Step 0, the very first frame. Nothing is drawn yet. */
        skip_net_frontend_audio_init();     /* does nothing: an empty function the game still calls */
        /* Our notes live in a block of memory the options menu lends us. Wipe all of it (NETSET_WORK_SIZE bytes) so
           nothing is left over from the last visit. */
        gNetSettingsWork = (ObYnWork *)gOptionsWorkMemory[0];
        memset(gNetSettingsWork, 0, NETSET_WORK_SIZE);
        /* Load the PlayStation 2's own programs for reading connection settings, and give them the part of our notes
           where the settings read from the card will go. */
        load_netcnf_modules(gNetSettingsWork->unk1180);
        /* Remember the two pictures (already loaded by load_net_pictures) that these screens are drawn from. */
        gNetSettingsWork->unk8 = D_0068C740[0];
        gNetSettingsWork->unkC = D_0068C744[0];
        /* Switch the network adaptor off if it was on: its settings are about to change. */
        shutdown_net_interface();
        /* Fetch the saved proxy settings (a proxy is a go-between computer some connections must use). */
        yn_proxy_wk_load();
        /* The caller chose how to begin (set_yn_font's value). 0: show the list for the player to pick from, with
           the background colour set to black. Anything else: try the settings used last time first. */
        if (gNetSettingsStartMode == 0) {
            flSetRenderState(RS_BG_COLOR, 0xFF000000);     /* the background colour: black */
            gNetSettingsStep = NETSET_STEP_READ_LIST;
        } else {
            gNetSettingsStep = NETSET_STEP_OFFER_STORED;
        }
        /* Get the on-screen keyboard ready in case a setting needs typing. */
        Lobby_InitKeyboard();
        /* Put up the first message (its text is on the disc) while the memory card is read. */
        gNetSettingsWork->msg = NETSET_MSG_OPENING;
        break;
    case NETSET_STEP_READ_LIST:
        /* Step 1: the memory card is being read. This takes many frames; read_settings_list does a little each frame
           and answers 0 until it has finished. */
        gNetSettingsWork->timer++;      /* one more frame has passed (the blinking parts use this) */
        switch (read_settings_list()) {
        case 0:
            /* Still reading. Wait. */
            break;
        case 1:
            /* The list is ready: take the message away and show the list (step 5), starting its card check and its
               detail level from the beginning. */
            gNetSettingsStep = NETSET_STEP_LIST;
            gNetSettingsWork->scanStep = 0;
            gNetSettingsWork->listDetail = 0;
            gNetSettingsWork->msg = YN_MSG_NONE;
            break;
        case -1:
            /* Reading failed, but the list is shown all the same (it will be empty). The game does exactly what it
               does for "ready" above. */
            gNetSettingsStep = NETSET_STEP_LIST;
            gNetSettingsWork->scanStep = 0;
            gNetSettingsWork->listDetail = 0;
            gNetSettingsWork->msg = YN_MSG_NONE;
            break;
        case -2:
            /* There is no memory card. Say so, play the "message" sound, and go to step 8, where a button press
               closes the screens. The answer cursor goes back to the first answer. */
            gNetSettingsStep = NETSET_STEP_ERROR_LEAVE;
            gNetSettingsWork->msg = NETSET_MSG_NO_CARD;
            gNetSettingsWork->answer = 0;
            eft26_e();      /* plays menu sound 0 (the name is Capcom's own and is not explained) */
            break;
        case -3:
            /* A settings file on the card is damaged or was made on another console. Say so with a sound and go to
               step 9, where a button press goes on to the list. */
            gNetSettingsStep = NETSET_STEP_ERROR_LIST;
            gNetSettingsWork->scanStep = 0;
            gNetSettingsWork->listDetail = 0;
            gNetSettingsWork->answer = 0;
            gNetSettingsWork->msg = YN_MSG_FILE_ERROR;
            eft26_e();
            /* Draw the list screen behind the message: its picture parts (1), its row of button names (set 4), its
               text (screen 1) and its help line (line 1, first wording). What unk4C is for is not known; the list
               screen always has 1 there. */
            gNetSettingsWork->drawnParts = 1;
            gNetSettingsWork->buttonSet = 4;
            gNetSettingsWork->unk4C = 1;
            gNetSettingsWork->screen = 1;
            gNetSettingsWork->help = 1;
            gNetSettingsWork->helpVariant = 0;
            break;
        }
        break;
    case NETSET_STEP_OFFER_STORED:
        /* Step 2: look on the memory card for the settings this player used last time. offer_stored_settings does
           a little each frame and answers 0 until it knows. */
        gNetSettingsWork->timer++;
        switch (offer_stored_settings()) {
        case 1:
            /* Found, and the player pressed confirm (no question was asked): finish (step 6) with nothing left
               drawn. */
            gNetSettingsStep = NETSET_STEP_DONE;
            gNetSettingsWork->step = 0;
            gNetSettingsWork->drawnParts = 0;
            gNetSettingsWork->buttonSet = 0;
            gNetSettingsWork->unk4C = 0;
            gNetSettingsWork->screen = 0;
            gNetSettingsWork->help = 0;
            gNetSettingsWork->helpVariant = 0;
            break;
        /* Every other answer is a reason the old settings cannot be used. Each shows its message with a sound and
           goes to step 8, where a button press closes the screens. */
        case -1:
            /* None of the settings on the card is the one used last time. */
            gNetSettingsStep = NETSET_STEP_ERROR_LEAVE;
            gNetSettingsWork->msg = NETSET_MSG_STORED_NOT_USABLE;
            eft26_e();
            break;
        case -2:
            /* There is no memory card. */
            gNetSettingsStep = NETSET_STEP_ERROR_LEAVE;
            gNetSettingsWork->msg = NETSET_MSG_NO_CARD;
            eft26_e();
            break;
        case -3:
            /* The network adaptor or modem those settings need is not plugged in, or will not start. */
            gNetSettingsStep = NETSET_STEP_ERROR_LEAVE;
            gNetSettingsWork->msg = YN_MSG_DEVICE_ABSENT;
            eft26_e();
            break;
        case -4:
            /* The proxy settings are not the ones used last time. Same message as "not found". */
            gNetSettingsStep = NETSET_STEP_ERROR_LEAVE;
            gNetSettingsWork->msg = NETSET_MSG_STORED_NOT_USABLE;
            eft26_e();
            break;
        case -5:
            /* The settings file is damaged or was made on another console. */
            gNetSettingsStep = NETSET_STEP_ERROR_LEAVE;
            gNetSettingsWork->msg = YN_MSG_FILE_ERROR;
            eft26_e();
            break;
        }
        break;
    case NETSET_STEP_START_GUIDE:
        /* Step 3: the player asked to make new settings. Shut the whole game down and start the network setup
           guide that is on the game disc. The game does not come back from this. */
        yn_scecom_reboot();
        break;
    case NETSET_STEP_LIST:
        /* Step 5: the list of settings is on screen and the player is using it. */
        gNetSettingsWork->timer++;
        gNetSettingsWork->numEditing = 0;   /* no number is being typed in */
        Yn_KeepRepeat(&gMenuPad);           /* keep a note of the buttons that repeat while held */
        /* Yn_NetcnfMenuMove runs the list for one frame and says what the player did. */
        switch (Yn_NetcnfMenuMove()) {
        case 0:
            /* Nothing final yet: the list stays. */
            break;
        case 1:
            /* The player chose a setting to use: finish (step 6) with nothing left drawn. */
            gNetSettingsStep = NETSET_STEP_DONE;
            gNetSettingsWork->step = 0;
            gNetSettingsWork->drawnParts = 0;
            gNetSettingsWork->buttonSet = 0;
            gNetSettingsWork->unk4C = 0;
            gNetSettingsWork->screen = 0;
            gNetSettingsWork->help = 0;
            gNetSettingsWork->helpVariant = 0;
            break;
        case 2:
            /* The player chose "make new settings": go to step 3, which starts the disc's guide. The "leave?"
               message is set and a sound played, but step 3 leaves the game before anything is drawn. */
            gNetSettingsStep = NETSET_STEP_START_GUIDE;
            gNetSettingsWork->step = 0;
            gNetSettingsWork->listDetail = 0;
            gNetSettingsWork->msg = YN_MSG_QUIT_ASK;
            gNetSettingsWork->answer = 0;
            eft26_e();
            break;
        case -1:
            /* The player pressed cancel: ask "leave?" (step 7), with the cursor on the first answer, No. */
            gNetSettingsStep = NETSET_STEP_ASK_LEAVE;
            gNetSettingsWork->step = 0;
            gNetSettingsWork->msg = YN_MSG_QUIT_ASK;
            gNetSettingsWork->listDetail = 0;
            gNetSettingsWork->answer = 0;
            eft26_e();
            break;
        case -2:
            /* The memory card was taken out or swapped: go back to step 1 and read the list again. */
            gNetSettingsStep = NETSET_STEP_READ_LIST;
            gNetSettingsWork->step = 0;
            break;
        }
        break;
    case NETSET_STEP_DONE:
        /* Step 6: a setting was chosen. Close the screens and tell the caller: 1 when the chosen setting is the one
           saved before (changed is 0), 2 when it is a different one (changed is 1). */
        end_settings_screens();
        return gNetSettingsWork->changed + 1;
    case NETSET_STEP_ASK_LEAVE:
        /* Step 7: the question "leave?" is on screen with two answers: the first (answer 0) is No, the second
           (answer 1) is Yes. gMenuPad.pressed holds the buttons that went down this frame, one bit (an on/off switch
           inside the number) for each button; "& CTRL_..." tests one of them. */
        gNetSettingsWork->timer++;
        if (gMenuPad.pressed & CTRL_MENU_CANCEL) {
            /* Cancel button: take the question away, play the "back" sound and return to the list. */
            gNetSettingsWork->msg = YN_MSG_NONE;
            request_network_menu_sound_event_one();
            gNetSettingsStep = NETSET_STEP_LIST;
        } else if (gMenuPad.pressed & CTRL_CONFIRM) {
            /* Confirm button. On Yes: play the "confirm" sound, close the screens and tell the caller the player
               left (-1). */
            if (gNetSettingsWork->answer != 0) {
                request_net_menu_sound_0a();
                end_settings_screens();
                return -1;
            }
            /* On No: the same as cancel. */
            gNetSettingsWork->msg = YN_MSG_NONE;
            request_network_menu_sound_event_one();
            gNetSettingsStep = NETSET_STEP_LIST;
        } else if (gMenuPad.pressed & (CTRL_MENU_UP | CTRL_MENU_DOWN)) {
            /* Up or down: move the cursor to the other answer, with the "cursor" sound. */
            if (gMenuPad.pressed & CTRL_MENU_UP) {
                gNetSettingsWork->answer--;
            }
            if (gMenuPad.pressed & CTRL_MENU_DOWN) {
                gNetSettingsWork->answer++;
            }
            /* There are only two answers, so going past either end wraps round to the other one: -1 becomes 1 and
               2 becomes 0 ("% 2" keeps the remainder after dividing by 2). */
            gNetSettingsWork->answer = (gNetSettingsWork->answer + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case NETSET_STEP_ERROR_LEAVE:
        /* Step 8: an error message is on screen and nothing more can be done here. Confirm or cancel plays the
           "confirm" sound, closes the screens, puts the cursor the online menus share back at 0, and tells the
           caller the player left (-1). */
        gNetSettingsWork->timer++;
        if ((gMenuPad.pressed & CTRL_CONFIRM) || (gMenuPad.pressed & CTRL_MENU_CANCEL)) {
            request_net_menu_sound_0a();
            end_settings_screens();
            gNetCommonCursor[0] = 0;
            return -1;
        }
        break;
    case NETSET_STEP_ERROR_LIST:
        /* Step 9: the "damaged file" message is on screen over the list. Confirm or cancel takes it away, with the
           "confirm" sound, and the list (step 5) takes over. */
        if ((gMenuPad.pressed & CTRL_CONFIRM) || (gMenuPad.pressed & CTRL_MENU_CANCEL)) {
            gNetSettingsStep = NETSET_STEP_LIST;
            gNetSettingsWork->msg = YN_MSG_NONE;
            request_net_menu_sound_0a();
        }
        break;
    }
    /* From here on: draw this frame's picture of the screens. Step 3 is leaving the game, so it draws nothing. */
    if (gNetSettingsStep == NETSET_STEP_START_GUIDE) {
        return 0;
    }
    /* Set the text up the way these screens want it, remembering the text width setting to put it back after:
       narrow ("half-width") letters, plain grey-white colour (0x80808080 is full brightness with nothing tinted),
       letters 22 dots wide and 20 high, drawn in front of the pictures (depth -32). */
    gNetSettingsWork->textMode = yn_get_halftype();
    yn_set_halftype(1);
    yn_set_pal(0x80808080);
    yn_set_size(22, 20);
    yn_set_z(-32);
    /* Draw the words, back to front: the screen's title, its own lines, the names of the buttons, the message box's
       text, and the help line at the bottom. */
    yn_title_font();
    yn_message_font();
    yn_button_font();
    yn_dialog_font_sub();
    yn_help_font();
    /* Draw the pictures: the background, the frames and the message box. */
    draw_screen_pictures();
    /* Draw the on-screen keyboard on top, when the list step put it up this frame. */
    if (gKeyboardShown != 0) {
        DispSoftkeyboard(0);
    }
    /* Put the text width setting back as it was. */
    yn_set_halftype(gNetSettingsWork->textMode);
    return 0;
}
