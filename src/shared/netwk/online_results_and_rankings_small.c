/* NETWK.BIN: short functions of the online results and rankings screens. */
#include "common.h"
#include "mh1/types.h"
#include "mh1/sk_g.h"

extern s8 D_0062F1D7[];
extern s32 D_0023C1D0;
extern s32 D_0023C1CC;
typedef struct { s16 a, b, c; } InetRetry; /* retry count and two cleared values */
extern InetRetry D_0023C1F8;
int func_00599AE0();
extern s8 D_0023C1F0;
extern s16 D_0023C1EC;
extern s8 D_0023BD3C;
void func_005BDD00(void);
extern s32 D_0023C1E4;
extern s8 D_0062E6C8[];
extern s8 D_0062E6C9[];
extern s8 D_0062E6CA[];
extern s8 D_0062E6CB[];

void *memset(void *, s32, u32);
extern s32 D_003065F4[];
extern void *D_005DDD1C[];
extern s8 D_0062E673[];
extern u8 D_0023C200[8];
void draw_displaylist_loop(void *);
void spawn_menu_widgets_from_table(s32, s32, u8 *, s32);

#define F(T, p, o) (*(T *)((u8 *)(p) + (o)))
u32 strlen(const char *);
void func_005B8B60(s32, u8 *);
extern s32 D_0031E814[];
void CpInetTcpAbort(s32);
void CpInetTcpDelete(void *);
s32 InetDisconnectAll(void *, void *);
extern s8 D_0062E23E[], D_0062E23F[], D_0062E64A[], D_0062E240[], D_0062E241[];
extern u8 D_008B8F00[];
extern u8 D_008B90A0[];
extern s8 D_0023C1E0;

#define NULL 0
extern u8 D_006A7D60[], D_006A7D50[];
extern s8 D_0062E64A[];
u8 *func_00548050(void);
void func_005BDAC0(u8 *);
void func_005BFC60(s32, s32);

extern s8 D_0062E65A[];
extern u8 D_0062E246[];
void func_005AACC0(u8 *);
void func_005AB3B0(u8 *);
extern s8 D_0062E230[], D_0062E231[], D_0062E23E[], D_0062E23F[], D_0062E240[], D_0062E241[];

typedef struct CNET_RES { s8 val; s8 id; u8 _pad02[6]; } CNET_RES;
char *strcpy(char *, const char *);
typedef struct { u16 id; u8 val; u8 pad[9]; } IdEntry;
extern IdEntry D_00358F00[];
void timeout_counter_reset(void);
void func_0055FA80(s32, void (*)(void));
void func_005B4060(void);
extern s8 D_0062E230[], D_0062E65B[], D_0062E777[], D_0062EBAA[];
extern s16 D_006294A2[];
void func_0055EC90(void *);
void func_005407B0(void *);

void Lb_shop_tag_init(void) {
    memset((void *)(D_003065F4[0] + 0xD7640), 0, 0xF48);
}

void func_005A9050();
void func_005A9280();
/* Runs the step byte 0x10 of o selects. */
void connect_flow_router(u8 *o) {
    switch (*(s8 *)(o + 0x10)) {
    case 0:
    case 1:
    case 2:
        func_005A9050(o);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        func_005A9280(o);
        break;
    }
}

void reset_wait_overlay_state(u8 *o) {
    o[0x429] = 0;
    o[0x42A] = 0;
}

s32 check_confirm_input(void) {
    if (InetDisconnectAll(D_0062E65A, D_0062E246) == 1) {
        D_0062E65A[0] = 0;
        return 1;
    }
    return 0;
}

void func_005A9900(u8 *o) {
    o[1] = 3;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

s8 func_005A9920(void) {
    return D_0062F1D7[0];
}

void func_005AAAD0(s32 chan) {
    u8 *t = func_00548050();

    if (t != NULL) {
        t[0] = 1;
        t[1] = 0;
        t[3] = chan;
        *(void (**)(u8 *))(t + 0xC) = func_005AACC0;
    }
}

void func_005AAC00(void) {
    draw_displaylist_loop(D_005DDD1C[0]);
}

void func_005AB360(void) {
    u8 *t = func_00548050();

    if (t != NULL) {
        t[0] = 1;
        t[1] = 1;
        *(s16 *)(t + 0x22) = 0x39;
        *(s32 *)(t + 0x30) = 1;
        t[2] = 0;
        *(void (**)(u8 *))(t + 0xC) = func_005AB3B0;
    }
}

void func_005AB5C0(void) {
    if (((s8 *)D_008B90A0)[3] == 0) {
        D_0062E230[0] = 0xC;
    } else {
        D_0062E230[0] = 2;
    }
    D_0062E231[0] = 0;
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
}

void func_005A9930();
void func_005AB6A0();
void func_005B68B0();
void func_005B97E0();
/* Runs the step byte 0x1 of o selects. */
void func_005AB620(u8 *o) {
    switch (*(s8 *)(o + 0x1)) {
    case 0:
        func_005AB6A0(o);
        break;
    case 2:
        func_005B68B0(o);
        break;
    case 3:
        func_005A9930(o);
        break;
    case 1:
        func_005B97E0(o);
        break;
    }
}

/* the id table D_00358F00 ends with id 999; ids there are stored minus 1 */
s32 lookup_id_to_byte(s32 id) {
    s32 i = 0;

    for (;;) {
        if (D_00358F00[i].id == 999) {
            return 999;
        }
        if (id - 1 == D_00358F00[i].id) {
            return D_00358F00[i].val;
        }
        i++;
    }
}

s32 wrap_index_mod(u8 *o, s32 i) {
    if (i < 0) {
        i = *(s16 *)(o + 0xA) - 1;
    } else {
        i %= *(s16 *)(o + 0xA);
    }
    return i;
}

void func_005AEB80();
void func_005AEC50();
void func_005AEDA0();
/* Runs the step byte 0xf of o selects. */
void func_005AEB10(u8 *o) {
    switch (*(s8 *)(o + 0xf)) {
    case 0:
        func_005AEB80(o);
        break;
    case 1:
        func_005AEC50(o);
        break;
    case 2:
        func_005AEDA0(o);
        break;
    }
}

void func_005B00F0(u8 *o) {
    o[1] = 1;
    *(s32 *)(o + 0x30) = 0;
    *(s32 *)(o + 0x34) = -0x1A;
}

s32 lookup_id_to_index(s32 id) {
    s32 i = 0;

    for (;;) {
        if (D_00358F00[i].id == 999) {
            i = -1;
            break;
        }
        if (id - 1 == D_00358F00[i].id) {
            break;
        }
        i++;
    }
    return i;
}

void func_005B1AB0();
void func_005B1B30();
void func_005B1E90();
void func_005B1F70();
void func_005B1FD0();
void func_005B2040();
void func_005B2660();
void func_005B2730();
void screen_advance_step();
/* Runs the step byte 0xf of o selects. */
void lobby_substate_dispatch(u8 *o) {
    switch (*(s8 *)(o + 0xf)) {
    case 0:
        func_005B1AB0(o);
        break;
    case 1:
        func_005B1B30(o);
        break;
    case 2:
        screen_advance_step(o);
        break;
    case 3:
        func_005B1E90(o);
        break;
    case 4:
        func_005B1F70(o);
        break;
    case 5:
        func_005B1FD0(o);
        break;
    case 6:
        func_005B2040(o);
        break;
    case 7:
        func_005B2660(o);
        break;
    case 8:
        func_005B2730(o);
        break;
    }
}

void screen_advance_step(u8 *o) {
    ((s8 *)o)[0xF]++;
    o[0x10] = 0;
}

void func_005B1F70(u8 *o) {
    ((s8 *)o)[0xF]++;
    o[0x10] = 0;
    o[0x443] = 2;
    timeout_counter_reset();
    o[0x42B] = 0x16;
    func_0055FA80(1, func_005B4060);
}

void func_005B2AD0();
void func_005B2B70();
void func_005B2C10();
void func_005B31B0();
void func_005B3B30();
/* Runs the step byte 0xe of o selects. */
void func_005B2A30(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        func_005B2AD0(o);
        break;
    case 1:
        func_005B2B70(o);
        break;
    case 2:
        func_005B2C10(o);
        break;
    case 3:
        func_005B31B0(o);
        break;
    case 4:
        func_005B3B30(o);
        break;
    }
}

void func_005B4390(CNET_RES res) {
    if (D_0062E230[0] != 6) {
        if (res.val == 0) {
            func_0055EC90(D_006294A2);
        } else {
            D_006294A2[0] = 0;
        }
    }
}

void func_005B43E0(CNET_RES res) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == 0x21) {
        D_0062E65B[0] = 0;
        func_005407B0(D_0062E230);
    }
}

void func_005B5330(u8 *o) {
    if (D_0062E777[0] != 0) {
        if (((s8 *)o)[3] == 0) {
            *(s16 *)(o + 0x22) = 0x36;
        } else {
            *(s16 *)(o + 0x22) = 0x38;
        }
    } else {
        if (((s8 *)o)[3] == 0) {
            *(s16 *)(o + 0x22) = 0x35;
        } else {
            *(s16 *)(o + 0x22) = 0x37;
        }
    }
}

u8 *emit_display_list_line(u8 *o, s16 kind, char *s) {
    *(s16 *)o = kind;
    if ((char *)(o + 2) != s) {
        strcpy((char *)(o + 2), s);
    }
    D_0062EBAA[0]++;
    return o + 0x80;
}

void func_005B6880(u8 *o) {
    o[1] = 2;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

s8 func_005B68A0(void) {
    return D_0062F1D7[0];
}

void func_005B7720(s32 a0, u8 *o) {
    ((s8 *)o)[1]++;
    o[2] = 0;
    o[6] = 1;
    spawn_menu_widgets_from_table(0x12, 0, o + 6, 3);
}

void func_005B7F60(s32 a0, u8 *o) {
    o[0] = 6;
    o[1] = 0;
    o[2] = 0;
    D_0062E673[0] = 1;
}

void func_005B8340(s32 a0, u8 *o) {
    F(s32, o, 0x18)--;
    if (F(s32, o, 0x18) <= 0) {
        ((s8 *)o)[1]++;
        o[2] = 0;
        func_005B8B60(a0, o);
    }
}

s32 func_005B8930(u8 *o) {
    if (((s8 *)o)[0xF0A] != 0 && strlen((char *)o + 0xF0A) == 6) {
        return 1;
    }
    return 0;
}

void func_005B9490(void) {
    D_0023C1D0 = 0;
    D_0023C1CC = 0;
}

void txn_set_action_1(u8 *o) {
    o[1] = 1;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

void txn_set_action_7(u8 *o) {
    o[1] = 7;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

void txn_set_action_6(u8 *o) {
    o[1] = 6;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

void func_005BA920(u8 *o) {
    s8 k = o[4];

    switch (k) {
    case 0:
        o[4] = k + 1;
    case 1:
        o[1] = 1;
        break;
    case 2:
        break;
    }
}

void func_005BB800(void) {
    memset(D_0023C200, 0, 8);
}

void func_005BBB80(void) {
    memset(&D_0023C1F8, 0, 8);
}

void func_005BBC90(void) {
    D_0023C1F8.a++;
    D_0023C1F8.b = 0;
    D_0023C1F8.c = 0;
    CpInetTcpAbort(D_0031E814[0]);
    CpInetTcpDelete(D_0031E814);
}

void func_005BC0B0(void) {
    D_0023C1F8.a = (s16) (D_0023C1F8.a + 1);
}

void func_005BC0C0(void) {
    func_00599AE0();
}

s32 internet_connect_minimum_cleanup(void) {
    CpInetTcpAbort(D_0031E814[0]);
    CpInetTcpDelete(D_0031E814);
    return 2;
}

void func_005BC160(void) {
    D_0023C1F0 = 0;
    D_0023C1EC = 0;
}

s32 func_005BC170(void) {
    if (InetDisconnectAll(&D_0023C1F0, &D_0023C1EC) == 1) {
        D_0023C1F0 = 0;
        return 1;
    }
    return 0;
}

void func_005BC1B0(void) {
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E64A[0] = 8;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_005BC160();
}

void cnLbc_Init_NgServerId(void) {
    memset(D_008B8F00, 0, 0xC8);
    D_0023C1E0 = 0;
    D_008B90A0[6] = 0;
}

void func_005BC9E0(void) {
    memset(D_006A7D60, 0, 0xC);
    D_0062E64A[0] = 7;
}

void arm_screen_state1_mode7(void) {
    memset(D_006A7D60, 0, 0xC);
    D_006A7D60[0] = 1;
    D_0062E64A[0] = 7;
}

void func_005BCA60(void) {
    func_005BDD00();
    D_0023BD3C = 2;
}

void set_substate5_with_val(u8 *o, s32 v) {
    o[0] = 5;
    o[1] = 0;
    *(s32 *)(o + 8) = v;
}

void func_005BCE10(s8 *arg0) {
    *arg0 += 1;
    D_0023C1E4 = 0x4650;
}

void register_render_callback(void) {
    u8 *t = func_00548050();

    if (t != NULL) {
        t[0] = 1;
        t[1] = 0;
        *(void (**)(u8 *))(t + 0xC) = func_005BDAC0;
    }
}

void func_005BDD00(void) {
    D_0062E64A[0] = 6;
    memset(D_006A7D50, 0, 0xC);
}

void func_005BE050(s32 *arg0) {
    *arg0 = 0xD2F0;
}

s8 func_005BE100(void) {
    if (D_0062E6C8[0] != 0) {
        return D_0062E6C9[0];
    }
    return D_0062E6CA[0];
}

s8 func_005BE130(void) {
    return D_0062E6CB[0];
}

char *strncpy(char *, const char *, int);
int apiask_19_Henkan();
extern u8 *lpSKey;
#define SKS8(o) (*(s8 *)(lpSKey + SKO(o)))
int Han2zen();
#define SKB(o) (*(u8 *)(lpSKey + SKO(o)))
int func_005BE2A0(void);
void func_005BE190(void);
extern u8 D_005E9CB8[];
extern char D_005FAA90[];
#define SKS32(o) (*(s32 *)(lpSKey + SKO(o)))

// src: MH1 0x0020C840 (the code of cmd_henkan; calls func_005BE190, func_005BE2A0)
void func_005BE3D0(void) {
    u8 *p = lpSKey + SKO(0x158);
    s8 c;

    if (SKS8(0x36) != 0) {
        strcpy((char *)p, D_005FAA90);
        SKS8(0x458) = 0;
        SKS8(0x558) = 0;
        SKS32(0x150) = func_005BE2A0();
    } else {
        if (SKB(0x2F) == 0 && SKB(0x158) == 0) {
            return;
        }
        while ((s8)p[0] != 0) {
            c = p[2];
            if ((s8)p[0] == 0x4E || (s8)p[0] == 0x6E) {
                if (c != 0x59 && c != 0x79) {
                    strncpy((char *)p, *(char **)(D_005E9CB8 + (s8)p[1] * 4 - 4), 2);
                }
            }
            p += 2;
        }
        Han2zen(lpSKey + SKO(0x158), lpSKey + SKO(0x258));
        SKS32(0x150) = apiask_19_Henkan(lpSKey + SKO(0x258), lpSKey + SKO(0x458), lpSKey + SKO(0x558));
    }
    func_005BE190();
    SKS8(0x358) = 0;
    SKB(0x2F) = 1;
    SKS8(0x26) = 1;
}

int apiask_21_NextKouho();
int apiask_38_FirstHenkanToHira();
void func_005BEA10(void);

// src: MH1 0x0020C980 (the code of cmd_muhenkan; calls func_005BE190, func_005BE2A0, func_005BEA10)
void func_005BE500(void) {
#ifdef VERSION_MH2
    if (SKS8(0x36) == 0 && lpSKey[0x150] == 0) {
#else
    if (SKS8(0x36) == 0) {
#endif
        if (SKS32(0x150) > 1) {
            apiask_38_FirstHenkanToHira(lpSKey + SKO(0x458), lpSKey + SKO(0x558));
            func_005BE190();
            SKS32(0x150) = func_005BE2A0();
            func_005BEA10();
            return;
        }
        if (SKS32(0x14C) == 1) {
            SKS32(0x14C) = apiask_21_NextKouho(lpSKey + SKO(0x458), lpSKey + SKO(0x558));
            SKS32(0x150) = func_005BE2A0();
            func_005BEA10();
        }
    }
}

#define SKU16(o) (*(u16 *)(lpSKey + SKO(o)))
int kbd_insert();
#define SKS16(o) (*(s16 *)(lpSKey + SKO(o)))

// src: MH1 0x0020CAA0 (the code of kbd_yn_kigou_kakutei)
void func_005BE610(void) {
    int r;

    if (SKS8(0x458) != 0 && SKB(0x2F) != 0) {
        r = kbd_insert(lpSKey + SKO(0x44), lpSKey + SKO(0x458), SKU16(0x2A), SKU16(0x3A));
        SKU16(0x2A) = SKU16(0x2A) + r;
        memset(lpSKey + SKO(0x158), 0, 0x100);
        SKB(0x2F) = 0;
        SKS8(0x26) = 0;
        SKS16(0x2C) = 0;
    }
}

s32 func_005BF9A0(s32 a0, u8 *o) {
    ((s8 *)o)[0]++;
    o[1] = 0;
    o[6] = 0;
    func_005BFC60(a0, ((s8 *)o)[4] + 1);
    return 1;
}

void func_005C10D0(u8 *o) {
    o[0] = 0xA;
    o[1] = 0;
    o[0x11] = 0;
    o[0x10] = 0;
    o[0xF] = 0;
    o[0xE] = 0;
}
