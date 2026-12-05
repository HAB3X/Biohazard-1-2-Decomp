/* Small functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: outbreak, online front end). */
#include "mh1/types.h"
#define NULL 0
typedef long long s64;
typedef unsigned long long u64;
extern s32 D_003065F4[];

extern s8 D_0062E64A[];
extern s8 D_0062E64B[];
int func_00540500();
void func_005407F0(u8 *o);
int func_00541270();
int func_005D0110();
int snap_submodule_init_0x337d40();
extern s32 D_0062DCD0[];
extern s32 D_0062EB70[];
extern s32 D_0062EB74[];
extern s8 D_0062EBA8[];
extern s32 D_0062EB9C[];

void *memset(void *, s32, u32);
void *memcpy(void *, const void *, u32);
extern u8 D_008B90A0[];
extern s8 D_0023C290;
extern s8 D_0023C0BC;
extern u8 D_008B5440[];
extern u8 D_0035E270[], tmp_friend_data[], Friend_data[];
extern s32 D_005D6080[];
void SoftKeyboard_exit(void);
s32 func_00540820();
s32 func_00541D90(u8 *, u8 *);
void flSndOutputMode(s32);
void func_001B5F40(s32, s32);
void func_0058D690(s16, s32, s32);
s8 func_0058D650(void);
s32 func_00552C40(void);
extern u8 *D_0062EAFC[];
extern s8 D_0062EBA8[], D_0062E66E[], D_0062E66D[];
extern u8 D_00639AF0[];
extern u8 D_005DB040[][24];
extern u8 D_0062DCE8[], D_006294A2[], D_0064AF90[];
extern u8 D_00301D60[];
extern u8 *D_0023C050;
void func_00544720(u8 *);
void func_00545080(u8 *, s32);
void func_00547650(u8 *);
void func_001D7D70(s32);
void func_005A50F0(void *);
void func_001AD420(s32);
void func_0055EC90(void *);
void func_0054F110(s32, s32, s32);
s32 func_00552A60(void);

char *strcpy(char *, const char *);
void FlushCache(s32);
extern s8 D_0062E230[], D_0062E23E[];
extern u8 D_0062E7F8[];
extern s8 D_0023C0C8;
extern s32 D_003065DC[], D_003065F4[];
extern s32 D_0062DCD8[], D_0062DCE0[];
extern u8 D_0062DCEA[];
void cnLBS_Get_ServerMessage(void *);
void func_00548020(void);
void func_00549860(void);
void func_0034AAE0(void);
void func_005749A0(s32);
void func_00560F90(s32);
void ui_sound_play_a(s32 id, s32 a1);
s32 ui_sound_is_idle(void);
s32 func_005489A0(void);
void func_0059A740(s32, s32);
void cnLBS_Init_LobbyBgProcess(void);
void cnLBS_Init_LobbyBgBurstProcess(void);
s32 rescache_lookup_current(s32);
void func_0019CD60(s32, s32 *);
void flSetRenderState(s32, s32);
typedef struct CNET_RES { s8 val; s8 id; u8 _pad02[6]; } CNET_RES;

#define F(T, p, o) (*(T *)((u8 *)(p) + (o)))
void flmatMakeScale(void *, f32, f32, f32);
void func_00192BE0(void *, void *);
f32 flvecCalcLength(f32 *);
typedef struct { f32 x, y, z; } VEC3;
s32 func_00544F70(u8 *);
void func_00546410(u8 *, u16, f32, f32);
void func_00546640(u8 *);
s32 func_00546680(u8 *, s32, f32, f32);

void func_00540080(void) {
    memset(D_008B90A0, 0, 0x9C);
    D_0023C290 = 0;
}

typedef struct {
    s8 unk0;
    u8 pad1[0x33];
    u8 *unk34;      /* 0x34 model; its +0x820 is the matrix block */
    u8 pad38[0x18];
    u8 unk50[0x64]; /* 0x50 */
    f32 unkB4[3];   /* 0xB4 scale */
} LbPlayerView;

void set_top_menu_state_4(void) {
    D_0062E64B[0] = 0;
    D_0062E64A[0] = 4;
}

void func_005404A0(void) {
    func_00540500();
}

void func_005407B0(u8 *o) {
    o[0] = 1;
    o[0xE] = 0;
    o[0xF] = 0;
    SoftKeyboard_exit();
}

void func_005407D0(u8 *o) {
    func_005407F0(o);
}

void func_005407E0(void) {
    func_00541270();
}

void func_005407F0(u8 *o) {
    switch (((s8 *)o)[0xE]) {
    case 0:
        func_00540820();
        break;
    }
}

void screen_obj_init_kind7(u8 *o) {
    o[0] = 7;
    o[1] = 0;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

void func_00540CB0(void) {
    func_005D0110();
}

void func_00540F30(CNET_RES res) {
    if (D_0062E230[0] != 6) {
        if (res.val == 0) {
            D_0062E23E[0] = 8;
        } else {
            D_0062E23E[0]++;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

s32 func_00541050(u8 *w) {
    ((s8 *)w)[0x963]++;
    w[0x456] = 0;
    D_0023C0BC = 0;
    w[0x449] = 1;
    return 0;
}

s32 func_00541080(u8 *w) {
    func_00548020();
    func_0034AAE0();
    func_00549860();
    ((s8 *)w)[0x963]++;
    return 0;
}

s32 func_005410D0(u8 *w) {
    ((s8 *)w)[0x963]++;
    D_0023C0C8 = 0;
    FlushCache(0);
    func_005749A0(D_003065DC[0] + 0x2FF000);
    func_00560F90(1);
    ui_sound_play_a(0, 0xA);
    return 0;
}

s32 func_00541130(u8 *w) {
    if (ui_sound_is_idle() == 0) {
        return 0;
    }
    ((s8 *)w)[0x963]++;
    return 0;
}

s32 func_005411F0(u8 *w) {
    ((s8 *)w)[0x963]++;
    return 0;
}

s32 func_00541210(u8 *w) {
    s32 r;

    w[0x963] = 0;
    w[0x456] = 1;
    w[0x449] = 0;
    r = func_005489A0();
    if (r != 0) {
        func_0059A740(D_003065F4[0] + 0x47640, r);
    } else {
        func_0059A740(0, 0);
    }
    return 1;
}

void func_00541340(u8 *o) {
    if (((s8 *)o)[0x439] == 0) {
        ((s8 *)o)[0xE]++;
        o[0xF] = 0;
        o[0x10] = 0;
    } else {
        o[0xE] = 7;
        o[0xF] = 0;
        o[0x10] = 0;
    }
}

s32 func_00541D60(u8 *w) {
    if (((s8 *)w)[0x8D0] != 0) {
        return -1;
    }
    return func_00541D90(w, w + 0x8D0);
}

void func_00542800(u8 *w) {
    w[0xB57C] = 0;
    w[0xB88E] = 0;
    w[0xB88F] = 0;
    w[0xB896] = 0;
    w[0xB892] = 0;
}

void func_00542840(u8 *w) {
    memset(w + 0x457, 0, 3);
    w[0x451] = 0;
    w[0x961] = 0;
    w[0x42B] = 0;
    cnLBS_Init_LobbyBgProcess();
    cnLBS_Init_LobbyBgBurstProcess();
}

void ui_draw_set_color(s16 i) {
    flSndOutputMode(D_005D6080[i]);
}

void ui_draw_set_size(s32 a) {
    func_001B5F40(a, a);
}

void ui_sound_play_a(s32 id, s32 a1) {
    func_0058D690(id, a1, 0);
}

void ui_sound_play_b(s32 id, s32 a1) {
    func_0058D690(id, a1, 1);
}

s32 ui_sound_is_idle(void) {
    return !func_0058D650();
}

void func_00542DD0(void) {
    snap_submodule_init_0x337d40();
}

void func_00542E30(void) {
    memcpy(D_0035E270, tmp_friend_data, 0x960);
}

void func_00542E50(void) {
    memcpy(Friend_data, tmp_friend_data, 0x960);
}

void func_00542E70(void) {
    memcpy(tmp_friend_data, Friend_data, 0x960);
}

void func_00542E90(void) {
    memset(D_008B5440, 0, 0x5A0);
}

s32 func_00542EB0(char (*tbl)[0x30], const char *name) {
    s32 i;

    for (i = 0; i < 0x1E; i++) {
        if (tbl[i][0] == 0) {
            strcpy(tbl[i], name);
            return 0;
        }
    }
    return 1;
}

void func_00542F10(u8 *o) {
    if ((*(s8 **)(o + 0x10))[6] == 0) {
        *(s16 *)(o + 0x22) = 0x1E;
    } else {
        *(s16 *)(o + 0x22) = 0x1F;
    }
}

void func_00543260(void) {
    s32 tex = rescache_lookup_current(0x4100);

    func_0019CD60(1, &tex);
    flSetRenderState(4, tex);
}

void func_005432A0(void) {

}

s8 func_005432C0(void) {
    return func_00552C40();
}

s32 input_pressed_L(void) {
    if ((D_0062DCE0[0] | D_0062DCD8[0]) & 0x20 || D_0062DCEA[0] == 0x28) {
        return 1;
    }
    return 0;
}

s32 input_pressed_R(void) {
    if (((D_0062DCE0[0] & 0xF000F) | D_0062DCD8[0]) & 0x10 || D_0062DCEA[0] == 0x29) {
        return 1;
    }
    return 0;
}

s32 func_00543F30(s32 arg0) {
    return (D_0062DCD0[0] & arg0) != 0;
}

void func_00544090(void) {
    s32 i;
    u8 *p = (u8 *)D_003065F4[0];

    for (i = 0; i < 8; i++) {
        memset(p, 0, 0x10E0);
        p[3] = i;
        p[0xB98] = i;
        p += 0x10E0;
    }
}

void func_00544510(LbPlayerView *o) {
    if (o->unk0 != 0) {
        flmatMakeScale(F(u8 *, o->unk34, 0x820) + 0x40, o->unkB4[0], o->unkB4[1], o->unkB4[2]);
        func_00192BE0(F(u8 *, o->unk34, 0x820), o->unk50);
    }
}

void func_005446F0(u8 *o) {
    switch (o[9]) {
    case 0:
        func_00544720(o);
        break;
    }
}

s32 func_00544E40(u8 *o, s32 held) {
    s32 b;

    if (held) {
        b = F(s32, o, 0xF78);
    } else {
        b = F(s32, o, 0xF80);
    }
    if (b & 1) {
        func_00545080(o, 1);
        return 1;
    }
    if (b & 2) {
        func_00545080(o, 2);
        return 1;
    }
    return 0;
}

s32 func_00544EA0(u8 *o) {
    if (*(s32 *)(o + 0xF80) & 0xC) {
        func_00545080(o, 3);
        return 1;
    }
    return 0;
}

s32 func_00544ED0(u8 *o) {
    if (F(s32, o, 0xF80) & 2 && F(s32, o, 0xF78) & 0x10) {
        func_00545080(o, 4);
        return 1;
    }
    return 0;
}

s32 func_00544F20(u8 *o) {
    if ((F(s32, o, 0xF78) & 0x20) && func_00544F70(o) != 0) {
        func_00545080(o, 6);
        return 1;
    }
    return 0;
}

/* the distance between a and b in the horizontal plane (y ignored) */
#ifdef NON_MATCHING /* keeps &v.y in a register for its two stores; the original addresses sp+0x14 twice */
/* the distance between a and b in the horizontal plane (y ignored) */
f32 func_00544FF0(f32 *a, f32 *b) {
    VEC3 v;

    v.x = b[0] - a[0];
    v.y = b[1] - a[1];
    v.z = b[2] - a[2];
    v.y = 0.0f;
    return flvecCalcLength(&v.x);
}
#endif

void func_00545040(u8 *o) {
    s32 b = F(s32, o, 0xF80);

    if (b & 8) {
        F(s16, o, 0x92) -= 0x222;
    } else if (b & 4) {
        F(s16, o, 0x92) += 0x222;
    }
}

void func_005451A0(u8 *o, s32 mot) {
    if (F(u16, o, 0x1F2) != mot) {
        o[0xB9B] = 0;
        o[0xB9D] = 0;
        func_00546410(o, mot, 0.0f, 15.0f);
        func_00546640(o);
    }
}

void func_005451F0(u8 *o, s32 mot, f32 a, f32 b) {
    if (F(u16, o, 0x1F2) != mot) {
        o[0xB9B] = 0;
        o[0xB9D] = 0;
        func_00546410(o, mot, a, b);
        func_00546640(o);
    }
}

void func_005455C0(u8 *o, f32 a) {
    if (func_00546680(o, 0, a, F(f32, o, 0xBA8)) != 0) {
        o[0xB9B] = 1;
    }
}

void func_005469F0(s32 a) {
    u8 *p = D_0062EAFC[0];
    if (p != NULL) {
        p[5] = 1;
        *(s32 *)(p + 0x10) = a;
    }
}

void run_menu_task_if_active(u8 *o) {
    if (((s8 *)o)[0x438]) {
        func_00547650(o);
    }
}

void clear_task_busy_flag(u8 *o) {
    o[0x42C] = 0;
}

void func_00548020(void) {
    D_0062EBA8[0] = 0;
    D_0062E66E[0] = 0;
    D_0062E66D[0] = -1;
    memset(D_00639AF0, 0, 0x1300);
}

void func_005480D0(void *p) {
    memset(p, 0, 0x4C);
}

void func_005489F0(u8 *o, s32 i) {
    *(s32 *)(o + 0x8C8) = 0;
    *(u8 **)(o + 0x8C8) = D_005DB040[i];
    func_001D7D70(i);
}

void func_00549800(void) {
    func_005A50F0(D_0062DCE8);
}

void func_00549860(void) {
    func_001AD420(0);
}

void func_0054DE80(void) {

}

void func_0054E8D0(void) {
    func_0055EC90(D_006294A2);
}

void timeout_counter_reset(void) {
    D_0062EB74[0] = 0;
    D_0062EB70[0] = 0xE10;
}

s32 widget_channel_matches(u8 *o) {
    s8 v = D_0062E66D[0];
    if (v == o[2]) {
        return 1;
    }
    return v == 0x4C;
}

void func_00552740(void) {
    D_0062EBA8[0] = 1;
}

void progress_gauge_dismiss(void) {
    D_0062EB9C[0] = 0x437F0000;
}

s32 func_00552A60(void) {
    return D_003065F4[0] + 0x15540;
}

s32 func_00552C40(void) {
    return ((s8 *)func_00552A60())[0xD83];
}

u8 func_00552C60(s32 i) {
    u8 *p = D_00301D60 + i * 12;
    return p[0x4154];
}

s8 func_00552E80(s8 i) {
    return ((s8 *)(D_00301D60 + i * 12))[0x4157];
}

void func_00553010(void) {
    func_001B5F40(0x14, 0x14);
}

s32 func_00553370(void) {
    return 0;
}

s32 func_00553380(void) {
    return 0;
}

void func_00553450(void) {
    D_0023C050 = D_0064AF90;
    D_0023C050[0x3B] = 0;
}
