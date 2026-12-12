/* NETWK.BIN: short functions of the network settings screens. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_yn.h"

int delete_netcnf_worker();
int func_005C8890();
int set_active_font_draw_order_second_entry();
int func_001B5F00();

void func_005C8F60(void) {
    func_005C8890(0);
    delete_netcnf_worker(D_0023C224->unk1180);
}

void request_network_menu_sound_event_one(void);

void func_005CA8E0(s8 v) {
    D_0023C224->unk21 = D_0023C224->unk20;
    D_0023C224->unk20 = v;
    D_0023C224->unk1F = 0;
    D_0023C224->unk4E = 1;
    request_network_menu_sound_event_one();
}

void set_font_glyph_sizes(s32 a, s32 b);

s32 periph_async_poll_sm(u8 *);
s32 yn_mc_get_current(u8 *);

s32 func_005CA910(void) {
    s32 seen = 0;
    u8 *mc;

    if (periph_async_poll_sm((u8 *)D_0023C224 + 0x10D8) >= 0) {
        mc = (u8 *)D_0023C224 + 0x10D8;
        seen |= ((mc[2] | mc[3]) >> 1) & 3;
        if (!(seen & (1 << yn_mc_get_current(mc)))) {
            return 1;
        }
    }
    return 0;
}

void str_outmode(u32);
extern char *D_005EBD70[];
s32 func_005CCD50(char *, s32);
void Yn_Print(s32, s32, char *);

void func_005CD380(s32, s32, s32);

void func_005CB310(void) {
    s8 step = *(s8 *)((u8 *)D_0023C224 + 0x4B);

    switch (step) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
        func_005CD380(step - 1, 0, 0);
        break;
    case 4:
        func_005CD380(2, 0, 0);
        break;
    case 5:
        func_005CD380(3, 0, 0);
        break;
    }
}

void func_005CB4A0(void) {
    char *s;

    str_outmode(0x80008080);
    s = D_005EBD70[*(s8 *)((u8 *)D_0023C224 + 0x4C)];
    Yn_Print(func_005CCD50(s, 0x16), 0x20, s);
    str_outmode(0x80808080);
}

void set_font_glyph_size_s16(s16 a, s16 b) {
    set_font_glyph_sizes(a, b);
}

void forward_network_font_draw_order(void) {
    set_active_font_draw_order_second_entry();
}

void forward_net_font_scope(void) {
    func_001B5F00();
}

s32 net_font_scope_marker(void) {
    return 1;
}

void func_005CCDE0(void) {
    strlen();
}

void func_005CCF20(u16 *value) {
    D_0023C224->numTarget = value;
    D_0023C224->numBackup = *value;
    D_0023C224->numStep = 1;
    D_0023C224->numDigitPos = 0;
}

typedef struct { u8 unk00[0x18]; s32 unk18; } ObUnk18;

void func_005CCF50(ObUnk18 *p) {
    D_0023C224->unk30 = p->unk18;
}

s32 SoftKeyboard_move(u8 *, s32, s32);
void SoftKeyboard_exit(void);
void func_005CD140(u8 *, s32);
extern u32 D_003063E0[];
extern s16 D_003063E8[];
extern s32 D_0023C228;

s32 func_005CD070(void) {
    switch ((s8)SoftKeyboard_move((u8 *)D_0023C224 + 0x58, D_003063E8[0], (s16)(D_003063E0[0] % 0xFFFF))) {
    case 0:
        D_0023C228 = 1;
        break;
    case 1:
        SoftKeyboard_exit();
        func_005CD140((u8 *)D_0023C224 + 0x58, *(s32 *)((u8 *)D_0023C224 + 0x54));
        return 1;
    case -1:
        SoftKeyboard_exit();
        return 1;
    }
    return 0;
}

void func_005CD370(void) {
}

int delete_mc2_socket();

typedef struct { u32 a[0x82]; } NetYnProxy;
extern u8 D_0035EF00[];
extern NetYnProxy D_0035F920[];
void voice_params_to_descriptor(u8 *, s32, u8 *);
void yn_netcnf_dev_to_work(u8 *, s32);

void func_005CDA50(s32 port) {
    u8 err[4];

    err[0] = 0;
    voice_params_to_descriptor(D_0035EF00, port, err);
    yn_netcnf_dev_to_work(D_0035EF00, port);
    D_0035F920[0] = *(NetYnProxy *)((u8 *)D_0023C224 + 0xED0);
}

typedef struct { u32 a[0x82]; } NetYnProxy2;
extern NetYnProxy2 D_0035EBE4[];

void func_005CDAD0(void) {
    *(NetYnProxy2 *)((u8 *)D_0023C224 + 0xED0) = D_0035EBE4[0];
}

void func_005CDB10(void) {
    D_0035EBE4[0] = *(NetYnProxy2 *)((u8 *)D_0023C224 + 0xED0);
}

/* The same code as cnLBS_Answer_LoginWarningMessage, other symbols. */
s32 my_close(void) {
    delete_mc2_socket();
    return 0;
}

int sceNetcnfifDeleteCallbackThread();

/* The same code as cnLBS_Answer_LoginWarningMessage, other symbols. */
s32 delete_netcnf_cb_worker(void) {
    sceNetcnfifDeleteCallbackThread();
    return 0;
}

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;
typedef struct {
    s8 state;
    s8 sub;
    s8 step;
    s8 unk3;
    s8 unk4;
    u8 unk5;
    s8 unk6;
    u8 unk7;
    s16 unk8;
    s16 unkA;
    u8 unkC;
    u8 unkD[3];
    s32 tex[16];
    u16 held;
    u16 pressed;
    u16 repeat;
    u16 heldStick;
    u16 pressedStick;
    u16 any;
    s32 skip;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    s32 unk70;
    u8 visible[13];
    u8 unk81[3];
    s32 itemTex[13];
    u8 unkB8[0xC];
    Sprite2D items[10];
    u8 unk18C[0x204 - 0x18C];
    s16 sel;
    s16 blink;
    u8 unk208[4];
    s32 unk20C;
    s32 demo;
    u8 unk214[0x224 - 0x214];
} TitleWork;
void sce_sync(TitleWork *w);

/* The same code as func_00542550, other symbols. */
void sceNetcnfifSync(TitleWork *w) {
    sce_sync(w);
}

s32 voice_descriptor_equal(u8 *a, void *b);
s32 roomlist_query_open(u8 *netcnf);
s32 func_005C8F90(void);
s32 func_005C8350(s32 id);
s32 match_compact_settings_to_enumerated_environment_identity_and_addresses(u8 *a, YnEntry *entries, s32 n);
void func_005CD7C0(u8 *config);
void eft26_e(s32 v);
void request_net_menu_sound_0a(void);

/* The settings screen's first frame step: checks the stored settings and offers them. */
s32 func_005C92D0(void);
#ifdef NON_MATCHING   /* the entry offset i*20 is kept in s0 and the switch's case-0/4/5 stores use the early address register; mine is about 9 words shorter and differs from the match-call return onward (87 words differ) */
s32 func_005C92D0(void) {
    s32 i;
    s32 r;

    switch (D_0023C224->unk20) {
    case 0:
        D_0023C224->unk20++;
        D_0023C224->unk26 = 0;
        D_0023C224->unk2D = 0;
    case 1:
        if (voice_descriptor_equal((u8 *)&D_0023C224->unkED0, D_0035F920) < 0) {
            return -4;
        }
        D_0023C224->unk20++;
        D_0023C224->unk2C = 0;
        break;
    case 2:
        r = func_005C8F90();
        if (r == 1) {
            i = match_compact_settings_to_enumerated_environment_identity_and_addresses(D_0035EF00, D_0023C224->entries, D_0023C224->unk24);
            if (i >= 0) {
                if (D_0023C224->entries[i].id < 0) {
                    return -3;
                }
                if (func_005C8350(D_0023C224->entries[i].id) < 0) {
                    return -3;
                }
                func_005CDA50((s32)D_0023C224->entries[i].config);
                func_005CD7C0(D_0023C224->entries[i].config);
                D_0023C224->unk20 = 5;
                D_0023C224->unk4E = 0x34;
                eft26_e(5);
                return 0;
            }
        } else if (r == -2) {
            return -2;
        }
        if (roomlist_query_open(D_0023C224->unk1180) != 0) {
            return -5;
        }
        D_0023C224->unk20 = 0;
        D_0023C224->unk4E = 0;
        return -1;
    case 3:
        D_0023C224->unk20 = 0;
        D_0023C224->unk4E = 0;
        return -1;
    case 4:
    case 5:
        if (D_003063E0[0] & 0x20) {
            D_0023C224->unk20 = 0;
            D_0023C224->unk4E = 0;
            request_net_menu_sound_0a();
            return 1;
        }
        break;
    }
    return 0;
}
#endif

void *memset(void *, s32, u32);
void periph_async_state_reset(u8 *);
s32 net_endpoint_open_close_a(u8 *);
void yn_mc_set_current(u8 *, s32);
void yn_netcnf_get_filename(u8 *, s32);
s32 roomlist_query_open(u8 *);
void yn_netcnf_set_current(u8 *, s32);
s64 sound_dma_transfer_wait(u8 *);
void yn_netcnf_get_list(u8 *);
void roomlist_populate_and_send(u8 *);
void func_005C77C0(u8 *, u8 *);
#ifdef NON_MATCHING   /* 5 words: after the first sound_dma_transfer_wait call, the s32 truncation of the 64-bit result (dsll32/dsra32) and the settings pointer use swapped registers */
s32 func_005C8F90(void) {
    s32 found;
    u8 slot;
    s64 count;

    switch (D_0023C224->unk2C) {
    case 0:
        D_0023C224->unk2C++;
        D_0023C224->unk25 = 0;
        D_0023C224->unk24 = 0;
        D_0023C224->unk27 = 0;
        D_0023C224->unk2F = D_0023C224->unk26;
        periph_async_state_reset((u8 *)D_0023C224 + 0x10D8);
        memset(D_0023C224->unk1180, 0, 0x19D40);
        memset(D_0023C224->entries, 0, 0x258);
    case 1:
        if (periph_async_poll_sm((u8 *)D_0023C224 + 0x10D8) >= 0) {
            u8 *mc = (u8 *)D_0023C224 + 0x10D8;
            D_0023C224->unk25 |= ((mc[2] | mc[3]) >> 1) & 3;
            if (D_0023C224->unk25 != 0) {
                D_0023C224->unk2C = 2;
            } else {
                D_0023C224->unk2C = 0;
                return -2;
            }
        }
        break;
    case 2:
    case 3:
        do {
            slot = D_0023C224->unk2F;
            if (D_0023C224->unk25 & (1 << slot)) {
                break;
            }
            D_0023C224->unk2F = (slot + 1) % 2;
            slot = D_0023C224->unk2F;
        } while (slot != D_0023C224->unk26);
        if (D_0023C224->unk2C == 3 && slot == D_0023C224->unk26) {
            D_0023C224->unk2C = 0;
            D_0023C224->unk26 = D_0023C224->unk2F;
            yn_mc_set_current((u8 *)D_0023C224 + 0x10D8, D_0023C224->unk2F);
            return -1;
        }
        D_0023C224->unk2C = 4;
        D_0023C224->unk26 = D_0023C224->unk2F;
        yn_mc_set_current((u8 *)D_0023C224 + 0x10D8, D_0023C224->unk2F);
        break;
    case 4:
        found = net_endpoint_open_close_a((u8 *)D_0023C224 + 0x10D8);
        if (found == -2) {
            break;
        }
        if (found == -1) {
            D_0023C224->unk2C = 5;
            break;
        }
        return -1;
    case 5:
        yn_netcnf_get_filename(D_0023C224->unk1180, yn_mc_get_current((u8 *)D_0023C224 + 0x10D8));
        D_0023C224->unk24 = 0;
        if (roomlist_query_open(D_0023C224->unk1180) != 0) {
            return -3;
        }
        found = 0;
        yn_netcnf_set_current(D_0023C224->unk1180, 0);
        count = sound_dma_transfer_wait(D_0023C224->unk1180);
        D_0023C224->unk24 = count;
        if ((s32)count == 0) {
            found = 1;
        }
        yn_netcnf_get_list(D_0023C224->unk1180);
        yn_netcnf_set_current(D_0023C224->unk1180, 2);
        if (sound_dma_transfer_wait(D_0023C224->unk1180) == 0) {
            found = 1;
        }
        yn_netcnf_get_list(D_0023C224->unk1180);
        yn_netcnf_set_current(D_0023C224->unk1180, 1);
        if (sound_dma_transfer_wait(D_0023C224->unk1180) == 0) {
            found = 1;
        }
        yn_netcnf_get_list(D_0023C224->unk1180);
        if (found == 0) {
            roomlist_populate_and_send(D_0023C224->unk1180);
            func_005C77C0(D_0023C224->unk1180, (u8 *)D_0023C224->entries);
            D_0023C224->unk2C = 0;
            return 1;
        }
        D_0023C224->unk2C = 0;
        return -1;
    }
    return 0;
}
#endif

s32 Yn_IsAddressSet(void *);
#define W D_0023C224
/* Draws the parts of the screen that the current screen number shows. */
void func_005CA990(void) {
    switch (W->unk4A) {
    case 1:
        func_005CD380(5, 0, 0);
        if (W->unk24 > 2) {
            func_005CD380(0x1F, 0, 0);
        }
        if (W->unk10 < 2) {
            func_005CD380(7, 0, (s16)(W->unk10 * 0x1A));
        } else {
            func_005CD380(7, 0, (s16)((W->unk13 - W->unk14) * 0x1A + 0x3F));
        }
        break;
    case 2:
        func_005CD380(0x21, 0, 0);
        func_005CD380(8, 0, (s16)(W->unk10 * 0x28));
        break;
    case 3:
        func_005CD380(0xA, 0, 0);
        func_005CD380(0xB, 0, 0);
        func_005CD380(9, 0, (s16)(W->unk11 * 0x38));
        break;
    case 4:
        func_005CD380(0xB, 0, 0);
        if (W->unk27 >= 4) {
            func_005CD380(0xE, 0, 0);
            func_005CD380(0xF, 0, 0);
        }
        func_005CD380(0x12, 0, (s16)((W->unk12 - W->unk1D) * 0x1C));
        break;
    case 17:
        func_005CD380(0xB, 0, 0);
        func_005CD380(0xD, 0, 0);
        func_005CD380(0xE, 0, 0);
        func_005CD380(0xF, 0, 0);
        {
            s32 d = W->unk4B8 - W->unk1C;

            if (d >= 0 && d < 3) {
                func_005CD380(0x10, 0, (s16)(d * 0x1C));
            }
        }
        func_005CD380(0x11, 0, (s16)((W->unk1A - W->unk1C) * 0x1C));
        break;
    case 5:
        func_005CD380(0xB, 0, 0);
        func_005CD380(0xD, 0, 0);
        func_005CD380(0x13, 0, (s16)(W->unk4B5 * 0x38));
        func_005CD380(0x14, 0, (s16)(W->unk13 * 0x38));
        break;
    case 6:
        func_005CD380(0xB, 0, 0);
        func_005CD380(0xC, 0, 0);
        if (W->unk4BC != 0 && W->unk6BC != 0) {
            func_005CD380(0xD, 0, 0);
        }
        func_005CD380(0x12, 0, (s16)(W->unk14 * 0x38));
        break;
    case 7:
        func_005CD380(0xB, 0, 0);
        func_005CD380(0xC, 0, 0);
        func_005CD380(0xD, 0, 0);
        func_005CD380(0x15, 0, (s16)(W->unk4B6 * 0x38));
        func_005CD380(0x16, 0, (s16)(W->unk15 * 0x38));
        break;
    case 8:
        func_005CD380(0xB, 0, 0);
        func_005CD380(0xC, 0, 0);
        if (Yn_IsAddressSet(&W->addrs[0]) != 0 && Yn_IsAddressSet(&W->addrs[4]) != 0 &&
            Yn_IsAddressSet(&W->addrs[8]) != 0) {
            func_005CD380(0xD, 0, 0);
        }
        if (W->numEditing == 0) {
            func_005CD380(0x12, 0, (s16)(W->unk16 * 0x1C));
        } else {
            func_005CD380(0x17, (s16)(W->numDigitPos * 0x37), (s16)(W->unk16 * 0x1C));
        }
        break;
    case 9:
        func_005CD380(0xB, 0, 0);
        func_005CD380(0xC, 0, 0);
        func_005CD380(0xD, 0, 0);
        func_005CD380(0x18, 0, (s16)(W->unk4B7 * 0x38));
        func_005CD380(0x19, 0, (s16)(W->unk17 * 0x38));
        break;
    case 10:
        func_005CD380(0xB, 0, 0);
        func_005CD380(0xC, 0, 0);
        if (Yn_IsAddressSet(&W->addrs[0xC]) != 0) {
            func_005CD380(0xD, 0, 0);
        }
        if (W->numEditing == 0) {
            func_005CD380(0x12, 0, (s16)(W->unk18 * 0x38));
        } else {
            func_005CD380(0x17, (s16)(W->numDigitPos * 0x37), (s16)(W->unk18 * 0x38));
        }
        break;
    case 11:
        func_005CD380(0xB, 0, 0);
        func_005CD380(0xC, 0, 0);
        if (W->unkAD0 != 0) {
            func_005CD380(0xD, 0, 0);
        }
        func_005CD380(0x12, 0, (s16)(0x1C));
        break;
    case 14:
        func_005CD380(0xB, 0, 0);
        func_005CD380(0xC, 0, 0);
        func_005CD380(0xD, 0, 0);
        func_005CD380(0x12, 0, (s16)(0x1C));
        break;
    case 12:
        func_005CD380(0xA, 0, 0);
        break;
    case 13:
        func_005CD380(0xB, 0, 0);
        if (W->unk24 > 3) {
            func_005CD380(0xE, 0, 0);
            func_005CD380(0xF, 0, 0);
        }
        func_005CD380(0x12, 0, (s16)((W->unk19 - W->unk1E) * 0x1C));
        break;
    case 15:
        func_005CD380(0xB, 0, 0);
        func_005CD380(0xD, 0, 0);
        func_005CD380(0x13, 0, (s16)((1 - W->unkED0) * 0x38));
        func_005CD380(0x14, 0, (s16)(W->unk15 * 0x38));
        break;
    case 16:
        func_005CD380(0xB, 0, 0);
        func_005CD380(0xC, 0, 0);
        if (W->unkED8 != 0 && W->unkED4 != 0) {
            func_005CD380(0xD, 0, 0);
        }
        switch (W->numEditing) {
        case 0:
        case 1:
            func_005CD380(0x12, 0, (s16)(W->unk16 * 0x18 - 0xA));
            break;
        case 2:
            func_005CD380(0x1C, (s16)(0x60), (s16)(W->unk16 * 0x18 - 0x18));
            func_005CD380(0x1D, (s16)(0x76 - W->numDigitPos * 0xB), (s16)(W->unk16 * 0x18 - 0x18));
            break;
        }
        break;
    default:
        return;
    }
    func_005CD380(4, 0, 0);
    func_005CD380(6, 0, 0);
}
