// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > memory cards > save_screens.c */
/* The save screens: the card check at boot, loading, saving and automatic saving. Each screen is a step function run
   once a frame; it starts card jobs (card_jobs.c) and shows a card message (CARD_MSG_* in mcjob.h, with each text in
   English). Many screens end in the shared steps SAVE_STEP_DONE, SAVE_STEP_FAILED and SAVE_STEP_ERROR (save_work.h);
   others end in their own steps. Start with SaveScreen_Run, File 1's screen runner (File 2's is
   SaveScreen_RunF2); Card_SetUpScreen (File 2: Card_SetUpScreenF2) opens a screen. Only screens 1 and 3 (the card
   check and loading) are built for both games. The other screens are each game's own; File 2's message numbers are
   those of its own text table (get_save_screen_text), and each is named in words where it is used. Places on the
   screen are in dots (pixels) of the 640 by 448 picture; frame counts run at 30 a second.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "menu_ver.h"
#include "ctrl_bits.h"
#include "options.h"
#include "cri.h"
#include "sce.h"
#include "mcjob.h"
#include "src/engine/memory_cards/card_jobs.h"
#include "src/engine/memory_cards/save_work.h"

/* Used by the US and PAL code below only. */
void clear_loaded_save(void);
s32 save_screen_clear_name(SaveScreenWork *w);

/* Text colours (red, green, blue, alpha; 0x80 is full). */
#define TEXT_WHITE 0x80808080
#define TEXT_RED 0x80000080

#ifdef VERSION_F2   /* each game's check of a loaded save before it is taken in */
#define restore_loaded_save verify_and_restore_save_sections
#else
#define restore_loaded_save unscramble_and_read_save_image
#endif
#ifdef VERSION_F1_US_V2_00
#define LOAD_LOST_SAVE_MSG CARD_MSG_LOAD_FAILED
#define AUTOLOAD_LOST_SAVE_MSG CARD_MSG_LOAD_FAILED_3
#else
#define LOAD_LOST_SAVE_MSG CARD_MSG_NO_SAVE
#define AUTOLOAD_LOST_SAVE_MSG CARD_MSG_NO_SAVE
#endif

#ifdef VERSION_F1_US
extern u8 gSuspendedGameUnk1B[];    /* saved with the suspended game: a scenario's number, counted from 1 */
s32 func_0037B8D0(s32 n);
#endif

#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
/* Where a card's save keeps a player's name, and the name's size. */
#define SAVE_NAME 0xAF0
#define SAVE_NAME_LENGTH 0x14
#ifdef VERSION_F2_PAL
#define CARD_TEXT_NO_SHADOW 0
#else
#define CARD_TEXT_NO_SHADOW 1
#endif
void set_text_no_shadow(s32 on);
#endif

#ifdef VERSION_F2
#ifdef VERSION_F2_PAL
#define PATCH_TEXT_X 0x3A
#define PATCH_TEXT_Y 0x28
#else
#define PATCH_TEXT_X 0x50
#define PATCH_TEXT_Y 0x8C
#endif

/* Opens a memory card screen (File 2's form of Card_SetUpScreen): clears the card screens' work (in the options' work
   memory: 0x1C0000 bytes in during a game, 0x2BF000 on the menus), splits it into its four buffers, and notes who
   asked (mode) and for what (kind). It picks the save layout: File 1's save (layout 2) for mode 5, else File 2's own
   (layout 0). It notes which part of the save a write puts on the card (writeBack: 0 the main data, 1 the scenario
   save, 2 the update patches). It also places the message box, at x 0x50 (80) and y 0x8C (140) dots for most
   screens, higher (y 0x5C or 0x60, 92 or 96) for mode 3's. SaveScreen_RunF2 then runs the screen each frame.
   In: mode, who opened it: 0 the boot check, 1 the options menu (and the COLLECTION's save), 2 the results screen after
   a scenario, 3 a scenario save (written during play, continued from the select screen), 4 the network screens, 5 the
   COLLECTION's data carry-over between the two games; kind, the job: 0 the boot check, 1 save, 2 load, 3 save once auto
   save is turned on, 5 "save your play so far?". Mode 4 kind 2 also clears the update patch in use.
   Runs when one of those menus opens a card screen; you then see the card message box.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Card_SetUpScreenF2(s32 mode, s32 kind) {
    /* The work goes in the work memory: further in during a game than on the menus. */
    if (gOptions.inGame) {
        gSaveScreenWorkF2 = (SaveScreenWork *)(gOptionsWorkMemory[0] + 0x1C0000);
    } else {
        gSaveScreenWorkF2 = (SaveScreenWork *)(gOptionsWorkMemory[0] + 0x2BF000);
    }
    memset(gSaveScreenWorkF2, 0, sizeof(SaveScreenWork));
    /* Four buffers: 0x100 bytes of notes, then two of 256 KB for the save, then the save pack. */
    gSaveScreenWorkF2->buf0 = (s32)gSaveScreenWorkF2;
    gSaveScreenWorkF2->buf1 = gSaveScreenWorkF2->buf0 + 0x100;
    gSaveScreenWorkF2->buf2 = gSaveScreenWorkF2->buf1 + 0x40000;
    gSaveScreenWorkF2->buf3 = gSaveScreenWorkF2->buf2 + 0x40000;
    gSaveScreenWorkF2->mode = mode;
    gSaveScreenWorkF2->kind = kind;
    gSaveScreenWorkF2->writeBack = 0;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    switch (gSaveScreenWorkF2->mode) {
    case 5:
        McActInit(2);
        break;
    case 6:
        McActInit(1);
        break;
    default:
        McActInit(0);
        break;
    }
#else
    /* The save layout: File 2's own, or File 1's save for the COLLECTION's carry-over (mode 5). */
    if (gSaveScreenWorkF2->mode != 5) {
        McActInit(0);
    } else {
        McActInit(2);
    }
#endif
    /* Where the message box goes and which part a write puts on the card, by who opened the screen and the job. */
    switch (gSaveScreenWorkF2->mode) {
    case 0:
        switch (gSaveScreenWorkF2->kind) {
        case 0:
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x8C;
            break;
        case 1:
        case 2:
            gSaveScreenWorkF2->wide = 1;
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x8C;
            break;
        case 3:
        case 4:
            break;
        }
        break;
    case 1:
        switch (gSaveScreenWorkF2->kind) {
        case 0:
        case 4:
            break;
        case 3:
        case 1:
        case 2:
            gSaveScreenWorkF2->wide = 1;
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x8C;
            break;
        }
        break;
    case 2:
        switch (gSaveScreenWorkF2->kind) {
        case 0:
        case 3:
        case 4:
            break;
        case 1:
        case 2:
            gSaveScreenWorkF2->wide = 1;
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x8C;
            break;
        case 5:
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x8C;
            break;
        }
        break;
    case 3:
        gSaveScreenWorkF2->writeBack = 1;
        switch (gSaveScreenWorkF2->kind) {
        case 0:
        case 3:
            break;
        case 1:
            gSaveScreenWorkF2->wide = 1;
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x5C;
            break;
        case 2:
        case 4:
            gSaveScreenWorkF2->wide = 1;
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x60;
            break;
        }
        break;
    case 4:
        gSaveScreenWorkF2->writeBack = 2;
        switch (gSaveScreenWorkF2->kind) {
        case 0:
        case 3:
        case 4:
            break;
        case 1:
            gSaveScreenWorkF2->wide = 1;
            gSaveScreenWorkF2->x = PATCH_TEXT_X;
            gSaveScreenWorkF2->y = PATCH_TEXT_Y;
            break;
        case 2:
            /* A network load starts with no update patch in use. */
            gSaveScreenWorkF2->x = PATCH_TEXT_X;
            gSaveScreenWorkF2->y = PATCH_TEXT_Y;
            gCurrentUpdatePatch[0] = 0;
            gCurrentUpdatePatchWork[0] = 0;
            gCurrentUpdatePatchInfo[0] = 0;
            break;
        }
        break;
    case 5:
        gSaveScreenWorkF2->writeBack = 0;
        switch (gSaveScreenWorkF2->kind) {
        case 2:
        case 1:
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x8C;
            break;
        }
        break;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    case 6:
        gSaveScreenWorkF2->writeBack = 0;
        gSaveScreenWorkF2->x = 0x50;
        gSaveScreenWorkF2->y = 0x8C;
        break;
#endif
    }
}
#else
#ifdef VERSION_F1_US
#define SAVE_TEXT_X 0x50
#define SAVE_TEXT_BOTTOM_Y 0x108
#else
#define SAVE_TEXT_X 0x68
#define SAVE_TEXT_BOTTOM_Y 0x120
#endif
/* Opens a memory card screen (File 1): clears the card screens' work (in a part of the work memory that depends on
   whether a game is running), splits it into its four buffers, and notes who asked (mode) and for what (kind). It also
   places the message box, in dots on the 640 by 448 screen: a wide box at x 0x68 (104), y 0x8C (140) for most saves
   and loads, the boot check's box low on the screen at x 0x30 (48), y 0x120 (288). SaveScreen_Run then runs the screen
   each frame. In: mode, who opened it: 0 the boot check, 1 the options, 2 the COLLECTION, 3 the select screen or the
   save in the game's own menu (files_and_map_3.c), 4 the network screens; kind, the job: 0 the boot check, 1 save,
   2 load, 3 save once auto save is turned on (options), 4 the suspended game (select screen).
   Runs when one of those menus opens a card screen; you then see the card message box.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Card_SetUpScreen(s32 mode, s32 kind) {
    /* The work goes in the work memory: 0xA0000 in during a game, 0x2BF000 in on the menus. */
    if (gOptions.inGame) {
        gSaveScreenWork = (SaveScreenWork *)(gOptionsWorkMemory[0] + 0xA0000);
    } else {
        gSaveScreenWork = (SaveScreenWork *)(gOptionsWorkMemory[0] + 0x2BF000);
    }
    memset(gSaveScreenWork, 0, sizeof(SaveScreenWork));
    /* Four buffers: 0x100 bytes of notes, then two of 256 KB for the save, then the icon file. */
    gSaveScreenWork->buf0 = (s32)gSaveScreenWork;
    gSaveScreenWork->buf1 = gSaveScreenWork->buf0 + 0x100;
    gSaveScreenWork->buf2 = gSaveScreenWork->buf1 + 0x40000;
    gSaveScreenWork->buf3 = gSaveScreenWork->buf2 + 0x40000;
    gSaveScreenWork->mode = mode;
    gSaveScreenWork->kind = kind;
    McActInit(0);
    /* Where the message box goes, by who opened the screen and the job. */
    switch (gSaveScreenWork->mode) {
    case 0:
        switch (gSaveScreenWork->kind) {
        case 0:
            gSaveScreenWork->x = 0x30;
            gSaveScreenWork->y = SAVE_TEXT_BOTTOM_Y;
            break;
        case 1:
        case 2:
            gSaveScreenWork->wide = 1;
            gSaveScreenWork->x = SAVE_TEXT_X;
            gSaveScreenWork->y = 0x8C;
            break;
        case 3:
        case 4:
            break;
        }
        break;
    case 1:
        switch (gSaveScreenWork->kind) {
        case 0:
        case 4:
            break;
        case 3:
        case 1:
        case 2:
            gSaveScreenWork->wide = 1;
            gSaveScreenWork->x = SAVE_TEXT_X;
            gSaveScreenWork->y = 0x8C;
            break;
        }
        break;
    case 2:
        switch (gSaveScreenWork->kind) {
        case 0:
        case 3:
        case 4:
            break;
        case 1:
        case 2:
            gSaveScreenWork->wide = 1;
            gSaveScreenWork->x = SAVE_TEXT_X;
            gSaveScreenWork->y = 0x8C;
            break;
        }
        break;
    case 3:
        switch (gSaveScreenWork->kind) {
        case 0:
        case 3:
            break;
        case 1:
#ifdef VERSION_F1_US
            gSaveScreenWork->x = SAVE_TEXT_X;
            gSaveScreenWork->y = 0x74;
            break;
#endif
        case 2:
        case 4:
            gSaveScreenWork->x = SAVE_TEXT_X;
            gSaveScreenWork->y = 0x8C;
            break;
        }
        break;
    case 4:
        switch (gSaveScreenWork->kind) {
        case 0:
        case 3:
        case 4:
            break;
        case 1:
        case 2:
            gSaveScreenWork->wide = 1;
            gSaveScreenWork->x = SAVE_TEXT_X;
            gSaveScreenWork->y = 0x8C;
            break;
        }
        break;
    }
}
#endif

#ifdef VERSION_F2

/* File 2's screen 7: saves a scenario's play over what is on the card. It runs when you save during a scenario (mode 3,
   kind 1; opened from the game program's SuspendScreen_Run). It reads the card first: with no save there it asks
   whether to make one; with an unformatted card, whether to format it; when the card already holds a scenario save, it
   shows that save's summary (draw_save_summary_panel) and asks whether to write over it. Then it writes the save's
   scenario part and signs it (a check number so a damaged save can be told). Out: 1 while it runs, 0 when it ends
   (done, failed or an error, each after its message).
   Messages (File 2's text table): 8 "accessing the card", 0xA "no main data: make it?", 0xE "not formatted: format
   it?", 0xF "formatting", 0x14 "saving the main data", 0x3A "this data is already there: write over it?", 0x3B
   "saving", 0x3F "the save is finished"; on a fault 5 "no card", 6 "not formatted", 7 "no main data", 9 "access to the
   card failed", 0x10 "could not format", 0x16 "could not save", 0x17 "not enough free space".
   Buttons: 0x20 the decide button (O) answers, 8 (right) and 4 (left) move between Yes and No, and 0xFFF0 is any
   button but the four directions.

   Steps: 0 read the card; 1 what it found; 2 the question; 4 format; 5 make the save file; 7 write the save; then
   SAVE_STEP_DONE (30 frames, 1 second), SAVE_STEP_FAILED or SAVE_STEP_ERROR (any button ends them). Steps 3 and 6 do
   nothing (no step leads to them).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 SaveScreen_Overwrite(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        /* Step 0: nothing loaded yet is an error; else start reading the card. Runs on into step 1. */
        w->writeBack = 1;
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->step = 1;
        w->msg = CARD_MSG_CHECKING;
        McActSave0Set(w->port, w->buf2, 1);
        McAct_PickExtraFile(1, 0);
        w->wait = 60;
        gSaveJustLoaded[0] = 0;
    case 1:
        /* Step 1: what the card holds. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            w->writeBack = 0;
            w->msg = CARD_MSG_ASK_CREATE;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_CREATE;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            w->writeBack = 0;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_UNFORMATTED:
            w->writeBack = 0;
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            w->writeBack = 0;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            goto write_new;
        case 0:
            McActNewClr();
            if (SaveData_VerifyScenarioPart(w) == 0 && save_block_has_extra_text(w->buf2) != 0) {
                w->msg = CARD_MSG_ASK_OVERWRITE_SCENARIO;
                w->step = 2;
                w->subStep = 1;
                w->question = SAVE_ASK_OVERWRITE;
                w->yesNo = 1;
                w->cursor = 1;
                w->wait = 5;
                w->writeBack = 1;
                McActCheckSet();
                w->cardRemoved = 0;
                register_unique_render_callback_up(draw_save_summary_panel);
            } else {
            /* Code note: one copy of these lines, which other steps jump to (goto), as in the original;
               written out twice the rebuilt code grows (tried). */
            write_new:
                w->writeBack = 1;
                w->step = 7;
                w->msg = CARD_MSG_SAVING_SCENARIO;
                write_and_sign_save_part(w);
                McActSaveSet(w->port, get_card_job_save_block(w, w->writeBack));
                McAct_PickExtraFile(1, 0);
            }
            break;
        case MC_BUSY:
            break;
        default:
        /* Code note: one copy of these lines, which other steps jump to (goto), as in the original;
           written out twice the rebuilt code grows (tried). */
        fail:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_UNFORMATTED;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_NO_SAVE;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM;
                break;
            }
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 2:
        /* Step 2: the question. A pulled-out card fails; O takes the answer; left and right move. */
        switch (w->subStep) {
        case 0:
            McActCheckSet();
            w->cardRemoved = 0;
            w->subStep++;
            break;
        case 1:
            if (McActConChk(0) == 0) {
                unregister_render_callback(draw_save_summary_panel);
                w->cardRemoved = 1;
                w->msg = CARD_MSG_NO_CARD;
                w->step = SAVE_STEP_FAILED;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (decide_button_pressed(w)) {
                request_card_confirm_sound();
                w->yesNo = 0;
                unregister_render_callback(draw_save_summary_panel);
                if (w->cursor == 0) {
                    switch (w->question) {
                    case SAVE_ASK_CREATE:
                        if (McActResult() == MC_UNFORMATTED) {
                            w->writeBack = 0;
                            w->msg = CARD_MSG_ASK_FORMAT;
                            w->step = 2;
                            w->subStep = 1;
                            w->question = SAVE_ASK_FORMAT;
                            w->yesNo = 1;
                            w->cursor = 1;
                            w->wait = 5;
                            w->writeBack = 0;
                            McActCheckSet();
                            w->cardRemoved = 0;
                        } else {
                            w->step = 5;
                            w->msg = CARD_MSG_SAVING;
                            fill_and_sign_save_image(w);
                            McActSaveSet(w->port, w->buf1);
                        }
                        break;
                    case SAVE_ASK_FORMAT:
                        w->step = 4;
                        w->msg = CARD_MSG_FORMATTING;
                        McActFormatSet(w->port);
                        break;
                    case SAVE_ASK_OVERWRITE:
                        w->writeBack = 1;
                        w->step = 7;
                        w->msg = CARD_MSG_SAVING_SCENARIO;
                        write_and_sign_save_part(w);
                        McActSaveSet(w->port, get_card_job_save_block(w, w->writeBack));
                        McAct_PickExtraFile(1, 0);
                        break;
                    }
                    w->wait = w->lastPoll = ps2_v_counter;
                    break;
                }
                return 0;
            }
            if (w->wait != 0) {
                w->wait--;
            } else if (((w->pressed & CTRL_MENU_RIGHT) && w->cursor == 0) ||
                       ((w->pressed & CTRL_MENU_LEFT) && w->cursor == 1)) {
                Sound_PlayCursor();
                w->cursor ^= 1;
                w->wait = 5;
            }
            break;
        }
        break;
    case 3:
        /* Step 3: not used. */
        break;
    case 4:
        /* Step 4: the format's answer. Done: make the save file ("saving the main data"); a failure shows "could not
           format". */
        switch (r = McActResult()) {
        case 0:
            w->step = 5;
            w->msg = CARD_MSG_SAVING;
            fill_and_sign_save_image(w);
            McActSaveSet(w->port, w->buf1);
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_FORMAT_FAILED;
            w->step = SAVE_STEP_FAILED;
            w->error = 1;
            break;
        default:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
        case MC_BUSY:
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 5:
        /* Step 5: the new file's answer; then write the save. */
        switch (r = McActResult()) {
        case 0:
            w->writeBack = 1;
            w->step = 7;
            McActSaveSet(w->port, get_card_job_save_block(w, w->writeBack));
            McAct_PickExtraFile(1, 0);
            w->error = 0;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step = SAVE_STEP_FAILED;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 2;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            break;
        default:
            goto fail;
        case MC_BUSY:
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 6:
        /* Step 6: not used. */
        break;
    case 7:
        /* Step 7: the write's answer: "the save is finished", "could not save", or the card wants formatting. */
        switch (r = McActResult()) {
        case 0:
            w->msg = CARD_MSG_SCENARIO_SAVED;
            w->step = SAVE_STEP_DONE;
            w->error = 0;
            McActNewClr();
            gOptionsUnsaved[0] = 0;
            w->wait = 30;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step = SAVE_STEP_FAILED;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 2;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            break;
        default:
            goto fail;
        case MC_BUSY:
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case SAVE_STEP_DONE:
        /* The end steps: done after 30 frames; failed or an error when a button is pressed. */
        if (--w->wait == 0) {
            return 0;
        }
        break;
    case SAVE_STEP_FAILED:
        if (w->pressed & CTRL_MENU_ANY_BUTTON) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & CTRL_MENU_ANY_BUTTON) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}
#endif

#ifdef VERSION_F2

/* File 2's screen 6: continues a scenario saved on the card. It runs when you pick a saved scenario at the scenario
   select (mode 3, kind 2). It reads the save from the card; when it holds a scenario save it shows that save's
   summary (draw_save_summary_panel) and asks "carry on the game with this data?" (step 10). Yes takes
   the scenario part into the game (load_save_sections_from_block); No ends with nothing loaded. Out: 1 while it runs,
   0 when it ends.
   Buttons: O answers, left and right move between Yes and No, any button but the directions ends an error message.
   Steps: 0 start reading; 1 what the card held; 10 the question; SAVE_STEP_ERROR a message that any button ends.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 SaveScreen_LoadTakeOver(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        /* Step 0: start reading the card's scenario save (extra file 1 of the save). */
        w->step++;
        w->msg = CARD_MSG_CHECKING;
        McActSave0Set(w->port, w->buf2, 1);
        McAct_PickExtraFile(1, 0);
        w->wait = 60;
        gSaveJustLoaded[0] = 0;
        /* fall through */
    case 1:
        /* Step 1: what the card held. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_NO_SCENARIO_SAVE;
            goto failed;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            w->msg = CARD_MSG_LOAD_FAILED_3;
            goto failed;
        case 0:
            McActNewClr();
            if (SaveData_VerifyScenarioPart(w) == 0) {
                /* A scenario save always has the text of its summary, so none is "no scenario saved". */
                if (save_block_has_extra_text(w->buf2) == 0) {
                    MemcardWork.result = MC_BROKEN;
                    w->msg = CARD_MSG_NO_SCENARIO_SAVE;
                    goto failed;
                } else {
                    w->msg = CARD_MSG_ASK_RESUME;
                    w->step = 10;
                    w->yesNo = 1;
                    w->cursor = 1;
                    w->wait = 5;
                    register_unique_render_callback_up(draw_save_summary_panel);
                }
            } else {
                MemcardWork.result = MC_BROKEN;
                w->msg = CARD_MSG_LOAD_FAILED_3;
            /* match: the other failures jump (goto) to this one copy of the two lines, as in the original; with the
               lines written out at each failure the code is 12 instructions longer. */
            failed:
                w->error = 1;
                w->step = SAVE_STEP_ERROR;
            }
            break;
        case MC_BUSY:
            break;
        default:
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_NO_SCENARIO_SAVE;
                break;
            }
            w->error = 1;
            w->step = SAVE_STEP_ERROR;
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 10:
        /* Step 10: "carry on the game with this data?": No ends the screen, Yes takes the scenario in. */
        if (w->pressed & PAD_OK) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                unregister_render_callback(draw_save_summary_panel);
                return 0;
            }
            load_save_sections_from_block(w->buf2);
            gSaveJustLoaded[0] = 1;
            unregister_render_callback(draw_save_summary_panel);
            return 0;
        }
        if (w->wait != 0) {
            w->wait--;
        } else if (((w->pressed & CTRL_MENU_RIGHT) && w->cursor == 0) ||
                   ((w->pressed & CTRL_MENU_LEFT) && w->cursor == 1)) {
            Sound_PlayCursor();
            w->cursor ^= 1;
            w->wait = 5;
        }
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & CTRL_MENU_ANY_BUTTON) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}
#endif

#ifdef VERSION_F2
/* File 2's save screen runner, once a frame while a card screen is up: on the first frame it picks the screen for the
   work's mode and kind (see Card_SetUpScreenF2), loads the save pack (MCICON1.BIN, File 1's, for mode 5's carry-over
   into File 1's save; else MCICON2.BIN, File 2's) and sets the card message and the yes/no choice to be drawn each
   frame; then it runs the screen. It returns 0 when the screen ends, and stops the two drawing jobs. A save or load
   that failed or lost its card goes on to a screen that asks whether to leave.
   Screens (w->state): 1 the boot check; 2 save (SaveScreen_SavingF2); 3 load; 4 the network load, which ends at
   once (func_001C50A0); 5 the network save (SaveScreen_CheckedSave); 6 continue a saved scenario
   (SaveScreen_LoadTakeOver); 7 save a scenario (SaveScreen_Overwrite); 8 "quit without saving?" (card_confirm_msg37);
   9 "quit without loading?" (card_confirm_msg38); 10 carry File 2's COLLECTION data into File 1's save
   (SaveScreen_Rewrite); 11 carry File 1's COLLECTION data into File 2 (SaveScreen_LoadFlags); 12 and 13 the same two
   questions after those (the _twin copies); 14 "save your play so far?" after a scenario
   (card_confirm_msg47_with_list).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 SaveScreen_RunF2(void) {
    SaveScreenWork *w = gSaveScreenWorkF2;
    char *name;

    w->held = gMenuPadHeld[0];
    w->pressed = gMenuPad.pressed;
    w->trigger = gMenuPadRepeat[0] | w->pressed;
    switch (w->state) {
    case 0:
        switch (w->mode) {
        case 0:
            switch (w->kind) {
            case 0:
                w->state = 1;
                break;
            default:
                return 0;
            }
            break;
        case 1:
            switch (w->kind) {
            case 1:
                w->state = 2;
                break;
            case 2:
                w->state = 3;
                break;
            case 3:   /* Code note: kind 3 (save once auto save is on) is listed though it ends like the others; the
                         original lists it */
            default:
                return 0;
            }
            break;
        case 2:
            switch (w->kind) {
            case 1:
                w->state = 2;
                break;
            case 2:
                w->state = 3;
                break;
            case 5:
                w->state = 14;
                break;
            default:
                return 0;
            }
            break;
        case 3:
            switch (w->kind) {
            case 1:
                w->state = 7;
                break;
            case 2:
                w->state = 6;
                break;
            default:
                return 0;
            }
            break;
        case 4:
            switch (w->kind) {
            case 1:
                w->state = 5;
                break;
            case 2:
                w->state = 4;
                break;
            default:
                return 0;
            }
            break;
        case 5:
            switch (w->kind) {
            case 1:
                w->state = 10;
                break;
            case 2:
                w->state = 11;
                break;
            default:
                return 0;
            }
            break;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        case 6:
            w->state = 15;
            break;
#endif
        }
        w->wait = 0;
        w->lastPoll = 0;
        w->port = 0;
        if (w->state != 14) {
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
            switch (w->mode) {
            case 5:
                name = "MCICON1.BIN";
                break;
            case 6:
                name = "CNICON.BIN";
                break;
            default:
                name = "MCICON2.BIN";
                break;
            }
#else
            if (w->mode == 5) {
                name = "MCICON1.BIN";
            } else {
                name = "MCICON2.BIN";
            }
#endif
            read_card_icon_asset(w, w->buf3, name);
        }
        register_unique_render_callback_up(draw_card_screen_message);
        register_unique_render_callback_up(draw_save_yes_no_choice);
        break;
    case 1:
        if (SaveScreen_CheckMemoryCard(w) == 0) {
            goto end;
        }
        break;
    case 2:
        if (SaveScreen_SavingF2(w) == 0) {
            if (w->wide == 0) {
                goto end;
            }
            if (McActResult() == 0 && w->cardRemoved == 0) {
                goto end;
            }
            w->state = 8;
            w->step = 0;
        }
        break;
    case 3:
        if (SaveScreen_Loading(w) == 0) {
            if (w->wide == 0) {
                goto end;
            }
            if (McActResult() == 0 && w->cardRemoved == 0) {
                goto end;
            }
            w->state = 9;
            w->step = 0;
        }
        break;
    case 4:
        if (func_001C50A0(w) == 0) {
            goto end;
        }
        break;
    case 5:
        if (SaveScreen_CheckedSave(w) == 0) {
            goto end;
        }
        break;
    case 6:
        if (SaveScreen_LoadTakeOver(w) == 0) {
            goto end;
        }
        break;
    case 7:
        if (SaveScreen_Overwrite(w) == 0) {
            goto end;
        }
        break;
    case 8:
        if (card_confirm_msg37(w) == 0) {
            goto end;
        }
        break;
    case 9:
        if (card_confirm_msg38(w) == 0) {
            goto end;
        }
        break;
    case 10:
        if (SaveScreen_Rewrite(w) == 0) {
            if (w->wide == 0) {
                goto end;
            }
            if (McActResult() == 0 && w->cardRemoved == 0) {
                goto end;
            }
            w->state = 12;
            w->step = 0;
        }
        break;
    case 11:
        if (SaveScreen_LoadFlags(w) == 0) {
            if (w->wide == 0) {
                goto end;
            }
            if (McActResult() == 0 && w->cardRemoved == 0) {
                goto end;
            }
            w->state = 13;
            w->step = 0;
        }
        break;
    case 12:
        if (card_confirm_msg37_twin(w) == 0) {
            goto end;
        }
        break;
    case 13:
        if (card_confirm_msg38_twin(w) == 0) {
            goto end;
        }
        break;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    case 15:
        if (save_screen_clear_name(w) == 0) {
            goto end;
        }
        break;
#endif
    case 14:
        if (card_confirm_msg47_with_list(w) == 0) {
            goto end;
        }
        return 1;
    }
    McActMain();
    return 1;
end:
    unregister_render_callback(draw_card_screen_message);
    unregister_render_callback(draw_save_yes_no_choice);
    return 0;
}
#endif

/* File 1's memory card screens, once a frame. On the first frame it picks the screen from the mode and kind that
   Card_SetUpScreen noted, and loads the save icon file (MCICON.BIN); then it runs that screen. When a wide save or load
   ends because it failed or the card was pulled out, it asks whether to leave without saving (screen 8) or without
   loading (screen 9). Out: 1 while a screen runs, 0 when it has ended.

   Screens (w->state): 1 the boot check; 2 save; 3 load; 4 automatic save; 5 save after auto save is turned on; 6 load
   from the select screen; 7 load and erase the suspended game; 8 "leave without saving?"; 9 "leave without loading?".
   Kind 1 opens screen 2, or 4 when auto save is on.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 SaveScreen_Run(void) {
    SaveScreenWork *w = gSaveScreenWork;

    /* This frame's buttons: held, newly pressed, and pressed or repeating. */
    w->held = gMenuPadHeld[0];
    w->pressed = gMenuPad.pressed;
    w->trigger = gMenuPadRepeat[0] | w->pressed;
    switch (w->state) {
    case 0:
        /* State 0: pick the screen, then load the icon file. */
        switch (w->mode) {
        case 0:
            switch (w->kind) {
            case 0:
                w->state = 1;
                break;
            default:
                return 0;
            }
            break;
        case 1:
            switch (w->kind) {
            case 1:
                if (gAutosaveOn[0] == 0) {
                    w->state = 2;
                } else {
                    w->state = 4;
                }
                break;
            case 2:
                w->state = 3;
                break;
            case 3:
                w->state = 5;
                break;
            default:
                return 0;
            }
            break;
        case 2:
            switch (w->kind) {
            case 1:
                if (gAutosaveOn[0] == 0) {
                    w->state = 2;
                } else {
                    w->state = 4;
                }
                break;
            case 2:
                w->state = 3;
                break;
            default:
                return 0;
            }
            break;
        case 3:
            switch (w->kind) {
            case 1:
                if (gAutosaveOn[0] == 0) {
                    w->state = 2;
                } else {
                    w->state = 4;
                }
                break;
            case 2:
                w->state = 6;
                break;
            case 4:
                w->state = 7;
                break;
            default:
                return 0;
            }
            break;
        case 4:
            switch (w->kind) {
            case 1:
                if (gAutosaveOn[0] == 0) {
                    w->state = 2;
                } else {
                    w->state = 4;
                }
                break;
            case 2:
                w->state = 3;
                break;
            default:
                return 0;
            }
            break;
        }
        {
            char *name = "MCICON.BIN";
            w->wait = 0;
            w->lastPoll = 0;
            w->port = 0;
            read_card_icon_asset(w, w->buf3, name);
        }
        break;
    case 1:
        /* Each screen runs until it answers 0. Screen 1: the boot check. */
        if (SaveScreen_CheckMemoryCard(w) == 0) {
            return 0;
        }
        break;
    case 2:
        /* Screen 2: save. A failed wide save asks whether to leave (screen 8). */
        if (SaveScreen_Saving(w) == 0) {
        /* Code note: one copy of these lines, which other steps jump to (goto), as in the original;
           written out twice the rebuilt code grows (tried). */
        save_end:
            if (w->wide == 0) {
                return 0;
            }
            if (McActResult() == 0 && w->cardRemoved == 0) {
                return 0;
            }
            w->state = 8;
            w->step = 0;
        }
        break;
    case 3:
        /* Screen 3: load. A failed wide load asks whether to leave (screen 9). */
        if (SaveScreen_Loading(w) == 0) {
            if (w->wide == 0) {
                return 0;
            }
            if (McActResult() == 0 && w->cardRemoved == 0) {
                return 0;
            }
            w->state = 9;
            w->step = 0;
        }
        break;
    case 4:
        /* Screen 4: automatic save; it ends as a save does. */
        if (SaveScreen_AutomaticSave(w) == 0) {
            goto save_end;
        }
        break;
    case 5:
        /* Screen 5: save after auto save was turned on. */
        if (SaveScreen_EnableAutoSave(w) == 0) {
            return 0;
        }
        break;
    case 6:
        /* Screen 6: load from the select screen. */
        if (SaveScreen_LoadFromSelect(w) == 0) {
            return 0;
        }
        break;
    case 7:
        /* Screen 7: load, and erase the suspended game. */
        if (SaveScreen_LoadAndRewrite(w) == 0) {
            return 0;
        }
        break;
    case 8:
        /* Screens 8 and 9: the two "leave?" questions. */
        if (SaveScreen_AskQuitUnsaved(w) == 0) {
            return 0;
        }
        break;
    case 9:
        if (SaveScreen_AskQuitUnloaded(w) == 0) {
            return 0;
        }
        break;
    }
    /* Move the card job on by one step. */
    McActMain();
    return 1;
}

/* The memory card check when the game starts (screen 1): it looks at the card in slot 1 and, when a save is there,
   loads it ("loaded" shows for 60 frames, 2 seconds). When there is no card, no room, or the save is damaged, it asks
   whether to start without saving: Yes starts, No checks again (the cursor starts on No). No save or an unformatted
   card starts at once. Out: 1 while it runs, 0 when the game can go on. Runs every frame of the boot check, before the
   title screen. Buttons: O answers, left and right move between Yes and No.

   Steps: 0 start the check; 1 the check's answer; 2 the load's answer; 3 the question; 4 wait, then end; 5 a message
   that any button ends (nothing leads to this step); 6 (File 2) the update patch file's answer.
   Name: worked out from what it does.

   How the games differ: File 2's check reads the save at once and checks its sections; then it also reads the save's
   update patch file and takes it in (step 6). File 1 loads the save in step 2.

   Games: Both games.
   Versions: Japanese. */
s32 SaveScreen_CheckMemoryCard(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        /* Step 0: start checking the card. Runs on into step 1. */
        w->step = 1;
        w->msg = CARD_MSG_CHECKING;
#ifdef VERSION_F2
        McActSave0Set(w->port, w->buf2, 1);
#else
        McActSave0Set(w->port, w->buf1, 0);
#endif
        /* fall through */
    case 1:
        /* Step 1: what the check found. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_NONE;
            w->step = 4;
            w->wait = 1;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED_START_ANYWAY;
            w->step = 3;
            w->wait = 5;
            w->yesNo = 1;
            w->cursor = 1;
            break;
        case 0:
#ifdef VERSION_F2
            if (verify_and_restore_save_sections(w) == 0) {
                /* The main data is in; now load the update patches (extra file 2 of the save). */
                w->writeBack = 2;
                start_card_job_two(w->port, w->buf2);
                McAct_PickExtraFile(2, 0);
                w->step = 6;
            } else {
                gAutosaveOn[0] = 0;
                w->msg = CARD_MSG_LOAD_FAILED_START_ANYWAY;
                w->step = 3;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
            }
#else
            McActLoadSet(w->port, w->buf2);
            w->step = 2;
            w->msg = CARD_MSG_LOADING;
#endif
            break;
        case MC_BAD_SAVE:
            w->msg = CARD_MSG_CHECK_FAILED_START_ANYWAY;
            w->step = 3;
            w->wait = 5;
            w->yesNo = 1;
            w->cursor = 1;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = 3;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD_START_ANYWAY;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_NONE;
                w->step = 4;
                w->wait = 1;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM_START_ANYWAY;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_NONE;
                w->step = 4;
                w->wait = 1;
                break;
            }
            break;
        }
        break;
    case 2:
        /* Step 2: what the load found; a good save is taken in. */
        switch (r = McActResult()) {
        case 0:
            if (restore_loaded_save(w) == 0) {
                w->msg = CARD_MSG_AUTOLOADED;
                McActNewClr();
                w->step = 4;
                w->error = 0;
                w->wait = 60;
            } else {
                gAutosaveOn[0] = 0;
                w->msg = CARD_MSG_LOAD_FAILED_START_ANYWAY;
                w->step = 3;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
            }
            break;
        case MC_BROKEN:
            w->step = 3;
            w->msg = CARD_MSG_LOAD_FAILED_START_ANYWAY;
            w->wait = 5;
            w->yesNo = 1;
            w->cursor = 1;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = 3;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD_START_ANYWAY;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case CARD_ERR_UNFORMATTED:
#ifndef VERSION_F1_US_V2_00
            case CARD_ERR_NO_SAVE:
#endif
                w->msg = CARD_MSG_NONE;
                w->step = 4;
                w->wait = 1;
                break;
#ifdef VERSION_F1_US_V2_00
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_LOAD_FAILED_START_ANYWAY;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
#endif
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM_START_ANYWAY;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            }
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 3:
        /* Step 3: "start anyway?": O takes the answer (Yes starts, No checks again); left and right move. */
        if (w->pressed & PAD_OK) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                w->step = 0;
            } else {
                w->msg = CARD_MSG_NONE;
                w->step = 4;
                w->wait = 1;
            }
        } else if (w->wait != 0) {
            w->wait--;
        } else if (((w->pressed & CTRL_MENU_RIGHT) && w->cursor == 0) ||
                   ((w->pressed & CTRL_MENU_LEFT) && w->cursor == 1)) {
            Sound_PlayCursor();
            w->cursor ^= 1;
            w->wait = 5;
        }
        break;
    case 4:
        /* Step 4: wait, then end. */
        if (--w->wait == 0) {
            return 0;
        }
        break;
    case 5:
        /* Step 5: any button but the directions ends it. */
        if (w->pressed & CTRL_MENU_ANY_BUTTON) {
            request_card_confirm_sound();
            return 0;
        }
        break;
#ifdef VERSION_F2
    case 6:
        /* Step 6 (File 2): the save's update patch file is being read; a good one is taken in. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_NONE;
            w->step = 4;
            w->wait = 1;
            break;
        case MC_BROKEN:
            w->step = 3;
            w->msg = CARD_MSG_LOAD_FAILED_START_ANYWAY;
            w->wait = 5;
            w->yesNo = 1;
            w->cursor = 1;
            break;
        case 0:
            verify_and_restore_update_patch_block(w);
            /* fall through: a missing or bad patch file does not spoil the load */
        case MC_BAD_SAVE:
        /* match: the "no patch file" answer below jumps (goto) to this one copy of the lines, as in the original; with
           the lines written out there too the code is 10 instructions longer. */
        loaded:
            w->writeBack = 0;
            w->msg = CARD_MSG_AUTOLOADED;
            McActNewClr();
            w->step = 4;
            w->error = 0;
            w->wait = 60;
            break;
        default:
            w->step = 3;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD_START_ANYWAY;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_NONE;
                w->step = 4;
                w->wait = 1;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM_START_ANYWAY;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case CARD_ERR_NO_SAVE:
                goto loaded;
            }
            /* fall through */
        case MC_BUSY:
            break;
        }
        break;
#endif
    }
#ifndef VERSION_F2   /* File 2 draws these elsewhere */
    /* File 1 draws the message and the Yes / No here. */
    draw_card_message(w);
    draw_yes_no_choice(w);
#endif
    return 1;
}

/* Screen 3 (both games), loading: checks the card, asks before loading, loads the save and takes it into the game
   (restore_loaded_save). When no save is there or the card is not usable, it says so. Out: 1 while it runs, 0 when it
   ends.
   Name: worked out from what it does.

   How the games differ: File 2 checks with buffer 2. When it was opened from the options (mode 1), after the load it
   also reads the save's update patch file and takes it in (step 6); 0x20 is its "the load is finished" message.
   Runs every frame while the load screen is up, after you pick Load. Any end message (step 4) also turns automatic
   saving off. Buttons: 0x20 (O) answers, 8 (right) and 4 (left) move, any button but the directions (0xFFF0) ends a
   message.

   Games: Both games.
   Versions: Japanese. */
s32 SaveScreen_Loading(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        /* Step 0: start checking the card. */
        w->step = 1;
        w->msg = CARD_MSG_CHECKING;
#ifdef VERSION_F2
        McActSave0Set(w->port, w->buf2, 0);
#else
        McActSave0Set(w->port, w->buf1, 1);
#endif
    case 1:
        /* Step 1: what the check found. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            w->msg = CARD_MSG_NO_SAVE;
            w->step = 4;
            w->error = 1;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = 4;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_NO_SAVE;
            w->step = 4;
            w->error = 1;
            break;
        case 0:
            w->msg = CARD_MSG_ASK_LOAD;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            w->step++;
            w->subStep = 0;
            break;
        case MC_BAD_SAVE:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = 4;
            w->error = 1;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = 4;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_UNFORMATTED;
                break;
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_NO_SAVE;
                break;
            }
            break;
        }
        break;
    case 2:
        /* Step 2: the question; O on Yes starts the load (File 1: McActLoadSet). */
        switch (w->subStep) {
        case 0:
            McActCheckSet();
            w->cardRemoved = 0;
            w->subStep++;
            break;
        case 1:
            if (McActConChk(0) == 0) {
                w->cardRemoved = 1;
                w->msg = CARD_MSG_NO_CARD;
                w->step = 4;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (w->pressed & PAD_OK) {
                request_card_confirm_sound();
                w->yesNo = 0;
                if (w->cursor == 0) {
#ifdef VERSION_F2
                    start_card_job_two(w->port, w->buf2);
#else
                    McActLoadSet(w->port, w->buf2);
#endif
                    w->step++;
                    w->msg = CARD_MSG_LOADING;
                    break;
                }
                return 0;
            }
            if (w->wait != 0) {
                w->wait--;
            } else if (((w->pressed & CTRL_MENU_RIGHT) && w->cursor == 0) ||
                       ((w->pressed & CTRL_MENU_LEFT) && w->cursor == 1)) {
                Sound_PlayCursor();
                w->cursor ^= 1;
                w->wait = 5;
            }
            break;
        }
        break;
    case 3:
        /* Step 3: the load's answer: take the save in, or say why not. */
        switch (r = McActResult()) {
        case 0:
            if (restore_loaded_save(w) == 0) {
#ifdef VERSION_F2
                if (w->mode == 1) {
                    start_card_job_two(w->port, w->buf2);
                    McAct_PickExtraFile(2, 0);
                    w->step = 6;
                } else {
                    w->msg = CARD_MSG_LOADED;
                    McActNewClr();
                    w->error = 0;
                    w->step = 5;
                }
#else
                w->msg = CARD_MSG_LOADED;
                McActNewClr();
                w->error = 0;
                w->step = 5;
#endif
            } else {
                w->msg = CARD_MSG_LOAD_FAILED;
                w->error = 5;   /* Code note: the original sets 5 here and at once 1 below;
                without this line File 2 rebuilds shorter. */
                w->error = 1;
                w->cardRemoved = 1;
                w->step = 4;
            }
            break;
        case MC_BROKEN:
            w->step = 4;
            w->error = 1;
            w->msg = CARD_MSG_LOAD_FAILED;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = 4;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_UNFORMATTED;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = LOAD_LOST_SAVE_MSG;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM;
                break;
            }
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 4:
        /* Steps 4 and 5: the end messages. Step 4 (a fault) also turns automatic saving off. */
        if (w->pressed & CTRL_MENU_ANY_BUTTON) {
            gAutosaveOn[0] = 0;
            request_card_confirm_sound();
            return 0;
        }
        break;
    case 5:
        if (w->pressed & CTRL_MENU_ANY_BUTTON) {
            request_card_confirm_sound();
            return 0;
        }
        break;
#ifdef VERSION_F2
    case 6:
        /* Step 6 (File 2): the save's update patch file is being read; a good one is taken in. */
        switch (McActResult()) {
        case 0:
            verify_and_restore_update_patch_block(w);
        default:
            w->msg = CARD_MSG_LOADED;
            McActNewClr();
            MemcardWork.result = 0;
            w->error = 0;
            w->step = 5;
        case MC_BUSY:
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
#endif
    }
#ifndef VERSION_F2   /* File 2 draws these elsewhere */
    draw_card_message(w);
    draw_yes_no_choice(w);
#endif
    return 1;
}

/* File 1's screen 7: runs when you answer the select screen's suspended game question. It checks the card and loads
   the save. When the save holds a suspended game, it clears it (gHasSuspendedGame) and writes the save back to the
   card, so the suspended game can be played only once. Out: 1 while it runs, 0 when it ends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 SaveScreen_LoadAndRewrite(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        /* Step 0: start checking the card. */
        w->step++;
        w->msg = CARD_MSG_CHECKING;
#ifndef VERSION_F1_US
        gLoadedSuspendedGame[0] = 0;
#endif
        McActSave0Set(w->port, w->buf1, 1);
        w->wait = 60;
    case 1:
        /* Step 1: the check's answer; start the load. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_NO_SAVE;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case 0:
            McActLoadSet(w->port, w->buf2);
            w->step++;
            w->msg = CARD_MSG_AUTOLOADING;
            McActNewClr();
            break;
        case MC_BUSY:
            break;
        default:
            w->error = r & 0xFF;
            w->step = SAVE_STEP_ERROR;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_NO_SAVE;
                break;
            }
            break;
        }
        break;
    case 2:
        /* Step 2: the load's answer: clear the suspended game and write the save back. */
        switch (r = McActResult()) {
        case 0:
            if (unscramble_and_read_save_image(w) == 0) {
#ifdef VERSION_F1_US
                if (gHasSuspendedGame[0] == 0) {
#else
                if (gLoadedSuspendedGame[0] == 0) {
#endif
                    return 0;
                }
                w->msg = CARD_MSG_AUTOSAVING;
#ifdef VERSION_F1_US
                gSuspendedGameUnk1B[0] = 0;
#endif
                gHasSuspendedGame[0] = 0;
                build_save_image(w);
                McActSaveSet(w->port, w->buf1);
                w->error = 0;
                w->step++;
            } else {
                gAutosaveOn[0] = 0;
                w->msg = CARD_MSG_LOAD_FAILED_3;
                w->error = 5;   /* Code note: the original sets 5 here and at once 1 below;
                without this line File 2 rebuilds shorter. */
                w->error = 1;
                w->step = SAVE_STEP_ERROR;
            }
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_LOAD_FAILED_3;
            w->error = 1;
            w->step = SAVE_STEP_ERROR;
            break;
        case MC_BUSY:
            break;
        default:
        /* Code note: one copy of these lines, which other steps jump to (goto), as in the original;
           written out twice the rebuilt code grows (tried). */
        fail:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_UNFORMATTED;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = LOAD_LOST_SAVE_MSG;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM;
                break;
            }
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 3:
        /* Step 3: the write's answer. */
        switch (r = McActResult()) {
        case 0:
            w->msg = CARD_MSG_AUTOSAVED;
            w->error = 0;
            return 0;
        case MC_BROKEN:
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_UNFORMATTED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BUSY:
            break;
        default:
            goto fail;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & CTRL_MENU_ANY_BUTTON) {
            gAutosaveOn[0] = 0;
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    draw_card_message(w);
    draw_yes_no_choice(w);
    return 1;
}

/* File 1's screen 6: the select screen's load. It checks the card and loads the save, then the select screen reads it.
   With no card, no save or an unformatted card it ends at once with no message. Out: 1 while it runs, 0 when it ends.
   Runs every frame while the select screen loads.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 SaveScreen_LoadFromSelect(SaveScreenWork *w) {
    s32 r;
#ifdef VERSION_F1_US
    s32 scenario;
#endif

    switch (w->step) {
    case 0:
        /* Step 0: start checking the card. */
        w->step++;
        w->msg = CARD_MSG_CHECKING;
#ifndef VERSION_F1_US
        gLoadedSuspendedGame[0] = 0;
#endif
        McActSave0Set(w->port, w->buf1, 1);
        w->wait = 60;
    case 1:
        /* Step 1: the check's answer; start the load. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_NO_SAVE;
            return 0;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case 0:
            McActLoadSet(w->port, w->buf2);
            w->step++;
            w->msg = CARD_MSG_AUTOLOADING;
            McActNewClr();
            break;
        case MC_BUSY:
            break;
        default:
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
            case CARD_ERR_UNFORMATTED:
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                return 0;
            }
            break;
        }
        break;
    case 2:
        /* Step 2: the load's answer. */
        switch (r = McActResult()) {
        case 0:
            if (unscramble_and_read_save_image(w) == 0) {
                w->msg = CARD_MSG_AUTOLOADED;
#ifdef VERSION_F1_US
                scenario = func_0037B8D0(gSuspendedGameUnk1B[0] - 1);
                if (scenario > 0) {
                    gOptions.scenario = scenario;
                } else {
                    gOptions.scenario = 0;
                }
#endif
                return 0;
            }
            gAutosaveOn[0] = 0;
            w->msg = CARD_MSG_LOAD_FAILED_3;
            w->error = 5;   /* Code note: the original sets 5 here and at once 1 below;
            without this line File 2 rebuilds shorter. */
            w->error = 1;
            w->step = SAVE_STEP_ERROR;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_LOAD_FAILED_3;
            w->error = 1;
            w->step = SAVE_STEP_ERROR;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_UNFORMATTED;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = AUTOLOAD_LOST_SAVE_MSG;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM;
                break;
            }
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & CTRL_MENU_ANY_BUTTON) {
            gAutosaveOn[0] = 0;
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    draw_card_message(w);
    draw_yes_no_choice(w);
    return 1;
}

/* Answers 1 when the decide button (0x20, O) is pressed this frame, else 0. In mode 3 (the select screen or the
   game's own menu) it reads the menus' buttons (D_48C020), otherwise the card screen's own.
   Called each frame while a save question waits for its answer.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 decide_button_pressed(SaveScreenWork *w) {
    switch (w->mode) {
    case 3:
        if (D_48C020[0] & 0x20) {
            return 1;
        }
        break;
    default:
        if (w->pressed & PAD_OK) {
            return 1;
        }
        break;
    }
    return 0;
}

#ifdef VERSION_F2
/* File 2's screen 2, saving (case 2 of SaveScreen_RunF2; File 1's is SaveScreen_Saving). It runs every frame after
   you pick Save in the options or answer Yes to "save your play so far?" after a scenario. It checks the card, asks
   before making a save file, formatting, or writing over the save already there, then writes the save's parts and
   signs each (a check number so a damaged save can be told). Out: 1 while it runs, 0 when it ends.
   After a scenario played offline (mode 2 with session mode 0), it first reads the card's save with its scenario
   part (step 0xA), so the summary of a scenario saved there can be shown; and after the main data is written it
   writes the scenario part as a second file (steps 5 and 7).
   Messages (File 2's text table): 8 "accessing the card", 0xA "no main data: make it?", 0xE "not formatted: format
   it?", 0xF "formatting", 0x13 "main data is already there: write over it?", 0x3A "this data is already there: write
   over it?" (with the summary panel), 0x14 "saving the main data", 0x15 "the save is finished"; on a fault 5 "no
   card", 6 "not formatted", 7 "no main data", 9 "access to the card failed", 0x10 "could not format", 0x16 "could not
   save", 0x17 "not enough free space". Buttons: 0x20 (O) answers, 8 (right) and 4 (left) move, any button but the
   directions (0xFFF0) ends the last message.
   Steps: 0 start; 0xA the first read's answer; 1 what the card holds; 2 the question; 4 format; 5 the main write;
   7 the scenario part's write; 6 and SAVE_STEP_ERROR the end messages. Step 3 is not used.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 SaveScreen_SavingF2(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        /* Step 0: start checking the card (and prepare the save's parts). After an offline scenario: read the
           card's save and its scenario part first (step 0xA). Else fill the part to write: the scenario part for
           mode 3, the main data for the others. */
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->step = 1;
        w->msg = CARD_MSG_CHECKING;
        if (w->mode == 2 && get_session_mode_byte() == 0) {
            McActSave0Set(w->port, w->buf2, 1);
            McAct_PickExtraFile(1, 0);
            w->step = 0xA;
        } else {
            McActSave0Set(w->port, w->buf1, 0);
            if (w->mode == 3) {
                w->writeBack = 1;
            } else {
                w->writeBack = 0;
            }
            write_and_sign_save_part(w);
        }
        break;
    case 1:
        /* Step 1: what the card holds: ask to make a save, format, or take over; or write at once. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            fill_and_sign_save_image(w);
            w->msg = CARD_MSG_ASK_CREATE;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_CREATE;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = 6;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            fill_and_sign_save_image(w);
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BAD_SAVE:
        case 0:
            if (w->mode == 3) {
                w->step = 5;
                w->msg = CARD_MSG_SAVING;
                McActSaveSet(w->port, w->buf1);
            } else {
                McActNewClr();
                w->msg = CARD_MSG_ASK_OVERWRITE;
                if (w->mode == 2 && get_session_mode_byte() == 0 && save_block_has_extra_text(w->buf2) != 0) {
                    register_unique_render_callback_up(draw_save_summary_panel);
                    w->msg = CARD_MSG_ASK_OVERWRITE_SCENARIO;
                }
                w->step = 2;
                w->subStep = 1;
                w->question = SAVE_ASK_OVERWRITE;
                w->yesNo = 1;
                w->cursor = 1;
                w->wait = 5;
                McActCheckSet();
                w->cardRemoved = 0;
            }
            break;
        case MC_BUSY:
            break;
        default:
        fail:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_UNFORMATTED;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_NO_SAVE;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM;
                break;
            }
            break;
        }
        break;
    case 2:
        /* Step 2: the question. */
        switch (w->subStep) {
        case 0:
            McActCheckSet();
            w->cardRemoved = 0;
            w->subStep++;
            break;
        case 1:
            if (McActConChk(0) == 0) {
                unregister_render_callback(draw_save_summary_panel);
                w->cardRemoved = 1;
                w->msg = CARD_MSG_NO_CARD;
                w->step = 6;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (decide_button_pressed(w)) {
                unregister_render_callback(draw_save_summary_panel);
                request_card_confirm_sound();
                w->yesNo = 0;
                if (w->cursor == 0) {
                    switch (w->question) {
                    case SAVE_ASK_CREATE:
                        w->step = 5;
                        w->msg = CARD_MSG_SAVING;
                        McActSaveSet(w->port, w->buf1);
                        break;
                    case SAVE_ASK_FORMAT:
                        w->step = 4;
                        w->msg = CARD_MSG_FORMATTING;
                        McActFormatSet(w->port);
                        break;
                    case SAVE_ASK_OVERWRITE:
                        w->step = 5;
                        w->msg = CARD_MSG_SAVING;
                        McActSaveSet(w->port, w->buf1);
                        break;
                    }
                    w->wait = w->lastPoll = ps2_v_counter;
                    break;
                }
                return 0;
            }
            if (w->wait != 0) {
                w->wait--;
            } else if (((w->pressed & CTRL_MENU_RIGHT) && w->cursor == 0) ||
                       ((w->pressed & CTRL_MENU_LEFT) && w->cursor == 1)) {
                Sound_PlayCursor();
                w->cursor ^= 1;
                w->wait = 5;
            }
            break;
        }
        break;
    case 3:
        /* Step 3: not used. */
        break;
    case 4:
        /* Step 4: the format's answer: done, write the save; a failure shows "could not format". */
        switch (r = McActResult()) {
        case 0:
            w->step = 5;
            w->msg = CARD_MSG_SAVING;
            McActSaveSet(w->port, w->buf1);
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_FORMAT_FAILED;
            w->step = 6;
            w->error = 1;
            break;
        default:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
        case MC_BUSY:
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 5:
        /* Step 5: the main write's answer. Done: "the save is finished"; after a scenario played offline (mode 2 or
           3, session mode 0), go on to write the scenario part as well (step 7). */
        switch (r = McActResult()) {
        case 0:
            w->msg = CARD_MSG_SAVED;
            w->step = 6;
            w->error = 0;
            McActNewClr();
            gOptionsUnsaved[0] = 0;
            if ((w->mode == 3 || w->mode == 2) && get_session_mode_byte() == 0) {
                w->step = 7;
                w->msg = CARD_MSG_SAVING;
                McActSaveSet(w->port, w->buf1);
                McAct_PickExtraFile(1, 0);
                w->writeBack = 1;
                write_and_sign_save_part(w);
            }
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step++;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 2;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            break;
        default:
            goto fail;
        case MC_BUSY:
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 6:
        /* Step 6: the end message ("finished" or a fault) stays until any button but the directions. */
        if (w->pressed & CTRL_MENU_ANY_BUTTON) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    case 7:
        /* Step 7: the scenario part's write: "the save is finished", "could not save", or the card wants
           formatting. */
        switch (r = McActResult()) {
        case 0:
            w->msg = CARD_MSG_SAVED;
            w->step = 6;
            w->error = 0;
            McActNewClr();
            gOptionsUnsaved[0] = 0;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step = 6;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 2;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            break;
        default:
            goto fail;
        case MC_BUSY:
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 0xA:
        /* Step 0xA: the first read's answer. Whatever it is (a good read is checked first, so its summary can be
           shown), go back to step 1: check the card again and fill and sign both parts to write, the main data
           (writeBack 0) and the scenario part (writeBack 1). */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
        case MC_BROKEN:
        case MC_BAD_SAVE:
        default:
        /* Code note: one copy of these lines, which case 0 jumps back to (goto), as in the original; written so
           that case 0 runs straight on into them, the rebuilt code differs. */
        write_again:
            w->step = 1;
            w->msg = CARD_MSG_CHECKING;
            McActSave0Set(w->port, w->buf1, 0);
            w->writeBack = 0;
            write_and_sign_save_part(w);
            w->writeBack = 1;
            write_and_sign_save_part(w);
            w->writeBack = 0;
            break;
        case 0:
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
            if (SaveData_VerifyScenarioPart(w) < 0) {
                clear_loaded_save();
            }
#else
            SaveData_VerifyScenarioPart(w);
#endif
            goto write_again;
        case MC_BUSY:
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & CTRL_MENU_ANY_BUTTON) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}
#endif

#ifdef VERSION_F2

/* File 2's screen 11: carries File 1's COLLECTION data into File 2. It runs when you pick DATA CONVERT in the
   COLLECTION and choose to take File 1's data (mode 5, kind 2). It reads File 1's save ("OUTBREAK", the first game)
   from the card, checks it, and adds what it has unlocked (its COLLECTION items) to File 2's own record
   (restore_flag_sets_from_save). Out: 1 while it runs, 0 when it ends.
   Messages (File 2's text table): 0x27 "loading the first OUTBREAK's main data", 0x42 "the first OUTBREAK's COLLECTION
   data was carried over to FILE 2"; on a fault 0x28 "no main data of the first OUTBREAK on the card", 0x29 "no card;
   put in one holding the first OUTBREAK's main data", 0x2A "the first OUTBREAK's main data is damaged", 9 "access to
   the card failed".
   Every ending, the good one too, goes through the message step SAVE_STEP_ERROR with error 1; any button but the
   directions (0xFFF0) closes it and turns automatic saving off.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 SaveScreen_LoadFlags(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        /* Step 0: start reading the card. */
        w->step = 1;
        w->msg = CARD_MSG_RESUMED;
        McActSave0Set(w->port, w->buf2, 1);
    case 1:
        /* Step 1: what the card held. A good save is checked; a sound one has its unlocks added to the game. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_ERASE_SUSPENDED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case 0:
            if (verify_and_restore_flag_block(w) == 0) {
#ifndef VERSION_F2_PAL
                restore_flag_sets_from_save(w);
#endif
                w->msg = 0x42;
            } else {
                w->msg = CARD_MSG_AUTOSAVE_ON;
                MemcardWork.result = MC_BROKEN;
            }
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_ERASING_SUSPENDED;
                break;
            case CARD_ERR_UNFORMATTED:
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_ASK_ERASE_SUSPENDED;
                break;
            }
            break;
        }
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & CTRL_MENU_ANY_BUTTON) {
            gAutosaveOn[0] = 0;
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}

/* File 2's screen 10: carries File 2's COLLECTION data into File 1's save. It runs when you pick DATA CONVERT in the
   COLLECTION and choose to give File 2's data to the first game (mode 5, kind 1). It reads File 1's save ("OUTBREAK")
   from the card and checks it; a sound one is copied with File 2's unlocks added (verify_and_restore_save_block).
   Then it asks "the first OUTBREAK's main data is already there: write over it?" and, on Yes, writes the copy back.
   Out: 1 while it runs, 0 when it ends.
   Messages (File 2's text table): 8 "accessing the card", 0x2C the question, 0x2B "saving the first OUTBREAK's main
   data", 0x15 "the save is finished"; 0x45 "the carry-over was stopped" (No), 0x44 "the card was taken out or put in;
   the carry-over was stopped"; on a fault 0x28 "no main data of the first OUTBREAK", 0x29 "no card", 0x2A "the main
   data is damaged", 9 "access to the card failed", 0x16 "could not save". Buttons: 0x20 (O) answers, 8 (right) and 4
   (left) move, any button but the directions (0xFFF0) ends the last message.
   Steps: 0 start reading; 1 what the card held; 2 the question; 3 the write's answer; SAVE_STEP_ERROR the end
   message (the good ending too).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 SaveScreen_Rewrite(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        /* Step 0: start reading the card. */
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->step = 1;
        w->writeBack = 0;
        w->msg = CARD_MSG_CHECKING;
        McActSave0Set(w->port, w->buf2, 1);
    case 1:
        /* Step 1: what the card held. A sound save: ask the question; a damaged one: say so. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_ERASE_SUSPENDED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case 0:
            if (verify_and_restore_save_block(w) == 0) {
                w->msg = CARD_MSG_NO_CARD_AUTOSAVE_OFF;
                w->step = 2;
                w->yesNo = 1;
                w->cursor = 1;
                w->wait = 5;
                McActCheckSet();
                w->cardRemoved = 0;
            } else {
                w->msg = CARD_MSG_AUTOSAVE_ON;
                w->step = SAVE_STEP_ERROR;
                w->error = 1;
            }
            break;
        case MC_BUSY:
            break;
        default:
        /* Code note: one copy of these lines, which other steps jump to (goto), as in the original;
           written out twice the rebuilt code grows (tried). */
        fail:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_ERASING_SUSPENDED;
                break;
            case CARD_ERR_UNFORMATTED:
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_ASK_ERASE_SUSPENDED;
                break;
            }
            break;
        }
        break;
    case 2:
        /* Step 2: the question. The card taken out stops it; Yes writes the copy back, No stops the carry-over. */
        if (McActConChk(0) == 0) {
            w->yesNo = 0;
            w->cardRemoved = 1;
            w->msg = 0x44;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        }
        if (decide_button_pressed(w)) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 0) {
                w->step = 3;
                w->msg = CARD_MSG_AUTOSAVE_OFF;
                McActSaveSet(w->port, w->buf1);
            } else {
                w->msg = 0x45;
                w->step = SAVE_STEP_ERROR;
                w->error = 1;
            }
        } else if (w->wait != 0) {
            w->wait--;
        } else if (((w->pressed & CTRL_MENU_RIGHT) && w->cursor == 0) ||
                   ((w->pressed & CTRL_MENU_LEFT) && w->cursor == 1)) {
            Sound_PlayCursor();
            w->cursor ^= 1;
            w->wait = 5;
        }
        break;
    case 3:
        /* Step 3 on: the write's answer and the end messages. */
        switch (r = McActResult()) {
        case 0:
            w->msg = CARD_MSG_SAVED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BROKEN:
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        default:
            goto fail;
        case MC_BUSY:
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & CTRL_MENU_ANY_BUTTON) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}
#endif

#ifdef VERSION_F2

/* Draws the card screen's current message, line by line (File 2's form of draw_card_message). It runs every frame
   while a File 2 card screen is up (SaveScreen_RunF2 sets it to run). Each line of the message (File 2's text table)
   is drawn 0x16 (22) dots below the last, in letters 0x14 (20) dots square, starting at the box's place. Marks in the
   text are filled in: "%s" becomes the card slot's number, 1, in red (a full-width Japanese "1" when the language is
   Japanese); "%a" becomes the room the save needs, in KB, in red. A line ending in "%r" adds text 0x1F, "press any
   button", below the message; one ending in "%t" (a message shown while the card works) adds text 0x49, the warning
   not to take out the card or controller or turn the console off. The network screens (mode 4) use their own text
   drawing.
   How the games differ: File 1's form knows no "%t" and adds only the first line of its "press any button".
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_card_screen_message(void) {
    char num[16];
    char *text;
#if !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)
    char *glyphEnd;
#endif
    s32 y;
    char out[80];
    s32 x;
#ifndef VERSION_F2_PAL
    char *end;
#endif
    char *q;
    s32 more;
    char **line;
    char *p;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    char *name;
#endif
    SaveScreenWork *w = gSaveScreenWorkF2;
    char src[80];
    Options *opt = &gOptions;

    /* No message: nothing to draw. Else pick the message's lines, the letter size and white. */
    if (w->msg == 0) {
        return;
    }
    line = get_save_screen_text(w->msg);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    set_text_no_shadow(CARD_TEXT_NO_SHADOW);
#endif
    set_font_square_size(0x14);
    set_active_font_packed_rgba(TEXT_WHITE);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    y = w->y;
    x = w->x;
    more = 0;
#else
    y = w->y;
    more = 0;
    x = w->x;
    glyphEnd = num + 2;
#endif
    /* Each line: copy it, then fill in its marks one at a time, building the finished line in out. */
    while ((text = *line++) != NULL) {
        p = src;
        out[0] = 0;
        strcpy(p, text);
        for (;;) {
            /* "%s": the slot's number, 1, in red. */
            if ((q = strstr(p, gCardTagSlot)) != NULL) {
                *q = 0;
                strcat(out, p);
                strcat(out, gCardColorRed);
                p = q + 2;
                if (opt->language == 0) {
                    strcpy(num, gCardFullWidthOne);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
                    num[2] = 0;
#else
                    *glyphEnd = 0;
#endif
                } else {
                    num[0] = '1';
#ifdef VERSION_F2_PAL
                    num[1] = 0;
#else
                    end = num + 1;
                    *end = 0;
#endif
                }
                strcat(out, num);
                strcat(out, gCardColorWhite);
            } else if ((q = strstr(p, gCardTagClusters)) != NULL) {
                /* "%a": the KB the save needs, in red. */
                *q = 0;
                strcat(out, p);
                strcat(out, gCardColorRed);
                p = q + 2;
                if (opt->language == 0) {
                    copy_three_digit_glyphs(num, w->saveClusters);
#ifdef VERSION_F2_PAL
                    num[6] = 0;
#else
                    end = num + 6;
                    *end = 0;
#endif
                } else {
                    sprintf(num, gCardDecimalFmt, w->saveClusters);
                }
                strcat(out, num);
                strcat(out, gCardColorWhite);
            } else if ((q = strstr(p, gCardTagPressButton)) != NULL) {
                /* "%r": cut it off; "press any button" follows the message. */
                *q = 0;
                more = 1;
            } else if ((q = strstr(p, gTagTimeF2)) != NULL) {
                /* "%t": cut it off; the "do not take the card out" warning follows the message. */
                *q = 0;
                more = 2;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
            } else {
                /* the name in the save; its 20 bytes do not fit in num */
                name = (char *)w->buf2;
                if ((q = strstr(p, "%l")) == NULL) {
                    break;
                }
                *q = 0;
                strcat(out, p);
                strcat(out, "<C3>");
                p = q + 2;
                memset(num, 0, 12);
                memcpy(num, name + SAVE_NAME, SAVE_NAME_LENGTH);
                strcat(out, num);
                strcat(out, gCardColorWhite);
            }
#else
            } else {
                break;
            }
#endif
        }
        /* Draw the finished line, then move down one line. */
        strcat(out, p);
        if (w->mode == 4) {
            draw_tagged_text_front(x, y, out, 0);
        } else {
            draw_color_tagged_text(x, y, out, 0);
        }
        y += 0x16;
    }
    /* The text that follows the message: 0x1F "press any button" or 0x49 the warning, every line of it. */
    if (more != 0) {
        if (more == 1) {
            line = get_save_screen_text(0x1F);
        } else {
            line = get_save_screen_text(0x49);
        }
        while ((text = *line++) != NULL) {
            if (w->mode == 4) {
                draw_tagged_text_front(x, y, text, 0);
            } else {
                draw_color_tagged_text(x, y, text, 0);
            }
            y += 0x16;
        }
    }
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    set_text_no_shadow(0);
#endif
}
#endif

#ifdef VERSION_F2
/* What the card screen shows about a save: the start of its image, after the 0x10-byte header. */
typedef struct {
    s32 frames;         /* play time, in frames (30 a second) */
    u8 unk4;
    u8 difficulty;      /* 0x05: index into the difficulty names (get_difficulty_names) */
    u8 unk6[4];
    u8 extras;          /* 0x0A: the extra rules played with: bit 0 and bit 3 each add a "mode" line */
} SaveSummary;

/* The save image as far as the panel reads it. */
typedef struct {
    u8 header[0x10];
    SaveSummary summary;
    u8 unk1C[0x8390 - 0x1C];
    char comment[3][0x80];  /* the scenario's name, the room's name and the character's name, as text */
} SaveImage;

/* Draws the summary of the scenario save the card holds, below the question about it. It runs every frame while
   File 2 asks whether to write over that save or carry on from it (SaveScreen_Overwrite, SaveScreen_SavingF2,
   SaveScreen_LoadTakeOver set it to run). The lines, each with its label from text 0x41: the difficulty; up to two
   "mode" lines for the extra rules played with (bits 0 and 3 of extras); the scenario's name, the room's name, the
   character; and the play time as hours:minutes:seconds. The panel starts 0x28 (40) dots right of and 0x78 (120)
   dots below the message box, with letters 0x14 (20) dots square and lines 0x14 (20) dots apart.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_save_summary_panel(void) {
    char time[16];
    s32 hours, minutes, seconds;
    SaveScreenWork *w = gSaveScreenWorkF2;
    char (*comment)[0x80] = ((SaveImage *)w->buf2)->comment;
    char **difficulty;
    s32 x, y;
    s32 n;
    s32 frames;
    char **extra;
    SaveSummary *s = &((SaveImage *)w->buf2)->summary;
    char **label;

    /* The first line: "Difficulty:" and the difficulty's name. */
    set_font_square_size(0x14);
    set_active_font_packed_rgba(TEXT_WHITE);
    y = w->y + 0x78;
    x = w->x + 0x28;
    label = get_save_screen_text(0x41);
    difficulty = get_difficulty_names();
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(*label);
    draw_text_at_cursor(difficulty[s->difficulty]);
    label++;
    /* A "mode" line for each extra rule played with (bit 0, bit 3); n counts them. */
    n = 0;
    extra = get_extra_rule_names();
    if (s->extras & 1) {
        y += 0x14;
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(*label);
        draw_text_at_cursor(extra[2]);
        label++;
        n++;
    }
    if (s->extras & 8) {
        y += 0x14;
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(*label);
        draw_text_at_cursor(extra[3]);
        label++;
        n++;
    }
    /* Skip the unused "mode" labels, then the scenario, room and character lines. */
    label += 2 - n;
    set_active_font_cursor_xy(x, y + 0x14);
    draw_text_at_cursor(label[0]);
    draw_text_at_cursor(comment[0]);
    set_active_font_cursor_xy(x, y + 0x28);
    draw_text_at_cursor(label[1]);
    draw_text_at_cursor(comment[1]);
    set_active_font_cursor_xy(x, y + 0x3C);
    draw_text_at_cursor(label[2]);
    draw_text_at_cursor(comment[2]);
    /* The play time: 108,000 frames are an hour, 1,800 a minute, 30 a second; at 1,000 hours or more it shows
       999:59:59. */
    frames = s->frames;
    hours = frames / 108000;
    if (hours > 999) {
        minutes = 59;
        hours = 999;
        seconds = minutes;
    } else {
        frames -= hours * 108000;
        minutes = frames / 1800;
        frames -= minutes * 1800;
        seconds = frames / 30;
    }
    set_active_font_cursor_xy(x, y + 0x50);
    draw_text_at_cursor(label[3]);
    sprintf(time, "%d:%02d:%02d", hours, minutes, seconds);
    draw_text_at_cursor(time);
}
#endif

/* File 1's screen 8: asks whether to leave without saving ("end the game without saving?" during a game). It runs
   every frame after a save failed or its card was taken out. No opens the save screen again (kind 1); Yes ends the
   screen. Buttons: 0x20 (O) answers, 8 (right) and 4 (left) move between Yes and No (the cursor starts on No).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 SaveScreen_AskQuitUnsaved(SaveScreenWork *w) {
    switch (w->step) {
    case 0:
        if (gOptions.inGame == 0) {
            w->msg = CARD_MSG_ASK_QUIT_UNSAVED;
        } else {
            w->msg = CARD_MSG_ASK_QUIT_GAME_UNSAVED;
        }
        w->yesNo = 1;
        w->cursor = 1;
        w->wait = 5;
        w->step++;
    case 1:
        if (w->pressed & PAD_OK) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                Card_SetUpScreen(w->mode, 1);
                return 1;
            }
            return 0;
        }
        if (w->wait != 0) {
            w->wait--;
        } else if (((w->pressed & CTRL_MENU_RIGHT) && w->cursor == 0) ||
                   ((w->pressed & CTRL_MENU_LEFT) && w->cursor == 1)) {
            Sound_PlayCursor();
            w->cursor ^= 1;
            w->wait = 5;
        }
        break;
    }
    draw_card_message(w);
    draw_yes_no_choice(w);
    return 1;
}

/* File 1's screen 9: asks whether to leave without loading. It runs every frame after a load failed or its card was
   taken out. No opens the load screen again (kind 2); Yes ends the screen. Buttons: 0x20 (O) answers, 8 (right) and
   4 (left) move between Yes and No (the cursor starts on No).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 SaveScreen_AskQuitUnloaded(SaveScreenWork *w) {
    switch (w->step) {
    case 0:
        w->msg = CARD_MSG_ASK_QUIT_UNLOADED;
        w->yesNo = 1;
        w->cursor = 1;
        w->wait = 5;
        w->step++;
    case 1:
        if (w->pressed & PAD_OK) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                Card_SetUpScreen(w->mode, 2);
                return 1;
            }
            return 0;
        }
        if (w->wait != 0) {
            w->wait--;
        } else if (((w->pressed & CTRL_MENU_RIGHT) && w->cursor == 0) ||
                   ((w->pressed & CTRL_MENU_LEFT) && w->cursor == 1)) {
            Sound_PlayCursor();
            w->cursor ^= 1;
            w->wait = 5;
        }
        break;
    }
    draw_card_message(w);
    draw_yes_no_choice(w);
    return 1;
}
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
#define CARD_TEXT_JAPANESE language
#else
#define CARD_TEXT_JAPANESE unk3
#endif

/* Draws the card screen's current message, line by line. File 1's screens call it every frame while they are up.
   Each line is drawn 0x16 (22) dots below the last, in letters 0x14 (20) dots square, starting at the box's place.
   "%s" becomes the card slot's number, 1, in red; "%a" the room the save needs, in KB, in red; a line ending in "%r"
   adds "press any button" below the message. The numbers are drawn in full-width Japanese digits when the options'
   byte 3 (gOptions.unk3, not named yet) is 0. The network screens (mode 4) use their own text drawing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void draw_card_message(SaveScreenWork *w) {
    s32 y;
    char *text;
    s32 x;
    char num[16];
    char *glyphEnd;
    char **line;
    s32 more;
    char *end;
    char *q;
    char out[80];
    Options *opt = &gOptions;
    char src[80];
    char *p;

    /* No message: nothing to draw. Else pick the message's lines, the letter size and white. */
    if (w->msg == 0) {
        return;
    }
    line = get_card_message_group(w->msg);
    set_font_square_size(0x14);
    set_active_font_packed_rgba(TEXT_WHITE);
    y = w->y;
    more = 0;
    x = w->x;
    glyphEnd = num + 2;
    /* Each line: copy it, then fill in its marks one at a time, building the finished line in out. */
    while ((text = *line++) != NULL) {
        p = src;
        out[0] = 0;
        strcpy(p, text);
        for (;;) {
            /* "%s": the slot's number, 1, in red. */
            if ((q = strstr(p, gCardTagSlot)) != NULL) {
                *q = 0;
                strcat(out, p);
                strcat(out, gCardColorRed);
                p = q + 2;
                if (opt->CARD_TEXT_JAPANESE == 0) {
                    strcpy(num, gCardFullWidthOne);
                    *glyphEnd = 0;
                } else {
                    num[0] = '1';
                    end = num + 1;
                    *end = 0;
                }
                strcat(out, num);
                strcat(out, gCardColorWhite);
            } else if ((q = strstr(p, gCardTagClusters)) != NULL) {
                /* "%a": the KB the save needs, in red. */
                *q = 0;
                strcat(out, p);
                strcat(out, gCardColorRed);
                p = q + 2;
                if (opt->CARD_TEXT_JAPANESE == 0) {
                    copy_three_digit_glyphs(num, w->saveClusters);
                    end = num + 6;
                    *end = 0;
                } else {
                    sprintf(num, gCardDecimalFmt, w->saveClusters);
                }
                strcat(out, num);
                strcat(out, gCardColorWhite);
            } else if ((q = strstr(p, gCardTagPressButton)) != NULL) {
                /* "%r": cut it off; "press any button" follows the message. */
                *q = 0;
                more = 1;
            } else {
                break;
            }
        }
        /* Draw the finished line, then move down one line. */
        strcat(out, p);
        if (w->mode == 4) {
            draw_tagged_text_front(x, y, out, 0);
        } else {
            draw_color_tagged_text(x, y, out, 0);
        }
        y += 0x16;
    }
    /* "Press any button" below the message, when a line asked for it. */
    if (more) {
        line = get_card_message_group(CARD_MSG_PRESS_ANY_BUTTON);
        if (w->mode == 4) {
            draw_tagged_text_front(x, y, line[0], 0);
        } else {
            draw_color_tagged_text(x, y, line[0], 0);
        }
    }
}

/* Draws the yes/no choice, the chosen one in red.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void draw_yes_no_choice(SaveScreenWork *w) {
    char **m;

    if (w->yesNo == 0) {
        return;
    }
    m = get_card_message_group(CARD_MSG_MENU_LABELS);
    set_font_square_size(0x14);
#ifdef VERSION_F1_US_V2_00
    if (((u8 *)&gOptions)[3] == 2) {    /* UTF-8 text is on: two plain spaces */
        draw_text_at_cursor("  ");
    } else {
        draw_text_at_cursor("\x81\x40");
    }
#else
    draw_text_at_cursor("\x81\x40");    /* a full-width space */
#endif
    if (w->cursor == 0) {
        set_active_font_packed_rgba(TEXT_RED);
    } else {
        set_active_font_packed_rgba(TEXT_WHITE);
    }
    draw_text_at_cursor(m[4]);
    set_active_font_packed_rgba(TEXT_WHITE);
    draw_text_at_cursor(m[6]);
    if (w->cursor == 1) {
        set_active_font_packed_rgba(TEXT_RED);
    } else {
        set_active_font_packed_rgba(TEXT_WHITE);
    }
    draw_text_at_cursor(m[5]);
}

/* Reads the save pack (gSaveIconPackName: the save's icon and file parts) from the disc into buf, waiting until it is
   all read, and takes the save's files from it; returns the card clusters (1 KB each) the save needs. The disc is read
   through ADXF, CRI's file reader (the sound library's own way of reading files); status 3 is "read finished". The
   network screens call it before a save, to show how much room it needs.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 load_network_card_icon_asset(void *buf) {
    char *name = gSaveIconPackName;
    ADXF adxf;

    while ((adxf = ADXF_Open(name, 0)) == 0) {
    }
    ADXF_ReadNw(adxf, ADXF_GetFsizeSct(adxf), buf);
    while (ADXF_GetStat(adxf) != 3) {
    }
    ADXF_Close(adxf);
    return compute_card_clusters_needed((s32 *)buf);
}

/* Loads the file named name (a save pack, MCICON.BIN or its File 2 forms) from the disc into buf, waiting until it is
   all read (status 3, "read finished"), then takes the save's files from it and notes the room the save needs. The
   disc is read through ADXF, CRI's file reader. The card screen runners call it on a screen's first frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void read_card_icon_asset(SaveScreenWork *w, s32 buf, char *name) {
    ADXF adxf;

    while ((adxf = ADXF_Open(name, 0)) == 0) {
    }
    ADXF_ReadNw(adxf, ADXF_GetFsizeSct(adxf), (void *)buf);
    while (ADXF_GetStat(adxf) != 3) {
    }
    ADXF_Close(adxf);
    w->loaded = 1;
    w->saveClusters = compute_card_clusters_needed((s32 *)buf);
}
