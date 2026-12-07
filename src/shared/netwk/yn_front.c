// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* NETWK.BIN: the network settings front end's frame step: sets the work up, follows the card scan's and the
 * list's answers, and draws the screen. The state D_0023C230 follows the same steps as Monster Hunter 2's
 * Yn_Update, but Outbreak's own code. */
#include "common.h"
#include "netwk_yn.h"

extern s32 D_0023C230;          /* the step */
extern s32 D_0023C22C;
extern s32 D_0023C228;
extern s32 D_003065DC[];        /* the memory the settings work is cut from */
extern s32 D_0068C740[];
extern s32 D_0068C744[];
extern s16 D_0068C5F8[];
extern s32 D_003063E0[];        /* the pad's buttons pressed */

void Packet_SetMode0(void);
void return_without_network_frontend_audio_initialization(void);
void *memset(void *dst, s32 c, u32 n);
s32 load_netcnf_modules_create_mc2_worker_and_initialize_rpc_heap(u8 *work);
void sequence_native_network_interface_shutdown_helpers(void);
void func_005CDAD0(void);
void flSetRenderState(s32 state, u32 value);
void func_00553450(void);
s32 func_005C8F90(void);
s32 func_005C92D0(void);
s32 func_005C94F0(void);
void eft26_e(void);
void func_005CDB50(void);
void func_005CCF50(s32 *pad);
void func_005C8F60(void);
void request_network_menu_sound_event_one(void);
void request_network_menu_sound_event_zero_first_entry(void);
void request_network_menu_sound_event_two_second_entry(void);
s8 return_constant_one_for_network_font_scope_marker(void);
void forward_network_font_scope_to_resident_empty_entry(s32 scope);
void str_outmode(u32 colour);
void set_font_glyph_size_with_signed_halfword_arguments(s16 a, s16 b);
void forward_network_font_draw_order(s32 order);
void func_005CB4A0(void);
void func_005CB510(void);
void func_005CB390(void);
void func_005CC2E0(void);
void func_005CCBD0(void);
void func_005CD260(void);
void func_00554E60(s32 mode);

s32 func_005C88C0(void) {
    Packet_SetMode0();
    switch (D_0023C230) {
    case 0:
        return_without_network_frontend_audio_initialization();
        D_0023C224 = (ObYnWork *)D_003065DC[0];
        memset(D_0023C224, 0, 0x1AF00);
        load_netcnf_modules_create_mc2_worker_and_initialize_rpc_heap(D_0023C224->unk1180);
        D_0023C224->unk8 = D_0068C740[0];
        D_0023C224->unkC = D_0068C744[0];
        sequence_native_network_interface_shutdown_helpers();
        func_005CDAD0();
        if (D_0023C22C == 0) {
            flSetRenderState(0x14, 0xFF000000);
            D_0023C230 = 1;
        } else {
            D_0023C230 = 2;
        }
        func_00553450();
        D_0023C224->unk4E = 0x38;
        break;
    case 1:
        D_0023C224->unk29++;
        switch (func_005C8F90()) {
        case 0:
            break;
        case 1:
            D_0023C230 = 5;
            D_0023C224->unk2C = 0;
            D_0023C224->unk10 = 0;
            D_0023C224->unk4E = 0;
            break;
        case -1:
            D_0023C230 = 5;
            D_0023C224->unk2C = 0;
            D_0023C224->unk10 = 0;
            D_0023C224->unk4E = 0;
            break;
        case -2:
            D_0023C230 = 8;
            D_0023C224->unk4E = 6;
            D_0023C224->unk1F = 0;
            eft26_e();
            break;
        case -3:
            D_0023C230 = 9;
            D_0023C224->unk2C = 0;
            D_0023C224->unk10 = 0;
            D_0023C224->unk1F = 0;
            D_0023C224->unk4E = 0x1D;
            eft26_e();
            D_0023C224->unk4A = 1;
            D_0023C224->unk4B = 4;
            D_0023C224->unk4C = 1;
            D_0023C224->unk4D = 1;
            D_0023C224->unk4F = 1;
            D_0023C224->unk50 = 0;
            break;
        }
        break;
    case 2:
        D_0023C224->unk29++;
        switch (func_005C92D0()) {
        case 1:
            D_0023C230 = 6;
            D_0023C224->unk20 = 0;
            D_0023C224->unk4A = 0;
            D_0023C224->unk4B = 0;
            D_0023C224->unk4C = 0;
            D_0023C224->unk4D = 0;
            D_0023C224->unk4F = 0;
            D_0023C224->unk50 = 0;
            break;
        case -1:
            D_0023C230 = 8;
            D_0023C224->unk4E = 0x2B;
            eft26_e();
            break;
        case -2:
            D_0023C230 = 8;
            D_0023C224->unk4E = 6;
            eft26_e();
            break;
        case -3:
            D_0023C230 = 8;
            D_0023C224->unk4E = 5;
            eft26_e();
            break;
        case -4:
            D_0023C230 = 8;
            D_0023C224->unk4E = 0x2B;
            eft26_e();
            break;
        case -5:
            D_0023C230 = 8;
            D_0023C224->unk4E = 0x1D;
            eft26_e();
            break;
        }
        break;
    case 3:
        func_005CDB50();
        break;
    case 5:
        D_0023C224->unk29++;
        D_0023C224->numEditing = 0;
        func_005CCF50(D_003063E0);
        switch (func_005C94F0()) {
        case 0:
            break;
        case 1:
            D_0023C230 = 6;
            D_0023C224->unk20 = 0;
            D_0023C224->unk4A = 0;
            D_0023C224->unk4B = 0;
            D_0023C224->unk4C = 0;
            D_0023C224->unk4D = 0;
            D_0023C224->unk4F = 0;
            D_0023C224->unk50 = 0;
            break;
        case 2:
            D_0023C230 = 3;
            D_0023C224->unk20 = 0;
            D_0023C224->unk10 = 0;
            D_0023C224->unk4E = 0x1A;
            D_0023C224->unk1F = 0;
            eft26_e();
            break;
        case -1:
            D_0023C230 = 7;
            D_0023C224->unk20 = 0;
            D_0023C224->unk4E = 0x1A;
            D_0023C224->unk10 = 0;
            D_0023C224->unk1F = 0;
            eft26_e();
            break;
        case -2:
            D_0023C230 = 1;
            D_0023C224->unk20 = 0;
            break;
        }
        break;
    case 6:
        func_005C8F60();
        return D_0023C224->unk2E + 1;
    case 7:
        D_0023C224->unk29++;
        if (D_003063E0[0] & 0x10) {
            D_0023C224->unk4E = 0;
            request_network_menu_sound_event_one();
            D_0023C230 = 5;
        } else if (D_003063E0[0] & 0x20) {
            if (D_0023C224->unk1F != 0) {
                request_network_menu_sound_event_zero_first_entry();
                func_005C8F60();
                return -1;
            }
            D_0023C224->unk4E = 0;
            request_network_menu_sound_event_one();
            D_0023C230 = 5;
        } else if (D_003063E0[0] & 3) {
            if (D_003063E0[0] & 1) {
                D_0023C224->unk1F--;
            }
            if (D_003063E0[0] & 2) {
                D_0023C224->unk1F++;
            }
            D_0023C224->unk1F = (D_0023C224->unk1F + 2) % 2;
            request_network_menu_sound_event_two_second_entry();
        }
        break;
    case 8:
        D_0023C224->unk29++;
        if ((D_003063E0[0] & 0x20) || (D_003063E0[0] & 0x10)) {
            request_network_menu_sound_event_zero_first_entry();
            func_005C8F60();
            D_0068C5F8[0] = 0;
            return -1;
        }
        break;
    case 9:
        if ((D_003063E0[0] & 0x20) || (D_003063E0[0] & 0x10)) {
            D_0023C230 = 5;
            D_0023C224->unk4E = 0;
            request_network_menu_sound_event_zero_first_entry();
        }
        break;
    }
    if (D_0023C230 == 3) {
        return 0;
    }
    D_0023C224->unk22 = return_constant_one_for_network_font_scope_marker();
    forward_network_font_scope_to_resident_empty_entry(1);
    str_outmode(0x80808080);
    set_font_glyph_size_with_signed_halfword_arguments(0x16, 0x14);
    forward_network_font_draw_order(-0x20);
    func_005CB4A0();
    func_005CB510();
    func_005CB390();
    func_005CC2E0();
    func_005CCBD0();
    func_005CD260();
    if (D_0023C228 != 0) {
        func_00554E60(0);
    }
    forward_network_font_scope_to_resident_empty_entry(D_0023C224->unk22);
    return 0;
}
