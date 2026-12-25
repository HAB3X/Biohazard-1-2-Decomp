// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > memory cards > save_screens.c */
/* The save screens: the card check at boot, loading, saving and automatic saving. Each screen is a step function run
   once a frame; it starts card jobs (card_jobs.c) and shows a card message (CARD_MSG_* in mcjob.h, with each text in
   English). Many screens end in the shared steps SAVE_STEP_DONE, SAVE_STEP_FAILED and SAVE_STEP_ERROR (save_work.h);
   others end in their own steps. Start with SaveScreen_Run, File 1's screen runner (File 2's is
   SaveScreen_RunF2); Card_SetUpScreen (File 2: Card_SetUpScreenF2) opens a screen. Only screens 1 and 3 (the card check
      and
   loading) are built for both games. The other screens are File 1's, except SaveScreen_CheckedSave, File 2's
   screen 5. */
#include "common.h"
#include "options.h"
#include "cri.h"
#include "sce.h"
#include "mcjob.h"
#include "src/engine/memory_cards/card_jobs.h"
#include "src/engine/memory_cards/save_work.h"

/* Text colours (red, green, blue, alpha; 0x80 is full). */
#define TEXT_WHITE 0x80808080
#define TEXT_RED 0x80000080

#ifdef VERSION_F2   /* each game's check of a loaded save before it is taken in */
#define restore_loaded_save verify_and_restore_save_sections
#else
#define restore_loaded_save unscramble_and_read_save_image
#endif

#ifdef VERSION_F2

/* Clears the card work area in the load buffer, lays out its sub-buffers and places the screen's text.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Card_SetUpScreenF2(s32 mode, s32 kind) {
    if (gOptions.inGame) {
        gSaveScreenWorkF2 = (SaveScreenWork *)(gOptionsWorkMemory[0] + 0x1C0000);
    } else {
        gSaveScreenWorkF2 = (SaveScreenWork *)(gOptionsWorkMemory[0] + 0x2BF000);
    }
    memset(gSaveScreenWorkF2, 0, sizeof(SaveScreenWork));
    gSaveScreenWorkF2->buf0 = (s32)gSaveScreenWorkF2;
    gSaveScreenWorkF2->buf1 = gSaveScreenWorkF2->buf0 + 0x100;
    gSaveScreenWorkF2->buf2 = gSaveScreenWorkF2->buf1 + 0x40000;
    gSaveScreenWorkF2->buf3 = gSaveScreenWorkF2->buf2 + 0x40000;
    gSaveScreenWorkF2->mode = mode;
    gSaveScreenWorkF2->kind = kind;
    gSaveScreenWorkF2->writeBack = 0;
    if (gSaveScreenWorkF2->mode != 5) {
        McActInit(0);
    } else {
        McActInit(2);
    }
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
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x8C;
            break;
        case 2:
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x8C;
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
    }
}
#else
/* Opens a memory card screen (File 1): clears the card screens' work (in a part of the work memory that depends on
   whether a game is running), splits it into its four buffers, and notes who asked (mode) and for what (kind). It also
   places the message box: a wide box at (0x68, 0x8C) for most saves and loads, the boot check's box low on the screen
   at (0x30, 0x120). SaveScreen_Run then runs the screen each frame. In: mode, who opened it: 0 the boot check, 1 the
   options, 2 the COLLECTION, 3 the select screen or the save in the game's own menu (files_and_map_3.c), 4 the network
   screens; kind, the job: 1 save, 2 load, 3 save once auto save is turned on (options), 4 the suspended game (select
   screen).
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
            gSaveScreenWork->y = 0x120;
            break;
        case 1:
        case 2:
            gSaveScreenWork->wide = 1;
            gSaveScreenWork->x = 0x68;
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
            gSaveScreenWork->x = 0x68;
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
            gSaveScreenWork->x = 0x68;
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
        case 2:
        case 4:
            gSaveScreenWork->x = 0x68;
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
            gSaveScreenWork->x = 0x68;
            gSaveScreenWork->y = 0x8C;
            break;
        }
        break;
    }
}
#endif

#ifdef VERSION_F2

/* File 2's save that writes over what is on the card. It reads the card first: with no save there it asks whether to
   make one; with an unformatted card, whether to format it; when the card's save holds extra sections (comment text),
   it shows the save's summary and asks whether to take them over. Then it writes and signs the save. Out: 1 while it
   runs, 0 when it ends (done, failed or an error, each after its message).

   Steps: 0 read the card; 1 what it found; 2 the question; 4 format; 5 make the save file; 7 write the save; then
   SAVE_STEP_DONE (30 frames), SAVE_STEP_FAILED or SAVE_STEP_ERROR (any button ends them).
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
        w->msg = 8;
        McActSave0Set(w->port, w->buf2, 1);
        start_save_of_file_n(1, 0);
        w->wait = 60;
        gSaveJustLoaded[0] = 0;
    case 1:
        /* Step 1: what the card holds. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            w->writeBack = 0;
            w->msg = 0xA;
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
            w->msg = 0xE;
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
            w->msg = 9;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            goto write_new;
        case 0:
            McActNewClr();
            if (verify_save_block_84d0(w) == 0 && save_block_has_extra_text(w->buf2) != 0) {
                w->msg = 0x3A;
                w->step = 2;
                w->subStep = 1;
                w->question = SAVE_ASK_TAKE_OVER;
                w->yesNo = 1;
                w->cursor = 1;
                w->wait = 5;
                w->writeBack = 1;
                McActCheckSet();
                w->cardRemoved = 0;
                register_unique_render_callback_up(draw_save_summary_panel);
            } else {
            /* match: (kept this way to rebuild the original exactly) one copy, reached by goto as in the original;
               written out twice it grows (tried) */
            write_new:
                w->writeBack = 1;
                w->step = 7;
                w->msg = 0x3B;
                write_and_sign_save_part(w);
                McActSaveSet(w->port, get_card_job_save_block(w, w->writeBack));
                start_save_of_file_n(1, 0);
            }
            break;
        case MC_BUSY:
            break;
        default:
        /* match: (kept this way to rebuild the original exactly) one copy, reached by goto as in the original; written
           out twice it grows (tried) */
        fail:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = 5;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = 6;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = 7;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = 0x17;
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
                w->msg = 5;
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
                            w->msg = 0xE;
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
                            w->msg = 0x14;
                            fill_and_sign_save_image(w);
                            McActSaveSet(w->port, w->buf1);
                        }
                        break;
                    case SAVE_ASK_FORMAT:
                        w->step = 4;
                        w->msg = 0xF;
                        McActFormatSet(w->port);
                        break;
                    case SAVE_ASK_TAKE_OVER:
                        w->writeBack = 1;
                        w->step = 7;
                        w->msg = 0x3B;
                        write_and_sign_save_part(w);
                        McActSaveSet(w->port, get_card_job_save_block(w, w->writeBack));
                        start_save_of_file_n(1, 0);
                        break;
                    }
                    w->wait = w->lastPoll = ps2_v_counter;
                    break;
                }
                return 0;
            }
            if (w->wait != 0) {
                w->wait--;
            } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
                Sound_PlayCursor();
                w->cursor ^= 1;
                w->wait = 5;
            }
            break;
        }
        break;
    case 3:
        /* Steps 3 and 4: the format's answer; then make the save file. */
        break;
    case 4:
        switch (r = McActResult()) {
        case 0:
            w->step = 5;
            w->msg = 0x14;
            fill_and_sign_save_image(w);
            McActSaveSet(w->port, w->buf1);
            break;
        case MC_BROKEN:
            w->msg = 0x10;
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
            start_save_of_file_n(1, 0);
            w->error = 0;
            break;
        case MC_BROKEN:
            w->msg = 0x16;
            w->step = SAVE_STEP_FAILED;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = 0xE;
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
        /* Steps 6 and 7: the write's answer: done, failed, or the card wants formatting. */
        break;
    case 7:
        switch (r = McActResult()) {
        case 0:
            w->msg = 0x3F;
            w->step = SAVE_STEP_DONE;
            w->error = 0;
            McActNewClr();
            gOptionsUnsaved[0] = 0;
            w->wait = 30;
            break;
        case MC_BROKEN:
            w->msg = 0x16;
            w->step = SAVE_STEP_FAILED;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = 0xE;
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
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}
#endif

#ifdef VERSION_F2

/* File 2's load that takes over the card's extra sections: it reads the save from the card and, after asking, takes its
   extra sections into the game. Out: 1 while it runs, 0 when it ends.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 SaveScreen_LoadTakeOver(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        /* Step 0: start reading the card. */
        w->step++;
        w->msg = 8;
        McActSave0Set(w->port, w->buf2, 1);
        start_save_of_file_n(1, 0);
        w->wait = 60;
        gSaveJustLoaded[0] = 0;
    case 1:
        /* Step 1 on: the card's answer, the question, and taking the sections over. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = 0x40;
            goto failed;
        case MC_BROKEN:
            w->msg = 9;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            w->msg = 0x34;
            goto failed;
        case 0:
            McActNewClr();
            if (verify_save_block_84d0(w) == 0) {
                if (save_block_has_extra_text(w->buf2) == 0) {
                    MemcardWork.result = MC_BROKEN;
                    w->msg = 0x40;
                    goto failed;
                } else {
                    w->msg = 0x18;
                    w->step = 0xA;
                    w->yesNo = 1;
                    w->cursor = 1;
                    w->wait = 5;
                    register_unique_render_callback_up(draw_save_summary_panel);
                }
            } else {
                MemcardWork.result = MC_BROKEN;
                w->msg = 0x34;
            /* match: (kept this way to rebuild the original exactly) one copy, reached by goto as in the original;
               written out twice it grows (tried) */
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
                w->msg = 5;
                break;
            case CARD_ERR_UNFORMATTED:
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                w->msg = 0x40;
                break;
            }
            w->error = 1;
            w->step = SAVE_STEP_ERROR;
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 0xA:
        if (w->pressed & 0x20) {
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
        } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
            Sound_PlayCursor();
            w->cursor ^= 1;
            w->wait = 5;
        }
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}
#endif

#ifdef VERSION_F2
/* File 2's save screen runner, once a frame: first picks the screen for the work's mode (0 to 5) and kind and shows
   the card message and the yes/no choice, then runs the screen; returns 0 when the screen ends, and takes the two
   drawing steps away. A save or load that failed or lost its card goes on to a screen that asks whether to leave.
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
            case 3:   /* match: (kept this way to rebuild the original exactly) named, though it does what the others do
            */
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
        }
        w->wait = 0;
        w->lastPoll = 0;
        w->port = 0;
        if (w->state != 14) {
            if (w->mode == 5) {
                name = "MCICON1.BIN";
            } else {
                name = "MCICON2.BIN";
            }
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
        /* match: (kept this way to rebuild the original exactly) one copy, reached by goto as in the original; written
           out twice it grows (tried) */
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
        if (SaveScreen_ConfirmedSave(w) == 0) {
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
   loads it ("loaded" shows for 60 frames). When there is no card, no room, or the save is damaged, it asks whether to
   start without saving: Yes starts, No checks again (the cursor starts on No). No save or an unformatted card starts at
   once. Out: 1 while it runs, 0 when the game can go on.

   Steps: 0 start the check; 1 the check's answer; 2 the load's answer; 3 the question; 4 wait, then end; 5 a message
   that any button ends.
   Name: worked out from what it does.

   How the games differ: File 2 checks the loaded save's sections and writes it back to the card (step 6); File 1 loads
   it in step 2.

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
    case 1:
        /* Step 1: what the check found. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = 0;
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
                w->writeBack = 2;
                start_card_job_two(w->port, w->buf2);
                start_save_of_file_n(2, 0);
                w->step = 6;
            } else {
                gAutosaveOn[0] = 0;
                w->msg = 0x39;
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
                w->msg = 0;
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
                w->msg = 0;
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
            case CARD_ERR_NO_SAVE:
                w->msg = 0;
                w->step = 4;
                w->wait = 1;
                break;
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
        if (w->pressed & 0x20) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                w->step = 0;
            } else {
                w->msg = 0;
                w->step = 4;
                w->wait = 1;
            }
        } else if (w->wait != 0) {
            w->wait--;
        } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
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
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
        break;
#ifdef VERSION_F2
    case 6:     /* the save just loaded is being written back */
        /* Step 6 (File 2): the loaded save is being written back. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = 0;
            w->step = 4;
            w->wait = 1;
            break;
        case MC_BROKEN:
            w->step = 3;
            w->msg = 0x39;
            w->wait = 5;
            w->yesNo = 1;
            w->cursor = 1;
            break;
        case 0:
            verify_and_restore_update_patch_block(w);
        case MC_BAD_SAVE:
        /* match: (kept this way to rebuild the original exactly) one copy, reached by goto as in the original; written
           out twice it grows (tried) */
        written:
            w->writeBack = 0;
            w->msg = 0x1A;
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
                w->msg = 0x1C;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = 0;
                w->step = 4;
                w->wait = 1;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = 0x1D;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case CARD_ERR_NO_SAVE:
                goto written;
            }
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

   How the games differ: File 2 checks with buffer 2 and, after loading, writes the save back to the card (step 6).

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
            if (w->pressed & 0x20) {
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
            } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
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
                    start_save_of_file_n(2, 0);
                    w->step = 6;
                } else {
                    w->msg = 0x20;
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
                w->error = 5;   /* match: (kept this way to rebuild the original exactly) a dead store the original has;
                without it File 2 is two instructions short */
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
    case 4:
        /* Steps 4 and 5: the end messages. */
        if (w->pressed & 0xFFF0) {
            gAutosaveOn[0] = 0;
            request_card_confirm_sound();
            return 0;
        }
        break;
    case 5:
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
        break;
#ifdef VERSION_F2
    case 6:     /* the save just loaded is being written back */
        /* Step 6 (File 2): the loaded save is being written back. */
        switch (McActResult()) {
        case 0:
            verify_and_restore_update_patch_block(w);
        default:
            w->msg = 0x20;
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

/* File 1's screen 7, from the select screen's suspended game question: checks the card and loads the save. When the
   save holds a suspended game, it clears it (gHasSuspendedGame) and writes the save back, so the suspended game is used
   up either way. Out: 1 while it runs, 0 when it ends.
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
        gLoadedSuspendedGame[0] = 0;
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
                if (gLoadedSuspendedGame[0] == 0) {
                    return 0;
                }
                w->msg = CARD_MSG_AUTOSAVING;
                gHasSuspendedGame[0] = 0;
                build_save_image(w);
                McActSaveSet(w->port, w->buf1);
                w->error = 0;
                w->step++;
            } else {
                gAutosaveOn[0] = 0;
                w->msg = CARD_MSG_LOAD_FAILED_3;
                w->error = 5;   /* match: (kept this way to rebuild the original exactly) a dead store the original has;
                without it File 2 is two instructions short */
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
        /* match: (kept this way to rebuild the original exactly) one copy, reached by goto as in the original; written
           out twice it grows (tried) */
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
        if (w->pressed & 0xFFF0) {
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
   Out: 1 while it runs, 0 when it ends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 SaveScreen_LoadFromSelect(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        /* Step 0: start checking the card. */
        w->step++;
        w->msg = CARD_MSG_CHECKING;
        gLoadedSuspendedGame[0] = 0;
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
                return 0;
            }
            gAutosaveOn[0] = 0;
            w->msg = CARD_MSG_LOAD_FAILED_3;
            w->error = 5;   /* match: (kept this way to rebuild the original exactly) a dead store the original has;
            without it File 2 is two instructions short */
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
    case SAVE_STEP_ERROR:
        if (w->pressed & 0xFFF0) {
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

/* 1 when the decide button (0x20) is pressed: the menu buttons in mode 3, otherwise the work's own.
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
        if (w->pressed & 0x20) {
            return 1;
        }
        break;
    }
    return 0;
}

#ifdef VERSION_F2
/* File 2's screen 2, saving (case 2 of SaveScreen_RunF2; File 1's is SaveScreen_Saving). It checks the card, asks
   before making a save file, formatting, or taking over the card's extra sections, then writes and signs the save's
   parts. Out: 1 while it runs, 0 when it ends.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 SaveScreen_SavingF2(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        /* Step 0: start checking the card (and prepare the save's parts). */
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->step = 1;
        w->msg = 8;
        if (w->mode == 2 && get_session_mode_byte() == 0) {
            McActSave0Set(w->port, w->buf2, 1);
            start_save_of_file_n(1, 0);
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
            w->msg = 0xA;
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
            w->msg = 9;
            w->step = 6;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            fill_and_sign_save_image(w);
            w->msg = 0xE;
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
                w->msg = 0x14;
                McActSaveSet(w->port, w->buf1);
            } else {
                McActNewClr();
                w->msg = 0x13;
                if (w->mode == 2 && get_session_mode_byte() == 0 && save_block_has_extra_text(w->buf2) != 0) {
                    register_unique_render_callback_up(draw_save_summary_panel);
                    w->msg = 0x3A;
                }
                w->step = 2;
                w->subStep = 1;
                w->question = SAVE_ASK_TAKE_OVER;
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
                w->msg = 5;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = 6;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = 7;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = 0x17;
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
                w->msg = 5;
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
                        w->msg = 0x14;
                        McActSaveSet(w->port, w->buf1);
                        break;
                    case SAVE_ASK_FORMAT:
                        w->step = 4;
                        w->msg = 0xF;
                        McActFormatSet(w->port);
                        break;
                    case SAVE_ASK_TAKE_OVER:
                        w->step = 5;
                        w->msg = 0x14;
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
            } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
                Sound_PlayCursor();
                w->cursor ^= 1;
                w->wait = 5;
            }
            break;
        }
        break;
    case 3:
        /* Steps 3 and 4: format, then make the save file. */
        break;
    case 4:
        switch (r = McActResult()) {
        case 0:
            w->step = 5;
            w->msg = 0x14;
            McActSaveSet(w->port, w->buf1);
            break;
        case MC_BROKEN:
            w->msg = 0x10;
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
        /* Step 5: write the save's parts. */
        switch (r = McActResult()) {
        case 0:
            w->msg = 0x15;
            w->step = 6;
            w->error = 0;
            McActNewClr();
            gOptionsUnsaved[0] = 0;
            if ((w->mode == 3 || w->mode == 2) && get_session_mode_byte() == 0) {
                w->step = 7;
                w->msg = 0x14;
                McActSaveSet(w->port, w->buf1);
                start_save_of_file_n(1, 0);
                w->writeBack = 1;
                write_and_sign_save_part(w);
            }
            break;
        case MC_BROKEN:
            w->msg = 0x16;
            w->step++;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = 0xE;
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
        /* Step 6: done. */
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    case 7:
        /* Step 7: the write's answer. */
        switch (r = McActResult()) {
        case 0:
            w->msg = 0x15;
            w->step = 6;
            w->error = 0;
            McActNewClr();
            gOptionsUnsaved[0] = 0;
            break;
        case MC_BROKEN:
            w->msg = 0x16;
            w->step = 6;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = 0xE;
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
        /* Step 0xA: write the save's second part. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
        case MC_BROKEN:
        case MC_BAD_SAVE:
        default:
        /* match: (kept this way to rebuild the original exactly) one copy, which case 0 jumps back to (written as a
           fall-through from case 0 the step switch's branches all change) */
        write_again:
            w->step = 1;
            w->msg = 8;
            McActSave0Set(w->port, w->buf1, 0);
            w->writeBack = 0;
            write_and_sign_save_part(w);
            w->writeBack = 1;
            write_and_sign_save_part(w);
            w->writeBack = 0;
            break;
        case 0:
            verify_save_block_84d0(w);
            goto write_again;
        case MC_BUSY:
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}
#endif

#ifdef VERSION_F2

/* File 2: loads the flag block from the card and takes its flag sets into the game. Out: 1 while it runs, 0 when it
   ends.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 SaveScreen_LoadFlags(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        /* Step 0: start reading the card. */
        w->step = 1;
        w->msg = 0x27;
        McActSave0Set(w->port, w->buf2, 1);
    case 1:
        /* Step 1: check the block and take the flags in. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = 0x28;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BROKEN:
            w->msg = 9;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case 0:
            if (verify_and_restore_flag_block(w) == 0) {
                restore_flag_sets_from_save(w);
                w->msg = 0x42;
            } else {
                w->msg = 0x2A;
                MemcardWork.result = MC_BROKEN;
            }
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            w->msg = 9;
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
                w->msg = 0x29;
                break;
            case CARD_ERR_UNFORMATTED:
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                w->msg = 0x28;
                break;
            }
            break;
        }
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & 0xFFF0) {
            gAutosaveOn[0] = 0;
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}

/* File 2: loads the save block from the card, asks, and writes it back. Out: 1 while it runs, 0 when it ends.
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
        w->msg = 8;
        McActSave0Set(w->port, w->buf2, 1);
    case 1:
        /* Step 1: check the block, then ask. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = 0x28;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BROKEN:
            w->msg = 9;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            w->msg = 9;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case 0:
            if (verify_and_restore_save_block(w) == 0) {
                w->msg = 0x2C;
                w->step = 2;
                w->yesNo = 1;
                w->cursor = 1;
                w->wait = 5;
                McActCheckSet();
                w->cardRemoved = 0;
            } else {
                w->msg = 0x2A;
                w->step = SAVE_STEP_ERROR;
                w->error = 1;
            }
            break;
        case MC_BUSY:
            break;
        default:
        /* match: (kept this way to rebuild the original exactly) one copy, reached by goto as in the original; written
           out twice it grows (tried) */
        fail:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = 0x29;
                break;
            case CARD_ERR_UNFORMATTED:
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                w->msg = 0x28;
                break;
            }
            break;
        }
        break;
    case 2:
        /* Step 2: the answer: write the save back. */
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
                w->msg = 0x2B;
                McActSaveSet(w->port, w->buf1);
            } else {
                w->msg = 0x45;
                w->step = SAVE_STEP_ERROR;
                w->error = 1;
            }
        } else if (w->wait != 0) {
            w->wait--;
        } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
            Sound_PlayCursor();
            w->cursor ^= 1;
            w->wait = 5;
        }
        break;
    case 3:
        /* Step 3 on: the write's answer and the end messages. */
        switch (r = McActResult()) {
        case 0:
            w->msg = 0x15;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BROKEN:
        case MC_UNFORMATTED:
            w->msg = 0x16;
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
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}
#endif

#ifdef VERSION_F2

/* File 2's form of draw_card_message, for the card screen on show: it also takes the %t mark, and draws every line
   of the text that follows.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_card_screen_message(void) {
    char num[16];
    char *text;
    char *glyphEnd;
    s32 y;
    char out[80];
    s32 x;
    char *end;
    char *q;
    s32 more;
    char **line;
    char *p;
    SaveScreenWork *w = gSaveScreenWorkF2;
    char src[80];
    Options *opt = &gOptions;

    if (w->msg == 0) {
        return;
    }
    line = get_save_screen_text(w->msg);
    set_font_square_size(0x14);
    set_active_font_packed_rgba(TEXT_WHITE);
    y = w->y;
    more = 0;
    x = w->x;
    glyphEnd = num + 2;
    while ((text = *line++) != NULL) {
        p = src;
        out[0] = 0;
        strcpy(p, text);
        for (;;) {
            if ((q = strstr(p, gCardTagSlot)) != NULL) {
                *q = 0;
                strcat(out, p);
                strcat(out, gCardColorRed);
                p = q + 2;
                if (opt->language == 0) {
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
                *q = 0;
                strcat(out, p);
                strcat(out, gCardColorRed);
                p = q + 2;
                if (opt->language == 0) {
                    copy_three_digit_glyphs(num, w->saveClusters);
                    end = num + 6;
                    *end = 0;
                } else {
                    sprintf(num, gCardDecimalFmt, w->saveClusters);
                }
                strcat(out, num);
                strcat(out, gCardColorWhite);
            } else if ((q = strstr(p, gCardTagPressButton)) != NULL) {
                *q = 0;
                more = 1;
            } else if ((q = strstr(p, gTagTimeF2)) != NULL) {
                *q = 0;
                more = 2;
            } else {
                break;
            }
        }
        strcat(out, p);
        if (w->mode == 4) {
            draw_tagged_text_front(x, y, out, 0);
        } else {
            draw_color_tagged_text(x, y, out, 0);
        }
        y += 0x16;
    }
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
}
#endif

#ifdef VERSION_F2
/* What the card screen shows about a save: the start of its image, after the 0x10-byte header. */
typedef struct {
    s32 frames;         /* play time, 30 to the second */
    u8 unk4;
    u8 difficulty;      /* 0x05: index into the difficulty names (get_difficulty_names) */
    u8 unk6[4];
    u8 extras;          /* 0x0A: bits 0 and 3 add a line each */
} SaveSummary;

/* The save image as far as the panel reads it. */
typedef struct {
    u8 header[0x10];
    SaveSummary summary;
    u8 unk1C[0x8390 - 0x1C];
    char comment[3][0x80];
} SaveImage;

/* Draws the panel about the save being asked about: who, what it holds, three comment lines and the play time.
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

/* File 1's screen 8: asks whether to leave without saving. No opens the save screen again
   (kind 1); Yes ends the screen.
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
        if (w->pressed & 0x20) {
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
        } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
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

/* File 1's screen 9: asks whether to leave without loading. No opens the load screen again
   (kind 2); Yes ends the screen.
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
        if (w->pressed & 0x20) {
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
        } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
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

/* Draws the current message. "%s" becomes slot 1, "%a" the save's size in clusters, and "%r"
   ends the line with a "press a button" line after the message.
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
    while ((text = *line++) != NULL) {
        p = src;
        out[0] = 0;
        strcpy(p, text);
        for (;;) {
            if ((q = strstr(p, gCardTagSlot)) != NULL) {
                *q = 0;
                strcat(out, p);
                strcat(out, gCardColorRed);
                p = q + 2;
                if (opt->unk3 == 0) {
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
                *q = 0;
                strcat(out, p);
                strcat(out, gCardColorRed);
                p = q + 2;
                if (opt->unk3 == 0) {
                    copy_three_digit_glyphs(num, w->saveClusters);
                    end = num + 6;
                    *end = 0;
                } else {
                    sprintf(num, gCardDecimalFmt, w->saveClusters);
                }
                strcat(out, num);
                strcat(out, gCardColorWhite);
            } else if ((q = strstr(p, gCardTagPressButton)) != NULL) {
                *q = 0;
                more = 1;
            } else {
                break;
            }
        }
        strcat(out, p);
        if (w->mode == 4) {
            draw_tagged_text_front(x, y, out, 0);
        } else {
            draw_color_tagged_text(x, y, out, 0);
        }
        y += 0x16;
    }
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
    draw_text_at_cursor("\x81\x40");    /* a full-width space */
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

/* Reads the save pack (gSaveIconPackName) into buf, waiting for it, and takes the save's files from it; returns the
   card clusters the save needs (the network screens keep it).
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

/* Loads file name into buf through ADXF, waiting for it, then takes the save's files from it.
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
