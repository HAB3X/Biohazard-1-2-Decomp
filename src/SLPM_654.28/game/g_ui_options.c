/* GAME.BIN (File 1 only): the original options screen. File 2's version is longer and lives elsewhere. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "ctrl.h"
#include "options.h"
#include "enemy.h"

/* The options screen's state at D_00720BE0. */
typedef struct {
    u8 step;            /* 0x0: 0 set-up, 1 running */
    u8 row;             /* 0x1: 0 to 7 settings, 8 reset to defaults, 9 the quit question, 10 leave, 11 closing */
    u8 phase;           /* 0x2: 0 browsing, 1 answering the quit question, else the closing countdown */
    u8 choice;          /* 0x3: the quit answer under the cursor, 0 leave and 1 stay */
} OptionsMenu;

/* One player's record (stride 0x10E0). */
typedef struct {
    u8 pad0[0x10E0];
} PlayerRec;

extern u8 D_00720BE0[];
extern Ctrl D_003063E0;
extern s32 D_0048C020[];
extern u8 D_0048C024[];
extern u8 D_0048C006[];
extern u8 D_0048C007[];
extern u8 D_00306659[];
extern u8 D_0048BF7D[];
extern PlayerRec D_00476DD0[];

void reset_ui_aux_flags_and_callback(void);
void enable_shared_ui_render_callback_once_candidate(void);
void request_bank_zero_sound_event_zero_candidate(void);
void request_bank_zero_sound_event_one_candidate(void);
void request_bank_zero_sound_event_two_candidate(void);
void request_port_zero_vibration_pattern_with_saved_option_gate_candidate(s32 arg);
s32 get_session_mode_byte(void);
void func_006AE930(void);
void func_006AB4E0(s32 a);
void func_00637ED0(void *player);
void func_1AE010(void);
void func_1B6D70(s32 sound);
void func_1B6DA0(s32 vol);
void func_1B6E30(s32 vol);
void tail_adapter_to_198C60(s32 x, s32 y);

/* Runs one frame of the original options screen: moves between rows, changes the selected setting, resets all
   settings to their defaults, and handles the quit question and the closing countdown. */
void tick_original_options_edit_defaults_quit_confirmation_and_saved_snapshot_candidate(void) {
    OptionsMenu *menu;
    u16 pressed;
    u16 buttons;
    u16 action;
    s32 fromDefault;
    s32 value;
    s32 phase;
    s32 before;

    menu = (OptionsMenu *)D_00720BE0;
    /* match: buttons is built before pressed is read into its own variable. */
    buttons = (u16)D_003063E0.repeat | (u16)D_003063E0.pressed;
    pressed = D_003063E0.pressed;
    action = D_0048C020[0];
    switch (D_00720BE0[0]) {
    case 0:
        reset_ui_aux_flags_and_callback();
        menu->step++;
        menu->row = 10;
        menu->phase = 0;
        enable_shared_ui_render_callback_once_candidate();
        break;
    case 1:
        if (get_session_mode_byte() == 1 && (pressed & 0x4000)) {
            func_006AE930();
            D_0048C024[0] = 0;
            func_006AB4E0(0);
            return;
        }
        phase = menu->phase;
        if (phase == 0) {
            if (buttons & 1) {
                if (menu->row == 0) {
                    menu->row = 10;
                } else {
                    menu->row--;
                }
                request_bank_zero_sound_event_two_candidate();
                return;
            }
            if (buttons & 2) {
                if (menu->row == 10) {
                    menu->row = 0;
                } else {
                    menu->row++;
                }
                request_bank_zero_sound_event_two_candidate();
                return;
            }
        }
        switch (menu->row) {
        case 0:
            if (buttons & 8) {
                if (D_00306590.unk2C == 5) {
                    D_00306590.unk2C = 0;
                } else {
                    D_00306590.unk2C++;
                }
                request_bank_zero_sound_event_two_candidate();
            } else if (buttons & 4) {
                if (D_00306590.unk2C == 0) {
                    D_00306590.unk2C = 5;
                } else {
                    D_00306590.unk2C--;
                }
                request_bank_zero_sound_event_two_candidate();
            }
            break;
        case 1:
            before = D_00306590.vibration;
            if (buttons & 8) {
                D_00306590.vibration = (before + 1) & 1;
                request_bank_zero_sound_event_two_candidate();
            } else if (buttons & 4) {
                D_00306590.vibration = (before - 1) & 1;
                request_bank_zero_sound_event_two_candidate();
            }
            if (before != D_00306590.vibration && D_00306590.vibration == 1) {
                request_port_zero_vibration_pattern_with_saved_option_gate_candidate(2);
            }
            break;
        case 2:
            if (buttons & 8) {
                D_00306590.sound = (D_00306590.sound + 1) & 1;
                func_1B6D70(D_00306590.sound);
                request_bank_zero_sound_event_two_candidate();
            } else if (buttons & 4) {
                D_00306590.sound = (D_00306590.sound - 1) & 1;
                func_1B6D70(D_00306590.sound);
                request_bank_zero_sound_event_two_candidate();
            }
            break;
        case 3:
            if ((buttons & 8) && D_00306590.bgmVol != 7) {
                D_00306590.bgmVol++;
                func_1B6E30(D_00306590.bgmVol);
                request_bank_zero_sound_event_two_candidate();
            } else if ((buttons & 4) && D_00306590.bgmVol != 0) {
                D_00306590.bgmVol--;
                func_1B6E30(D_00306590.bgmVol);
                request_bank_zero_sound_event_two_candidate();
            }
            break;
        case 4:
            if ((buttons & 8) && D_00306590.seVol != 7) {
                D_00306590.seVol++;
                func_1B6DA0(D_00306590.seVol);
                request_bank_zero_sound_event_two_candidate();
            } else if ((buttons & 4) && D_00306590.seVol != 0) {
                D_00306590.seVol--;
                func_1B6DA0(D_00306590.seVol);
                request_bank_zero_sound_event_two_candidate();
            }
            break;
        case 5:
            if (buttons & 8) {
                value = D_00306590.brightness;
                fromDefault = value - 0x80;
                if (fromDefault == 0) {
                    value++;
                    D_00306590.brightness = value;
                } else if (fromDefault > 0) {
                    value++;
                    if (value < 0xA4) {
                        D_00306590.brightness = value;
                    }
                } else {
                    value += 2;
                    if (value < 0xA4) {
                        D_00306590.brightness = value;
                    }
                }
                if (fromDefault != D_00306590.brightness - 0x80) {
                    request_bank_zero_sound_event_two_candidate();
                }
            } else if (buttons & 4) {
                value = D_00306590.brightness;
                fromDefault = value - 0x80;
                if (fromDefault == 0) {
                    value -= 2;
                    D_00306590.brightness = value;
                } else if (fromDefault > 0) {
                    value--;
                    if (value > 0x38) {
                        D_00306590.brightness = value;
                    }
                } else {
                    value -= 2;
                    if (value > 0x38) {
                        D_00306590.brightness = value;
                    }
                }
                if (fromDefault != D_00306590.brightness - 0x80) {
                    request_bank_zero_sound_event_two_candidate();
                }
            }
            break;
        case 6:
            if ((buttons & 8) && D_00306590.adjustX < 10) {
                D_00306590.adjustX++;
                tail_adapter_to_198C60(D_00306590.adjustX, D_00306590.adjustY);
                request_bank_zero_sound_event_two_candidate();
            } else if ((buttons & 4) && D_00306590.adjustX > -10) {
                D_00306590.adjustX--;
                tail_adapter_to_198C60(D_00306590.adjustX, D_00306590.adjustY);
                request_bank_zero_sound_event_two_candidate();
            }
            break;
        case 7:
            if ((buttons & 8) && D_00306590.adjustY < 10) {
                D_00306590.adjustY += 2;
                tail_adapter_to_198C60(D_00306590.adjustX, D_00306590.adjustY);
                request_bank_zero_sound_event_two_candidate();
            } else if ((buttons & 4) && D_00306590.adjustY > -10) {
                D_00306590.adjustY -= 2;
                tail_adapter_to_198C60(D_00306590.adjustX, D_00306590.adjustY);
                request_bank_zero_sound_event_two_candidate();
            }
            break;
        case 8:
            if (action & 0x20) {
                D_00306590.unk2C = 0;
                D_00306590.vibration = 1;
                D_00306590.sound = 0;
                D_00306590.bgmVol = 7;
                D_00306590.brightness = 0x80;
                D_00306590.seVol = 7;
                D_00306590.adjustX = 0;
                D_00306590.adjustY = 0;
                func_1B6D70(D_00306590.sound);
                func_1B6E30(D_00306590.bgmVol);
                func_1B6DA0(D_00306590.seVol);
                tail_adapter_to_198C60(D_00306590.adjustX, D_00306590.adjustY);
                request_bank_zero_sound_event_zero_candidate();
            }
            break;
        case 9:
            switch ((u8)phase) {
            case 0:
                if (action & 0x20) {
                    D_0048C020[0] &= ~0x20;
                    request_bank_zero_sound_event_zero_candidate();
                    menu->phase++;
                    menu->choice = 1;
                }
                break;
            case 1:
                if (buttons & 8) {
                    if (menu->choice == 0) {
                        menu->choice = 1;
                        request_bank_zero_sound_event_two_candidate();
                    }
                } else if (buttons & 4) {
                    if (menu->choice == 1) {
                        menu->choice = 0;
                        request_bank_zero_sound_event_two_candidate();
                    }
                } else if (action & 0x20) {
                    D_0048C020[0] &= ~0x20;
                    request_bank_zero_sound_event_zero_candidate();
                    if (menu->choice == 0) {
                        menu->phase = 10;
                        menu->row = 11;
                    } else {
                        menu->phase = 0;
                    }
                } else if (buttons & 0x10) {
                    request_bank_zero_sound_event_one_candidate();
                    menu->phase = 0;
                }
                break;
            }
            break;
        case 10:
            if (action & 0x20) {
                D_0048C020[0] &= ~0x20;
                request_bank_zero_sound_event_zero_candidate();
                func_006AE930();
                D_0048C024[0] = 0;
                func_006AB4E0(0);
            }
            break;
        case 11:
            if (--menu->phase == 0) {
                func_00637ED0(&D_00476DD0[D_0048BF7D[0]]);
                D_0048C007[0] = 1;
                D_0048C006[0] = 1;
                func_006AE930();
                if (get_session_mode_byte() == 0) {
                    D_00306659[0] = 1;
                }
            }
            break;
        }
        func_1AE010();
        break;
    }
}
