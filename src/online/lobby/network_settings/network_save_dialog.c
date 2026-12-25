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

/* Answers its argument unchanged (it makes the compiler treat the value as worked out).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static inline s32 Value(s32 v) {
    return v;
}

/* Draws count of the dialog's pictures, each moved down by dy and one pixel narrower on the right of its texture.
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
        /* match: the helper keeps the two halves in the original's registers */
        d.color = (def->colHi << 16) | Value(def->colLo);
        def++;
        Sprite2D_DrawTexRectScreen(&d);
    }
}

/* Makes the network settings file on the memory card in slot 1, one step a frame: starts the save, checks the card,
   and by the card job's answer writes the settings, or asks first (yes/no) whether to overwrite, to format the card or
   to try again; each refusal or failure shows its message and starts over or gives up. Returns 1 when saved, -1 when
   the player gave up, 0 while working.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 NetFile_Create(void) {
    s32 r = 0;
    s32 error;

    switch (net_common_w.sub) {
    case 0:
        /* Step 0: start: load the save icon and start the save. */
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
                Ncm_mssage_disp_req(0x68);
            } else {
                Ncm_mssage_disp_req(0x65);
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
        if (net_common_w.wait == 0) {
            Ncm_mssage_disp_req(0x68);
        } else {
            Ncm_mssage_disp_req(0x65);
        }
        if (--net_common_w.timer <= 0) {
            net_common_w.sub = 0;
        }
        break;
    case 10:
        /* Steps 10-12: no card: give up, or put one in and start over. */
        net_common_w.cursor = -0xFF;
        Ncm_mssage_disp_req(0x66);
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
        r = -1;
        break;
    case 12:
        Ncm_mssage_disp_req(0x66);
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
            Ncm_mssage_disp_req(0x67);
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
        r = -1;
        break;
    case 22:
        Ncm_mssage_disp_req(0x67);
        if (--net_common_w.timer <= 0) {
            net_common_w.sub = 0;
        }
        break;
    case 30:
        /* Steps 30-32: the write failed. */
        if (net_common_w.wait == 0) {
            Ncm_mssage_disp_req(0x8D);
        } else {
            Ncm_mssage_disp_req(0x69);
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
        r = -1;
        break;
    case 32:
        if (net_common_w.wait == 0) {
            Ncm_mssage_disp_req(0x8D);
        } else {
            Ncm_mssage_disp_req(0x69);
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
            Ncm_mssage_disp_req(0x6A);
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
        Ncm_mssage_disp_req(0x6B);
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
        Ncm_mssage_disp_req(0x88);
        if ((net_common_w.timer == 0 || --net_common_w.timer <= 0) && is_confirm_pressed() != 0) {
            net_common_w.sub = 0;
        }
        break;
    case 45:
        if (net_common_w.timer == 0 || --net_common_w.timer <= 0) {
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 46:
        Ncm_mssage_disp_req(0x8C);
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
        r = -1;
        break;
    case 49:
        /* Steps 49-53: the save was not written over. */
        Ncm_mssage_disp_req(0x6A);
        if (--net_common_w.timer <= 0) {
            net_common_w.sub = 51;
            net_common_w.timer = 0x14;
            net_common_w.yesNo = 1;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 50:
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            net_common_w.yesNo = 1;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 51:
        Ncm_mssage_disp_req(0x78);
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
    case 53:
        r = -1;
        break;
    case 60:
        /* Steps 60-62: the card is damaged. */
        Ncm_mssage_disp_req(0x75);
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
        r = -1;
        break;
    case 62:
        Ncm_mssage_disp_req(0x75);
        if (--net_common_w.timer <= 0) {
            net_common_w.sub = 0;
        }
        break;
    case 70:
        /* Steps 70-73: another card error. */
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            net_common_w.yesNo = 1;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 71:
        if (net_common_w.wait == 0) {
            Ncm_mssage_disp_req(0x8E);
        } else {
            Ncm_mssage_disp_req(0x87);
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
        r = -1;
        break;
    case 73:
        if (net_common_w.wait == 0) {
            Ncm_mssage_disp_req(0x8E);
        } else {
            Ncm_mssage_disp_req(0x87);
        }
        if (--net_common_w.timer <= 0) {
            net_common_w.sub = 0;
        }
        break;
    }
    return r;
}

/* Always 1; NetFile_SaveToCard passes it 0.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 func_00591C00(s32 unused) {
    return 1;
}

/* Empty.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_00591C10(void) {
}

/* Empty.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_00591C20(void) {
}

/* Loads the network settings file from the memory card in slot 1, a step a frame. When its flags are good the game
   takes it as its network settings (CNFile). A card error shows its message first. Answers 1 when done, -1 after an
   error, 0 while working.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 NetFile_Load(void) {
    s32 r = 0;
    s32 error;
    s16 slot;

    switch (net_common_w.sub) {
    case 0:
        /* Step 0: start: read the card. */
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
        net_common_w.sub = 2;
        break;
    case 2:
        /* Step 2: the card's answer. */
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
        /* Steps 3 and 4: load the file; its answer. */
        Ncm_mssage_disp_req(0x61);
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
            net_common_w.timer = 0x3C;
            net_common_w.unk79 = net_common_w.unkD;
            start_card_load(NET_FILE_BUFFER);
        }
        break;
    case 4:
        Ncm_mssage_disp_req(0x61);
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
        Ncm_mssage_disp_req(0x62);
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
        r = 1;
        break;
    case 10:
        /* Step 10: the error's message, by what went wrong. */
        switch (net_common_w.wait) {
        case MC_NO_CARD:
            Ncm_mssage_disp_req(0x83);
            error = -0xFF;
            break;
        case MC_UNFORMATTED:
            Ncm_mssage_disp_req(0x91);
            error = -0xFE;
            break;
        case MC_NO_SAVE:
            error = -0xFD;
            Ncm_mssage_disp_req(0x84);
            break;
        case MC_NO_ROOM:
            error = -0xFC;
            Ncm_mssage_disp_req(0x84);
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
        Ncm_mssage_disp_req(0x63);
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
    case 22:
        r = -1;
        break;
    }
    return r;
}

/* Always answers 1.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 func_00593730(s32 unused) {
    return 1;
}

/* Saves the network settings to the memory card in slot 1, as Monster Hunter's SaveNetFile does: makes the save, writes
   the settings and shows "done". On a card error it shows its message until the card is back (then tries again) or the
   player gives up. Answers 1 when saved, -1 when given up, 0 while working.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 SaveNetFile(void) {
    s32 r = 0;

    switch (net_common_w.sub) {
    case 0:
        /* Steps 0 and 1: start: load the save icon and start the save. */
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
        /* Step 2: the card's answer: write, or wait for the card (up to 900 frames). */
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
        /* Steps 20-41: the error messages; the card coming back tries again, giving up answers -1. */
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
        r = -1;
        break;
    case 25:
        net_common_w.unk3 = 0;
        net_common_w.sub = 2;
        net_common_w.timer = 0x14;
        start_card_save(NET_FILE_BUFFER);
        break;
    case 30:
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
        r = -1;
        break;
    }
    return r;
}

/* Saves the network settings to a memory card the player picks, a step a frame. It asks which slot (up and down move,
   confirm takes it), checks the card, writes the file and shows that it is done. Each card error opens its own yes/no
   question: no card, not formatted (format it?), no room, an old file to write over, a failed write (try again?). "No"
   goes back to the slot question or gives up. Answers 1 when saved, -1 when given up, 0 while working.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 NetFile_SaveToCard(void) {
    s32 result;
    s32 r;
    result = 0;
    switch (net_common_w.sub) {
    case 0:
        /* Steps 0 and 1: start the card work. */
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
        Ncm_mssage_disp_req(0x6D);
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
        Ncm_mssage_disp_req(0x5A);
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
        Ncm_mssage_disp_req(0x5B);
        if (net_common_w.timer == 0) {
            net_common_w.sub++;
        } else {
            if (--net_common_w.timer < 0xA && is_confirm_pressed() != 0) {
                net_common_w.sub++;
            }
        }
        break;
    case 6:
        /* Steps 6 on: the error questions, ten steps apart (0x64 on), each asking yes or no. */
        result = 1;
        break;
    case 0x64:
        if (--net_common_w.timer <= 0) {
            net_common_w.yesNo = 0;
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0x65:
        Ncm_mssage_disp_req(0x6E);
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
        if (--net_common_w.timer <= 0) {
            net_common_w.yesNo = 0;
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0x6F:
        Ncm_mssage_disp_req(0x6F);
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
        if (--net_common_w.timer <= 0) {
            net_common_w.yesNo = 0;
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0x79:
        Ncm_mssage_disp_req(0x6A);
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
        Ncm_mssage_disp_req(0x6B);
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
        Ncm_mssage_disp_req(0x70);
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
        if (--net_common_w.timer <= 0) {
            net_common_w.yesNo = 0;
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
            McActCheckSet();
        }
        break;
    case 0x83:
        Ncm_mssage_disp_req(0x71);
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
        if (--net_common_w.timer <= 0) {
            net_common_w.yesNo = 0;
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0x8D:
        Ncm_mssage_disp_req(0x72);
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
        if (--net_common_w.timer <= 0) {
            net_common_w.yesNo = 0;
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0x97:
        Ncm_mssage_disp_req(0x76);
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
        if (--net_common_w.timer <= 0) {
            net_common_w.yesNo = 0;
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0xA1:
        Ncm_mssage_disp_req(0x73);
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
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
            net_common_w.timer = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
            McActStopSet();
        }
        break;
    case 0xAB:
        Ncm_mssage_disp_req(0x8A);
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
   ended well, -1 when the card reported an error.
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

/* Opens a message box on the save screen with message, and notes step as the step to go on to once it is shut.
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

/* Shuts the save screen's message box, then goes on to step.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007D2890
// src: MH1 0x0028A150
void dialog_close_set(s8 step) {
    net_common_w.nextStep = step;
    net_common_w.dialogStep = 0x6E;
}

/* Turns a save screen message number into the web browser's error number for it; 0 for the messages that have none (the
   name is Capcom's, from Monster Hunter's symbols).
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
