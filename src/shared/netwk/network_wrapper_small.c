/* NETWK.BIN: short functions of the network wrapper. */
#include "common.h"
#include "mh1/types.h"
#include "task.h"
extern s32 D_003063E0[];
extern s32 D_003063F8[];

extern s8 D_0068C601[];
extern s8 D_0068C749[];
extern s8 D_0068C74A[];
int func_0058E290();
extern s32 D_0023C0D4;
int Ncm_spr_kill_all();
extern s8 D_0068C61A[];
extern s8 D_0068C61B[];
extern s32 D_0068C61C[];
int McActMain();
int McActResult();
int McActCheckSet();
int bind_optional_profile_asset_sections_and_compute_required_card_clusters_candidate();
extern s32 D_0023C0EC;
extern s32 D_0023C0E8;
int func_0034AA60();

/* net_common_w (netwk05.c) as the join screen uses it: its step, waits and yes/no cursor */
typedef struct { u8 unk0; u8 step; u8 unk2[2]; s16 wait; s16 fade; s16 cursor; u8 unkA[0x22]; s32 x2C; } NetCommonWork;
extern NetCommonWork net_common_w;
void func_0058DEC0(u8);
s32 func_005898A0(void);
void func_0058D680(void);
void func_0058D740();
s32 net_ready_flag_get(void);
void Ncm_spr_set_diarog_b(void);
void element_config_show_B(s32, s32);
void func_005897E0(void);
s32 input_edge_flags_read(void);
void func_0058D430(void);
s32 func_0058D530(void);
void redraw_flags_hide_transition(s32);
s32 input_bit200_check_act_v2(void);
void Ncm_spr_kill_all_ex_BG(void);
void configure_stream_channel_level_ramp_candidate(s32, s32, s32);
s32 func_0058D690(s16, s32, s16);
int func_0058D650(void);
void stop_three_stream_channels_in_status_three_candidate(void);
int Ncm_spr_kill_all();

/* The join screen's yes/no (net_common_w's cursor, 1 first): shows the dialog once ready, then moves
   the cursor (pad edges 2 and 1) until it is answered or cancelled, and fades out. Returns 1 for yes, -1 for
   cancel, else 0. */
s32 screen_sm_join(void) {
    s32 r = 0;
    s32 pad;

    switch (net_common_w.step) {
    case 0:
        func_0058DEC0(0x36);
        if (func_005898A0() != 0) {
            net_common_w.step++;
            func_0058D680();
            func_0058D740(0);
        }
        break;
    case 1:
        func_0058DEC0(0x36);
        if (net_ready_flag_get() != 0) {
            net_common_w.step++;
            net_common_w.wait = 0xA;
            net_common_w.cursor = 1;
            Ncm_spr_set_diarog_b();
            element_config_show_B(3, 2);
            func_005897E0();
        }
        break;
    case 2:
        func_0058DEC0(0x13);
        func_0058DEC0(0x14);
        func_0058DEC0(0x16);
        func_0058DEC0(0x15);
        if (net_common_w.wait == 0) {
            pad = input_edge_flags_read();
            if (pad & 2) {
                if (net_common_w.cursor != 1) {
                    func_0058D430();
                    net_common_w.cursor = 1;
                }
            } else if ((pad & 1) && net_common_w.cursor != 0) {
                func_0058D430();
                net_common_w.cursor = 0;
            }
            if (func_0058D530() != 0) {
                net_common_w.step++;
                net_common_w.fade = 0xF;
                redraw_flags_hide_transition(0x80000);
                redraw_flags_hide_transition(0x100000);
                redraw_flags_hide_transition(0x200000);
            } else if (input_bit200_check_act_v2() != 0) {
                net_common_w.step = 6;
                redraw_flags_hide_transition(0x400);
                redraw_flags_hide_transition(0x80000);
                redraw_flags_hide_transition(0x100000);
                redraw_flags_hide_transition(0x200000);
            }
        } else {
            net_common_w.wait--;
        }
        break;
    case 3:
        func_0058DEC0(0x13);
        func_0058DEC0(0x14);
        func_0058DEC0(0x16);
        if (--net_common_w.fade <= 0) {
            if (net_common_w.cursor == 0) {
                Ncm_spr_kill_all_ex_BG();
                net_common_w.step++;
                configure_stream_channel_level_ramp_candidate(0, 0, 0xA);
                func_0058D690(0, 0x14, 1);
            } else {
                redraw_flags_hide_transition(0x400);
                net_common_w.step = 6;
            }
        }
        break;
    case 4:
        if (func_0058D650() != 0) {
            break;
        }
        stop_three_stream_channels_in_status_three_candidate();
        net_common_w.step++;
        Ncm_spr_kill_all();
    case 5:
        r = 1;
        break;
    case 6:
        if (func_0058D650() != 0) {
            break;
        }
        net_common_w.step++;
    case 7:
        r = -1;
        break;
    }
    return r;
}

void ms_net_patch_set_init(void) {
    D_0068C749[0] = 0;
    D_0068C74A[0] = 0;
    D_0068C601[0] = 1;
}

s32 func_0058D420(void) {
    return 1;
}

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void func_0058D430(void) {
    request_bank_twelve_sound_by_event_second_entry_candidate(0);
}

/* The same code as _cnet_RecvFromLbs_NoticeLobbyLeaver, other symbols. */
void func_0058D440(void) {
    request_bank_twelve_sound_by_event_second_entry_candidate(1);
}

s32 input_edge_flags_read(void) {
    return D_003063E0[0] | D_003063F8[0];
}

extern u8 *D_0023BAB8;

typedef struct { u8 unk0[0x10]; u32 held0; u8 unk14[0x20]; u32 held1; } NetPadWords;
extern u8 *D_0023BAB8;

/* Pad 0's held words, or 0 for the other pads. */
u32 LoginPad_Held(s8 pad) {
    if (pad != 0) {
        return 0;
    }
    return ((NetPadWords *)D_0023BAB8)->held0 | ((NetPadWords *)D_0023BAB8)->held1;
}

s32 func_0058D4B0(s32 unused) {
    if (*(s32 *)(D_0023BAB8 + 0x10) & 0x20) {
        func_0058D440();
        return 1;
    }
    return 0;
}

s32 func_0058D4F0(s32 unused) {
    if (*(s32 *)(D_0023BAB8 + 0x10) & 0x10) {
        func_0058D450();
        return 1;
    }
    return 0;
}

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
s32 func_0058D530(void) {
    return func_0058D4B0(0);
}

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
s32 input_bit200_check_act_v2(void) {
    return func_0058D4F0(0);
}

static s32 cursor_index_step(u16 pad, s32 cur, s32 max) {
    if ((pad & 1) && cur != 0) {
        return cur - 1;
    }
    if ((pad & 2) && cur != max) {
        return cur + 1;
    }
    return cur;
}

extern u8 D_0068C619[];
/* Moves the two-entry cursor D_0068C619 with up and down: 0 when it moved (sound 0); else, if func_0058D530 takes
   the cancel button, 1 or -1 for the first or second entry; else -1 for the confirm button, 0 for nothing. */
s32 menu_cursor_navigate(void) {
    u16 pad = input_edge_flags_read();
    s32 old = D_0068C619[0];

    D_0068C619[0] = cursor_index_step(pad, old, 1);
    if (old != D_0068C619[0]) {
        func_0058D430();
        return 0;
    }
    if (func_0058D530()) {
        return D_0068C619[0] ? -1 : 1;
    }
    return -(input_bit200_check_act_v2() != 0);
}

void func_0058D630(void) {
}

void func_0058D640(void) {
    func_0058E290();
}

/* match: int here, as screen_sm_join takes the result unextended; ui_sound_is_idle's file declares it s8 */
int func_0058D650(void) {
    D_0023C0D4 = is_fullscreen_fade_advancing_candidate();
    return (s8) D_0023C0D4;
}

void clear_pause_work__Fv(void);

void func_0058D680(void) {
    D_0023C0D4 = 0;
    clear_pause_work__Fv();
}

extern u32 D_0023B620[2];
void begin_fullscreen_color_fade_with_reciprocal_step_candidate(s32, u32, s32);

/* Starts the full-screen fade towards (in 1) or away from the colour D_0023B620[id], over half of `frames`. */
s32 func_0058D690(s16 id, s32 frames, s16 in) {
    s32 color = D_0023B620[id];
    s32 half = frames / 2;

    begin_fullscreen_color_fade_with_reciprocal_step_candidate(in, color, half);
    return 1;
}

void Net_fade_kill(void) {
    Ncm_spr_kill_all();
}

void func_0058D720(void) {
    Net_fade_kill();
}

void func_0058D730(void) {
}

void func_0058D740(void) {
}

/* The same code as _cnet_RecvFromLbs_NoticeLobbyLeaver, other symbols. */
void func_0058D750(void) {
    McActInit(1);
}

void func_0058D760(void) {
}

void Net_demo_camera_set(void) {
}

void empty_stub_f1a0(void) {
}

void func_0058DCD0(void) {
    D_0068C61A[0] = 0;
    D_0068C61B[0] = 0;
    D_0068C61C[0] |= 0x200;
}

void redraw_flags_set_bit2000(void) {
    D_0068C61C[0] |= 0x2000;
}

void func_0058DE60(void) {
    D_0068C61C[0] |= 0x04000000;
}

void func_0058DE80(void) {
    D_0068C61C[0] |= 0x10000;
}

void func_0058DEA0(void) {
    D_0068C61C[0] |= 0x20;
}

/* The network wrapper's two message queues of up to 8 entries each: a message id and its kind. */
typedef struct {
    u8 unk0[2];
    s8 countA;                  /* 0x02 */
    s8 countB;                  /* 0x03 */
    u8 unk4[0xC];
    u8 idA[8];                  /* 0x10 */
    u8 kindA[8];                /* 0x18 */
    u8 idB[8];                  /* 0x20 */
    u8 kindB[8];                /* 0x28 */
} NetMsgQueues;
extern NetMsgQueues D_0068C620;

/* Adds menu item id, kind 0: ids 0x1F and 0x29 to 0x38 to the first list, the others up to 0x98 (0x99 in File 2)
   to the second. */
void func_0058DEC0(u8 id) {
    switch (id) {
    case 0:
        break;
    case 0x01: case 0x02: case 0x03: case 0x04: case 0x05: case 0x06: case 0x07: case 0x08:
    case 0x09: case 0x0A: case 0x0B: case 0x0C: case 0x0D: case 0x0E: case 0x0F: case 0x10:
    case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17: case 0x18:
    case 0x19: case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x20: case 0x21:
    case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x39:
    case 0x3A: case 0x3B: case 0x3C: case 0x3D: case 0x3E: case 0x3F: case 0x40: case 0x41:
    case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47: case 0x48: case 0x49:
    case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: case 0x50: case 0x51:
    case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: case 0x58: case 0x59:
    case 0x5A: case 0x5B: case 0x5C: case 0x5D: case 0x5E: case 0x5F: case 0x60: case 0x61:
    case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67: case 0x68: case 0x69:
    case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: case 0x70: case 0x71:
    case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: case 0x78: case 0x79:
    case 0x7A: case 0x7B: case 0x7C: case 0x7D: case 0x7E: case 0x7F: case 0x80: case 0x81:
    case 0x82: case 0x83: case 0x84: case 0x85: case 0x86: case 0x87: case 0x88: case 0x89:
    case 0x8A: case 0x8B: case 0x8C: case 0x8D: case 0x8E: case 0x8F: case 0x90: case 0x91:
    case 0x92: case 0x93: case 0x94: case 0x95: case 0x96: case 0x97: case 0x98:
#ifdef VERSION_F2
    case 0x99:
#endif
        if (D_0068C620.countB < 8) {
            D_0068C620.idB[D_0068C620.countB] = id;
            D_0068C620.kindB[D_0068C620.countB] = 0;
            D_0068C620.countB++;
        }
        break;
    case 0x1F: case 0x29: case 0x2A: case 0x2B: case 0x2C: case 0x2D: case 0x2E: case 0x2F:
    case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
    case 0x38:
        if (D_0068C620.countA < 8) {
            D_0068C620.idA[D_0068C620.countA] = id;
            D_0068C620.kindA[D_0068C620.countA] = 0;
            D_0068C620.countA++;
        }
        break;
    }
}

void Ncm_err_mssage_disp_req(u8 id) {
    switch (id) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        if (D_0068C620.countB < 8) {
            D_0068C620.idB[D_0068C620.countB] = id;
            D_0068C620.kindB[D_0068C620.countB] = 3;
            D_0068C620.countB++;
        }
        break;
    }
}

void ui_menu_item_add_a(u8 id) {
    switch (id) {
    case 0:
    case 1:
    case 2:
        if (D_0068C620.countA < 8) {
            D_0068C620.idA[D_0068C620.countA] = id;
            D_0068C620.kindA[D_0068C620.countA] = 1;
            D_0068C620.countA++;
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        if (D_0068C620.countB < 8) {
            D_0068C620.idB[D_0068C620.countB] = id;
            D_0068C620.kindB[D_0068C620.countB] = 1;
            D_0068C620.countB++;
        }
        break;
    }
}

void ui_menu_item_add_b(u8 id) {
    switch (id) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        if (D_0068C620.countB < 8) {
            D_0068C620.idB[D_0068C620.countB] = id;
            D_0068C620.kindB[D_0068C620.countB] = 2;
            D_0068C620.countB++;
        }
        break;
    case 3:
    case 4:
    case 6:
        if (D_0068C620.countA < 8) {
            D_0068C620.idA[D_0068C620.countA] = id;
            D_0068C620.kindA[D_0068C620.countA] = 2;
            D_0068C620.countA++;
        }
        break;
    }
}


s32 func_0058E1D0(void) {
    return 0;
}

s32 func_0058E1E0(void) {
    return 1;
}

void func_0058E1F0(void) {
}

void func_0058E200(void) {
}

extern u32 D_003065DC[];
void *memset(void *, int, int);

void func_0058E210(void) {
    memset((void *)(D_003065DC[0] + 0x40000), 0, 0x1BEC);
}

int func_0058D420();

void func_0058E230(void) {
    if (D_0023C0D4 != 0) {
        if (D_0023C0D4 == 1) {
            if (func_0058D420(0) != 0) {
                D_0023C0D4 = 0;
            }
        } else if (func_0058D420(1) != 0) {
            D_0023C0D4 = 0;
        }
    }
}

extern s32 D_0068C700[];
void tail_alias_texture_palette_residency_list_admission_candidate(s32, s32 *);
void func_00195970(s32, s32);

s32 func_0058E7B0(s32 i) {
    s32 tex;

    tex = D_0068C700[i];
    if (tex == 0) {
        return 0;
    }
    tail_alias_texture_palette_residency_list_admission_candidate(1, &tex);
    func_00195970(4, tex);
    return 1;
}

s32 func_00591C00(void) {
    return 1;
}

void func_00591C10(void) {
}

void func_00591C20(void) {
}

s32 func_00593730(void) {
    return 1;
}

extern s8 D_0068C66C[], D_0068C66D[];
void func_001C0940(s32, s32);
s32 func_001C0C20(void);
s32 McActResult(void);

s32 func_00595220(void) {
    s32 r = 0;

    switch (D_0068C66C[0]) {
    case 0:
        func_001C0940(4, 1);
        D_0068C66C[0]++;
        break;
    case 1:
        if (func_001C0C20() == 0) {
            s32 err = McActResult();

            D_0068C66D[0] = 0;
            D_0068C66C[0] = 0;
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

s32 func_00596D80(void) {
    return 1;
}

extern u8 D_0068C5F1[], D_0068C5F2[];
void empty_adjacent_archive_startup_hook_candidate(void);
void clr_set_work(void);
void func_00540190(void);
s32 ObjAttach_FreeUnkept(void);

extern u8 D_0035E270[];
extern u8 D_0068C5FC[], D_0068C600[], D_0068C602[];
extern s32 D_0023C0B0;
typedef struct { u8 unk0[0xC7E]; s8 unkC7E; } NetSaveFlag;

s32 func_00598550(void) {
    NetSaveFlag *p = (NetSaveFlag *)D_0035E270;

    if (((NetSaveFlag *)D_0035E270)->unkC7E == 2) {
        D_0068C5FC[0] = 0;
        D_0023C0B0 = 0;
        D_0068C602[0] = 1;
    } else {
        D_0068C5FC[0] = 1;
        D_0023C0B0 = 1;
    }
    D_0068C600[0] = 1;
    return p->unkC7E;
}

s32 func_00598740(void) {
    s32 r = 0;

    switch (D_0068C5F1[0]) {
    case 0:
        D_0068C5F1[0]++;
        empty_adjacent_archive_startup_hook_candidate();
        break;
    case 1:
        if (--D_0068C5F2[0] == 0) {
            clr_set_work();
            D_0068C5F1[0]++;
            func_00540190();
        }
        break;
    case 2:
        r = ObjAttach_FreeUnkept();
        break;
    }
    return r;
}

s32 func_00598800(void) {
    return 1;
}

/* The same code as _cnet_RecvFromLbs_NoticeLobbyLeaver, other symbols. */
void func_00598A70(void) {
    McActInit(1);
}

void func_00598A80(int a) {
    McActSave0Set(0, a, 0);
}

void func_00598A90(void) {
    McActMain();
    McActResult();
}

/* The same code as request_port_zero_vibration_pattern_with_saved_option_gate_candidate, other symbols. */
void func_00598AC0(s32 n) {
    func_1BE830(0, n);
}

void *memcpy(void *, const void *, int);
void check_sum_set_cn_file(void *);
void McActSaveSet(int, void *);

void ui_ctx_init_blob(void *dst) {
    memcpy(dst, D_0035E270, 0x1BEC);
    check_sum_set_cn_file(dst);
    McActSaveSet(0, dst);
}

void func_00598B20(void) {
    McActCheckSet();
}

void AdxVSyncCallBack__Fv(void) {
    McActFormatSet(0);
}

void func_00598B70(void) {
    bind_optional_profile_asset_sections_and_compute_required_card_clusters_candidate();
}

void func_005996A0();

extern u8 D_005F80E0[], D_0035C580[];
void load_named_nested_archive_partition_and_poll_ready_candidate(u8 *, u8 *, s32, s32);

void halt_baddata_stub(void) {
    load_named_nested_archive_partition_and_poll_ready_candidate(D_005F80E0, D_0035C580, 2, 1);
}

void func_005995C0(); /* the task */
void initialize_network_frontend_reentry_in_three_poll_phases(); /* the task */

/* The same code as func_00540080, other symbols. */
void dispatch_network_frontend_initialize_or_update_by_state8(Task *t) {
    switch (t->step) {
    case 0:
        func_005995C0(t);
        break;
    case 1:
        func_005996A0(t);
        break;
    }
}

void Obj_FreeAll(Task *t);

extern s32 D_0023C0EC, D_0023C0E8;
void func_00599EE0(void);
void restart_frontend_archive_movie_and_reset_counter(void);
void Obj_FreeUnkept(void);
void StageObj_FreeUnkept(void);
void func_00596CE0(void *);

void set_session_byte_3243CD(void);
void set_resident_callback_slot_cleanup_function_candidate(s32, u8 *);
void func_001B39B0(s32);
void reset_default_font_state_and_two_saved_resource_cursors_candidate(void);
void load_named_assets_pair(void);
void configure_network_backend_mode_1_11(void);
void halt_baddata_stub(void);
void func_00553450(void);
void func_00540080(void);
void load_lobby_dictionary_into_workspace(void);
void func_005749A0(u32);
extern u8 Stream_Server[];
extern s32 D_0023C270;
extern u8 D_0068BA70[];
extern u8 D_00306659[];

void func_005995C0(u8 *t) {
    set_session_byte_3243CD();
    t[8]++;
    set_resident_callback_slot_cleanup_function_candidate(4, Stream_Server);
    func_001B39B0(7);
    reset_default_font_state_and_two_saved_resource_cursors_candidate();
    load_named_assets_pair();
    if (D_0023C270 == 0) {
        configure_network_backend_mode_1_11();
        D_0023C270 = 1;
    }
    halt_baddata_stub();
    func_00553450();
    func_00540080();
    load_lobby_dictionary_into_workspace();
    memset(D_0068BA70, 0, 0xA28);
    memset(D_0035E270, 0, 0x1BEC);
    func_005749A0(D_003065DC[0] + 0x2FF000);
    D_00306659[0] = 1;
}

void func_005996A0(void *a) {
    if (D_0023C0EC == 1) {
        D_0023C0E8++;
        if (D_0023C0E8 == 0x1A5E0) {
            func_00599EE0();
        }
        if (D_0023C0E8 == 0x1A5EA) {
            restart_frontend_archive_movie_and_reset_counter();
        }
    }
    Obj_FreeUnkept();
    StageObj_FreeUnkept();
    func_00596CE0(a);
}

/* The same code as func_00540080, other symbols. */
void dispatch_reentry_network_frontend_initialize_or_update(Task *t) {
    switch (t->step) {
    case 0:
        initialize_network_frontend_reentry_in_three_poll_phases(t);
        break;
    case 1:
        Obj_FreeAll(t);
        break;
    }
}

void func_8229F0(void);
s32 internet_connect_minimum_cleanup(void);
extern u16 D_003065AA[];
extern s16 D_0031F866[], D_0031F868[];

void initialize_network_frontend_reentry_in_three_poll_phases(u8 *t) {
    s32 r;

    switch (t[9]) {
    case 0:
        t[9]++;
        D_003065AA[0] = 0xFFFF;
        memset(D_0068BA70, 0, 0xA28);
    case 1:
        set_resident_callback_slot_cleanup_function_candidate(4, Stream_Server);
        func_001B39B0(7);
        if (D_0023C270 == 0) {
            configure_network_backend_mode_1_11();
            D_0023C270 = 1;
        }
        halt_baddata_stub();
        func_8229F0();
        t[9]++;
        break;
    case 2:
        if ((r = internet_connect_minimum_cleanup()) != 0) {
            t[8]++;
            t[9] = 0;
            D_0031F866[0] = 0x64;
            D_0031F868[0] = r;
            func_00540190();
        }
        break;
    }
}

void cancel_profile_fade_and_clear_fullscreen_fade_candidate(void);
s32 LobbyDialog_GetGrow(void);
s32 func_0034B0C0(s32);
s32 get_selected_room_field(s32);
s32 func_005BE100(void);
s32 func_005BE130(void);
void clr_eft_work(void);
void replace_slot_four_with_external5fe360_then_select_secondary_by_query_candidate(void);
extern u8 D_002F88B0[];
extern u8 D_002F88B2[], D_002F88B3[], D_002F88B6[], D_002F88B8[], D_002F88BC[];
extern s16 D_002F88C0[];
extern u8 D_003065C2[];
extern s16 D_0023BB98;

#ifdef VERSION_F2
/* File 2 carries a longer record, and applies the option flags itself. */
s32 func_0034E4F0(s32);
void apply_option_flags(void);
void func_005B65C0(void);
void copy_network_selected_game_parameters_and_return_single_play_frontend(void) {
    cancel_profile_fade_and_clear_fullscreen_fade_candidate();
    memset(D_002F88B0, 0, 0x36);
    D_002F88B6[0] = LobbyDialog_GetGrow();
    D_002F88B3[0] = func_0034E4F0(LobbyDialog_GetGrow());
    D_002F88B8[0] = get_selected_room_field(0);
    D_002F88C0[0] = get_selected_room_field(1);
    D_002F88BC[0] = get_selected_room_field(2);
    D_002F88B2[0] = func_005BE100();
    apply_option_flags();
    func_005B65C0();
    clr_set_work();
    clr_eft_work();
    D_003065C2[0] = 1;
    D_0023BB98 = 0;
    replace_slot_four_with_external5fe360_then_select_secondary_by_query_candidate();
}
#else
void copy_network_selected_game_parameters_and_return_single_play_frontend(void) {
    u8 *p;

    cancel_profile_fade_and_clear_fullscreen_fade_candidate();
    p = D_002F88B0;
    memset(p, 0, 0x30);
    D_002F88B6[0] = LobbyDialog_GetGrow();
    D_002F88B3[0] = func_0034B0C0(LobbyDialog_GetGrow());
    D_002F88B8[0] = get_selected_room_field(0);
    D_002F88C0[0] = get_selected_room_field(1);
    D_002F88BC[0] = get_selected_room_field(2);
    D_002F88B2[0] = func_005BE100();
    if (func_005BE130() != 0) {
        p[1] |= 2;
    } else {
        p[1] &= ~2;
    }
    clr_set_work();
    clr_eft_work();
    D_003065C2[0] = 1;
    D_0023BB98 = 0;
    replace_slot_four_with_external5fe360_then_select_secondary_by_query_candidate();
}
#endif

void restart_frontend_archive_movie_and_reset_counter(void) {
    func_0034AA60();
    D_0023C0EC = 1;
    D_0023C0E8 = 1;
}

void func_001BA7A0(s32);
extern s16 D_0068C5F6[];
void func_00599EB0(void);
/* Shuts the netcnf library down with a pause either side; 1 once done. */
s32 func_00598970(void) {
    s32 result = 0;

    switch (D_0068C5F1[0]) {
    case 0:
        func_001BA7A0(7);
        D_0068C5F6[0] = 0x14;
        D_0068C5F1[0]++;
        break;
    case 1:
        if (--D_0068C5F6[0] == 0) {
            func_00599EB0();
            D_0068C5F6[0] = 0xA;
            D_0068C5F1[0]++;
        }
        break;
    case 2:
        if (--D_0068C5F6[0] == 0) {
            cancel_profile_fade_and_clear_fullscreen_fade_candidate();
            result = 1;
        }
        break;
    }
    return result;
}

void InetConnectInitialize(void);
void Ncm_spr_CON_AN_set(s32);
void Ncm_spr_set_diarog_b();
extern s16 D_0068C5F4[];
extern s16 D_003063E8[];
s32 InetConnectAll(void);
extern u8 D_0031F86D[];
s32 func_00598B80(void);
void func_005BC160();
s32 func_005BC170();
/* Brings the network up: shows the connecting window, then connects until it is up or has failed. */
s32 func_005983D0(void) {
    s32 result = 0;
    s32 state;

    switch (D_0068C5F1[0]) {
    case 0:
        InetConnectInitialize();
        Ncm_spr_CON_AN_set(0);
        redraw_flags_set_bit2000();
        Ncm_spr_set_diarog_b();
        D_0068C5F4[0] = 0;
        D_0068C5F1[0]++;
        break;
    case 1:
        if (*(u32 *)D_003063E8 & 0x8000) {
            D_0031F866[0] += 2;
        } else {
            D_0031F866[0] = 0;
        }
        state = InetConnectAll();
        D_0068C5F4[0] = D_0031F86D[0];
        switch (state) {
        case 2:
            D_0068C5F1[0]++;
            break;
        case 4:
            D_0068C5F2[0] = 0;
            D_0068C5F1[0] = 3;
            break;
        }
        result = 0;
        break;
    case 2:
        Ncm_spr_kill_all();
        result = 1;
        break;
    case 3:
        if (func_00598B80() != 0) {
            D_0068C5F1[0]++;
        }
        break;
    case 4:
        Ncm_spr_kill_all();
        result = -1;
        break;
    }
    return result;
}

/* Restarts the connection module between two pauses; 1 once done. */
s32 func_00598810(void) {
    s32 result = 0;

    switch (D_0068C5F1[0]) {
    case 0:
        func_001BA7A0(7);
        D_0068C5F6[0] = 0x14;
        D_0068C5F1[0]++;
        break;
    case 1:
        if (--D_0068C5F6[0] == 0) {
            func_00599EB0();
            D_0068C5F6[0] = 0xA;
            D_0068C5F1[0]++;
        }
        break;
    case 2:
        if (--D_0068C5F6[0] == 0) {
            cancel_profile_fade_and_clear_fullscreen_fade_candidate();
            func_0058D730();
            func_005BC160();
            D_0068C5F1[0]++;
        }
        break;
    case 3:
        if (func_005BC170() == 1) {
            D_0068C5F1[0]++;
        }
        break;
    case 4:
        result = 1;
        break;
    }
    return result;
}

extern char D_0068C4A0[];
extern char D_005F80B0[];
extern s8 D_0023BD3C;
extern s8 D_0023C0C8;
void func_00560F90(s32);
s32 func_005615F0(void);
extern u8 *D_0023C090;
void func_00561350(void);
char *strcpy(char *, const char *);
/* Writes the connection log to its file, reporting how the poster ends: 1 posted, 2 posted without a reply, -1. */
s32 func_005985B0(void) {
    s32 result = 0;

    switch (D_0068C5F1[0]) {
    case 0:
        D_0068C5F1[0]++;
        D_0068C5F4[0] = 0xA;
    case 1:
        if (--D_0068C5F4[0] == 0) {
            func_0058D680();
            D_0068C5F1[0]++;
        }
        break;
    case 2:
        func_005749A0(D_003065DC[0] + 0x2FF000);
        memset(D_0068C4A0, 0, 0x100);
        strcpy(D_0068C4A0, D_005F80B0);
        D_0023BD3C = 0;
        D_0023C0C8 = 0;
        func_00560F90(0);
        D_0068C5F1[0]++;
        break;
    case 3:
        switch (func_005615F0()) {
        case 0:
            break;
        case 1:
            if (D_0023C090[0x2E] == 0) {
                D_0023BD3C = 0;
                func_00561350();
                result = 2;
            } else {
                D_0023BD3C = 1;
                func_00561350();
                result = 1;
            }
            break;
        case -1:
            D_0023BD3C = 0;
            func_00561350();
            result = -1;
            break;
        }
        break;
    }
    return result;
}

s32 net_ready_flag_get(void);
extern u8 D_0068C5F3[];
extern u8 D_0068C618[];
int sprintf(char *, const char *, ...);
