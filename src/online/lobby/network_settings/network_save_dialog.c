// cc: mwcps2-3.0b38-030307 -O3
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > network settings > network_save_dialog.c */
/* The memory card steps of the network settings screens: making, loading and saving the network settings file (the
   connection settings the player sets up for online play) on a memory card. It is the same code as Monster Hunter's
   network save dialog. Each step function runs once a frame through net_common_w.sub, starts card jobs and shows the
   card's messages (Ncm_mssage_disp_req with a message number). A card job answers 0 when it worked, or one of the MC_
   results in mcjob.h: no card, not formatted, no save, no room, a bad save, a broken card. Most questions are yes/no
   (net_yesno_operation_move): one answer gives up (the function answers -1), the other starts over.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "netwk_ver.h"
#include "task.h"
#include "engine_memory_cards_decls.h"
#include "mcjob.h"
#include "network_save_dialog_decls.h"
#include "sprite2d.h"

/* A sprite as the dialog's tables keep it: the colour is stored as two halves. */
typedef struct {
    s16 x, y, w, h;
    s16 u0, v0, u1, v1;
    s16 colHi;
    u16 colLo;
} SpriteDef;                        /* 0x14 */

/* Answers its argument unchanged. Code note: Sprites_DrawShifted needs it to rebuild the original's instructions.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static inline s32 Value(s32 v) {
    return v;
}

/* Draws count of the dialog's pictures, each moved down by dy dots, and each showing one dot less of the right edge
   of its image. The network screens' drawing (disp_spr_sub) calls it every frame for the window parts the player
   sees on the network settings screens.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Sprites_DrawShifted(SpriteDef *def, s32 count, long dy) {
    Sprite2D d;
    s32 i;

    for (i = 0; i < count; i++) {
        d.x = def->x;
        d.y = def->y;
        d.y += (s16)dy;
        d.w = def->w;
        d.h = def->h;
        d.u0 = def->u0;
        d.v0 = def->v0;
        d.u1 = def->u1;
        d.u1 -= 1;
        d.v1 = def->v1;
        /* The colour, kept in the table as two halves, put back together. */
        d.color = (def->colHi << 16) | Value(def->colLo);
        def++;
        Sprite2D_DrawTexRectScreen(&d);
    }
}

/* Makes the network settings file on the memory card in slot 1, one step a frame: starts the save, checks the card,
   and by the card job's answer writes the settings, or asks first (yes/no) whether to overwrite, to format the card or
   to try again; each refusal or failure shows its message and starts over or gives up. File 1's network settings
   file screen (NetFile_RunScreen) runs it every frame when there is no file yet; the player sees the card messages
   and yes/no questions. Returns 1 when saved, -1 when the player gave up, 0 while working.
   Times are frames at 30 a second: 20 frames (two thirds of a second) is the usual pause before a step acts.
   Messages are numbered (Ncm_mssage_disp_req); their words sit in the game's message table and are not read yet,
   so each is named here by when it shows. Most questions are yes/no (net_yesno_operation_move answers 1 or -1).
   Step map (net_common_w.sub):
     0       start: get the card work ready, load the save's card picture, start the check for a save (job 3)
     1       (nothing sets it) on to step 2
     2       message 8 ("checking"); after 20 frames, the check's answer: a save there (good or bad) -> 3; none -> 4
             (write at once); no card -> 10; not formatted -> 40; no room -> 20; broken card -> 60
     3       a save is there: message 104 (good save) or 101 (bad save), "write over it?": 1 writes (step 4), -1 -> 50
     4       message 9 ("writing"); the write's answer: done -> 5; not formatted -> 40; no card or broken -> 30
     5, 6    messages 10 and 7 ("saved"), 2 seconds each (confirm skips them in their last third of a second)
     7       saved: answer 1
     9       (nothing sets it) message 104 or 101 for a moment, then start over
     10-12   no card, message 102: 1 gives up (11, answer -1); -1 shows it for 20 frames more and starts over (12)
     20-22   no room, message 103: the same pair of answers
     30-32   the write failed, message 141 (card gone) or 105 (broken): the same pair
     40      not formatted, message 106, "format it?": 1 starts formatting (41); -1 -> 49
     41      message 107 ("formatting"); done -> write (step 4); broken -> 45
     42      (nothing sets it) message 136 until confirm, then start over
     45-47   the format failed: after 2 seconds, message 140, "try again?": 1 gives up (47); -1 starts over
     49      after saying no to formatting: message 106 for 20 frames more, then 51
     50      after saying no to writing over: 20 frames, then 51
     51-53   message 120: 1 gives up after 20 frames (52, 53, answer -1); -1 starts over
     60-62   broken card, message 117: 1 gives up (61); -1 shows it 20 frames more and starts over (62)
     70-73   (nothing here sets them) another card error, message 142 or 135, with the same pair of answers
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 NetFile_Create(void) {
    s32 r = 0;
    s32 error;

    switch (net_common_w.sub) {
    case 0:
        /* Step 0: start: load the save's card picture and start the check for a save. unk3 is the screens' own
           step counter, cleared; unkA a count of held frames, cleared. */
        net_common_w.sub = 2;
        net_common_w.unk3 = 0;
        Net_McWorkInit();
        clear_settings_load_buffer();
        net_common_w.unk7A = load_network_card_icon_asset((u8 *)NET_ICON_BUFFER);
        net_common_w.timer = 0x14;
        net_common_w.unkA = 0;
        start_card_save(NET_FILE_BUFFER);
        break;
    case 1:
        /* Step 1 (nothing sets it): on to step 2. */
        net_common_w.sub++;
        break;
    case 2:
        /* Step 2: after 20 frames, the card's answer picks the next step. */
        Ncm_mssage_disp_req(8);
        if (net_common_w.timer == 0 || --net_common_w.timer <= 0) {
            error = run_card_job();
            net_common_w.wait = error;
            switch (error) {
            case MC_BAD_SAVE:
            case 0:
                net_common_w.sub++;
                net_common_w.timer = 0x14;
                net_common_w.yesNo = 1;
                Ncm_spr_D_MENU_set(0, 2);
                start_card_check();
                break;
            case MC_NO_SAVE:
                net_common_w.unk3 = 0;
                net_common_w.sub = 4;
                net_common_w.timer = 0x14;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                save_net_settings((void *)NET_FILE_BUFFER);
                break;
            case MC_NO_CARD:
                net_common_w.sub = 10;
                net_common_w.timer = 0x14;
                net_common_w.yesNo = 1;
                Ncm_spr_D_MENU_set(0, 2);
                break;
            case MC_UNFORMATTED:
                net_common_w.sub = 40;
                net_common_w.timer = 0x14;
                net_common_w.yesNo = 1;
                Ncm_spr_D_MENU_set(0, 2);
                start_card_check();
                break;
            case MC_NO_ROOM:
                net_common_w.sub = 20;
                net_common_w.timer = 0x14;
                net_common_w.yesNo = 1;
                Ncm_spr_D_MENU_set(0, 2);
                start_card_check();
                break;
            case MC_BROKEN:
                net_common_w.sub = 60;
                net_common_w.timer = 0x14;
                net_common_w.yesNo = 1;
                Ncm_spr_D_MENU_set(0, 2);
                break;
            }
        }
        break;
    case 3:
        /* Step 3: check the card; a save is there: write over it? Yes writes, no stops (step 50). */
        if (step_card_check() == 0) {
            net_common_w.sub = 10;
            net_common_w.timer = 0x14;
            net_common_w.yesNo = 1;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
            Ncm_spr_D_MENU_set(0, 2);
        } else {
            if (net_common_w.wait == 0) {
                Ncm_mssage_disp_req(NET_MSG(0x68));
            } else {
                Ncm_mssage_disp_req(NET_MSG(0x65));
            }
            Ncm_menu_disp_req(4);
            if (net_common_w.timer == 0 || --net_common_w.timer <= 0) {
                switch (net_yesno_operation_move()) {
                case 1:
                    net_common_w.unk3 = 0;
                    net_common_w.sub++;
                    net_common_w.timer = 0x14;
                    Ncm_spr_kill(0x80000);
                    Ncm_spr_kill(0x100000);
                    Ncm_spr_kill(0x200000);
                    save_net_settings((void *)NET_FILE_BUFFER);
                    break;
                case -1:
                    net_common_w.sub = 50;
                    net_common_w.timer = 0x14;
                    Ncm_spr_kill(0x80000);
                    Ncm_spr_kill(0x100000);
                    if (is_confirm_pressed() != 0) {
                        Ncm_spr_kill(0x200000);
                    } else {
                        Ncm_spr_kill2(0x200000);
                    }
                    break;
                }
            }
        }
        break;
    case 4:
        /* Step 4: write the settings. */
        Ncm_mssage_disp_req(9);
        if (net_common_w.timer == 0 || --net_common_w.timer <= 0) {
            switch (run_card_job()) {
            case 0:
                net_common_w.unk3 = 0;
                net_common_w.sub++;
                net_common_w.timer = 0x3C;
                break;
            case MC_UNFORMATTED:
                net_common_w.unk3 = 0;
                net_common_w.sub = 40;
                net_common_w.timer = 0x14;
                net_common_w.yesNo = 1;
                Ncm_spr_D_MENU_set(0, 2);
                break;
            case MC_NO_CARD:
            case MC_BROKEN:
#ifdef VERSION_F1_US    /* one more card result ends the same way on US File 1 */
            case -251:
#endif
                net_common_w.unk3 = 0;
                net_common_w.sub = 30;
                net_common_w.timer = 0x14;
                net_common_w.yesNo = 1;
                Ncm_spr_D_MENU_set(0, 2);
                break;
            }
        }
        break;
    case 5:
        /* Steps 5 and 6: the done messages (confirm skips them after a moment). */
        Ncm_mssage_disp_req(0xA);
        if (--net_common_w.timer > 0) {
            if (net_common_w.timer < 0xB && is_confirm_pressed() != 0) {
                net_common_w.sub++;
                net_common_w.timer = 0x3C;
            }
        } else {
            net_common_w.sub++;
            net_common_w.timer = 0x3C;
        }
        break;
    case 6:
        Ncm_mssage_disp_req(7);
        if (--net_common_w.timer > 0) {
            if (net_common_w.timer < 0xB && is_confirm_pressed() != 0) {
                net_common_w.sub++;
            }
        } else {
            net_common_w.sub++;
        }
        break;
    case 7:
        /* Step 7: saved. */
        r = 1;
        break;
    case 9:
        /* Step 9 (nothing sets it): the save message for a moment, then start over. */
        if (net_common_w.wait == 0) {
            Ncm_mssage_disp_req(NET_MSG(0x68));
        } else {
            Ncm_mssage_disp_req(NET_MSG(0x65));
        }
        if (--net_common_w.timer <= 0) {
            net_common_w.sub = 0;
        }
        break;
    case 10:
        /* Steps 10-12: no card: give up, or put one in and start over. */
        net_common_w.cursor = -0xFF;
        Ncm_mssage_disp_req(NET_MSG(0x66));
        Ncm_menu_disp_req(4);
        if (net_common_w.timer == 0 || --net_common_w.timer <= 0) {
            switch (net_yesno_operation_move()) {
            case 1:
                net_common_w.sub++;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                break;
            case -1:
                net_common_w.sub = 12;
                net_common_w.timer = 0x14;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                break;
            }
        }
        break;
    case 11:
        /* Step 11: gave up. */
        r = -1;
        break;
    case 12:
        /* Step 12: the message for 20 frames more, then start over. */
        Ncm_mssage_disp_req(NET_MSG(0x66));
        if (--net_common_w.timer <= 0) {
            net_common_w.sub = 0;
        }
        break;
    case 20:
        /* Steps 20-22: no room on the card. */
        if (step_card_check() == 0) {
            net_common_w.sub = 10;
            net_common_w.timer = 0x14;
            net_common_w.yesNo = 1;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
            Ncm_spr_D_MENU_set(0, 2);
        } else {
            net_common_w.cursor = -0xFC;
            Ncm_mssage_disp_req(NET_MSG(0x67));
            Ncm_menu_disp_req(4);
            if (net_common_w.timer == 0 || --net_common_w.timer <= 0) {
                switch (net_yesno_operation_move()) {
                case 1:
                    net_common_w.sub++;
                    Ncm_spr_kill(0x80000);
                    Ncm_spr_kill(0x100000);
                    Ncm_spr_kill(0x200000);
                    break;
                case -1:
                    net_common_w.sub = 22;
                    net_common_w.timer = 0x14;
                    Ncm_spr_kill(0x80000);
                    Ncm_spr_kill(0x100000);
                    if (is_confirm_pressed() != 0) {
                        Ncm_spr_kill(0x200000);
                    } else {
                        Ncm_spr_kill2(0x200000);
                    }
                    break;
                }
            }
        }
        break;
    case 21:
        /* Step 21: gave up. */
        r = -1;
        break;
    case 22:
        /* Step 22: the message for 20 frames more, then start over. */
        Ncm_mssage_disp_req(NET_MSG(0x67));
        if (--net_common_w.timer <= 0) {
            net_common_w.sub = 0;
        }
        break;
    case 30:
        /* Steps 30-32: the write failed. */
        if (net_common_w.wait == 0) {
            Ncm_mssage_disp_req(NET_MSG(0x8D));
        } else {
            Ncm_mssage_disp_req(NET_MSG(0x69));
        }
        Ncm_menu_disp_req(4);
        if (net_common_w.timer == 0 || --net_common_w.timer <= 0) {
            switch (net_yesno_operation_move()) {
            case 1:
                net_common_w.sub++;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                break;
            case -1:
                net_common_w.sub = 32;
                net_common_w.timer = 0x14;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                break;
            }
        }
        break;
    case 31:
        /* Step 31: gave up. */
        r = -1;
        break;
    case 32:
        /* Step 32: the message for 20 frames more, then start over. */
        if (net_common_w.wait == 0) {
            Ncm_mssage_disp_req(NET_MSG(0x8D));
        } else {
            Ncm_mssage_disp_req(NET_MSG(0x69));
        }
        if (--net_common_w.timer <= 0) {
            net_common_w.sub = 0;
        }
        break;
    case 40:
        /* Steps 40-47: the card is not formatted: format it, then write. */
        if (step_card_check() == 0) {
            net_common_w.sub = 10;
            net_common_w.timer = 0x14;
            net_common_w.yesNo = 1;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
            Ncm_spr_D_MENU_set(0, 2);
        } else {
            net_common_w.cursor = -0xFE;
            Ncm_mssage_disp_req(NET_MSG(0x6A));
            Ncm_menu_disp_req(4);
            if (net_common_w.timer == 0 || --net_common_w.timer <= 0) {
                switch (net_yesno_operation_move()) {
                case 1:
                    net_common_w.sub++;
                    net_common_w.timer = 0x14;
                    Ncm_spr_kill(0x80000);
                    Ncm_spr_kill(0x100000);
                    Ncm_spr_kill(0x200000);
                    start_card_format();
                    break;
                case -1:
                    net_common_w.sub = 49;
                    net_common_w.timer = 0x14;
                    Ncm_spr_kill(0x80000);
                    Ncm_spr_kill(0x100000);
                    if (is_confirm_pressed() != 0) {
                        Ncm_spr_kill(0x200000);
                    } else {
                        Ncm_spr_kill2(0x200000);
                    }
                    break;
                }
            }
        }
        break;
    case 41:
        /* Step 41: formatting; when done, write the settings (step 4), keeping the card's slot. */
        Ncm_mssage_disp_req(NET_MSG(0x6B));
        if (net_common_w.timer != 0) {
            net_common_w.timer--;
        } else {
            switch (run_card_job()) {
            case 0:
                net_common_w.sub = 4;
                net_common_w.timer = 1;
                net_common_w.unk79 = net_common_w.unkD;
                save_net_settings((void *)NET_FILE_BUFFER);
                break;
            case MC_BROKEN:
                net_common_w.sub = 45;
                net_common_w.timer = 0x3C;
                break;
            }
        }
        break;
    case 42:
        /* Step 42 (nothing sets it): a message until confirm, then start over. */
        Ncm_mssage_disp_req(NET_MSG(0x88));
        if ((net_common_w.timer == 0 || --net_common_w.timer <= 0) && is_confirm_pressed() != 0) {
            net_common_w.sub = 0;
        }
        break;
    case 45:
        /* Steps 45 and 46: the format failed: after 60 frames (2 seconds), "try again?". */
        if (net_common_w.timer == 0 || --net_common_w.timer <= 0) {
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 46:
        Ncm_mssage_disp_req(NET_MSG(0x8C));
        Ncm_menu_disp_req(4);
        if (net_common_w.timer == 0 || --net_common_w.timer <= 0) {
            switch (net_yesno_operation_move()) {
            case 1:
                net_common_w.sub++;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                break;
            case -1:
                net_common_w.sub = 0;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                break;
            }
        }
        break;
    case 47:
        /* Step 47: gave up. */
        r = -1;
        break;
    case 49:
        /* Step 49: the player said no to formatting (step 40): the message stays 20 frames more, then step 51. */
        Ncm_mssage_disp_req(NET_MSG(0x6A));
        if (--net_common_w.timer <= 0) {
            net_common_w.sub = 51;
            net_common_w.timer = 0x14;
            net_common_w.yesNo = 1;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 50:
        /* Step 50: the player said no to writing over the save (step 3): after 20 frames, step 51. */
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            net_common_w.yesNo = 1;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 51:
        /* Step 51: message 120 with a yes/no: 1 gives up after 20 frames, -1 starts over. */
        Ncm_mssage_disp_req(NET_MSG(0x78));
        Ncm_menu_disp_req(4);
        if (net_common_w.timer == 0 || --net_common_w.timer <= 0) {
            switch (net_yesno_operation_move()) {
            case 1:
                net_common_w.sub++;
                net_common_w.timer = 0x14;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                break;
            case -1:
                net_common_w.sub = 0;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                break;
            }
        }
        break;
    case 52:
        if (--net_common_w.timer > 0) {
            break;
        }
        net_common_w.sub++;
        /* fallthrough: on into step 53 */
    case 53:
        r = -1;
        break;
    case 60:
        /* Steps 60-62: the card is damaged. */
        Ncm_mssage_disp_req(NET_MSG(0x75));
        Ncm_menu_disp_req(4);
        if (net_common_w.timer == 0 || --net_common_w.timer <= 0) {
            switch (net_yesno_operation_move()) {
            case 1:
                net_common_w.sub++;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                break;
            case -1:
                net_common_w.sub = 62;
                net_common_w.timer = 0x14;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                break;
            }
        }
        break;
    case 61:
        /* Step 61: gave up. */
        r = -1;
        break;
    case 62:
        /* Step 62: the message for 20 frames more, then start over. */
        Ncm_mssage_disp_req(NET_MSG(0x75));
        if (--net_common_w.timer <= 0) {
            net_common_w.sub = 0;
        }
        break;
    case 70:
        /* Steps 70-73 (nothing here sets them): another card error: 20 frames, then message 142 or 135 with a
           yes/no. */
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            net_common_w.yesNo = 1;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 71:
        if (net_common_w.wait == 0) {
            Ncm_mssage_disp_req(NET_MSG(0x8E));
        } else {
            Ncm_mssage_disp_req(NET_MSG(0x87));
        }
        Ncm_menu_disp_req(4);
        if (net_common_w.timer == 0 || --net_common_w.timer <= 0) {
            switch (net_yesno_operation_move()) {
            case 1:
                net_common_w.sub++;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                break;
            case -1:
                net_common_w.sub = 73;
                net_common_w.timer = 0x14;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                break;
            }
        }
        break;
    case 72:
        /* Step 72: gave up. */
        r = -1;
        break;
    case 73:
        /* Step 73: the message for 20 frames more, then start over. */
        if (net_common_w.wait == 0) {
            Ncm_mssage_disp_req(NET_MSG(0x8E));
        } else {
            Ncm_mssage_disp_req(NET_MSG(0x87));
        }
        if (--net_common_w.timer <= 0) {
            net_common_w.sub = 0;
        }
        break;
    }
    return r;
}

/* Always answers 1, a stand-in the game keeps: NetFile_SaveToCard calls it (passing 0) when the card check found the
   card ready, just before the save starts, and does not use the answer.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 func_00591C00(s32 unused) {
    return 1;
}

/* Does nothing: an empty function NetFile_SaveToCard still calls right after func_00591C00, just before the save
   starts.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_00591C10(void) {
}

/* Does nothing: an empty function NetFile_SaveToCard still calls each time the player says yes to trying the save
   again after a card error, just before the save starts again.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_00591C20(void) {
}

/* Loads the network settings file from the memory card in slot 1, a step a frame. When its option bytes are good
   (check_option_flags) the game takes it as its network settings. A card error shows its message first. File 1's
   network settings file screen (NetFile_RunScreen) runs it every frame when the player loads their settings; the
   player sees the card messages. Answers 1 when done, -1 after an error, 0 while working.
   Times are frames at 30 a second (60 frames are 2 seconds; confirm cuts a message short in its last 10 frames).
   Messages are numbered; their words are in the game's message table and are not read yet.
   Step map (net_common_w.sub): 0 start the check that the save is there (message 8, "checking"); 2 the check's
   answer; 3 and 4 load the file (message 97) and take its answer; 5 and 6 "loaded" (message 98, then 7), then done
   (7, answer 1); 10 the check's error message by its kind; 20 to 22 message 99, then give up (answer -1).
   @bug: for a bad save or a broken card, step 10 shows no message of its own, and on to step 20 it keeps an error
   number it never set this frame (whatever was in memory). Step 20 shows the same message whatever it is, so the
   player sees no difference.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 NetFile_Load(void) {
    s32 r = 0;
    s32 error;
    s16 slot;

    switch (net_common_w.sub) {
    case 0:
        /* Step 0: start: check that the save is on the card (start_card_save, despite its name, starts that
           check). Keep the card's slot; clear the screens' own step counter. */
        net_common_w.timer = 0x14;
        net_common_w.sub++;
        net_common_w.unk3 = 0;
        net_common_w.unkA = net_common_w.unkD;
        Net_McWorkInit();
        slot = net_common_w.unkA;
        net_common_w.sub = 2;
        net_common_w.timer = 0x14;
        net_common_w.unkD = slot;
        net_common_w.unk79 = slot;
        init_card_work();
        start_card_save(NET_FILE_BUFFER);
        break;
    case 1:
        /* Step 1 (nothing sets it): on to step 2. */
        net_common_w.sub = 2;
        break;
    case 2:
        /* Step 2: after 20 frames, the check's answer: there -> load it (3); any card error -> its message (10). */
        Ncm_mssage_disp_req(8);
        if (net_common_w.timer != 0) {
            net_common_w.timer--;
        } else {
            error = run_card_job();
            switch (error) {
            case 0:
                net_common_w.sub++;
                net_common_w.timer = 0x3C;
                break;
            case MC_BAD_SAVE:
            case MC_NO_CARD:
            case MC_UNFORMATTED:
            case MC_NO_SAVE:
            case MC_NO_ROOM:
            case MC_BROKEN:
                net_common_w.wait = error;
                net_common_w.sub = 10;
                net_common_w.timer = 0x14;
                break;
            case -1:
                break;
            }
        }
        break;
    case 3:
        /* Steps 3 and 4: after 2 seconds start loading the file; then its answer. A file whose option bytes are
           wrong counts as a broken card (-256). */
        Ncm_mssage_disp_req(NET_MSG(0x61));
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
            net_common_w.timer = 0x3C;
            net_common_w.unk79 = net_common_w.unkD;
            start_card_load(NET_FILE_BUFFER);
        }
        break;
    case 4:
        Ncm_mssage_disp_req(NET_MSG(0x61));
        if (net_common_w.timer != 0) {
            net_common_w.timer--;
        } else {
            error = run_card_job();
            switch (error) {
            case 0:
                net_common_w.sub++;
                net_common_w.timer = 0x3C;
                if (check_option_flags((s8 *)NET_FILE_BUFFER) != 0) {
                    error = -0x100;
                    goto failed;
                }
                memcpy(CNFile, (void *)NET_FILE_BUFFER, 0x1BEC);
                break;
            case MC_NO_CARD:
            case MC_BROKEN:
            case MC_UNFORMATTED:
            case MC_NO_SAVE:
            case MC_NO_ROOM:
            failed:
                net_common_w.wait = error;
                net_common_w.sub = 20;
                net_common_w.timer = 0x14;
                break;
            }
        }
        break;
    case 5:
        /* Steps 5-7: "loaded", then done. */
        Ncm_mssage_disp_req(NET_MSG(0x62));
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
            net_common_w.timer = 0x3C;
        } else if (net_common_w.timer < 0xB && is_confirm_pressed() != 0) {
            net_common_w.sub++;
            net_common_w.timer = 0x3C;
        }
        break;
    case 6:
        Ncm_mssage_disp_req(7);
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
        } else if (net_common_w.timer < 0xB && is_confirm_pressed() != 0) {
            net_common_w.sub++;
        }
        break;
    case 7:
        /* Step 7: loaded. */
        r = 1;
        break;
    case 10:
        /* Step 10: the error's message, by what went wrong: no card 131, not formatted 145, no save (with or without
           room for one) 132. */
        switch (net_common_w.wait) {
        case MC_NO_CARD:
            Ncm_mssage_disp_req(NET_MSG(0x83));
            error = -0xFF;
            break;
        case MC_UNFORMATTED:
            Ncm_mssage_disp_req(NET_MSG(0x91));
            error = -0xFE;
            break;
        case MC_NO_SAVE:
            error = -0xFD;
            Ncm_mssage_disp_req(NET_MSG(0x84));
            break;
        case MC_NO_ROOM:
            error = -0xFC;
            Ncm_mssage_disp_req(NET_MSG(0x84));
            break;
        }
        if (--net_common_w.timer <= 0) {
            net_common_w.wait = error;
            net_common_w.sub = 20;
            net_common_w.timer = 0x14;
        } else if (net_common_w.timer < 0xB && is_confirm_pressed() != 0) {
            net_common_w.wait = error;
            net_common_w.sub = 20;
            net_common_w.timer = 0x14;
        }
        break;
    case 20:
        /* Steps 20-22: the message, then give up. */
        Ncm_mssage_disp_req(NET_MSG(0x63));
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
        } else if (net_common_w.timer < 0xB && is_confirm_pressed() != 0) {
            net_common_w.sub++;
            net_common_w.timer = 0x14;
        }
        break;
    case 21:
        if (--net_common_w.timer > 0) {
            break;
        }
        net_common_w.sub++;
        /* fallthrough: on into step 22 */
    case 22:
        r = -1;
        break;
    }
    return r;
}

/* Always answers 1, a stand-in the game keeps. The network save screens (SaveNetFile, NetFile_SaveToCard, the
   lobby's saves) and the update steps (ms_net_patch_set) call it on their way.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 func_00593730(s32 unused) {
    return 1;
}

/* Saves the network settings to the memory card in slot 1, as Monster Hunter's SaveNetFile does: makes the save, writes
   the settings and shows "done". On a card error it shows its message until the card is back (then tries again) or the
   player gives up. The network menu's "erase the login" (NetMenu_EraseLogin) and the network start steps
   (run_network_start_steps) run it every frame while they save; the player sees the card messages. Answers 1 when
   saved, -1 when given up, 0 while working.
   Times are frames at 30 a second. Messages are numbered; their words are in the game's message table, not read yet.
   Step map (net_common_w.sub):
     0, 1    get the card work ready; load the save's card picture; start the check that the save is there
     2       message 8 ("checking"); after 20 frames the check's answer: a save there (good or bad) -> write (3);
             no card -> 20; broken card -> 40; any other error -> 30. Each error message waits up to 900 frames
             (30 seconds) and starts a fresh card check
     3       message 9 ("writing"); done -> 4; no card -> 20; broken -> 40
     4, 5    message 10 ("done") for 2 seconds (confirm cuts it short in its last 10 frames), then saved (answer 1)
     20      no card: messages 13 and 14. Confirm gives up (21) once 59 frames (about 2 seconds) have passed (the
             count is below 841); a card put back in tries again (25)
     21      gave up: answer -1
     25      start the check again and go back to step 2
     30      another error (no save, no room and so on): messages 15 and 16; confirm gives up, the card's state
             changing tries again
     35      (nothing here sets it) messages 15 and 16; the card check's answer 1 tries again
     40      broken card: messages 11 and 12; the same as step 30
     41      (nothing here sets it) answer -1
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 SaveNetFile(void) {
    s32 r = 0;

    switch (net_common_w.sub) {
    case 0:
        /* Steps 0 and 1: start: load the save's card picture and start the check for a save. */
        net_common_w.unk3 = 0;
        net_common_w.sub++;
        Net_McWorkInit();
        net_common_w.cursor = 0;
        net_common_w.unk79 = net_common_w.unkD;
        break;
    case 1:
        if (func_00593730(0) != 0) {
            net_common_w.unk3 = 0;
            net_common_w.timer = 0x14;
            net_common_w.sub++;
            init_card_work();
            net_common_w.unk7A = load_network_card_icon_asset((void *)NET_ICON_BUFFER);
            start_card_save(NET_FILE_BUFFER);
        }
        break;
    case 2:
        /* Step 2: the check's answer: write, or an error message that waits up to 900 frames (30 seconds). */
        Ncm_mssage_disp_req(8);
        if (net_common_w.timer != 0) {
            net_common_w.timer--;
        } else {
            switch (run_card_job()) {
            case MC_BAD_SAVE:
            case 0:
                net_common_w.timer = 0x3C;
                net_common_w.sub++;
                net_common_w.unk79 = net_common_w.unkD;
                save_net_settings((void *)NET_FILE_BUFFER);
                McActNewClr();
                break;
            case -1:
                break;
            case MC_NO_CARD:
                net_common_w.sub = 20;
                net_common_w.timer = 0x384;
                start_card_check();
                break;
            case MC_BROKEN:
                net_common_w.sub = 40;
                net_common_w.timer = 0x384;
                start_card_check();
                break;
            default:
                net_common_w.sub = 30;
                net_common_w.timer = 0x384;
                start_card_check();
                break;
            }
        }
        break;
    case 3:
        /* Step 3: write the settings. */
        Ncm_mssage_disp_req(9);
        if (net_common_w.timer != 0) {
            net_common_w.timer--;
        } else {
            switch (run_card_job()) {
            case 0:
                net_common_w.sub++;
                net_common_w.timer = 0x3C;
                McActNewClr();
                break;
            case -1:
                break;
            case MC_NO_CARD:
                net_common_w.sub = 20;
                net_common_w.timer = 0x384;
                start_card_check();
                break;
            case MC_BROKEN:
                net_common_w.sub = 40;
                net_common_w.timer = 0x384;
                break;
            }
        }
        break;
    case 4:
        /* Steps 4 and 5: "done", then saved. */
        Ncm_mssage_disp_req(0xA);
        if (--net_common_w.timer > 0) {
            if (net_common_w.timer < 0xB && is_confirm_pressed() != 0) {
                net_common_w.sub++;
            }
        } else {
            net_common_w.sub++;
        }
        break;
    case 5:
        r = 1;
        break;
    case 20:
        /* Step 20: no card. Confirm gives up once about 2 seconds have passed; a card coming back tries again. */
        net_common_w.cursor = -0xFF;
        Ncm_mssage_disp_req(0xD);
        Ncm_mssage_disp_req(0xE);
        if (net_common_w.timer > 0) {
            net_common_w.timer--;
        }
        if (net_common_w.timer < 0x349 && is_confirm_pressed() != 0) {
            net_common_w.sub++;
            McActStopSet();
            Ncm_spr_kill(0x400);
        } else {
            run_card_job();
            if (McActConChk(0) != 0) {
                McActStopSet();
                net_common_w.sub = 25;
                net_common_w.timer = 0x14;
            }
        }
        break;
    case 21:
        /* Step 21: gave up. */
        r = -1;
        break;
    case 25:
        /* Step 25: start the check again, back at step 2. */
        net_common_w.unk3 = 0;
        net_common_w.sub = 2;
        net_common_w.timer = 0x14;
        start_card_save(NET_FILE_BUFFER);
        break;
    case 30:
        /* Step 30: another card error (no save, no room ...); confirm gives up after about 2 seconds; the card's
           state changing tries again. */
        net_common_w.cursor = -0xFD;
        Ncm_mssage_disp_req(0xF);
        Ncm_mssage_disp_req(0x10);
        if (net_common_w.timer > 0) {
            net_common_w.timer--;
        }
        if (net_common_w.timer < 0x349 && is_confirm_pressed() != 0) {
            net_common_w.sub = 21;
            McActStopSet();
            Ncm_spr_kill(0x400);
        } else {
            run_card_job();
            if (McActConChk(0) == 0) {
                McActStopSet();
                net_common_w.sub = 25;
                net_common_w.timer = 0x14;
            }
        }
        break;
    case 35:
        /* Step 35 (nothing here sets it): as step 30, but confirm works in the last 10 frames of the wait. */
        Ncm_mssage_disp_req(0xF);
        Ncm_mssage_disp_req(0x10);
        if (net_common_w.timer > 0) {
            net_common_w.timer--;
        }
        if (net_common_w.timer < 0xB && is_confirm_pressed() != 0) {
            net_common_w.sub = 21;
            McActStopSet();
            Ncm_spr_kill(0x400);
        } else {
            switch (step_card_check()) {
            case 1:
                McActStopSet();
                net_common_w.sub = 25;
                net_common_w.timer = 0x14;
                break;
            case 0:
                break;
            }
        }
        break;
    case 40:
        /* Step 40: a broken card; as step 30. */
        Ncm_mssage_disp_req(0xB);
        Ncm_mssage_disp_req(0xC);
        if (net_common_w.timer > 0) {
            net_common_w.timer--;
        }
        if (net_common_w.timer < 0x349 && is_confirm_pressed() != 0) {
            net_common_w.sub = 21;
            Ncm_spr_kill(0x400);
        } else {
            run_card_job();
            if (McActConChk(0) == 0) {
                McActStopSet();
                net_common_w.sub = 25;
                net_common_w.timer = 0x14;
            }
        }
        break;
    case 41:
        /* Step 41 (nothing here sets it): answer -1. */
        r = -1;
        break;
    }
    return r;
}

/* Saves the network settings to a memory card the player picks, a step a frame. It asks which slot (up and down move,
   confirm takes it), checks the card, writes the file and shows that it is done. Each card error opens its own yes/no
   question: no card, not formatted (format it?), no room, an old file to write over, a failed write (try again?). "No"
   goes back to the slot question or gives up. The choose-connection screen (NetMenu_ChooseConnection) runs it every
   frame when the player saves new settings; the player sees the slot question and the card messages. Answers 1 when
   saved, -1 when given up, 0 while working.
   Times are frames at 30 a second. Messages are numbered; their words are in the game's message table, not read yet.
   Step map (net_common_w.sub):
     0, 1     get the card work ready and clear the file's 92,160-byte buffer
     2        the slot question (message 109): up and down pick slot 1 or 2, confirm takes it and starts the check,
              cancel goes to the "stop saving?" question (100)
     3        message 8 ("checking"): ready -> write (4); each card error -> its question group below
     4        message 90 ("writing"); done -> 5; no card -> 110; not formatted -> 120; broken -> 160
     5        message 91 ("saved") for 2 seconds (confirm cuts it short in the last third of a second)
     6        saved: answer 1
   The error questions, each group ten steps apart from 100 (0x64) on. In each, the first step waits 20 frames and
   puts the yes/no up, the next asks, and the last (where there is one) answers -1:
     100-103  "stop saving?" (message 110): yes gives up; no goes back to the slot question (103 waits 20 frames)
     110-112  no card (111)                    120-124  not formatted (106, "format it?"; 107 while formatting;
     130-131  no save yet, room for one (113)            112 when the format failed)
     140-142  no room (114)                    150-152  broken card (118)
     160-162  the write failed (115)           170-172  the card changed while asking (138)
     One answer goes on (write, or format), the other back to the slot question or to "stop saving?".
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 NetFile_SaveToCard(void) {
    s32 result;
    s32 r;
    result = 0;
    switch (net_common_w.sub) {
    case 0:
        /* Steps 0 and 1: start the card work and clear the file's buffer (92,160 bytes). */
        net_common_w.unk3 = 0;
        net_common_w.sub++;
        Net_McWorkInit();
        McActInit(0);
        memset((void *)NET_FILE_BUFFER, 0, 0x16800);
        break;
    case 1:
        if (func_00593730(1) != 0) {
            net_common_w.unk3 = 0;
            net_common_w.timer = 0x14;
            net_common_w.unkA = 0;
            net_common_w.sub++;
            Ncm_spr_D_MENU_set(0xB, 1);
        }
        break;
    case 2:
        /* Step 2: which slot? */
        Ncm_mssage_disp_req(NET_MSG(0x6D));
        Ncm_menu_disp_req(0xB);
        if (net_common_w.timer == 0) {
            r = read_pad_presses();
            if (r & 1) {
                if (net_common_w.unkA != 0) {
                    play_cursor_sound();
                    net_common_w.unkA = 0;
                }
            } else if ((r & 2) && net_common_w.unkA != 1) {
                play_cursor_sound();
                net_common_w.unkA = 1;
            }
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                net_common_w.timer = 0x14;
                net_common_w.sub++;
                net_common_w.unk7A = measure_save_size((void *)NET_ICON_BUFFER);
                net_common_w.unk79 = net_common_w.unkA;
                save_net_settings((void *)NET_FILE_BUFFER);
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                net_common_w.sub = 0x64;
                net_common_w.timer = 0x14;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 3:
        /* Step 3: the card's answer: write, or the question for its error. */
        Ncm_mssage_disp_req(8);
        if (net_common_w.timer == 0) {
            net_common_w.wait = run_card_job();
            switch (net_common_w.wait) {
            case 0:
                net_common_w.sub++;
                net_common_w.timer = 0x3C;
                func_00591C00(0);
                func_00591C10();
                McActSaveSet(net_common_w.unk79, NET_FILE_BUFFER);
                break;
            case MC_NO_CARD:
                net_common_w.sub = 0x6E;
                break;
            case MC_UNFORMATTED:
                net_common_w.sub = 0x78;
                break;
            case MC_NO_SAVE:
                net_common_w.sub = 0x82;
                break;
            case MC_NO_ROOM:
                net_common_w.sub = 0x8C;
                break;
            case MC_BROKEN:
                net_common_w.sub = 0x96;
                break;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 4:
        /* Step 4: write; its answer. */
        Ncm_mssage_disp_req(NET_MSG(0x5A));
        if (net_common_w.timer == 0) {
            McActMain();
            net_common_w.wait = McActResult();
            switch (net_common_w.wait) {
            case 0:
                net_common_w.sub++;
                net_common_w.timer = 0x3C;
                break;
            case MC_NO_CARD:
                net_common_w.sub = 0x6E;
                break;
            case MC_UNFORMATTED:
                net_common_w.sub = 0x78;
                break;
            case MC_BROKEN:
                net_common_w.sub = 0xA0;
                break;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 5:
        /* Step 5: "saved". */
        Ncm_mssage_disp_req(NET_MSG(0x5B));
        if (net_common_w.timer == 0) {
            net_common_w.sub++;
        } else {
            if (--net_common_w.timer < 0xA && is_confirm_pressed() != 0) {
                net_common_w.sub++;
            }
        }
        break;
    case 6:
        /* Step 6: saved: answer 1. (The error questions follow, from step 0x64, 100, on.) */
        result = 1;
        break;
    case 0x64:
        /* Steps 100 to 103: "stop saving?". */
        if (--net_common_w.timer <= 0) {
            net_common_w.yesNo = 0;
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0x65:
        Ncm_mssage_disp_req(NET_MSG(0x6E));
        Ncm_menu_disp_req(4);
        if (net_common_w.timer == 0) {
            r = net_yesno_operation_move();
            switch (r) {
            case 1:
                net_common_w.unk3 = 0;
                net_common_w.timer = 0x14;
                net_common_w.sub++;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                break;
            case -1:
                net_common_w.unk3 = 0;
                net_common_w.sub = 0x67;
                net_common_w.timer = 0x14;
                net_common_w.unkA = 0;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                break;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 0x66:
        result = -1;
        break;
    case 0x67:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk3 = 0;
            net_common_w.sub = 2;
            net_common_w.timer = 0x14;
            net_common_w.unkA = 0;
            Ncm_spr_D_MENU_set(0xB, 1);
        }
        break;
    case 0x6E:
        /* Steps 110 to 112: no card. */
        if (--net_common_w.timer <= 0) {
            net_common_w.yesNo = 0;
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0x6F:
        Ncm_mssage_disp_req(NET_MSG(0x6F));
        Ncm_menu_disp_req(4);
        if (net_common_w.timer == 0) {
            r = net_yesno_operation_move();
            switch (r) {
            case 1:
                net_common_w.unk3 = 0;
                net_common_w.timer = 0x14;
                net_common_w.sub++;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                break;
            case -1:
                net_common_w.unk3 = 0;
                net_common_w.sub = 0x67;
                net_common_w.timer = 0x14;
                net_common_w.unkA = 0;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                break;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 0x70:
        result = -1;
        break;
    case 0x78:
        /* Steps 120 to 124: the card is not formatted. */
        if (--net_common_w.timer <= 0) {
            net_common_w.yesNo = 0;
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0x79:
        Ncm_mssage_disp_req(NET_MSG(0x6A));
        Ncm_menu_disp_req(4);
        if (net_common_w.timer == 0) {
            r = net_yesno_operation_move();
            switch (r) {
            case 1:
                net_common_w.unk3 = 0;
                net_common_w.timer = 0x14;
                net_common_w.sub++;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                start_card_format();
                break;
            case -1:
                net_common_w.unk3 = 0;
                net_common_w.sub = 0x64;
                net_common_w.timer = 0x14;
                net_common_w.unkA = 0;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                break;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 0x7A:
        Ncm_mssage_disp_req(NET_MSG(0x6B));
        if (net_common_w.timer == 0) {
            net_common_w.wait = run_card_job();
            switch (net_common_w.wait) {
            case 0:
                net_common_w.unk3 = 0;
                net_common_w.sub = 0x67;
                net_common_w.timer = 0x3C;
                net_common_w.unkA = 0;
                break;
            case MC_BROKEN:
                net_common_w.yesNo = 0;
                net_common_w.timer = 0x14;
                net_common_w.sub++;
                Ncm_spr_D_MENU_set(0, 2);
                break;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 0x7B:
        Ncm_mssage_disp_req(NET_MSG(0x70));
        Ncm_menu_disp_req(4);
        if (net_common_w.timer == 0) {
            r = net_yesno_operation_move();
            switch (r) {
            case 1:
                net_common_w.unk3 = 0;
                net_common_w.timer = 0x14;
                net_common_w.sub++;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                start_card_format();
                break;
            case -1:
                net_common_w.unk3 = 0;
                net_common_w.sub = 0x67;
                net_common_w.timer = 0x14;
                net_common_w.unkA = 0;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                break;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 0x7C:
        result = -1;
        break;
    case 0x82:
        /* Steps 130 and 131: no save on the card yet (there is room for one). */
        if (--net_common_w.timer <= 0) {
            net_common_w.yesNo = 0;
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
            McActCheckSet();
        }
        break;
    case 0x83:
        Ncm_mssage_disp_req(NET_MSG(0x71));
        Ncm_menu_disp_req(4);
        if (step_card_check() == 0) {
            net_common_w.yesNo = 0;
            net_common_w.sub = 0xAA;
            net_common_w.timer = 0x14;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
        } else if (net_common_w.timer == 0) {
            r = net_yesno_operation_move();
            switch (r) {
            case 1:
                net_common_w.unk3 = 0;
                net_common_w.sub = 4;
                net_common_w.timer = 0x14;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                McActStopSet();
                func_00591C20();
                McActSaveSet(net_common_w.unk79, NET_FILE_BUFFER);
                break;
            case -1:
                net_common_w.unk3 = 0;
                net_common_w.sub = 0x64;
                net_common_w.timer = 0x14;
                net_common_w.unkA = 0;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                break;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 0x8C:
        /* Steps 140 to 142: no room on the card. */
        if (--net_common_w.timer <= 0) {
            net_common_w.yesNo = 0;
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0x8D:
        Ncm_mssage_disp_req(NET_MSG(0x72));
        Ncm_menu_disp_req(4);
        if (net_common_w.timer == 0) {
            r = net_yesno_operation_move();
            switch (r) {
            case 1:
                net_common_w.unk3 = 0;
                net_common_w.timer = 0x14;
                net_common_w.sub++;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                func_00591C20();
                McActSaveSet(net_common_w.unk79, NET_FILE_BUFFER);
                break;
            case -1:
                net_common_w.unk3 = 0;
                net_common_w.sub = 0x67;
                net_common_w.timer = 0x14;
                net_common_w.unkA = 0;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                break;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 0x8E:
        result = -1;
        break;
    case 0x96:
        /* Steps 150 to 152: a broken card. */
        if (--net_common_w.timer <= 0) {
            net_common_w.yesNo = 0;
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0x97:
        Ncm_mssage_disp_req(NET_MSG(0x76));
        Ncm_menu_disp_req(4);
        if (net_common_w.timer == 0) {
            r = net_yesno_operation_move();
            switch (r) {
            case 1:
                net_common_w.unk3 = 0;
                net_common_w.timer = 0x14;
                net_common_w.sub++;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                func_00591C20();
                McActSaveSet(net_common_w.unk79, NET_FILE_BUFFER);
                break;
            case -1:
                net_common_w.unk3 = 0;
                net_common_w.sub = 0x67;
                net_common_w.timer = 0x14;
                net_common_w.unkA = 0;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                break;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 0x98:
        result = -1;
        break;
    case 0xA0:
        /* Steps 160 to 162: the write failed. */
        if (--net_common_w.timer <= 0) {
            net_common_w.yesNo = 0;
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0xA1:
        Ncm_mssage_disp_req(NET_MSG(0x73));
        Ncm_menu_disp_req(4);
        if (net_common_w.timer == 0) {
            r = net_yesno_operation_move();
            switch (r) {
            case 1:
                net_common_w.unk3 = 0;
                net_common_w.timer = 0x14;
                net_common_w.sub++;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                func_00591C20();
                McActSaveSet(net_common_w.unk79, NET_FILE_BUFFER);
                break;
            case -1:
                net_common_w.unk3 = 0;
                net_common_w.sub = 0x67;
                net_common_w.timer = 0x14;
                net_common_w.unkA = 0;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                break;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 0xA2:
        result = -1;
        break;
    case 0xAA:
        /* Steps 170 to 172: the card changed while a question was up. */
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
            McActStopSet();
        }
        break;
    case 0xAB:
        Ncm_mssage_disp_req(NET_MSG(0x8A));
        Ncm_menu_disp_req(4);
        if (net_common_w.timer == 0 || --net_common_w.timer <= 0) {
            r = net_yesno_operation_move();
            switch (r) {
            case 1:
                net_common_w.sub++;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                break;
            case -1:
                net_common_w.unk3 = 0;
                net_common_w.sub = 0x67;
                net_common_w.timer = 0x14;
                net_common_w.unkA = 0;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                break;
            }
        }
        break;
    case 0xAC:
        result = -1;
        break;
    }
    return result;
}

/* Runs the main program's memory card check and save screens for the network settings: 0 while they run, 1 when they
   ended well, -1 when the card reported an error. The update steps (ms_net_patch_set) run it every frame while they
   save; the player sees the main game's own memory card screens.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 run_card_screen(void) {
    s32 r = 0;

    switch (gNetCommonDialogStep[0]) {
    case 0:
        Card_SetUpScreen(4, 1);
        gNetCommonDialogStep[0]++;
        break;
    case 1:
        if (SaveScreen_Run() == 0) {
            s32 err = McActResult();

            gNetCommonDialogKind[0] = 0;
            gNetCommonDialogStep[0] = 0;
            if (err == 0) {
                r = 1;
            } else {
                r = -1;
            }
        }
        break;
    }
    return r;
}

/* Opens a message box on the save screen with message, and notes step as the step to go on to once it is shut. The
   lobby's saves (SaveNetFile_ForLobby, SaveNetFileBr) call it for each box the player sees. It sends the save's
   steps to their box helper (step 100), which shows the box for 8 frames before going on, and starts a countdown of
   930 frames (31 seconds at 30 a second) that the steps use as the time before they give up.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0028A110
void dialog_open_set(s8 step, s8 message) {
    net_common_w.nextStep = step;
    net_common_w.message = message;
    net_common_w.dialogStep = 0x64;
    net_common_w.timer = 8;
    net_common_w.wait = 0x3A2;
}

/* Shuts the save screen's message box, then goes on to step: it sends the save's steps to their box-closing helper
   (step 110), which waits 3 frames. The lobby's saves (SaveNetFile_ForLobby, SaveNetFileBr) call it as a box ends.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007D2890
// src: MH1 0x0028A150
void dialog_close_set(s8 step) {
    net_common_w.nextStep = step;
    net_common_w.dialogStep = 0x6E;
}

/* Turns a save screen message number into the web browser's error number for it, so the browser's save
   (SaveNetFileBr) shows its own box for the same news; 0 for the messages that have none. The messages (as
   SaveNetFile_ForLobby uses them): 29 "checking the card" -> 20; 49 "saving" -> 40; 50 "saved" -> 41; 44 "insert a
   card" -> -10; 35 "the card is broken" -> -21; 114 "no room or not formatted" -> -23.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007D3370
// src: MH1 0x0028B210
s32 mc_bs_chg(s8 message) {
    s32 error;

    error = 0;
    switch (message) {
    case 29:
        error = 20;
        break;
    case 49:
        error = 40;
        break;
    case 50:
        error = 41;
        break;
    case 44:
        error = -10;
        break;
    case 35:
        error = -21;
        break;
    case 114:
        error = -23;
        break;
    }
    return error;
}
