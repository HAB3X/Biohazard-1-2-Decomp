/* NETWK.BIN: short functions of the online results and rankings screens. */
#include "common.h"
#include "mh1/types.h"
#include "mh1/sk_g.h"
#include "netwk_front.h"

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
/* The lobby entry selection (D_0062EB00). */
typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 unk3;
    u8 unk4[2];
    s8 unk6;
    u8 unk7[0x18 - 7];
    s32 unk18;
} NetLobbySel;
extern NetLobbySel D_0062EB00[];

typedef struct { s8 used; u8 pad1[0x2F]; } ObSlot30;
typedef struct { u8 unk0[0x18]; s32 unk18; u8 unk1C[0x14]; } ObUser30b;
extern ObUser30b D_006A7330[];
extern s8 D_0062E230[], D_0062E65B[], D_0062E777[], D_0062EBAA[];
extern s16 D_006294A2[];
void func_0055EC90(void *);
void func_005407B0(void *);

typedef struct { u32 unk0; u32 unk4; u32 unk8; u8 unkC[0xC]; u8 unk18; u8 unk19; u8 unk1A; } NetPadState;
extern NetPadState D_0062DCD0;
extern u8 D_0023C1C0;

s32 func_005A80E0(void) {
    NetPadState *pad = &D_0062DCD0;

    if (D_0062DCD0.unk8 & 0x20002) {
        D_0023C1C0 = 0x14;
        return 1;
    }
    if (pad->unk1A == 0x51) {
        D_0023C1C0 = 0x14;
        return 1;
    }
    if (pad->unk1A == 0x4E) {
        D_0023C1C0 = 0x14;
        return 5;
    }
    if (D_0023C1C0 != 0) {
        D_0023C1C0--;
        return 0;
    }
    if (pad->unk0 & 0x20002) {
        D_0023C1C0 = 4;
        return 1;
    }
    if (pad->unk18 == 0x51) {
        D_0023C1C0 = 4;
        return 1;
    }
    if (pad->unk18 == 0x4E) {
        D_0023C1C0 = 4;
        return 5;
    }
    return 0;
}

void Lb_shop_tag_init(void) {
    memset((void *)(D_003065F4[0] + 0xD7640), 0, 0xF48);
}

void func_005A9050();
void func_005A9280();
void func_005A8B20(void);

void func_005A8AA0(u8 kind) {
    s32 i;
    s32 n;

    for (i = 0, n = kind ? 5 : 0xA; i < n; i++) {
        u8 *t = func_00548050();

        if (t == 0) {
            break;
        }
        t[0] = 1;
        t[1] = 0;
        t[2] = kind;
        t[3] = i;
        *(void (**)(void))(t + 0xC) = func_005A8B20;
    }
}

void func_00550EC0();
extern u8 D_0062E7F8[];
void func_005510F0(u8, s32);

void play_transition_sfx(s8 kind) {
    switch (kind) {
    case 0:
    case 2:
        break;
    case 1:
        func_00550EC0(-0x64);
        break;
    case 3:
        func_00550EC0(0x2A);
        break;
    case 4:
    case 6:
        func_00550EC0(0x11);
        break;
    case 5:
    case 7:
        func_005510F0(0, (s32)D_0062E7F8);
        break;
    }
}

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

extern s8 D_0062E230[], D_0062E23E[], D_0062E23F[], D_0062E240[], D_0062E241[];
extern u8 D_0062DCBC[], D_0062DCC0[], D_0062BED0[];
void func_00542840(u8 *);
void *memset(void *, int, unsigned int);

void func_005AB530(void) {
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E230[0] = 2;
    D_0062E23E[0] = 7;
    D_0062E241[0] = 0;
    func_00542840((u8 *)D_0062E230);
    D_0062DCBC[0] = 0;
    D_0062DCC0[0] = 0;
    memset(D_0062BED0, 0, 0x1B30);
    memset(D_0062EB00, 0, 0x20);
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
void timeout_counter_tick(NetFrontWork *);

void func_005B1FD0(NetFrontWork *w) {
    switch (w->unk10) {
    case 0:
        timeout_counter_tick(w);
        break;
    case 1:
        w->unkF++;
        w->unk10 = 0;
        w->unk97E = 0;
        w->unk97D = 0;
        w->unk97B = 0;
        w->unk97A = 0;
        break;
    }
}

extern u16 D_0062E682[], D_0062E684[], D_0062E66A[];
extern s8 D_0062E680[];
void Lb_mix_init_member(void);

void func_005B2920(void) {
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E230[0] = 0xE;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    Lb_mix_init_member();
    func_00542840((u8 *)D_0062E230);
    D_0062E684[0] = 0;
    D_0062E680[0] = 1;
    D_0062E682[0] = 0;
    D_0062E66A[0] = 0;
}

s32 func_00542890(u8 *);
void func_005B2A30(u8 *);
void func_005B97E0(u8 *);
void func_005B68B0(u8 *);
void func_005B2D90(u8 *);

void func_005B29A0(u8 *w) {
    if (func_00542890(w) == 0) {
        switch (*(s8 *)(w + 1)) {
        case 0:
            func_005B2A30(w);
            break;
        case 1:
            func_005B97E0(w);
            break;
        case 2:
            func_005B68B0(w);
            break;
        }
        if (*(s16 *)(w + 0x43A) != 0) {
            func_005B2D90(w);
        }
    }
}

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

extern s8 D_006A72B0[];

s8 *copy_name_padded17(s8 *name) {
    s32 len;
    s32 i;

    memset(D_006A72B0, 0, 0x40);
    memset(D_006A72B0, 0x20, 0x24);
    len = strlen((char *)name);
    for (i = 0; i < len; i++) {
        D_006A72B0[i] = name[i];
    }
    return D_006A72B0;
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

s8 func_005B68A0() {
    return D_0062F1D7[0];
}

void func_005B7530(void);
void func_005B7590(void);

void func_00542E70(void);
void func_00548020(void);
void func_005B8CE0(u8 *, s32);

s32 func_005B6A80(u8 *w, s8 *step) {
    step[0]++;
    memset(w + 0xFA8, 0, 0x20A);
    func_00542E70();
    func_00548020();
    func_005B8CE0(w, 0);
    spawn_menu_widgets_from_table(0x10, 0, (u8 *)step + 6, 4);
    return -1;
}

void func_005B6D20(u8 *, s8 *);
void func_005B6DB0(u8 *, s8 *);
void func_005B6EB0(u8 *, s8 *);
void func_005B6FD0(u8 *, s8 *);

s32 func_005B6C90(u8 *w, s8 *step) {
    switch (step[1]) {
    case 0:
        func_005B6D20(w, step);
        break;
    case 1:
        func_005B6DB0(w, step);
        break;
    case 2:
        func_005B6EB0(w, step);
        break;
    case 3:
        func_005B6FD0(w, step);
        break;
    }
    return -1;
}

extern u8 tmp_friend_data[];
s32 func_005BA1F0(ObSlot30 *, u8);

void func_005B6D20(u8 *w, s8 *step) {
    step[1]++;
    step[2] = 0;
    step[5] = func_005BA1F0((ObSlot30 *)tmp_friend_data, 0x32);
    step[6] = 0;
    step[7] = 0;
    step[8] = 0;
    func_00548020();
    func_005B8CE0(w, 1);
    if (step[5] != 0) {
        spawn_menu_widgets_from_table(0x11, 0, (u8 *)step + 8, step[5]);
    }
}

s32 func_005B74E0(void *w, s8 *p) {
    switch (p[1]) {
    case 0:
        func_005B7530();
        break;
    case 1:
        func_005B7590();
        break;
    }
    return -1;
}

void func_005B7720(s32 a0, u8 *o) {
    ((s8 *)o)[1]++;
    o[2] = 0;
    o[6] = 1;
    spawn_menu_widgets_from_table(0x12, 0, o + 6, 3);
}

void func_005B7E40(u8 *, s8 *);
void func_005B7F60(s32, u8 *);
void func_005B7EC0(u8 *, s8 *);
void func_005B7F80(u8 *, s8 *);

void func_005B7D30(u8 *w, s8 *step) {
    switch (step[2]) {
    case 0:
        step[2]++;
        D_0062E673[0] = 1;
        break;
    case 1:
        w[0x456] = 1;
        step[0] = 1;
        step[1] = 0;
        step[2] = 0;
        step[6] = 2;
        spawn_menu_widgets_from_table(0x10, 0, (u8 *)step + 6, 4);
        break;
    }
}

s32 func_005B7DB0(u8 *w, s8 *step) {
    switch (step[1]) {
    case 0:
        func_005B7E40(w, step);
        break;
    case 1:
        func_005B7EC0(w, step);
        break;
    case 2:
        func_005B7F60((s32)w, (u8 *)step);
        break;
    case 3:
        func_005B7F80(w, step);
        break;
    }
    return -1;
}

void func_00550EC0(s32);
typedef struct { s8 unk0; s8 unk1; s8 unk2; u8 unk3[0x15]; s32 unk18; } NetStep;
void func_005B8A50(NetFrontWork *);

void func_005B7E40(u8 *w, s8 *step) {
    NetStep *p = (NetStep *)step;

    switch (p->unk2) {
    case 0:
        p->unk2++;
        p->unk18 = 0x2E;
        func_00550EC0(0x64);
        break;
    case 1:
        p->unk18--;
        if (p->unk18 <= 0) {
            p->unk1++;
            p->unk2 = 0;
            func_005B8A50((NetFrontWork *)w);
        }
        break;
    }
}

void func_005B7F60(s32 a0, u8 *o) {
    o[0] = 6;
    o[1] = 0;
    o[2] = 0;
    D_0062E673[0] = 1;
}

typedef struct { u8 unk0; s8 unk1; u8 unk2; u8 pad3[0x15]; s32 unk18; } ObStepTimer;

extern u8 ClassInfo_by39[];
extern u8 D_0062DCBC[], D_0062DCC0[];

s32 func_005B80E0(NetFrontWork *w) {
    s32 r = 0;
    u16 level = w->unkFA8;
    s32 sub;

    if (ClassInfo_by39[0] == level && level == 2 && w->unkFAF == 3) {
        sub = w->unkFAA;
        if (sub != 0 && ((u16)sub != D_0062DCBC[0] || w->unkFAC != D_0062DCC0[0])) {
            r = 1;
        }
    }
    return r;
}

void func_005B82F0(void *w, ObStepTimer *p) {
    p->unk18--;
    if (p->unk18 <= 0) {
        p->unk1++;
        p->unk2 = 0;
        p->unk18 = 0x2E;
        func_00550EC0(0x34);
    }
}

void func_005B8340(s32 a0, u8 *o) {
    F(s32, o, 0x18)--;
    if (F(s32, o, 0x18) <= 0) {
        ((s8 *)o)[1]++;
        o[2] = 0;
        func_005B8B60(a0, o);
    }
}

extern u8 D_0062DCBC[];
extern s8 D_0062E230[];
extern s8 D_0062E65B[];
extern s8 D_0062EB02[];
extern u8 D_0062F1D6[];
extern u16 D_0062F1D8[];
extern u16 D_0062F1DA[];
void enter_screen_mode(s32);

void func_00551170(s32);
void cnLBS_Get_ServerMessage(void *);

void func_005B87F0(NetResult res) {
    if (D_0062E230[0] != 6 && (u8)(u8)D_0062E65B[0] == 8) {
        NetLobbySel *s = D_0062EB00;

        if (res.val != 2) {
            if (res.val == 0) {
                D_0062E65B[0] = 0;
                s->unk2++;
                s->unk3 = 0;
            } else {
                D_0062E65B[0] = 0;
                s->unk1 = 5;
                s->unk2 = 0;
                s->unk18 = 6;
                func_00551170(0x4C);
                cnLBS_Get_ServerMessage(D_0062E7F8);
            }
        }
    }
}

void func_005B8890(NetResult res) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == 0x13) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062F1D6[0] = 0;
            D_0062EB02[0]++;
            ClassInfo_by39[0] = D_0062F1D8[0];
            D_0062DCBC[0] = D_0062F1DA[0];
        } else {
            enter_screen_mode(4);
        }
    }
}

s32 func_005B8930(u8 *o) {
    if (((s8 *)o)[0xF0A] != 0 && strlen((char *)o + 0xF0A) == 6) {
        return 1;
    }
    return 0;
}

void func_005B8BC0(NetResult);
void LobbyReq_EnterLevels(u16, u16, u16, void (*)(NetResult));

void func_005B89C0(NetResult);
void func_0055F540(char *, char *, void (*)(NetResult));

void func_005B8970(NetFrontWork *w) {
    w->unkE = 2;
    w->unkF = 0;
    w->unkFA7 = 0;
    timeout_counter_reset();
    w->unk42B = 0x1C;
    func_0055F540(w->unkF0A, w->unkF26, func_005B89C0);
}

void func_005B8AA0(NetResult);
void LobbyReq_DlFileInfo(char *, void (*)(NetResult));

extern s8 D_0062E23E[];
extern s8 D_0062E23F[];

void func_005B89C0(NetResult res) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == 0x1C) {
        D_0062E65B[0] = 0;
        D_0062E23E[0] = 1;
        D_0062E23F[0] = 0;
        if (res.val == 0) {
            D_0062F1D7[0] = 2;
        } else {
            D_0062F1D7[0] = 1;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

void func_005B8A50(NetFrontWork *w) {
    w->unkE = 2;
    w->unkF = 0;
    w->unkFA7 = 0;
    timeout_counter_reset();
    w->unk42B = 0x1D;
    LobbyReq_DlFileInfo(w->unkF0A, func_005B8AA0);
}

extern u16 D_0062F1DC[];
extern u8 D_0062F1DF[];
extern u8 D_0062F1E0[];
void cnLBS_Get_SerchUserPlace(u16 *, u16 *, u16 *, u8 *);
void cnLBS_Get_SerchUserPlaceMessage(u8 *);

void func_005B8AA0(NetResult res) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == 0x1D) {
        D_0062E65B[0] = 0;
        D_0062E23E[0] = 1;
        D_0062E23F[0] = 0;
        if (res.val == 0) {
            D_0062F1D7[0] = 2;
            cnLBS_Get_SerchUserPlace(D_0062F1D8, D_0062F1DA, D_0062F1DC, D_0062F1DF);
            cnLBS_Get_SerchUserPlaceMessage(D_0062F1E0);
        } else {
            D_0062F1D7[0] = 1;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

void func_005B8B60(s32 obj, u8 *o) {
    NetFrontWork *w = (NetFrontWork *)obj;

    w->unkE = 2;
    w->unkF = 0;
    w->unkFA7 = 0;
    w->unk979 = -1;
    timeout_counter_reset();
    w->unk42B = 0x1E;
    LobbyReq_EnterLevels(w->unkFA8, w->unkFAA, w->unkFAC, func_005B8BC0);
}

void func_005AC0C0(void);
void func_005B2890(void);

extern u8 D_0062DCC0[];

void func_005B8BC0(NetResult res) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == 0x1E) {
        D_0062E65B[0] = 0;
        D_0062E23E[0] = 1;
        D_0062E23F[0] = 0;
        if (res.val == 0) {
            D_0062F1D7[0] = 2;
            ClassInfo_by39[0] = D_0062F1D8[0];
            D_0062DCBC[0] = D_0062F1DA[0];
            D_0062DCC0[0] = D_0062F1DC[0];
        } else {
            D_0062F1D7[0] = 1;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

void func_005B8C80(NetFrontWork *w) {
    ClassInfo_by39[0] = w->unkFA8;
    D_0062DCBC[0] = w->unkFAA;
    D_0062DCC0[0] = w->unkFAC;
    if (w->unkFAC == 0) {
        func_005AC0C0();
    } else {
        func_005B2890();
    }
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

void func_005B9750(s8 *w) {
    if (w[0] == 0xE) {
        w[0xE] = 3;
        w[0xF] = 0;
        w[0x10] = 0;
        w[0x11] = 0;
        w[0x8D6] = 0;
        w[0x8D7] = w[0x448];
        w[0x8D8] = 0;
    } else if (w[0] == 4) {
        w[0xE] = 0;
        w[0xF] = 6;
        w[0x10] = 0;
        w[0x11] = 0;
    } else {
        if (w[0xFA6] != 0) {
            w[0xE] = 4;
        } else {
            w[0xE] = 0;
        }
        w[0xF] = 0;
        w[0x10] = 0;
        w[0x11] = 0;
    }
    w[1] = 0;
}

extern char D_0062FC0C[];
s32 strncmp(const char *, const char *, u32);
s32 strcmp(const char *, const char *);

s32 func_005BA160(char *name) {
    s32 i;

    for (i = 0; i < 0x32; i++) {
        if (strncmp((char *)&D_006A7330[i], name, 8) == 0) {
            return 0;
        }
        if (strcmp(D_0062FC0C, name) == 0) {
            return 0;
        }
    }
    return 1;
}

s32 func_005BA1F0(ObSlot30 *p, u8 n) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < n; i++) {
        if (p[i].used == 0) {
            break;
        }
        count++;
    }
    return count;
}

typedef struct { s8 name[0x30]; } NetListName;

s32 func_005BA240(NetListName *list, u8 count, char *name) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (list[i].name[0] != 0 && strncmp((char *)list[i].name, name, 8) == 0) {
            return i;
        }
    }
    return -1;
}

s32 func_005BA2D0(ObSlot30 *p, u8 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        if (p[i].used == 0) {
            return i;
        }
    }
    return -1;
}

s32 func_005BA320(void) {
    s32 i;
    s32 found;

    for (found = 0, i = 0; i < 0x32; i++) {
        if (D_006A7330[i].unk18 == 1) {
            return 1;
        }
        if (D_006A7330[i].unk18 == 3) {
            found = 1;
        }
    }
    return found ? 2 : 0;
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

u8 *alloc_draw_node(s32 id) {
    u8 *n = func_00548050();

    if (n == NULL) {
        return NULL;
    }
    n[0] = 1;
    n[1] = 1;
    *(s16 *)(n + 0x22) = id;
    *(s32 *)(n + 0x30) = 1;
    n[2] = 0;
    return n;
}

void func_005BB800(void) {
    memset(D_0023C200, 0, 8);
}

s32 func_005BB870(s32);

s32 lobby_resolve_step_wrapper(void) {
    switch (func_005BB870(1)) {
    case -1:
        return -1;
    case -2:
        return 0;
    case 0:
        return 1;
    default:
        return -1;
    }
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

extern s8 D_0062EB90[];
extern s8 D_0023C0B4;
extern u8 D_0062E752[];
void LobbyToMcsInit(s8, s8, u8 *);
void LobbyToMcsInitSocket(s32);

void func_005BBE70(void) {
    D_0023C1F8.a++;
    LobbyToMcsInit(D_0062EB90[0], D_0023C0B4, D_0062E752);
    LobbyToMcsInitSocket(D_0031E814[0]);
    D_0023C1F8.b = 0x708;
}

void func_005BC0B0(void) {
    D_0023C1F8.a = (s16) (D_0023C1F8.a + 1);
}

void func_005BC0C0(void) {
    func_00599AE0();
}

extern s32 D_008B910C[];
extern u8 D_0023C290;
void func_001AE5C0(void);
void func_00548AE0(void);
void func_001AEC40(void (*)(void));
void func_00548140(void);
void func_00553450(void);
void func_00540240(void);
void func_005BC9E0(void);

void func_005BC0D0(void) {
    D_008B910C[0] = 3;
    D_0023C290 = 1;
    func_001AE5C0();
    func_00548AE0();
    func_00548020();
    func_001AEC40(func_00548140);
    func_00553450();
    func_00540240();
    func_005BC9E0();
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

typedef struct { u8 unk0; u8 unk1; u8 unk2[2]; s8 unk4; u8 unk5[0x1D]; s16 unk22; } ObMark;
extern s8 D_006A7CD0[][2];

s32 ui_sound_is_idle(void);
void func_0034AAE0(void);
void func_00549860(void);
void func_00542DD0(void);
void func_005BCA60(void);

void func_005BCF80(s8 *w) {
    switch (w[1]) {
    case 0:
        if (ui_sound_is_idle() != 0) {
            w[1]++;
            func_0034AAE0();
            func_00549860();
        }
        break;
    case 1:
        func_00542DD0();
        func_00548020();
        func_005BCA60();
        break;
    }
}

typedef struct { s16 id; u8 unk2[6]; void (*fn)(void); } NetNodeDef;
extern NetNodeDef D_005E9C90[];
void spawn_room_header_widget(s32);
void func_00552740(void);

void build_menu_node_list(void) {
    NetNodeDef *d;

    for (d = D_005E9C90; d->id >= 0; d++) {
        u8 *t = func_00548050();

        if (t == 0) {
            return;
        }
        t[0] = 1;
        t[1] = 1;
        *(s16 *)(t + 0x22) = d->id;
        *(void (**)(void))(t + 0xC) = d->fn;
    }
    spawn_room_header_widget(0x1F);
    func_00552740();
}

void func_005BDA10(ObMark *m) {
    NetLobbySel *sel = D_0062EB00;

    switch (m->unk4) {
    case 0:
        m->unk4++;
        m->unk1 = 1;
    case 1:
        if (D_006A7CD0[sel->unk6][0] == 0) {
            m->unk22 = 0x1F;
        } else {
            m->unk22 = 0x1E;
        }
        break;
    }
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

extern u8 *D_0023C050;
extern u8 kouhogun[];
void Kbd_OpenConv(void);

void func_005BE140(void) {
    memset(D_0023C050 + 0x148, 0, 0x514);
    memset(kouhogun, 0, 0x300);
    Kbd_OpenConv();
}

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

s32 sk_yn_check(void);
void func_005544F0(void);
void func_001B6F00(s32);
void func_005BE3D0(void);
s32 func_005BE2A0(void);

void func_005BE590(void) {
    if (sk_yn_check() == 1 && *(s8 *)(D_0023C050 + 0x3A) == 0) {
        func_005544F0();
        func_001B6F00(1);
    } else {
        func_005BE3D0();
        *(s32 *)(D_0023C050 + 0x154) = func_005BE2A0();
        func_005BEA10();
        func_001B6F00(0);
    }
}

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

typedef struct { u8 unk0[0x26]; s16 unk26; s16 unk28; } ObWidgetPos;
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void func_00542BF0(s32, s32, s8, void *);
extern u8 D_005FAB20[];

void func_005C0490(void *a, ObWidgetPos *p) {
    ui_draw_set_color(0);
    ui_draw_set_size(0x18);
    func_00542BF0(p->unk26, (s16)(p->unk28 - 0x18), 0, D_005FAB20);
}

extern u8 D_005FAB50[], D_005FAB60[];

void func_005C0E70(void *a, ObWidgetPos *p) {
    ui_draw_set_color(0);
    ui_draw_set_size(0x18);
    func_00542BF0(p->unk26, (s16)(p->unk28 - 0x18), 0, D_005FAB20);
}

void func_005C1060(u8 *w) {
    w[1] = 0;
    ui_draw_set_size(0x18);
    ui_draw_set_color(0);
    func_00542BF0(0xFA, 0x54, 0, D_005FAB50);
    ui_draw_set_size(0x18);
    ui_draw_set_color(0);
    func_00542BF0(0x10E, 0xF4, 0, D_005FAB60);
}

void func_005C10D0(u8 *o) {
    o[0] = 0xA;
    o[1] = 0;
    o[0x11] = 0;
    o[0x10] = 0;
    o[0xF] = 0;
    o[0xE] = 0;
}
