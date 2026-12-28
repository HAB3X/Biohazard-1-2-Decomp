/* BOTH GAMES | engine > memory cards > save_screens_saving.c */
/* The memory card screens that save the game, one frame at a time: File 1's "save your game" screen
   (SaveScreen_Saving), its save after the player says yes (SaveScreen_EnableAutoSave) and its automatic save
   (SaveScreen_AutomaticSave), and File 2's saving screen (SaveScreen_CheckedSave). Card work takes many frames, so each
   piece is started as a job (the McAct...Set calls) and the frames after it ask McActResult whether it has finished
   (MC_BUSY: not yet). SaveScreen_Saving's opening explains the steps in full; the others follow the same plan.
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

#ifdef VERSION_F2

/* File 2's saving screen (screen 5; its runner is SaveScreen_RunF2): checks the memory card, asks before making a new
   save or formatting the card, then writes the save's update patch part (writeBack 2). Runs once a frame while the
   screen is up, when the network screens save to the card (mode 4, kind 1). In: w, the save screens' notes (which
   message is up, where the cursor is, the buttons pressed this frame...). Returns 1 while the screen is still up, 0
   once it has closed. Answering No (or pulling the card out) marks the card job as failed (MC_BROKEN), so the
   network screen knows nothing was saved.
   Name: worked out from what it does.

   Steps (w->step), as File 1's SaveScreen_Saving: 0 starts the check; 1 waits for it, then asks (2), writes at once (5)
   or shows an error; 2 the Yes / No question; 4 formats; 5 writes; 6 and SAVE_STEP_ERROR show the last message until a
   button is pressed. Step 3 does nothing.

   Games: File 2 only.
   Versions: Japanese. */
s32 SaveScreen_CheckedSave(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        /* Step 0: nothing loaded to save is an error; else start the check and fill in a part of the save
           (write_and_sign_save_part). */
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->step = 1;
        McActSave0Set(w->port, w->buf1, 0);
        w->writeBack = 2;
        write_and_sign_save_part(w);
        break;
    case 1:
        /* Step 1: what did the check find? */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            /* No save on the card: fill in the whole save and ask "create it?" (cursor on No). */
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
            /* The card could not be read: "checking the card failed", wait for a button. */
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = 6;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            /* An unformatted card: fill in the whole save and ask "format it?". */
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
        /* A save there already: write over it at once (no question in File 2). */
        case MC_BAD_SAVE:
        case 0:
            w->step = 5;
            w->msg = CARD_MSG_SAVING;
            McActSaveSet(w->port, w->buf1);
            McAct_PickExtraFile(2, 0);
            break;
        case MC_BUSY:
            /* Still checking: look again next frame. */
            break;
        default:
            /* Any other answer is a card problem: show its message (no card, not formatted, no save, no room). */
        /* Code note: one copy, which other steps jump to (goto), as in the original (tried). */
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
        /* Step 2: the Yes / No question. Part 0 starts the job that watches for the card being pulled out. */
        switch (w->subStep) {
        case 0:
            McActCheckSet();
            w->cardRemoved = 0;
            w->subStep++;
            break;
        case 1:
            /* Card pulled out: take the question away, say "no memory card", wait for a button. */
            if (McActConChk(0) == 0) {
                unregister_render_callback(draw_save_summary_panel);
                MemcardWork.result = MC_BROKEN;
                w->cardRemoved = 1;
                w->msg = CARD_MSG_NO_CARD;
                w->step = 6;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            /* Confirm pressed: Yes formats (4) or writes (5); No marks the job failed and closes the screen. */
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
                MemcardWork.result = MC_BROKEN;
                return 0;
            }
            /* Left and right move the cursor between Yes and No (5 frames apart). */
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
        break;
    case 4:
        /* Step 4: the format. Done: write the save (5); failed: "the card could not be formatted". */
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
        /* Step 5: the write. Done: "the save is finished"; failed: "could not save"; card unformatted: ask "format
           it?". */
        switch (r = McActResult()) {
        case 0:
            w->msg = CARD_MSG_SAVED;
            w->step = 6;
            w->error = 0;
            McActNewClr();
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
        /* Steps 6 and SAVE_STEP_ERROR: the last message stays until any button (0xFFF0) is pressed. */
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
#else
/* The steps of File 1's saving screen (SaveScreen_Saving), kept in the screen's notes as w->step. */
enum SavingStep {
    SAVING_STEP_START = 0,       /* begin checking the memory card */
    SAVING_STEP_CHECK = 1,       /* wait for the check; choose what to ask */
    SAVING_STEP_ASK = 2,         /* a Yes / No question is up */
    SAVING_STEP_CHECK_AGAIN = 3, /* a second check; nothing in this function chooses it */
    SAVING_STEP_FORMAT = 4,      /* the card is being formatted */
    SAVING_STEP_WRITE = 5,       /* the save is being written */
    SAVING_STEP_RESULT = 6       /* "saved" or a failure message; any button leaves */
};

/* SaveScreen_Saving: the "save your game" screen, one frame at a time.

   What the player sees. After choosing to save, a box says "Checking the memory card". Then one of three questions
   with Yes and No: "No save data. Create it?", "The card is not formatted. Format it?" or "Overwrite the save
   data?". After Yes: "Formatting" (if needed), "Saving. Do not remove the memory card", and at the end "Save
   finished" or an error. Any button then closes the screen.
   When the game runs it. Once every frame (30 a second) while this screen is up. The save screens' runner
   (SaveScreen_Run) calls it as screen number 2.

   How it works. Reading and writing a memory card takes many frames. So each piece of card work is started as a
   "job" (the McAct...Set calls), and the frames after that ask McActResult whether the job has finished. MC_BUSY is
   "not yet". w->step remembers which step the screen is at:

     0 START        begin checking the card, then straight on to step 1 in the same frame
     1 CHECK        wait for the check; then ask a question (-> 2), write at once (-> 5) or show an error
     2 ASK          the Yes / No question. Yes -> 4 or 5. No closes the screen. Card pulled out -> 6
     3 CHECK_AGAIN  the same choices as step 1; nothing in this function goes to it
     4 FORMAT       wait for the format; then write (-> 5)
     5 WRITE        wait for the write; then show the result (-> 6)
     6 RESULT       the last message stays up until a button is pressed
     0x63 ERROR     a card problem (no card, not formatted, no room...): the same wait for a button

   In: w, the save screens' notes (which message is up, where the cursor is, the buttons pressed this frame...).
   Out: 1 while the screen is still up; 0 when it has closed.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. File 2's saving screen is SaveScreen_CheckedSave, above. */
s32 SaveScreen_Saving(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case SAVING_STEP_START:
        /* Step 0. The game's save data was never loaded into memory, so there is nothing to save: show the error. */
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        /* Say "checking" and start the job that looks at the card. buf1 is the 256 KB block of memory the save is
           put together in. */
        w->step = SAVING_STEP_CHECK;
        w->msg = CARD_MSG_CHECKING;
        McActSave0Set(w->port, w->buf1, 0);
        /* No "break" here: the game carries straight on into step 1 in the same frame. */
    case SAVING_STEP_CHECK:
        /* Step 1: has the check finished, and what did it find? */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            /* A good card with no save on it: ask "create it?". Every question is set up the same way: the
               message, step 2 (at its second part, 1), which question it is, the Yes / No choice shown with the
               cursor on No (1), five frames before the cursor may move, and a new job that watches for the card
               being pulled out. */
            w->msg = CARD_MSG_ASK_CREATE;
            w->step = SAVING_STEP_ASK;
            w->subStep = 1;
            w->question = SAVE_ASK_CREATE;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BROKEN:
            /* The card could not be read: "check failed", and wait for a button (step 6). */
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVING_STEP_RESULT;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            /* A new, unformatted card: ask "format it?". */
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = SAVING_STEP_ASK;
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
            /* There is a save on the card already (0), or one of the wrong size (MC_BAD_SAVE). */
            if (w->mode == 3) {
                /* Mode 3 does not ask: put the save together and start writing it (step 5). */
                w->step = SAVING_STEP_WRITE;
                w->msg = CARD_MSG_SAVING;
                build_save_image(w);
                McActSaveSet(w->port, w->buf1);
            } else {
                /* Otherwise ask "overwrite it?". */
                w->msg = CARD_MSG_ASK_OVERWRITE;
                w->step = SAVING_STEP_ASK;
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
            /* The check is still running: look again next frame. */
            break;
        default:
            /* Any other answer is a card problem (no card, no room...). The lines that pick its message are in
               step 3, at "fail"; jump there. */
            goto fail;
        }
        break;
    case SAVING_STEP_ASK:
        /* Step 2: a Yes / No question is on screen. It has two parts (w->subStep). */
        switch (w->subStep) {
        case 0:
            /* Part 0: start the job that watches for the card being pulled out, then go to part 1. The questions
               above start that job themselves and begin at part 1. Only step 5's "format it?" can arrive here. */
            McActCheckSet();
            w->cardRemoved = 0;
            w->subStep++;
            break;
        case 1:
            /* Part 1. First: is the card still in? If not, take the question away, say "no memory card" and wait
               for a button (step 6). */
            if (McActConChk(0) == 0) {
                w->cardRemoved = 1;
                w->msg = CARD_MSG_NO_CARD;
                w->step = SAVING_STEP_RESULT;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            /* The player pressed the button that chooses. Play the "chosen" sound and take the Yes / No away. */
            if (decide_button_pressed(w)) {
                request_card_confirm_sound();
                w->yesNo = 0;
                if (w->cursor == 0) {
                    /* The cursor was on Yes: do what the question offered. */
                    switch (w->question) {
                    case SAVE_ASK_CREATE:
                        /* "Create it?" Yes. Take any suspended game out of the menus (a new save has none), put the
                           save together and start writing it (step 5). */
                        w->step = SAVING_STEP_WRITE;
                        w->msg = CARD_MSG_SAVING;
                        clear_suspended_game_from_menus(w);
                        build_save_image(w);
                        McActSaveSet(w->port, w->buf1);
                        break;
                    case SAVE_ASK_FORMAT:
                        /* "Format it?" Yes. Start formatting (step 4). */
                        w->step = SAVING_STEP_FORMAT;
                        w->msg = CARD_MSG_FORMATTING;
                        McActFormatSet(w->port);
                        break;
                    case SAVE_ASK_OVERWRITE:
                        /* "Overwrite it?" Yes. Put the save together and start writing it (step 5). */
                        w->step = SAVING_STEP_WRITE;
                        w->msg = CARD_MSG_SAVING;
                        build_save_image(w);
                        McActSaveSet(w->port, w->buf1);
                        break;
                    }
                    /* Note the time (ps2_v_counter counts the pictures the TV has shown). Nothing reads it back. */
                    w->wait = w->lastPoll = ps2_v_counter;
                    break;
                }
                /* The cursor was on No: close the screen without saving. */
                return 0;
            }
            /* Moving the cursor. It may move once every five frames, so one push moves it once. Right moves it from
               Yes (0) to No (1); left moves it back. */
            if (w->wait != 0) {
                w->wait--;
            } else if (((w->pressed & CTRL_MENU_RIGHT) && w->cursor == 0) ||
                       ((w->pressed & CTRL_MENU_LEFT) && w->cursor == 1)) {
                Sound_PlayCursor();
                w->cursor ^= 1;     /* flips 0 to 1 and 1 to 0 */
                w->wait = 5;
            }
            break;
        }
        break;
    case SAVING_STEP_CHECK_AGAIN:
        /* Step 3: wait for a card check and choose what to do, as step 1 does, with two differences: no save on the
           card goes straight to writing, and an unreadable card says "save failed". Nothing in this function sets
           step 3, and no other code found so far does. Its "fail" lines are used by steps 1 and 5. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            w->step = SAVING_STEP_WRITE;
            w->msg = CARD_MSG_SAVING;
            build_save_image(w);
            McActSaveSet(w->port, w->buf1);
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step = SAVING_STEP_RESULT;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = SAVING_STEP_ASK;
            w->subStep = 1;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case 0:
            if (w->mode == 3) {
                w->step = SAVING_STEP_WRITE;
                w->msg = CARD_MSG_SAVING;
                build_save_image(w);
                McActSaveSet(w->port, w->buf1);
            } else {
                w->msg = CARD_MSG_ASK_OVERWRITE;
                w->step = SAVING_STEP_ASK;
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
        /* A card problem, from step 1, 3 or 5. Go to the error step, keep which problem it is (the low byte of the
           job's answer) and pick the message that names it. Other problems keep the message already up.
           Code note: one copy, which other steps jump to (goto), as in the original (tried). */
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
    case SAVING_STEP_FORMAT:
        /* Step 4: the card is being formatted. Has it finished? */
        switch (r = McActResult()) {
        case 0:
            /* Formatted. The card is empty now, so make a new save: take any suspended game out of the menus, put
               the save together and start writing it (step 5). */
            w->step = SAVING_STEP_WRITE;
            w->msg = CARD_MSG_SAVING;
            clear_suspended_game_from_menus(w);
            build_save_image(w);
            McActSaveSet(w->port, w->buf1);
            break;
        case MC_BROKEN:
            /* "Format failed", and wait for a button. */
            w->msg = CARD_MSG_FORMAT_FAILED;
            w->step = SAVING_STEP_RESULT;
            w->error = 1;
            break;
        case MC_BUSY:
            break;
        default:
            /* A card problem. Unlike "fail" above, no message is chosen: "formatting" stays up. */
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case SAVING_STEP_WRITE:
        /* Step 5: the save is being written. Has it finished? */
        switch (r = McActResult()) {
        case 0:
            /* Written. Say "save finished" and wait for a button (step 6). The card no longer counts as newly put
               in, and the game no longer has changes waiting to be saved. */
            w->msg = CARD_MSG_SAVED;
            w->step++;
            w->error = 0;
            McActNewClr();
            gUnsavedChanges[0] = 0;
            break;
        case MC_BROKEN:
            /* "Save failed", and wait for a button (step 6). */
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step++;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            /* The card turned out to be unformatted (it was swapped): ask "format it?" again. */
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = SAVING_STEP_ASK;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            break;
        case MC_BUSY:
            break;
        default:
            goto fail;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case SAVING_STEP_RESULT:
        /* Step 6: the last message is up. Any button newly pressed that is not one of the four directions (the
           test 0xFFF0 leaves the direction buttons out) plays the "chosen" sound and closes the screen. */
        if (w->pressed & CTRL_MENU_ANY_BUTTON) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    case SAVE_STEP_ERROR:
        /* A card problem is being shown: the same wait for a button. */
        if (w->pressed & CTRL_MENU_ANY_BUTTON) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    /* The screen is still up: draw the message box and, if a question is up, its Yes / No. */
    draw_card_message(w);
    draw_yes_no_choice(w);
    return 1;
}
#endif

/* File 1's screen 5: the save the game makes when the player turns the automatic save on. It checks the memory card,
   asks one of three questions (create, format or overwrite), then formats and writes. When the card work fails or the
   player says No, the automatic save setting is flipped back; when the save pack was never loaded (step 0) it is not.
   Runs every frame after you turn the automatic save on in the options (kind 3). Buttons: O answers, left and right
   move between Yes and No, any button but the directions ends the last message. In: w, the save screens' notes. Returns
   1 while the screen is still up, 0 once it has closed.
   Name: worked out from what it does.

   Steps (w->step): 0 starts the check (-> 2); 1 the Yes / No question; 2 waits for the check and asks; 3 formats; 4
   writes; 5 and SAVE_STEP_ERROR show the last message until a button is pressed.

   Games: File 1 only.
   Versions: Japanese. */
s32 SaveScreen_EnableAutoSave(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        /* Step 0: nothing loaded to save is an error; else start the check (-> 2). */
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->question = SAVE_ASK_CREATE;
        w->msg = CARD_MSG_CHECKING;
        McActSave0Set(w->port, w->buf1, 1);
        w->step = 2;
        break;
    case 1:
        /* Step 1: the Yes / No question. Part 0 starts the job that watches for the card being pulled out. */
        switch (w->subStep) {
        case 0:
            McActCheckSet();
            w->cardRemoved = 0;
            w->subStep++;
            break;
        case 1:
            /* Card pulled out: flip the setting back, say "no memory card", wait for a button. */
            if (McActConChk(0) == 0) {
                w->cardRemoved = 1;
                gAutosaveOn[0] ^= 1;
                w->msg = CARD_MSG_NO_CARD;
                w->step = 5;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            /* O pressed: Yes writes (a new save also drops a suspended game) or formats. */
            if (w->pressed & PAD_OK) {
                request_card_confirm_sound();
                w->yesNo = 0;
                if (w->cursor == 0) {
                    switch (w->question) {
                    case SAVE_ASK_CREATE:
                        w->step = 4;
                        w->msg = CARD_MSG_SAVING;
                        clear_suspended_game_from_menus(w);
                        build_save_image(w);
                        McActSaveSet(w->port, w->buf1);
                        break;
                    case SAVE_ASK_FORMAT:
                        w->step = 3;
                        w->msg = CARD_MSG_FORMATTING;
                        McActFormatSet(w->port);
                        break;
                    case SAVE_ASK_OVERWRITE:
                        w->step = 4;
                        w->msg = CARD_MSG_SAVING;
                        build_save_image(w);
                        McActSaveSet(w->port, w->buf1);
                        break;
                    }
                    /* The original stores the frame counter in the cursor's countdown too. Every question sets that
                       countdown again before it is read. */
                    w->wait = w->lastPoll = ps2_v_counter;
                    break;
                }
                /* No: flip the setting back and close. */
                gAutosaveOn[0] ^= 1;
                return 0;
            }
            /* Left and right move the cursor between Yes and No (5 frames apart). */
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
    case 2:
        /* Step 2: what did the check find? Each answer asks its question (cursor on No) or fails. */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            w->msg = CARD_MSG_ASK_CREATE;
            w->step = 1;
            w->subStep = 1;
            w->question = SAVE_ASK_CREATE;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BROKEN:
            gAutosaveOn[0] ^= 1;
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step = 5;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 1;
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
            w->msg = CARD_MSG_ASK_OVERWRITE;
            w->step = 1;
            w->subStep = 1;
            w->question = SAVE_ASK_OVERWRITE;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BUSY:
            break;
        default:
            /* A card problem: flip the setting back and show its message. */
        /* match: steps 3 and 4 jump (goto) to this one copy, as in the original; with the lines written out in both
           the code is 63 instructions longer. */
        fail:
            gAutosaveOn[0] ^= 1;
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
    case 3:
        /* Step 3: the format. Done: drop any suspended game and write the save (4). */
        switch (r = McActResult()) {
        case 0:
            w->step = 4;
            w->msg = CARD_MSG_SAVING;
            clear_suspended_game_from_menus(w);
            build_save_image(w);
            McActSaveSet(w->port, w->buf1);
            break;
        case MC_BROKEN:
            gAutosaveOn[0] ^= 1;
            w->msg = CARD_MSG_FORMAT_FAILED;
            w->step = 5;
            w->error = 1;
            break;
        case MC_BUSY:
            break;
        default:
            goto fail;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 4:
        /* Step 4: the write. Done: "saved", and nothing is left unsaved; card unformatted: ask "format it?". */
        switch (r = McActResult()) {
        case 0:
            w->msg = CARD_MSG_SAVED;
            w->step++;
            w->error = 0;
            McActNewClr();
            gUnsavedChanges[0] = 0;
            break;
        case MC_BROKEN:
            gAutosaveOn[0] ^= 1;
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step++;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 1;
            w->subStep = 0;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            break;
        case MC_BUSY:
            break;
        default:
            goto fail;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 5:
        /* Steps 5 and SAVE_STEP_ERROR: the last message stays until a button is pressed.
           match: the two steps have a copy each, as in the original; with one copy under both labels the code is 8
           instructions shorter. */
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
    /* Still up: draw the message box and, if a question is up, its Yes / No. */
    draw_card_message(w);
    draw_yes_no_choice(w);
    return 1;
}

/* File 1's screen 4: the automatic save, made without asking when it is on. It checks the save on the memory card, then
   writes the new save over it. When the card was changed or anything fails, it turns the automatic save off and says
   so. Runs every frame while the automatic save works, when you pick Save with the automatic save on. In: w, the
   save screens' notes. Returns 1 while the screen is still up, 0 once it has closed.

   Steps (w->step): 0 starts the check; 1 waits for it; 2 writes; SAVE_STEP_FAILED shows "saved" for 60 frames, 2
   seconds (despite its name, the step after a good save); SAVE_STEP_ERROR shows the failure until a button is
   pressed.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 SaveScreen_AutomaticSave(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        /* Step 0: nothing to do when the automatic save is off; nothing loaded is an error; else start the check. */
        if (gAutosaveOn[0] == 0) {
            return 0;
        }
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->question = SAVE_ASK_CREATE;
        w->msg = CARD_MSG_CHECKING;
        McActSave0Set(w->port, w->buf1, 1);
        w->step++;
        break;
    case 1:
        /* Step 1: what did the check find? */
        switch (r = McActResult()) {
        /* A save is there: a different card turns the automatic save off; else write over it. */
        case MC_BAD_SAVE:
        case 0:
            if (McActNewChk(0)) {
                w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
                w->error = 0;
                w->cardRemoved = 1;
                gAutosaveOn[0] = 0;
                w->step = SAVE_STEP_ERROR;
                w->wait = 60;
            } else {
                w->msg = CARD_MSG_AUTOSAVING;
                w->error = 0;
                build_save_image(w);
                McActSaveSet(w->port, w->buf1);
                w->step++;
            }
            break;
        case MC_NO_SAVE:
            /* No save, or a card that cannot be read or is unformatted: turn the automatic save off. */
            w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
            w->error = 0;
            goto fail;
        case MC_BROKEN:
            w->msg = CARD_MSG_SAVE_FAILED_AUTOSAVE_OFF;
            w->error = 0;
            goto fail;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
            w->error = 0;
            /* falls through */
        default:
            /* Any card problem: turn the automatic save off and show its message. */
        /* Code note: one copy, which other steps jump to (goto), as in the original (tried). */
        fail:
            gAutosaveOn[0] = 0;
            w->step = SAVE_STEP_ERROR;
            w->wait = 60;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD_AUTOSAVE_OFF;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
                break;
            }
            break;
        case MC_BUSY:
            break;
        }
        break;
    case 2:
        /* Step 2: the write. Done: "saved" for 60 frames, nothing left unsaved; failed: turn it off. */
        switch (r = McActResult()) {
        case 0:
            w->msg = CARD_MSG_AUTOSAVED;
            w->error = 0;
            w->step = SAVE_STEP_FAILED;
            w->wait = 60;
            gUnsavedChanges[0] = 0;
            break;
        case MC_BROKEN:
            gAutosaveOn[0] = 0;
            w->msg = CARD_MSG_AUTOSAVE_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->wait = 60;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            gAutosaveOn[0] = 0;
            w->msg = CARD_MSG_UNFORMATTED_AUTOSAVE_OFF;
            w->step = SAVE_STEP_ERROR;
            w->wait = 60;
            w->error = 1;
            break;
        case MC_BUSY:
            break;
        default:
            goto fail;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case SAVE_STEP_FAILED:
        /* After a good save: close once the 60 frames are up. */
        if (--w->wait == 0) {
            return 0;
        }
        break;
    case SAVE_STEP_ERROR:
        /* A failure: the message stays until any button (0xFFF0) is pressed. */
        if (w->pressed & CTRL_MENU_ANY_BUTTON) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    /* Still up: draw the message box. */
    draw_card_message(w);
    draw_yes_no_choice(w);
    return 1;
}
