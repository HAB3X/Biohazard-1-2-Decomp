/* NETWK.BIN, File 1: small functions of the work at D_0068C5F0 (File 2 keeps the same work behind a pointer, in its cnf_work.c). */
#include "mh1/types.h"

typedef struct {
    u8 pad0;
    u8 unk1;                        /* 0x1: the step of one page */
    u8 unk2;                        /* 0x2: the step of another */
    u8 pad3;
    s16 unk4;                       /* 0x4 */
    s16 unk6;                       /* 0x6 */
} F1CnfWork;

extern F1CnfWork D_0068C5F0[];
extern s8 D_0031F86F[];
void func_001BA7A0(s32);
void empty_stub_f1a0(void);
void Ncm_spr_TITLE_set(void);
void Ncm_spr_set_diarog_m(void);
void func_0058D750(void);
void func_0058DE80(void);
void func_0058DEC0(u8);
void ui_menu_item_add_a(s32);
s32 func_0058D530(void);
s32 input_bit200_check_act_v2(void);
void redraw_flags_hide_transition(s32);
void Ncm_spr_kill_all_ex_BG(void);
void Ncm_spr_set_diarog_b(void);
void Ncm_err_mssage_disp_req(u8);

s32 func_00597570(void) {
    s32 r = 0;

    switch (D_0068C5F0[0].unk1) {
    case 0:
        func_001BA7A0(0xA);
        D_0068C5F0[0].unk1++;
        empty_stub_f1a0();
        Ncm_spr_TITLE_set();
        Ncm_spr_set_diarog_m();
        D_0068C5F0[0].unk6 = 0xA;
        func_0058D750();
        break;
    case 1:
        if (D_0068C5F0[0].unk6 > 0) {
            D_0068C5F0[0].unk6--;
            if (D_0068C5F0[0].unk6 == 0) {
                func_0058DE80();
            }
        } else {
            func_0058DEC0(0x35);
            func_0058DEC0(1);
            ui_menu_item_add_a(3);
            if (func_0058D530() != 0) {
                D_0068C5F0[0].unk1 = 3;
                redraw_flags_hide_transition(0x10000);
                func_0058D750();
                D_0068C5F0[0].unk4 = 0xF;
            } else if (input_bit200_check_act_v2() != 0) {
                redraw_flags_hide_transition(0x10000);
                D_0068C5F0[0].unk4 = 1;
                D_0068C5F0[0].unk1 = 0xA;
            }
        }
        break;
    case 3:
        func_0058DEC0(0x35);
        if (D_0068C5F0[0].unk4 > 0) {
            D_0068C5F0[0].unk4--;
        }
        D_0068C5F0[0].unk1++;
    case 4:
        r = 1;
        break;
    case 10:
        D_0068C5F0[0].unk1++;
    case 11:
        r = -1;
        break;
    }
    return r;
}

s32 func_00598B80(void) {
    s32 r = 0;

    switch (D_0068C5F0[0].unk2) {
    case 0:
        (D_0068C5F0[0].unk2)++;
        D_0068C5F0[0].unk4 = 0x14;
        Ncm_spr_kill_all_ex_BG();
        break;
    case 1:
        if (--D_0068C5F0[0].unk4 <= 0) {
            D_0068C5F0[0].unk2++;
            D_0068C5F0[0].unk4 = 0x258;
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
        if (--D_0068C5F0[0].unk4 <= 0) {
            D_0068C5F0[0].unk2++;
        } else if (D_0068C5F0[0].unk4 <= 0x1E0 && func_0058D530() != 0) {
            D_0068C5F0[0].unk2++;
        }
        break;
    case 3:
        (D_0068C5F0[0].unk2)++;
    case 4:
        r = 1;
        break;
    }
    return r;
}
