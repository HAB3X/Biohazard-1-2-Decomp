/* NETWK.BIN, File 2: small functions of the work D_0024B4E4 points to. */
#include "netwk_cnfwork.h"

#define NET_CNF_FILE_SIZE 0x1BEC

void Ncm_spr_kill_all_ex_BG(void);
void Ncm_err_mssage_disp_req(u8);
extern s8 D_0031F86F[];
extern f32 D_00249198, D_002491EC;   /* match: float literals in small data, kept as data */
extern u8 f2_D_005E5730[];
extern char D_005FCFC0[];
int sprintf(char *, const char *, ...);
void initialize_render_state_if_flag_clear_candidate(void);
void publish_combined_render_mode_from_two_lookup_tables(s32, s32);
void flSetRenderState(s32, s32);
void tail_alias_texture_palette_residency_list_admission_candidate(s32, s32 *);
void func_00594900(u8 *, f32);
s32 func_005898A0(void);
void func_0058D740(s32);
void func_0058AD50(void);
void func_0058DEC0(u8);
void func_005CAC90(s32);
s32 func_005CAD30(void);
void func_001BA7A0(s32);
void empty_stub_f1a0(void);
void Ncm_spr_TITLE_set(void);
void Ncm_spr_set_diarog_m(void);
void register_unique_render_callback_up_to_eight(void *);
void unregister_first_render_callback_and_compact(void *);
void configure_stream_channel_level_ramp_candidate(s32, s32, s32);
void cancel_profile_fade_and_clear_fullscreen_fade_candidate(void);
void func_005BC160(void);
s32 func_005BC170(void);
void func_0058DD20(s32);
void ui_menu_item_add_a(s32);
s32 func_0058D530(void);
s32 input_bit200_check_act_v2(void);
void redraw_flags_hide_transition(s32, s32);
void func_005C99A0(void);
s32 load_network_card_icon_asset_and_prepare_manifest_candidate(u8 *);
s32 func_005CADF0(void);
void McActMain(void);
extern u8 D_0035E270[];      /* the settings file in memory */
void *memcpy(void *, const void *, unsigned int);
void check_sum_set_cn_file(void *);
s32 func_005C7050(u8 *);
void func_005C9870(void);
void func_0058D560(s32);
void func_005C9770(void);
s32 func_005C99F0(void);
void ui_gfx_page_setup(void);
void clr_set_work(void);
void func_005431E0(void);
s32 ObjAttach_FreeUnkept(void);
void func_0058D720(s32);
void func_0058D730(void);
void func_0058D680(void);
void func_005C8890(u8);
s32 func_005C88C0(void);
extern u32 D_003063E8[];
extern s16 D_0031F866[];
extern u8 D_0031F86D[];
void InetConnectInitialize(void);
s32 InetConnectAll(void);
void Ncm_spr_CON_AN_set(s32);
void Ncm_spr_set_diarog_b(void);
void Ncm_spr_kill_all(void);
void func_0058DC60(void);
s32 func_005CAA60(void);
extern s32 D_003065DC[];
extern u8 D_0023BD3C, D_0023C0C8;
extern u8 *D_0023C090;
extern char D_0068C4A0[];
extern char f2_D_005FCFE0[];
void *memset(void *, int, unsigned int);
char *strcpy(char *, const char *);
void func_005749A0(u8 *);
void func_00560F90(s32);
s32 func_005615F0(void);
void func_00561350(void);
void McActInit(s32);

/* Points the work at net_common_w, then clears it, sets it up and runs its page. */
void func_005C97B0(void) {
    D_0024B4E4 = &net_common_w;
    switch (D_0024B4E4->unk108) {
    case 0:
        func_005C9770();
        D_0024B4E4->unk108++;
        break;
    case 1:
        if (func_005C99F0() != 0) {
            D_0024B4E4->unk108++;
        }
        break;
    case 2:
        ui_gfx_page_setup();
        break;
    }
}

/* Switches the work to a new mode, step 0. */
void func_005C9850(u8 mode) {
    D_0024B4E4->mode = mode;
    D_0024B4E4->step = 0;
}

/* match: only at -O4 is the work pointer for each wrap in v0 */
#pragma push
#pragma optimization_level 4
void func_005C9870(void) {
    s32 tex = D_0024B4E4->tex;

    if (tex != 0) {
        D_0024B4E4->scroll0 += D_00249198;
        if (D_0024B4E4->scroll0 >= 512.0f) {
            D_0024B4E4->scroll0 -= 512.0f;
        }
        D_0024B4E4->scroll1 += D_002491EC;
        if (D_0024B4E4->scroll1 >= 512.0f) {
            D_0024B4E4->scroll1 -= 512.0f;
        }
        initialize_render_state_if_flag_clear_candidate();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        tail_alias_texture_palette_residency_list_admission_candidate(1, &tex);
        flSetRenderState(4, tex);
        publish_combined_render_mode_from_two_lookup_tables(4, 5);
        func_00594900(f2_D_005E5730, D_0024B4E4->scroll0);
        func_00594900(f2_D_005E5730, D_0024B4E4->scroll1);
    }
}
#pragma pop

void func_005C99A0(void) {
    if (D_0024B4E4->unk158 != 0) {
        func_005C9870();
    }
    if (!(D_0024B4E4->unkE & 2)) {
        func_0058D560(0);
    }
}

/* A card step: waits for func_005898A0, then resets the work, names unk88 if empty and returns 1. */
s32 func_005C9FE0(void) {
    u8 *step = &D_0024B4E4->step;

    switch (*step) {
    case 0:
        (*step)++;
        D_0024B4E4->unk11 = 1;
        break;
    case 1:
        if (func_005898A0() != 0) {
            D_0024B4E4->step++;
        }
        break;
    case 2:
        D_0024B4E4->unk2 = 0;
        D_0024B4E4->unk3 = 0;
        D_0024B4E4->unk12 = 0;
        D_0024B4E4->unk28 = 0;
        D_0024B4E4->unk15 = 0;
        D_0024B4E4->unkC = 0;
        D_0024B4E4->unkC = 0;
        if (D_0024B4E4->unk88[0] == 0) {
            memset(D_0024B4E4->unk88, 0, sizeof(D_0024B4E4->unk88));
            sprintf(D_0024B4E4->unk88, D_005FCFC0);
        }
        func_0058D730();
        func_0058D740(0);
        func_0058AD50();
        return 1;
    }
    return 0;
}

/* A confirm page: opens it, then waits for yes (1) or cancel (-1). */
s32 func_005CA0E0(void) {
    s32 r = 0;

    switch (D_0024B4E4->step) {
    case 0:
        func_001BA7A0(0xA);
        D_0024B4E4->step++;
        empty_stub_f1a0();
        Ncm_spr_TITLE_set();
        Ncm_spr_set_diarog_m();
        D_0024B4E4->unk6 = 0xA;
        register_unique_render_callback_up_to_eight(func_005C99A0);
        break;
    case 1:
        if (--D_0024B4E4->unk6 == 0) {
            func_0058DD20(0xA);
            D_0024B4E4->step++;
        }
        break;
    case 2:
        func_0058DEC0(0x37);
        func_0058DEC0(1);
        ui_menu_item_add_a(3);
        if (func_0058D530() != 0) {
            D_0024B4E4->step = 3;
            D_0024B4E4->unk4 = 0xF;
            redraw_flags_hide_transition(0x10000, 3);
        } else if (input_bit200_check_act_v2() != 0) {
            D_0024B4E4->step = 0xA;
            D_0024B4E4->unk4 = 1;
            redraw_flags_hide_transition(0x10000, 0xA);
        }
        break;
    case 3:
        func_0058DEC0(0x37);
        if (--D_0024B4E4->unk4 != 0) {
            break;
        }
        D_0024B4E4->step++;
    case 4:
        r = 1;
        break;
    case 10:
        r = -1;
        break;
    }
    return r;
}

/* Runs the card access (func_005CAC90 then func_005CAD30) after a countdown; 1 done, -1 when unk180 is set. */
s32 func_005CA2A0(void) {
    s32 r = 0;
    u8 *step;
    u8 *p;

    func_0058DEC0(0x38);
    step = &D_0024B4E4->step;
    switch (*step) {
    case 0:
        if (D_0024B4E4->unk4 == 0) {
            (*step)++;
            D_0024B4E4->unk2 = 0;
            D_0024B4E4->unk6 = 0xA;
        } else {
            D_0024B4E4->unk4--;
        }
        break;
    case 1:
        if (D_0024B4E4->unk6 > 0) {
            D_0024B4E4->unk6--;
        } else {
            p = &D_0024B4E4->unk2;
            switch (*p) {
            case 0:
                (*p)++;
                D_0024B4E4->unk8 = 0;
                D_0024B4E4->unkA = 0;
                func_005CAC90(0);
                break;
            case 1:
                if (func_005CAD30() == 0) {
                    r = -1;
                    if (D_0024B4E4->unk180 == 0) {
                        r = 1;
                    }
                    D_0024B4E4->step = 0;
                    D_0024B4E4->unk4 = 0xA;
                    func_0058D730();
                    Ncm_spr_kill_all();
                }
                break;
            }
        }
        break;
    }
    func_0058DEC0(D_0024B4E4->unk16C[0]);
    return r;
}

/* A card step: starts func_005C8890 and follows func_005C88C0's answer; 1 done, -1 failed. */
s32 func_005CA3D0(void) {
    s32 r = 0;
    u8 *step = &D_0024B4E4->step;

    switch (*step) {
    case 0:
        (*step)++;
        func_0058D720(0);
        func_0058D730();
        func_0058D680();
        break;
    case 1:
        (*step)++;
        func_005C8890(D_0024B4E4->unk10);
        break;
    case 2:
        switch (func_005C88C0()) {
        case 0:
            break;
        case 2:
            D_0024B4E4->unk28 = 1;
        case 1:
            D_0024B4E4->step = 3;
            break;
        case -1:
            D_0024B4E4->step = 4;
            break;
        }
        break;
    case 3:
        r = 1;
        break;
    case 4:
        r = -1;
        break;
    }
    return r;
}

/* The connection step (File 1's func_005983D0 on this work): connects, then waits for func_005CAA60; 1 done,
   -1 failed. */
s32 func_005CA4E0(void) {
    s32 r = 0;
    s32 state;

    switch (D_0024B4E4->step) {
    case 0:
        InetConnectInitialize();
        Ncm_spr_CON_AN_set(0);
        func_0058DC60();
        Ncm_spr_set_diarog_b();
        D_0024B4E4->unk4 = 0;
        D_0024B4E4->step++;
        break;
    case 1:
        if (D_003063E8[0] & 0x8000) {
            D_0031F866[0] += 2;
        } else {
            D_0031F866[0] = 0;
        }
        state = InetConnectAll();
        D_0024B4E4->unk4 = D_0031F86D[0];
        switch (state) {
        case 2:
            D_0024B4E4->step++;
            break;
        case 4:
            D_0024B4E4->step = 3;
            D_0024B4E4->unk2 = 0;
            break;
        }
        r = 0;
        break;
    case 2:
        Ncm_spr_kill_all();
        r = 1;
        break;
    case 3:
        if (func_005CAA60() != 0) {
            D_0024B4E4->step++;
        }
        break;
    case 4:
        Ncm_spr_kill_all();
        r = -1;
        break;
    }
    return r;
}

/* Marks the work by the settings file's byte 0xC81 (2: unkC clear) and returns the settings file's byte 0xC81. */
s32 func_005CA660(void) {
    u8 *file = D_0035E270;       /* match: the file's address is taken first */

    if ((s8)D_0035E270[0xC81] == 2) {
        D_0024B4E4->unk12 = 1;
        D_0024B4E4->unkC = 0;
        D_0024B4E4->unkC = 0;
    } else {
        D_0024B4E4->unkC = 1;
        D_0024B4E4->unkC = 1;
    }
    D_0024B4E4->unk10 = 1;
    return (s8)file[0xC81];
}

/* A page fetch step: waits 10 frames, asks for f2_D_005FCFE0's page, then follows func_005615F0; returns 1 or 2
   by D_0023C090's byte 0x2E, -1 on failure, and starts over on -100. */
s32 func_005CA6C0(void) {
    s32 r = 0;

    switch (D_0024B4E4->step) {
    case 0:
        D_0024B4E4->step++;
        D_0024B4E4->unk4 = 10;
    case 1:
        if (--D_0024B4E4->unk4 == 0) {
            func_0058D680();
            D_0024B4E4->step++;
        }
        break;
    case 2:
        func_005749A0((u8 *)(D_003065DC[0] + 0x2FF000));
        memset(D_0068C4A0, 0, 0x100);
        strcpy(D_0068C4A0, f2_D_005FCFE0);
        D_0023BD3C = 0;
        D_0023C0C8 = 0;
        func_00560F90(0);
        D_0024B4E4->step++;
        break;
    case 3:
        switch (func_005615F0()) {
        case 0:
            break;
        case 1:
            if (D_0023C090[0x2E] == 0) {
                D_0023BD3C = 0;
                func_00561350();
                r = 2;
            } else {
                D_0023BD3C = 1;
                func_00561350();
                r = 1;
            }
            break;
        case -1:
            D_0023BD3C = 0;
            func_00561350();
            r = -1;
            break;
        case -100:
            D_0023BD3C = 0;
            func_00561350();
            D_0024B4E4->step = 2;
            break;
        }
        break;
    }
    return r;
}

/* Waits unk2 frames, then clears the settings and returns ObjAttach_FreeUnkept's answer. */
s32 func_005CA860(void) {
    s32 r = 0;
    u8 *step = &D_0024B4E4->step;

    switch (*step) {
    case 0:
        (*step)++;
        break;
    case 1:
        if (--D_0024B4E4->unk2 == 0) {
            clr_set_work();
            D_0024B4E4->step++;
            func_005431E0();
        }
        break;
    case 2:
        r = ObjAttach_FreeUnkept();
        break;
    }
    return r;
}

/* Leaves the screen: fades out, then for mode 0x28 waits for func_005BC170. */
s32 f2_func_005CA910(void) {
    switch (D_0024B4E4->step) {
    case 0:
        func_001BA7A0(7);
        D_0024B4E4->unk6 = 0x14;
        D_0024B4E4->step++;
        break;
    case 1:
        if (--D_0024B4E4->unk6 == 0) {
            unregister_first_render_callback_and_compact(func_005C99A0);
            configure_stream_channel_level_ramp_candidate(0, 0, 8);
            D_0024B4E4->unk6 = 0xA;
            D_0024B4E4->step++;
        }
        break;
    case 2:
        if (--D_0024B4E4->unk6 == 0) {
            cancel_profile_fade_and_clear_fullscreen_fade_candidate();
            func_0058D730();
            if (D_0024B4E4->mode == 0x28) {
                func_005BC160();
                D_0024B4E4->step++;
            } else {
                return 1;
            }
        }
        break;
    case 3:
        if (func_005BC170() == 1) {
            return 1;
        }
        break;
    }
    return 0;
}

/* A card error page: opens it, shows the message for the library's error byte D_0031F86F for 0x258 frames (a button
   ends it after the first 0x78), then returns 1. */
s32 func_005CAA60(void) {
    s32 r = 0;
    u8 *step = &D_0024B4E4->unk2;

    switch (*step) {
    case 0:
        (*step)++;
        D_0024B4E4->unk4 = 0x14;
        Ncm_spr_kill_all_ex_BG();
        break;
    case 1:
        if (--D_0024B4E4->unk4 <= 0) {
            D_0024B4E4->unk2++;
            D_0024B4E4->unk4 = 0x258;
            Ncm_spr_set_diarog_b();
        }
        break;
    case 2:
        switch (D_0031F86F[0]) {
        case -2:
            Ncm_err_mssage_disp_req(3);
            break;
        case -3:
            Ncm_err_mssage_disp_req(4);
            break;
        case -5:
            Ncm_err_mssage_disp_req(5);
            break;
        case -81:
            Ncm_err_mssage_disp_req(1);
            break;
        case -82:
            Ncm_err_mssage_disp_req(2);
            break;
        case -83:
            Ncm_err_mssage_disp_req(6);
            break;
        case -84:
            Ncm_err_mssage_disp_req(7);
            break;
        case -85:
            Ncm_err_mssage_disp_req(8);
            break;
        case -86:
            Ncm_err_mssage_disp_req(0xC);
            break;
        }
        if (--D_0024B4E4->unk4 <= 0) {
            D_0024B4E4->unk2++;
        } else if (D_0024B4E4->unk4 <= 0x1E0 && func_0058D530() != 0) {
            D_0024B4E4->unk2++;
        }
        break;
    case 3:
        (*step)++;
    case 4:
        r = 1;
        break;
    }
    return r;
}

#pragma push
#pragma opt_common_subs off /* match: loads the buffer offsets first, reloads the work for each store */
/* Resets the work for a card operation: x kept at 0x168, three buffers carved from D_003065DC's. */
void func_005CAC90(s32 x) {
    D_0024B4E4->unkD = 0;
    D_0024B4E4->unk79 = 0;
    D_0024B4E4->unk160 = 0;
    D_0024B4E4->unk161 = 0;
    D_0024B4E4->unk162 = 0;
    D_0024B4E4->unk163 = 0;
    D_0024B4E4->unk164 = 0;
    D_0024B4E4->unk168 = x;
    D_0024B4E4->unk170 = (u8 *)(D_003065DC[0] + 0x2FF000);
    D_0024B4E4->unk174 = (u8 *)(D_003065DC[0] + 0x31F000);
    D_0024B4E4->unk178 = (u8 *)(D_003065DC[0] + 0x33F000);
    McActInit(1);
}
#pragma pop

/* Steps the card write: starts load_network_card_icon_asset_and_prepare_manifest_candidate when unk168 is 0, waits for func_005CADF0; 1 while McActMain runs. */
s32 func_005CAD30(void) {
    s8 *step = (s8 *)&D_0024B4E4->unk160;

    switch (*step) {
    case 0:
        switch (D_0024B4E4->unk168) {
        case 0:
            *step = 1;
            break;
        case 1:
        default:
            return 0;
        }
        D_0024B4E4->unk17C = load_network_card_icon_asset_and_prepare_manifest_candidate(D_0024B4E4->unk178);
        break;
    case 1:
        if (func_005CADF0() == 0) {
            return 0;
        }
        break;
    case 2:
        return 0;
    }
    McActMain();
    return 1;
}

/* Copies the settings file out to the work's write buffer and sets its checksum. */
void func_005CB820(void) {
    memcpy(D_0024B4E4->unk170, D_0035E270, NET_CNF_FILE_SIZE);
    check_sum_set_cn_file(D_0024B4E4->unk170);
}

/* Takes the settings file from the work's read buffer if func_005C7050 passes it; 1 when it does not. */
s32 func_005CB860(void) {
    if (func_005C7050(D_0024B4E4->unk174) != 0) {
        return 1;
    }
    memcpy(D_0035E270, D_0024B4E4->unk174, NET_CNF_FILE_SIZE);
    return 0;
}
