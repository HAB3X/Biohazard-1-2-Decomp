// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > network settings > settings_menu_steps.c */
/* NETWK.BIN: the network settings menu's steps: the first screen, choosing a memory card
   slot, and the state machine that moves between the settings screens. Built with an older compiler than the rest. */
#include "common.h"
#include "netwk_yn.h"
#include "capcom/yn.h"
#include "collection_f2.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "src/engine/memory_cards/save_work.h"
#include "settings_menu_steps_externs.h"

s32 Yn_NetcnfMenuMove(void);
void yn_mc_set_current(u8 *mc, s32 slot);
s32 Yn_McGmfileCheck(u8 *mc);
s32 Yn_McFormat(u8 *mc);


#define W gNetSettingsWork

/* One frame of the network settings screens: sets them up, offers the stored settings, runs the settings list and
   the questions on leaving. Returns 0 while they run, 1 or 2 when a setting was chosen and -1 when the player left.
   File 1 JP/US + File 2 only. */
s32 run_settings_screens(void) {
    clear_keyboard_shown();
    switch (gNetSettingsStep) {
    case 0:
        skip_net_frontend_audio_init();
        gNetSettingsWork = (ObYnWork *)gOptionsWorkMemory[0];
        memset(gNetSettingsWork, 0, 0x1AF00);
        load_netcnf_modules(gNetSettingsWork->unk1180);
        gNetSettingsWork->unk8 = D_0068C740[0];
        gNetSettingsWork->unkC = D_0068C744[0];
        shutdown_net_interface();
        yn_proxy_wk_load();
        if (D_0023C22C == 0) {
            flSetRenderState(0x14, 0xFF000000);
            gNetSettingsStep = 1;
        } else {
            gNetSettingsStep = 2;
        }
        Lobby_InitKeyboard();
        gNetSettingsWork->msg = 0x38;
        break;
    case 1:
        gNetSettingsWork->timer++;
        switch (read_settings_list()) {
        case 0:
            break;
        case 1:
            gNetSettingsStep = 5;
            gNetSettingsWork->scanStep = 0;
            gNetSettingsWork->listDetail = 0;
            gNetSettingsWork->msg = 0;
            break;
        case -1:
            gNetSettingsStep = 5;
            gNetSettingsWork->scanStep = 0;
            gNetSettingsWork->listDetail = 0;
            gNetSettingsWork->msg = 0;
            break;
        case -2:
            gNetSettingsStep = 8;
            gNetSettingsWork->msg = 6;
            gNetSettingsWork->unk1F = 0;
            eft26_e();
            break;
        case -3:
            gNetSettingsStep = 9;
            gNetSettingsWork->scanStep = 0;
            gNetSettingsWork->listDetail = 0;
            gNetSettingsWork->unk1F = 0;
            gNetSettingsWork->msg = 0x1D;
            eft26_e();
            gNetSettingsWork->unk4A = 1;
            gNetSettingsWork->buttonSet = 4;
            gNetSettingsWork->unk4C = 1;
            gNetSettingsWork->screen = 1;
            gNetSettingsWork->help = 1;
            gNetSettingsWork->helpVariant = 0;
            break;
        }
        break;
    case 2:
        gNetSettingsWork->timer++;
        switch (offer_stored_settings()) {
        case 1:
            gNetSettingsStep = 6;
            gNetSettingsWork->step = 0;
            gNetSettingsWork->unk4A = 0;
            gNetSettingsWork->buttonSet = 0;
            gNetSettingsWork->unk4C = 0;
            gNetSettingsWork->screen = 0;
            gNetSettingsWork->help = 0;
            gNetSettingsWork->helpVariant = 0;
            break;
        case -1:
            gNetSettingsStep = 8;
            gNetSettingsWork->msg = 0x2B;
            eft26_e();
            break;
        case -2:
            gNetSettingsStep = 8;
            gNetSettingsWork->msg = 6;
            eft26_e();
            break;
        case -3:
            gNetSettingsStep = 8;
            gNetSettingsWork->msg = 5;
            eft26_e();
            break;
        case -4:
            gNetSettingsStep = 8;
            gNetSettingsWork->msg = 0x2B;
            eft26_e();
            break;
        case -5:
            gNetSettingsStep = 8;
            gNetSettingsWork->msg = 0x1D;
            eft26_e();
            break;
        }
        break;
    case 3:
        yn_scecom_reboot();
        break;
    case 5:
        gNetSettingsWork->timer++;
        gNetSettingsWork->numEditing = 0;
        Yn_KeepRepeat(gMenuPad);
        switch (Yn_NetcnfMenuMove()) {
        case 0:
            break;
        case 1:
            gNetSettingsStep = 6;
            gNetSettingsWork->step = 0;
            gNetSettingsWork->unk4A = 0;
            gNetSettingsWork->buttonSet = 0;
            gNetSettingsWork->unk4C = 0;
            gNetSettingsWork->screen = 0;
            gNetSettingsWork->help = 0;
            gNetSettingsWork->helpVariant = 0;
            break;
        case 2:
            gNetSettingsStep = 3;
            gNetSettingsWork->step = 0;
            gNetSettingsWork->listDetail = 0;
            gNetSettingsWork->msg = 0x1A;
            gNetSettingsWork->unk1F = 0;
            eft26_e();
            break;
        case -1:
            gNetSettingsStep = 7;
            gNetSettingsWork->step = 0;
            gNetSettingsWork->msg = 0x1A;
            gNetSettingsWork->listDetail = 0;
            gNetSettingsWork->unk1F = 0;
            eft26_e();
            break;
        case -2:
            gNetSettingsStep = 1;
            gNetSettingsWork->step = 0;
            break;
        }
        break;
    case 6:
        end_settings_screens();
        return gNetSettingsWork->changed + 1;
    case 7:
        gNetSettingsWork->timer++;
        if (gMenuPad[0] & 0x10) {
            gNetSettingsWork->msg = 0;
            request_network_menu_sound_event_one();
            gNetSettingsStep = 5;
        } else if (gMenuPad[0] & 0x20) {
            if (gNetSettingsWork->unk1F != 0) {
                request_net_menu_sound_0a();
                end_settings_screens();
                return -1;
            }
            gNetSettingsWork->msg = 0;
            request_network_menu_sound_event_one();
            gNetSettingsStep = 5;
        } else if (gMenuPad[0] & 3) {
            if (gMenuPad[0] & 1) {
                gNetSettingsWork->unk1F--;
            }
            if (gMenuPad[0] & 2) {
                gNetSettingsWork->unk1F++;
            }
            gNetSettingsWork->unk1F = (gNetSettingsWork->unk1F + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case 8:
        gNetSettingsWork->timer++;
        if ((gMenuPad[0] & 0x20) || (gMenuPad[0] & 0x10)) {
            request_net_menu_sound_0a();
            end_settings_screens();
            gNetCommonCursor[0] = 0;
            return -1;
        }
        break;
    case 9:
        if ((gMenuPad[0] & 0x20) || (gMenuPad[0] & 0x10)) {
            gNetSettingsStep = 5;
            gNetSettingsWork->msg = 0;
            request_net_menu_sound_0a();
        }
        break;
    }
    if (gNetSettingsStep == 3) {
        return 0;
    }
    gNetSettingsWork->textMode = yn_get_halftype();
    yn_set_halftype(1);
    yn_set_pal(0x80808080);
    yn_set_size(0x16, 0x14);
    yn_set_z(-0x20);
    yn_title_font();
    yn_message_font();
    yn_button_font();
    yn_dialog_font_sub();
    yn_help_font();
    draw_screen_pictures();
    if (D_0023C228 != 0) {
        DispSoftkeyboard(0);
    }
    yn_set_halftype(gNetSettingsWork->textMode);
    return 0;
}

/* 1 instruction short, 15 places differ. Two of them (the cursor and detail compares before a pad test) put the
   compare's result in $at where this file's compiler (3.0.3, which run_settings_screens needs) uses v0 whenever the
   next instruction is `lui $at`; only the 2003 builds (3.0b38 and later) write it the original's way, and they
   compile the rest of the function differently. The others: the slot loop's hoists, an if/else the other way round,
   the number editor's divides, and two store orders */
#ifdef NON_MATCHING
/* Puts the slot choice on the first slot that holds a card, or on slot 1 when neither does.
   File 1 JP/US + File 2 only. */
static inline void SelectFirstCardSlot(ObYnWork *w) {
    s32 slot;

    for (slot = 0; slot < 2; slot++) {
        if (w->cardSlots & (1 << slot)) {
            break;
        }
    }
    if (slot == 2) {
        slot = 0;
    }
    w->unk11 = slot;
}

/* One frame of the settings list screen. Returns 0 while it stays open, 1 to use the chosen setting, 2 to start the
   game disc's network setup guide, -1 when cancel was pressed (a question whether to leave follows) and -2 when the
   memory card changed and the list must be read again.
   File 1 JP/US + File 2 only. */
s32 Yn_NetcnfMenuMove(void) {
    s32 i;
    s32 r;
    s8 old;
    ObYnWork *w;

    if ((W->step >= 6 && W->step <= 8) || (W->step >= 12 && W->step <= 13)) {
        if (is_card_slot_lost() != 0) {
            W->step = 15;
            W->msg = 7;
            eft26_e();
        }
    }
    w = W;
    switch (w->step) {
    case 0:
        W->step++;
        i = 1;
        do {
            (&W->listDetail)[i] = 0;
            i++;
        } while (i < 16);
        reset_card_screen(&W->cardCheck);
        yn_proxy_wk_load();
    case 1:
        W->unk4A = 1;
        W->buttonSet = !(W->listDetail >= 2) ? 2 : 4;
        W->unk4C = 1;
        W->screen = 1;
        W->help = 1;
        r = W->listDetail;
        if (r >= 2) {
            r = 2;
        }
        W->helpVariant = r;
        if (is_card_slot_lost() != 0) {
            return -2;
        }
        if (gMenuPad[0] & 0x10) {
            return -1;
        }
        if (gMenuPad[0] & 0x20) {
            switch (W->listDetail) {
            case 0:
                W->step = 19;
                W->msg = 0x37;
                W->unk1F = 0;
                break;
            case 1:
                W->step = 2;
                break;
            default:
                W->step = 18;
                break;
            }
            request_net_menu_sound_0a();
            break;
        }
        if (gMenuPad[0] & 0x200) {
            if (W->listDetail >= 2) {
                W->backStep = W->step;
                W->step = 13;
                W->msg = 0x19;
                request_net_menu_sound_0a();
            }
        } else if (gMenuPad[0] & 3) {
            if (W->listDetail >= 2) {
                if (W->cursor > 0 && (gMenuPad[0] & 1)) {
                    W->cursor--;
                }
                if (W->cursor < W->entryCount - 1 && (gMenuPad[0] & 2)) {
                    W->cursor++;
                }
                if (W->cursor - W->listTop < 0 && W->listTop > 0 && (gMenuPad[0] & 1)) {
                    W->listTop--;
                }
                if (W->cursor >= 2) {
                    if (W->listTop < W->entryCount - 2 && (gMenuPad[0] & 2)) {
                        W->listTop++;
                    }
                }
            }
            if (W->listDetail > 0 && (gMenuPad[0] & 1)) {
                W->listDetail--;
                request_net_menu_sound_2b();
            }
            if (W->listDetail < W->entryCount + 1 && (gMenuPad[0] & 2)) {
                W->listDetail++;
                request_net_menu_sound_2b();
            }
        }
        break;
    case 2:
        W->step++;
        i = 0;
        do {
            if (i != 0 && i != 3 && i != 4) {
                (&W->listDetail)[i] = 0;
            }
            i++;
        } while (i < 16);
        W->step = 13;
        W->backStep = 6;
        W->msg = 0x17;
        yn_proxy_wk_load();
        break;
    case 3:
        w->unk4A = 3;
        W->buttonSet = 2;
        W->unk4C = 0x13;
        W->screen = 0x15;
        W->help = 0x1E;
        W->helpVariant = 0;
        if (yn_mc_device_check_all(&W->cardCheck) >= 0) {
            W->cardSlots |= ((((u8 *)W)[0x10DA] | ((u8 *)W)[0x10DB]) >> 1) & 3;
            if (W->cardSlots != 0) {
                W->step++;
                SelectFirstCardSlot(W);
            } else {
                W->step = 15;
                W->msg = 6;
                eft26_e();
            }
        }
        break;
    case 4:
        if (gMenuPad[0] & 0x10) {
            go_to_settings_screen(14);
        } else if (gMenuPad[0] & 0x20) {
            W->step++;
            request_net_menu_sound_0a();
            yn_mc_set_current((u8 *)W + 0x10D8, W->unk11);
            yn_mc_gmfile_current_set((u8 *)W + 0x10D8);
        } else if (gMenuPad[0] & 3) {
            i = old = W->unk11;
            do {
                if (gMenuPad[0] & 1) {
                    i--;
                }
                if (gMenuPad[0] & 2) {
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
    case 5:
        if ((r = Yn_McGmfileCheck((u8 *)W + 0x10D8)) != -2) {
            eft26_e();
            switch (r) {
            case -1:
                W->step = 13;
                W->backStep = 6;
                W->msg = 0x17;
                break;
            case -7:
                W->step = 15;
                W->msg = 0x2C;
                break;
            case -5:
                W->step = 16;
                W->msg = 10;
                W->unk1F = 0;
                eft26_e();
                break;
            default:
                W->step = 15;
                W->msg = 0x22;
                break;
            }
        }
        break;
    case 6:
        W->unk4A = 15;
        W->buttonSet = 2;
        W->unk4C = 0x13;
        W->screen = 0x16;
        W->help = 0x1F;
        W->helpVariant = 0;
        if (gMenuPad[0] & 0x10) {
            go_to_settings_screen(14);
        } else if (gMenuPad[0] & 0x20) {
            W->proxyUse = 1 - W->proxyCursor;
            request_net_menu_sound_0a();
        } else if (gMenuPad[0] & 8) {
            request_net_menu_sound_2a();
            if (W->proxyUse != 0) {
                W->step = 7;
                W->backStep = W->step;
            } else {
                W->backStep = W->step;
                W->step = 8;
                W->msg = 0x18;
            }
        } else if (gMenuPad[0] & 3) {
            if (gMenuPad[0] & 1) {
                W->proxyCursor--;
            }
            if (gMenuPad[0] & 2) {
                W->proxyCursor++;
            }
            W->proxyCursor = (W->proxyCursor + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case 7:
        W->unk4A = 16;
        W->buttonSet = 2;
        W->unk4C = 0x13;
        W->screen = 0x17;
        W->help = 0x20;
        W->helpVariant = W->menuCursor;
        if (gMenuPad[0] & 0x10) {
            go_to_settings_screen(14);
        } else if (gMenuPad[0] & 0x20) {
            request_net_menu_sound_0a();
            switch (W->menuCursor) {
            case 0:
                W->step = 11;
                yn_keyboard_init(1, (char *)W + 0xED8);
                break;
            case 1:
                W->step = 12;
                yn_port_init((u16 *)((u8 *)W + 0xED4));
                break;
            case 2:
                W->step = 11;
                yn_keyboard_init(1, (char *)W + 0xFD8);
                break;
            case 3:
                W->step = 12;
                yn_port_init((u16 *)((u8 *)W + 0xED6));
                break;
            }
        } else if (gMenuPad[0] & 4) {
            W->step = 6;
            request_net_menu_sound_2a();
        } else if (gMenuPad[0] & 8) {
            if (W->proxyHttp != 0 && W->proxyHttpPort != 0) {
                W->step = 8;
                W->msg = 0x18;
                request_net_menu_sound_2a();
            } else {
                request_network_menu_sound_event_three();
            }
        } else if (gMenuPad[0] & 3) {
            if (gMenuPad[0] & 1) {
                W->menuCursor--;
            }
            if (gMenuPad[0] & 2) {
                W->menuCursor++;
            }
            W->menuCursor = (W->menuCursor + 4) % 4;
            request_net_menu_sound_2b();
        }
        break;
    case 8:
        if (gMenuPad[0] & 0x10) {
            W->step = 6;
            W->msg = 0;
            request_network_menu_sound_event_one();
        } else if (gMenuPad[0] & 0x20) {
            if (W->unk1F != 0) {
                W->step++;
                request_net_menu_sound_0a();
                W->step = 10;
                W->msg = 0x32;
                yn_proxy_wk_save();
            } else {
                W->step = 6;
                W->msg = 0;
                request_network_menu_sound_event_one();
            }
        } else if (gMenuPad[0] & 3) {
            if (gMenuPad[0] & 1) {
                W->unk1F--;
            }
            if (gMenuPad[0] & 2) {
                W->unk1F++;
            }
            W->unk1F = (W->unk1F + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case 9:
        if ((r = yn_mc_gmfile_save((u8 *)W + 0x10D8)) != -2) {
            eft26_e();
            switch (r) {
            case -1:
                W->step = 10;
                W->msg = 0x13;
                break;
            case -3:
            case -7:
                W->step = 13;
                W->msg = 0x14;
                break;
            case -6:
                W->step = 13;
                W->msg = 0x1F;
                break;
            case -5:
                W->step = 13;
                W->msg = 9;
                break;
            default:
                W->step = 13;
                W->msg = 0x22;
                break;
            }
        }
        break;
    case 10:
        if (gMenuPad[0] & 0x20) {
            W->step = 0;
            W->msg = 0;
            request_net_menu_sound_0a();
            return -2;
        }
        break;
    case 11:
        if (run_soft_keyboard() != 0) {
            W->step = W->backStep;
        }
        break;
    case 12:
        W->numEditing = 2;
        if (gMenuPad[0] & 0x10) {
            W->step = W->backStep;
            *W->numTarget = W->numBackup;
            W->numDigitPos = 0;
            request_network_menu_sound_event_one();
        } else if (gMenuPad[0] & 0x20) {
            W->step = W->backStep;
            W->numDigitPos = 0;
            request_net_menu_sound_0a();
        } else if (gMenuPad[0] & 0xC) {
            if (gMenuPad[0] & 4) {
                if (W->numStep != 10000) {
                    W->numStep *= 10;
                    W->numDigitPos++;
                }
            }
            if (gMenuPad[0] & 8) {
                if (W->numStep != 1) {
                    W->numStep /= 10;
                    W->numDigitPos--;
                }
            }
            request_net_menu_sound_2b();
        } else {
            u32 pad = gMenuPad[0] | W->unk30;

            if (pad & 3) {
                u16 step = W->numStep;
                u16 *target = W->numTarget;
                u16 value = *target;
                u32 digit = value / step % 10;
                s32 base = value - step * digit;

                do {
                    if (pad & 1) {
                        digit = (digit + 9) % 10;
                    }
                    if (pad & 2) {
                        digit = (digit + 11) % 10;
                    }
                } while ((u32)(base + digit * step) >= 0x10000);
                *target = base + digit * step;
                request_net_menu_sound_2b();
            }
        }
        break;
    case 13:
        if ((gMenuPad[0] & 0x20) || (gMenuPad[0] & 0x10)) {
            W->step = W->backStep;
            W->msg = 0;
            request_net_menu_sound_0a();
        }
        break;
    case 14:
        if (gMenuPad[0] & 0x10) {
            W->step = W->backStep;
            W->msg = 0;
            request_network_menu_sound_event_one();
        } else if (gMenuPad[0] & 0x20) {
            if (W->unk1F != 0) {
                W->step = 0;
                request_net_menu_sound_0a();
                W->msg = 0;
                return -2;
            } else {
                W->step = W->backStep;
                W->msg = 0;
                request_network_menu_sound_event_one();
            }
        } else if (gMenuPad[0] & 3) {
            if (gMenuPad[0] & 1) {
                W->unk1F--;
            }
            if (gMenuPad[0] & 2) {
                W->unk1F++;
            }
            W->unk1F = (W->unk1F + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case 15:
        if (gMenuPad[0] & 0x20) {
            W->step = 0;
            W->msg = 0;
            request_net_menu_sound_0a();
            return -2;
        }
        break;
    case 16:
        if (gMenuPad[0] & 0x10) {
            W->step = 2;
            W->msg = 0;
            request_network_menu_sound_event_one();
        } else if (gMenuPad[0] & 0x20) {
            if (W->unk1F != 0) {
                W->step = 17;
                request_net_menu_sound_0a();
                W->msg = 11;
                reset_card_screen(&W->cardCheck);
            } else {
                W->step = 2;
                W->msg = 0;
                request_network_menu_sound_event_one();
            }
        } else if (gMenuPad[0] & 3) {
            if (gMenuPad[0] & 1) {
                W->unk1F--;
            }
            if (gMenuPad[0] & 2) {
                W->unk1F++;
            }
            W->unk1F = (W->unk1F + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case 17:
        switch (Yn_McFormat((u8 *)W + 0x10D8)) {
        case -2:
            break;
        case -1:
            W->step = 13;
            W->backStep = 5;
            W->msg = 12;
            reset_card_screen(&W->cardCheck);
            eft26_e();
            break;
        default:
            W->step = 13;
            W->backStep = 2;
            W->msg = 13;
            reset_card_screen(&W->cardCheck);
            eft26_e();
            break;
        }
        break;
    case 18:
        yn_strcpy((char *)W + 0x1ACB4,
                  yn_netcnf_search_usr_name((YnNetcnf *)W->unk1180, (char *)W + W->cursor * 0x1340 + 0xAF00));
        {
            char *name = (char *)W + 0x1ACB4;

            if (name == NULL || *name == 0) {
                W->step = 13;
                W->backStep = 1;
                W->msg = 0x33;
                eft26_e();
                break;
            }
        }
#ifdef VERSION_F2
        /* File 2 refuses an entry of state 1 whose record has a name, type 2 and the mark 0xFF. */
        if (W->entries[W->cursor].state == 1) {
            u8 *record = (u8 *)W + W->cursor * 0x1340;

            if (*(s8 *)(record + 0xB700) != 0 && *(s32 *)(record + 0xC200) == 2 && *(u8 *)(record + 0xC225) == 0xFF) {
                W->step = 13;
                W->backStep = 1;
                W->msg = 0x1B;
                eft26_e();
                break;
            }
        }
#endif
        if (W->entries[W->cursor].id < 0) {
            W->step = 13;
            W->backStep = 1;
            W->msg = 5;
            eft26_e();
        } else if (yn_hard_type_check(W->entries[W->cursor].id) < 0) {
            W->step = 13;
            W->backStep = 1;
            W->msg = 5;
            eft26_e();
        } else if (yn_netcnf_magicno_check((YnNetcnf *)W->unk1180) != 0) {
            W->step = 15;
            W->msg = 0x1D;
            eft26_e();
        } else {
            if (yn_netcnf_pastproxy_check((u8 *)&W->proxyUse, D_0035F920) < 0) {
                W->changed = 1;
            }
            if (yn_netcnf_pastdata_check(
                    (YnConfig *)D_0035EF00, (YnCombo *)&W->entries[W->cursor], 1) < 0) {
                W->changed = 1;
            }
            yn_backup_allwork((NetcnfData *)W->entries[W->cursor].config);
            yn_setup_allwork((NetcnfData *)W->entries[W->cursor].config);
            return 1;
        }
        break;
    case 19:
        if (gMenuPad[0] & 0x10) {
            W->step = 1;
            W->msg = 0;
            request_network_menu_sound_event_one();
        } else if (gMenuPad[0] & 0x20) {
            if (W->unk1F != 0) {
                W->step = 0;
                request_net_menu_sound_0a();
                W->msg = 0;
                return 2;
            } else {
                W->step = 1;
                W->msg = 0;
                request_network_menu_sound_event_one();
            }
        } else if (gMenuPad[0] & 3) {
            if (gMenuPad[0] & 1) {
                W->unk1F--;
            }
            if (gMenuPad[0] & 2) {
                W->unk1F++;
            }
            W->unk1F = (W->unk1F + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    }
    return 0;
}
#endif
