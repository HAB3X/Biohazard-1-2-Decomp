/* NETWK.BIN: short functions of the online results and rankings screens. */
#include "common.h"
#include "mh1/types.h"
#include "mh1/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#define lpSKey D_0023C050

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
u8 *func_00548050();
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
typedef struct { s8 name[0x30]; } NetListName;
typedef struct { u8 unk0[0x18]; s32 unk18; u8 unk1C[0x14]; } ObUser30b;
extern ObUser30b D_006A7330[];
extern s8 D_0062E230[], D_0062E65B[], D_0062E777[], D_0062EBAA[];
extern s16 D_006294A2[];
void func_0055EC90(void *);
void func_005407B0(void *);

typedef struct { u32 unk0; u32 unk4; u32 unk8; u32 unkC; u32 unk10; u32 unk14; u8 unk18; u8 unk19; u8 unk1A; } NetPadState;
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
    memset((void *)(D_003065F4[0] + BY_GAME(0xD7640, 0xC2100)), 0, 0xF48);
}

void func_005A9050();
void func_005A9280();
void func_005A8B20(s8 *);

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
        *(void (**)(void))(t + 0xC) = (void (*)(void))func_005A8B20;
    }
}

void func_00550EC0();
extern u8 D_0062E7F8[];
void func_005510F0();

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

typedef struct { s16 unk0; s16 unk2; u8 unk4; s8 unk5; u8 unk6[2]; s32 unk8; } NetRowDef;
typedef struct { s16 a, b; } NetRowSize;
extern NetRowDef *D_0023B7D0[2];
extern NetRowSize D_005E9710[];
void func_00548020(void);
void spawn_room_header_widget();
void func_00552740(void);

void func_005AAA10(s8 kind) {
    NetRowDef *d;
    NetWidget *o;

    func_00548020();
    for (d = D_0023B7D0[kind]; d->unk0 >= 0; d++) {
        o = (NetWidget *)func_00548050();
        if (o == 0) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = d->unk0;
        o->unkC = (void *)d->unk8;
        o->unk3 = d->unk5;
        o->unk26 = D_005E9710[d->unk2].a;
        o->unk28 = D_005E9710[d->unk2].b;
    }
    spawn_room_header_widget(0xD);
    func_00552740();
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

extern u8 D_0062EBB0[], D_0062EBB4[];
void func_005480D0();

void func_005AAC10(s8 *w) {
    switch (w[4]) {
    case 0:
        w[4]++;
    case 1:
        if (D_0062EBB0[0] > w[3]) {
            w[1] = 1;
            if (D_0062EBB4[w[3] * 0x9D] == 0) {
                *(s16 *)(w + 0x22) = BY_GAME(0x7A, 0x82);
            } else {
                *(s16 *)(w + 0x22) = BY_GAME(0x7B, 0x83);
            }
        } else {
            w[1] = 0;
        }
        break;
    case 2:
        func_005480D0(w);
        break;
    }
}

typedef struct { char name[8]; char comment[0x10]; s32 unk18; u8 unk1C[0x14]; } NetFriendRow;
s32 func_005BA240(NetListName *, u8, char *);
s32 func_005BA2D0(ObSlot30 *, u8);
char *strncpy(char *, const char *, int);

/* Puts name and comment in a list of 50 rows: 0 if the name was there, 1 if a free row was taken, -1 if none. */
s32 func_005AB210(NetFriendRow *list, char *name, char *comment) {
    s32 i;
    s32 isNew;

    if ((i = func_005BA240((NetListName *)list, 0x32, name)) != -1) {
        isNew = 0;
    } else if ((i = func_005BA2D0((ObSlot30 *)list, 0x32)) != -1) {
        isNew = 1;
        strcpy(list[i].name, name);
        list[i].unk18 = 0;
    } else {
        return -1;
    }
    strncpy(list[i].comment, comment, 0x10);
    return isNew;
}

/* Bumps unk18 of the friend row named name (of 50), unless it is -1; 1 if there is such a row, else -1. */
s32 func_005AB2F0(NetFriendRow *list, char *name) {
    s32 i = func_005BA240((NetListName *)list, 0x32, name);

    if (i != -1) {
        if (list[i].unk18 != -1) {
            list[i].unk18++;
        }
        return 1;
    }
    return -1;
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

void Lb_mix_init_member(void);
extern u8 D_0062EB00raw[];

void func_001B6F00(s32);

void func_005AB3B0(u8 *obj) {
    s8 *w = (s8 *)obj;
    s8 *f = (s8 *)D_0062E230;

    switch (w[4]) {
    case 0:
        if (f[0x981] != 0) {
            w[4] = 1;
            w[8] = 0xC;
            w[9] = 0;
            if (f[0x983] != 0) {
                func_001B6F00(3);
                f[0x983] = 0;
            }
        } else {
            *(s16 *)(w + 0x22) = 0x39;
        }
        break;
    case 1:
        if (f[0x981] == 0) {
            w[4] = 0;
            *(s16 *)(w + 0x22) = 0x39;
        } else if (--w[8] < 0) {
            w[9] ^= 1;
            w[8] = 0xC;
            *(s16 *)(w + 0x22) = w[9] + 0x39;
        }
        break;
    }
}

void func_005AB490(void) {
    Lb_mix_init_member();
    D_0062E231[0] = 0;
    D_0062E230[0] = 2;
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_00542840((u8 *)D_0062E230);
    D_0062DCBC[0] = 0;
    D_0062DCC0[0] = 0;
    memset(D_0062BED0, 0, 0x1B30);
    memset(D_0062EB00, 0, 0x20);
}

#ifdef VERSION_F2
extern u8 D_0024B480[8];
void func_005AB530(void) {
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E230[0] = 2;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_00542840((u8 *)D_0062E230);
    D_0062DCC0[0] = 0;
    memset(D_0062EB00, 0, 0x20);
    memset(D_0024B480, 0xFF, 8);
}
#else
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
#endif

#ifdef VERSION_F2
extern u8 D_0062EE36[];
extern s8 D_0062EB06[];
void func_005AB5C0(void) {
    D_0062E230[0] = 2;
    D_0062E231[0] = 0;
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    D_0062EB06[0] = D_0062EE36[0];
}
#else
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
#endif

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

void func_005AD680();
void func_005AD980();
void func_005ADDF0();
void func_005AE130();
void set_prompt_state(s32);
void func_005AE300();
void func_005AE450();

typedef struct { s16 a, b, c; } NetTabDef;
extern NetTabDef D_005E97B0[];
void func_005ABAB0();
void spawn_menu_widgets_from_table();
void func_0054F080(s32, s32, void *);
void func_005AB360(void);
void func_005A8AA0(u8);

void func_005AB9D0(u8 *w) {
    NetWidget *o;
    s32 i;

    for (i = 0; i < 3; i++) {
        o = (NetWidget *)func_00548050();
        if (o == 0) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = D_005E97B0[i].a;
        o->unk34 = D_005E97B0[i].b;
        o->unk30 = D_005E97B0[i].c;
        o->unk2 = i;
        o->unkC = func_005ABAB0;
    }
    spawn_menu_widgets_from_table(1, 0, w + 0x8D6, 3);
    func_0054F080(4, 2, w + 0x8D6);
    func_005AB360();
    spawn_room_header_widget(5);
    func_005A8AA0(0);
    func_00552740();
}

void func_005AD5D0(s8 *w) {
    switch (w[0xF]) {
    case 0:
        func_005AD680();
        break;
    case 1:
        func_005AD980();
        break;
    case 2:
        func_005ADDF0();
        break;
    case 3:
        func_005AE130();
        break;
    case 4:
        w[BY_GAME(0x94C, 0x974)] = 4;
        set_prompt_state(0x89);
        break;
    case 5:
        func_005AE300();
        break;
    case 6:
        func_005AE450();
        break;
#ifdef VERSION_F2
    case 7:
        w[0x974] = 4;
        set_prompt_state(0xB8);
        break;
    case 8:
        w[0x974] = 4;
        set_prompt_state(0xB9);
        break;
#endif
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
s32 cnLbc_CheckInFloorOrder(s32);
typedef struct { u8 unk0; u8 unk1[0x15C - 1]; } NetFloorRow;
extern NetFloorRow D_0062960E[];
extern s8 D_0062E673[], D_0062E66E[], D_0062E66D[];
void clear_task_busy_flag(u8 *);
void SoftKeyboard_exit(void);
void func_00551170(s32);

extern u8 D_00306645[];
extern NetRoomAttr D_00629614[];
s32 func_005AEA60();
s32 cnLbc_CheckInFloorOrder(s32);
void func_00550EC0();
void func_00551170(s32);
void func_001B6F00(s32);
s32 input_pressed(s32);

/* Waits out the chosen room: when its scenario (attribute bits 20-23) is not ours, says so and goes back to the
   list. */
extern u8 D_00306645[];
extern u8 D_005FFF42[];
void func_00822A30(void *);
void cnLBS_Send_UserMiniData();
void func_005AFA90();
void cnLBS_RoomEntry();
void func_005AFD40();
void func_0055B020(void (*)());
void func_005AFCC0();
void func_005B1820(void);
void timeout_counter_reset();
void timeout_counter_tick();
s32 cnLbc_CheckInFloorOrder(s32);
/* our own short record for the room's other members */
typedef struct {
    u8 unk0[0xC8];                  /* filled by netaq's func_00822A30 */
    s16 id;                         /* 0xC8: the chosen entry's id */
    s16 kind;                       /* 0xCA */
    s16 sub;                        /* 0xCC */
    s16 scenario;                   /* 0xCE */
} NetMiniData;
extern s8 D_0062E230[];

/* Enters the chosen room: sends our short record (func_00822A30 and the entry's settings), asks to enter and waits
   up to 0x708 frames for the answer (unk979: 0 yes, 1 no). */
void func_005AE130(u8 *b) {
    NetFrontWork *w = (NetFrontWork *)b;
    NetListView *v = (NetListView *)b;
    NetMiniData *d;

    switch (w->unk10) {
    case 0:
        w->unk10 = 1;
        timeout_counter_reset();
        w->unk42B = 0xC;
        d = (NetMiniData *)(b + 0x19F8);
        memset(d, 0, sizeof(NetMiniData));
        func_00822A30(d);
        /* match: the entry (the front work's unk4) read through the byte view, so each store through d reloads it */
        d->id = v->e[*(s16 *)&D_0062E230[4]].id;
        d->kind = (s8)v->e[*(s16 *)&D_0062E230[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&D_0062E230[4]].sub;
        d->scenario = D_00306645[0];
        cnLBS_Send_UserMiniData(d, sizeof(NetMiniData), func_005AFA90);
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        w->unk10++;
        timeout_counter_reset();
        w->unk42B = 0x10;
        w->unk974 = 0x708;
        w->unk979 = -1;
        cnLBS_RoomEntry((u16)cnLbc_CheckInFloorOrder(2), D_005FFF42, func_005AFD40);
        break;
    case 3:
    case 6:
        timeout_counter_tick();
        break;
    case 4:
        w->unk974--;
        if (w->unk979 == 0) {
            func_005B1820();
        } else if (w->unk979 == 1) {
            w->unk10++;
        } else if (w->unk974 <= 0) {
            w->unk10++;
        }
        break;
    case 5:
        w->unk10++;
        timeout_counter_reset();
        w->unk42B = 0x13;
        func_0055B020(func_005AFCC0);
        break;
    }
}

void func_005AE300(NetFrontWork *w) {
    u32 scenario;
    s32 n;

    if (func_005AEA60() != 0) {
        w->unkF = 4;
        w->unk10 = 0;
        return;
    }
    switch (w->unk10) {
    case 0:
        n = cnLbc_CheckInFloorOrder(2) - 1;
        scenario = (u32)(D_00629614[n].attr & 0xF00000) >> 20;
        if (D_00306645[0] == scenario) {
            w->unkF++;
            w->unk10 = 0;
        } else {
            w->unk10++;
            w->unk49D = scenario;
        }
        break;
    case 1:
        func_00550EC0(-0x60);
        w->unk16 = 0x10;
        w->unk10++;
        break;
    case 2:
        if (--w->unk16 < 0) {
            w->unk10++;
        }
        break;
    case 3:
        if (input_pressed(0x30) != 0) {
            w->unkE = 1;
            w->unkF = 0;
            w->unk10 = 0;
            func_00551170(0x4C);
            func_001B6F00(1);
        }
        break;
    }
}

extern u8 D_003065A1[];
extern NetRoomAttr D_00629614[];
s32 func_005AEA60();
void func_005AE660(NetFrontWork *, s32);
s32 cnLbc_CheckInFloorOrder(s32);
void func_00550EC0();
void func_00551170(s32);
void func_001B6F00(s32);
s32 input_pressed(s32);

/* Checks the chosen room's restrictions (attribute bits 0x10000 and 0x20000) against D_003065A1 and goes on, asks
   (func_005AE660) or refuses with message -0x5F. */
void func_005AE450(NetFrontWork *w) {
    s32 attr;
    s32 n;

    switch (w->unk10) {
    case 0:
        if (func_005AEA60() != 0) {
            w->unkF = 4;
            w->unk10 = 0;
            w->unk11 = 0;
        } else {
            n = cnLbc_CheckInFloorOrder(2) - 1;
            attr = D_00629614[n].attr;
            if (attr & 0x10000) {
                if (D_003065A1[0] == 2) {
                    w->unk10 = 3;
                    w->unk11 = 0;
                    w->unk966 = 1;
                } else {
                    w->unkF = 0;
                    w->unk10 = 0;
                    w->unk11 = 0;
                }
            } else if (attr & 0x20000) {
                if (D_003065A1[0] == 2) {
                    w->unkF = 0;
                    w->unk10 = 0;
                    w->unk11 = 0;
                } else if (D_003065A1[0] != 0) {
                    w->unk10 = 1;
                    w->unk11 = 0;
                    w->unk966 = 1;
                } else {
                    w->unk10 = 2;
                    w->unk11 = 0;
                }
            } else {
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
            }
        }
        break;
    case 1:
        func_005AE660(w, 1);
        break;
    case 2:
        switch (w->unk11) {
        case 0:
            func_00550EC0(-0x5F);
            w->unk16 = 0x10;
            w->unk11++;
            break;
        case 1:
            if (--w->unk16 < 0) {
                w->unk16 = 0;
                w->unk11++;
            }
            break;
        case 2:
            if (input_pressed(0x30) != 0) {
                w->unkE = 1;
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
                func_00551170(0x4C);
                func_001B6F00(1);
            }
            break;
        }
        break;
    case 3:
        func_005AE660(w, 0);
        break;
    }
}

extern u8 D_0062DCEA[], D_0062DCEB[];
s32 func_005AEA60();
void func_0034AA60();
void net_action_if_link_ready();
void func_00550F40();
void func_00550EC0();
void func_00551170(s32);
void func_001B6F00(s32);
void func_001BC8C0(s32);
s32 func_001BC8F0(void);
s32 input_pressed(s32);
s32 input_pressed_L(void);
s32 input_pressed_R(void);

/* Asks yes or no before entering a restricted room (message -0x55 or -0x54), then runs the dialog of func_001BC8C0
   and its answer; kind picks the messages. */
void func_005AE660(NetFrontWork *w, s32 kind) {
    if (func_005AEA60() != 0) {
        w->unkF = 4;
        w->unk10 = 0;
        w->unk11 = 0;
        w->unk456 = 1;
        if (w->unk966 == 0) {
            func_0034AA60();
            net_action_if_link_ready(BY_GAME(0x3D, 0x3));
        }
        return;
    }
    switch (w->unk11) {
    case 0:
        w->unk43C = 1;
        w->unk43F = 0;
        w->unk11++;
        if (kind != 0) {
            func_00550F40(-0x55, &w->unk43C);
        } else {
            func_00550F40(-0x54, &w->unk43C);
        }
        break;
    case 1:
        if (input_pressed(0x40004) != 0 || D_0062DCEA[0] == 0x50 ||
            (D_0062DCEA[0] == 0x2B && (D_0062DCEB[0] & 0x22))) {
            if (w->unk43C != 0) {
                func_001B6F00(0);
            }
            w->unk43C = 0;
        } else if (input_pressed(0x80008) != 0 || D_0062DCEA[0] == 0x4F || D_0062DCEA[0] == 0x2B) {
            if (w->unk43C == 0) {
                func_001B6F00(0);
            }
            w->unk43C = 1;
        } else if (input_pressed_L() != 0) {
            if (w->unk43C == 0) {
                w->unk11++;
                w->unk43F = 1;
                w->unk16 = 8;
                w->unk456 = 0;
            } else {
                w->unkE = 1;
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
                func_00551170(0x4C);
            }
            func_001B6F00(1);
        } else if (input_pressed_R() != 0) {
            w->unkE = 1;
            w->unkF = 0;
            w->unk10 = 0;
            w->unk11 = 0;
            func_001B6F00(2);
            func_00551170(0x4C);
        }
        break;
    case 2:
        if (--w->unk16 < 0) {
            w->unk11++;
            w->unk43F = 0;
            func_00551170(0x4C);
            func_001BC8C0(kind);
        }
        break;
    case 3:
        switch (func_001BC8F0()) {
        case 1:
            w->unk966 = 0;
            break;
        case 0:
            w->unk966 = 1;
            func_0034AA60();
            net_action_if_link_ready(BY_GAME(0x3D, 0x3));
            if (kind != 0) {
                func_00550EC0(-0x5C);
            } else {
                func_00550EC0(-0x5D);
            }
            w->unk11++;
            w->unk16 = 0x5A;
            break;
        case -1:
            w->unk11 = 5;
            func_0034AA60();
            net_action_if_link_ready(BY_GAME(0x3D, 0x3));
            func_00550EC0(-0x53);
            w->unk16 = 0x1E;
            break;
        }
        break;
    case 4:
        if (--w->unk16 < 0) {
            w->unkF = 0;
            w->unk10 = 0;
            w->unk11 = 0;
            func_00551170(0x4C);
            w->unk456 = 1;
        }
        break;
    case 5:
        if (--w->unk16 < 0) {
            w->unk11++;
            w->unk16 = 0x5A;
        }
        break;
    case 6:
        w->unk16--;
        if (input_pressed(0x30) != 0 || w->unk16 < 0) {
            w->unkE = 1;
            w->unkF = 0;
            w->unk10 = 0;
            w->unk11 = 0;
            func_00551170(0x4C);
            w->unk456 = 1;
        }
        break;
    }
}

s32 func_005AEA60(void) {
    s32 n;

    n = cnLbc_CheckInFloorOrder(2) - 1;
    switch (D_0062960E[n].unk0) {
    case 3:
    case 4:
        return 0;
    }
#ifdef VERSION_F2
    D_0062E673[0] = 1;
#else
    D_0062E23F[0] = 4;
    D_0062E673[0] = 1;
    D_0062E240[0] = 0;
#endif
    clear_task_busy_flag((u8 *)D_0062E230);
    D_0062E66E[0] = 0;
    D_0062E66D[0] = 0x4C;
    SoftKeyboard_exit();
    func_00551170(0x4C);
    return 1;
}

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
#ifdef VERSION_F2
    case 3:
        func_00540820(o);
        break;
#endif
    }
}

void timeout_counter_tick();
void func_005AFBD0();
void func_0055A4B0(void (*)());

void func_005AEB80(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        func_005510F0(0x14, w + BY_GAME(0x5C8, 0x5E4));
        *(s16 *)(w + 0x16) = 0x2E;
        break;
    case 1:
        if (--*(s16 *)(w + 0x16) < 0) {
            w[0x10]++;
        }
        break;
    case 2:
        w[0x10]++;
        timeout_counter_reset();
        w[0x42B] = BY_GAME(0x11, 0x12);
        func_0055A4B0(func_005AFBD0);
        break;
    case 3:
        timeout_counter_tick();
        break;
    }
}

void func_005AFC50();
void func_0055B020(void (*)());

void func_005510F0();
void func_00550EC0();
void func_00551170(s32);
s32 input_pressed(s32);
void func_005AEE70();

/* Shows message w->unk15 until 0x20 or 0x10, then goes on by the entry chosen (unk94C). */
void func_005AEC50(NetFrontWork *w) {
    s8 msg;

    switch (w->unk10) {
    case 0:
        w->unk10++;
        msg = w->unk15;
        if (msg == 0x14) {
            func_005510F0(0x14, w->unk5C8);
        } else {
            func_00550EC0(msg);
        }
        break;
    case 1:
        if (input_pressed(0x30) != 0) {
            switch (w->unk94C) {
            case 0:
                w->unkE = 1;
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
                break;
            case 1:
                w->unkE = 1;
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
                break;
            case 2:
                w->unkE = 1;
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
                break;
            case 3:
                w->unkE = 2;
                w->unkF = 1;
                w->unk10 = 0;
                w->unk11 = 0;
                break;
            case 4:
                w->unkE = BY_GAME(1, 0);
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
                w->unk444 = 0;
                w->unk445 = 0;
                w->unk94C = 1;
                func_005AEE70();
                break;
            }
            w->unk440 = 0;
            func_00551170(0x4C);
        }
        break;
    }
}

void func_005AEDA0(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        func_005510F0(0x14, w + BY_GAME(0x5C8, 0x5E4));
        *(s16 *)(w + 0x16) = 0x2E;
        break;
    case 1:
        if (--*(s16 *)(w + 0x16) < 0) {
            w[0x10]++;
        }
        break;
    case 2:
        w[0x10]++;
        timeout_counter_reset();
        w[0x42B] = BY_GAME(0x12, 0x13);
        func_0055B020(func_005AFC50);
        break;
    case 3:
        timeout_counter_tick();
        break;
    }
}

typedef struct { s16 x, y; } NetRowPos;
extern NetRowPos D_005E9800[];
extern s8 D_0062E674[];
typedef struct { u8 unk0; u8 unk1[0x15C - 1]; } NetRowFlag;
extern NetRowFlag D_0062960F[];

extern u8 D_0062DCC2[];
void func_00548020(void);
void func_005AF010();
void func_005AF520();
void roomlist_row_marker_widget_cb();
void spawn_room_header_widget();
void func_00552740(void);

/* The five-row room list's widgets: the frame, then for each row its three texts, its marker and its cursor
   (func_005AF520); the page's table widgets last. Gives up when the widgets run out. */
void func_005AEE70(void) {
    NetWidget *o;
    s32 i;

    func_00548020();
    D_0062E66D[0] = -1;
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = BY_GAME(0x3E, 0x42);
    o->unk30 = 1;
    for (i = 0; i < 5; i++) {
        o = (NetWidget *)func_00548050();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 0;
        o->unk22 = BY_GAME(0x45, 0x49);
        o->unkC = (void *)func_005AF010;
        o->unk3 = i;
        o->unk2 = 2;
        o = (NetWidget *)func_00548050();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 0;
        o->unk22 = BY_GAME(0x43, 0x47);
        o->unkC = (void *)func_005AF010;
        o->unk3 = i;
        o = (NetWidget *)func_00548050();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 0;
        o->unk22 = BY_GAME(0x44, 0x48);
        o->unkC = (void *)func_005AF010;
        o->unk3 = i;
        o->unk2 = 1;
        o->unk2C = 0xFF804000;
        o->unk3A = 1;
        o->unk24 |= 0x400;
        o = (NetWidget *)func_00548050();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = BY_GAME(0x5F, 0x63);
        o->unkC = (void *)roomlist_row_marker_widget_cb;
        o->unk3 = i;
        o->unk30 = 1;
        o = (NetWidget *)func_00548050();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = BY_GAME(0x60, 0x64);
        o->unkC = (void *)func_005AF520;
        o->unk3 = i;
        o->unk30 = 1;
    }
    spawn_menu_widgets_from_table(8, 0, D_0062DCC2, 0);
    spawn_room_header_widget(6);
    func_00552740();
}

/* views of the room list's entries (0x15C bytes) at their members' addresses */
extern NetRoomAttr D_00629614[];
extern s8 D_0062E230[];
s32 func_005432C0(void);
char *func_00552A80(s8);

/* The cursor of the five-row room list (row w->unk3 from the list's first, unk444): beside the room's name, its
   shape by the room's attribute bits 20-23; lit while the room is open (state 3) and the pad is free. */
void func_005AF520(NetWidget *w) {
    NetFrontWork *f = (NetFrontWork *)D_0062E230;
    s32 *attr;
    s32 k;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk1 = 1;
        w->unk30 = 0;
    case 1:
        k = (s8)(f->unk444 + w->unk3);
#ifdef VERSION_F2
        if (D_0062960E[k].unk0 >= 3) {
#else
        if (D_0062960E[k].unk0 == 3) {
#endif
            if (func_005432C0() != 0) {
                w->unk1 = 1;
            } else {
                w->unk1 = 0;
            }
        } else {
            w->unk1 = 0;
        }
        attr = &D_00629614[k].attr;
        w->unk26 = strlen(func_00552A80(*(s8 *)attr)) * 0xA + 0x70;
        w->unk28 = w->unk3 * 0x38 + 0x77;
        w->unk22 = ((u32)(*attr & 0xF00000) >> 20) + BY_GAME(0x60, 0x64);
        break;
    }
}

void roomlist_row_marker_widget_cb(s8 *w) {
    switch (w[4]) {
    case 0:
        w[4]++;
        *(s16 *)(w + 0x26) = D_005E9800[w[3]].x;
        *(s16 *)(w + 0x28) = D_005E9800[w[3]].y;
    case 1:
        if (D_0062960F[D_0062E674[0] + w[3]].unk0 != 0) {
            w[1] = 1;
        } else {
            w[1] = 0;
        }
        break;
    case 2:
        func_005480D0(w);
        break;
    }
}

extern s8 D_0062E66D[];
extern WidgetDef *D_005E9A00[], D_005E9820[];
extern NetMenuPos D_005E9A10[];
void func_00548020(void);
void spawn_room_header_widget();
void func_00552740(void);
void func_005B0900();
void func_005B0B50();
u8 *alloc_menu_widget_obj();

/* Builds a room entry dialog's widgets: kind 0 and 1 the question and its two texts, 2 the same with the texts off,
   3 three of D_005E9820's; then the kind's table (D_005E9A00) and its header. */
void func_005AFDC0(s32 kind) {
    s8 k;
    NetWidget *o;
    WidgetDef *d;
    s32 j;

    D_0062E66D[0] = -1;
    func_00548020();
    k = kind;
    switch (k) {
    case 0:
    case 1:
        o = (NetWidget *)func_00548050();
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = BY_GAME(0x4C, 0x50);
        o->unkC = (void *)func_005B0900;
        o->unk2 = 2;
        o = (NetWidget *)func_00548050();
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = BY_GAME(0x4D, 0x51);
        o->unkC = (void *)func_005B0900;
        o->unk2 = 2;
        o->unk3 = 1;
        for (j = 0; j < 2; j++) {
            o = (NetWidget *)func_00548050();
            o->unk0 = 1;
            o->unk1 = 1;
            o->unk2 = j;
            o->unk3 = 1;
            o->unk22 = j + BY_GAME(0xC4, 0xD9);
            o->unkC = (void *)func_005B0B50;
        }
        goto last;
    case 2:
        o = (NetWidget *)func_00548050();
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = BY_GAME(0x4C, 0x50);
        o->unkC = (void *)func_005B0900;
        o = (NetWidget *)func_00548050();
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = BY_GAME(0x4D, 0x51);
        o->unkC = (void *)func_005B0900;
        o->unk3 = 1;
        for (j = 0; j < 2; j++) {
            o = (NetWidget *)func_00548050();
            o->unk0 = 1;
            o->unk1 = 1;
            o->unk2 = j;
            o->unk3 = 0;
            o->unk22 = j + BY_GAME(0xC4, 0xD9);
            o->unkC = (void *)func_005B0B50;
        }
    last:
        o = (NetWidget *)func_00548050();
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = BY_GAME(0x4C, 0x50);
        o->unkC = (void *)func_005B0900;
        o->unk2 = 1;
        break;
    case 3:
        for (j = 0; (u32)j < 3; j++) {
            d = &D_005E9820[j];
            o = (NetWidget *)alloc_menu_widget_obj(d);
            if (o == NULL) {
                return;
            }
            o->unk26 = D_005E9A10[d->pos].x;
            o->unk28 = D_005E9A10[d->pos].y;
            o->unk2 = kind & 0xFF;
            if (j == 2) {
                o->unk2C = 0x32003CFF;
            }
            o->unk30 = 1;
        }
        break;
    }
    for (d = D_005E9A00[k]; d->kind >= 0; d++) {
        o = (NetWidget *)alloc_menu_widget_obj(d);
        if (o == NULL) {
            return;
        }
        o->unk26 = D_005E9A10[d->pos].x;
        o->unk28 = D_005E9A10[d->pos].y;
        o->unk2 = kind & 0xFF;
        o->unk30 = 1;
    }
    if (k == 1) {
        spawn_room_header_widget(0x1C);
    } else if (kind == 0 || k == 2) {
        spawn_room_header_widget(0xB);
    }
    func_00552740();
}

void func_005B00F0(u8 *o) {
    o[1] = 1;
    *(s32 *)(o + 0x30) = 0;
    *(s32 *)(o + 0x34) = -0x1A;
}

extern s8 D_00630E54[];
typedef struct { u8 unk0[0x3A8]; } NetSlot3A8;
typedef struct { u8 unk0[0xC8]; s16 unkC8; s16 unkCA; u8 unkCC[0x3A8 - 0xCC]; } NetRoom3A8;
typedef struct { u8 unk0[BY_GAME(0x2C40, 0x2E88)]; NetRoom3A8 rooms[8]; } NetRoomView;

s32 func_005432C0(void);
char *func_00552A80(s8);
s32 func_00552BA0(s8);
unsigned int strlen(const char *);
extern s16 gLobbyDialogGrow[];

void func_005B0110(s8 *w) {
    char *s;

    switch (w[4]) {
    case 0:
        w[4]++;
        w[1] = 1;
    case 1:
        if (func_005432C0() != 0) {
            w[1] = 1;
        } else {
            w[1] = 0;
        }
        if ((s = func_00552A80(*(s8 *)gLobbyDialogGrow)) != 0) {
            *(s16 *)(w + 0x26) = strlen(s) * 10 + 0x84;
            *(s16 *)(w + 0x28) = 0x6C;
            *(s16 *)(w + 0x22) = (s8)func_00552BA0(*(s8 *)gLobbyDialogGrow) + BY_GAME(0x5F, 0x63);
        } else {
            w[1] = 0;
        }
        break;
    }
}

/* where the room entry dialog's widgets go, by the dialog's step: position, frame and lit frame */
typedef struct {
    s16 x;
    s16 y;
    s16 frame;
    s16 lit;
} NetDlgFrame;
extern NetDlgFrame D_005E9A50[], D_005E9A98[];
/* match: the steps (D_0062E230 + 0x8D7/0x8D8) read through a byte view, so every store through w reloads them */
extern u8 D_0062EB07[], D_0062EB08[];
extern s16 D_0062E234[];
extern NetListEntry D_0062E24A[];

/* The room entry dialog's frames (w->unk2 0: the question, by D_0062EB07; 2: the texts, by D_0062EB08), lit ones
   cycling their colour; 1: the chosen scenario's picture. */
void func_005B0900(NetWidget *w) {
    s32 n;
    s32 step = w->unk2;

    if (step == 0) {
        w->unk26 = D_005E9A50[*(s8 *)D_0062EB07].x;
        w->unk28 = D_005E9A50[*(s8 *)D_0062EB07].y;
        w->unk22 = D_005E9A50[*(s8 *)D_0062EB07].frame;
        if (w->unk3 != 0) {
            w->unk22 = D_005E9A50[*(s8 *)D_0062EB07].lit;
            if (w->unk4 == 0) {
                w->unk4++;
                w->unk2C = 0xFF804000;
                w->unk3A = 1;
                w->unk24 |= 0x400;
            }
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->unk40 = w->unk40 - w->unk3A;
            w->unk40 &= 0x3F;
        }
    } else if ((u8)step == 1) {
        w->unk1 = 1;
        w->unk26 = 0x130;
        w->unk28 = 0x150;
        n = D_0062E234[0];
        if ((s8)D_0062E24A[n].kind != 0) {
            w->unk22 = BY_GAME(0xC1, 0xD6);
        } else {
            w->unk22 = D_0062E24A[n].id + BY_GAME(0xB9, 0xCE);
        }
    } else {
        w->unk26 = D_005E9A98[*(s8 *)D_0062EB08].x;
        w->unk28 = D_005E9A98[*(s8 *)D_0062EB08].y;
        w->unk22 = D_005E9A98[*(s8 *)D_0062EB08].frame;
        if (w->unk3 != 0) {
            w->unk22 = D_005E9A98[*(s8 *)D_0062EB08].lit;
            if (w->unk4 == 0) {
                w->unk4++;
                w->unk2C = 0xFF804000;
                w->unk3A = 1;
                w->unk24 |= 0x400;
            }
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->unk40 = w->unk40 - w->unk3A;
            w->unk40 &= 0x3F;
        }
    }
}

void func_005B0E70(u8 *o) {
    NetRoom3A8 *r;

    if (D_00630E54[*(s8 *)(o + 3) * 0x3A8] == 0) {
        o[1] = 0;
    } else {
        o[1] = 1;
    }
    r = &((NetRoomView *)D_0062E230)->rooms[*(s8 *)(o + 3)];
    if (r->unkCA != 0) {
        *(s16 *)(o + 0x22) = BY_GAME(0xC1, 0xD6);
    } else {
        *(s16 *)(o + 0x22) = r->unkC8 + BY_GAME(0xB9, 0xCE);
    }
}

void func_005B1620(u8 *w) {
    char *s;

    *(s32 *)(w + 0x30) = 0;
    if (func_005432C0() != 0) {
        if ((s = func_00552A80(*(s8 *)gLobbyDialogGrow)) != 0) {
            *(s16 *)(w + 0x26) = strlen(s) * 9 + 0x138;
            *(s16 *)(w + 0x28) = 0x136;
            w[1] = 1;
            *(s16 *)(w + 0x22) = (s8)func_00552BA0(*(s8 *)gLobbyDialogGrow) + BY_GAME(0x5F, 0x63);
        } else {
            w[1] = 0;
        }
    } else {
        w[1] = 0;
    }
}

typedef struct { u8 unk0[4]; u8 unk4[8]; u32 unkC[4]; } NetUnlocks;
extern NetUnlocks D_00301D60;

void func_005B16C0(u8 *w) {
    NetListView *v = (NetListView *)w;
    s32 n = 0;
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        NetListEntry *e = &v->e[n++];
        u8 bits;

        e->kind = 0;
        e->sub = 0;
        e->id = i;
        bits = D_00301D60.unk4[i];
        for (j = 0; j < 2; j++) {
            if (bits & (1 << j)) {
                e = &v->e[n++];
                e->kind = 0;
                e->id = i;
                e->sub = j + 1;
            }
        }
    }
    for (i = 0; i < 0x80; i++) {
        if (D_00301D60.unkC[i >> 5] & (1 << (i % 32))) {
            v->e[n].kind = 1;
            v->e[n].sub = 0;
            v->e[n].id = D_00358F00[i].id + 1;
            n++;
        }
    }
    v->count = n;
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
void func_005B1B30(u8 *b);
void func_005B1E90();
void func_005B1F70();
void func_005B1FD0();
void func_005B2040();
void func_005B2660();
void func_005B2730();
void screen_advance_step();
s32 func_00542890(u8 *);
void lobby_substate_dispatch(u8 *);
void func_005B97E0(u8 *);
void prepare_ctx_state_machine(u8 *, s32);
void func_005B68B0(u8 *);
void func_005A9930(u8 *);

void func_005B1920(u8 *w) {
    if (func_00542890(w) == 0) {
        switch (*(s8 *)(w + 1)) {
        case 0:
            lobby_substate_dispatch(w);
            break;
        case 1:
            func_005B97E0(w);
            break;
        case 7:
            prepare_ctx_state_machine(w, 0);
            break;
        case 6:
            prepare_ctx_state_machine(w, 1);
            break;
        case 2:
            func_005B68B0(w);
            break;
        case 3:
            func_005A9930(w);
            break;
        }
    }
}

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

#ifdef VERSION_F2
extern u8 D_0062EB07[], D_0062EB08[];
extern u8 D_0062EB7E[];
void func_005B1AB0(s8 *w) {
    if (w[0x975] != 0 || w[0x976] != 0) {
        w[0xF] = 4;
        w[0x10] = 0;
    } else {
        w[0xF]++;
        w[0x10] = 0;
    }
    w[0x563] = 0;
    func_00548020();
    if ((s8)D_0062EB7E[0] != 0) {
        D_0062EB06[0] = 1;
        D_0062EB08[0] = 1;
    } else {
        D_0062EB06[0] = 0;
        D_0062EB08[0] = 0;
    }
    D_0062EB07[0] = 0;
    *(s32 *)(w + 0x97C) = 0x3C;
    *(s32 *)(w + 0x980) = 0x14;
    w[0x977] = 0;
}
#else
void func_005B1AB0(s8 *w) {
    w[0x8D6] = 0;
    w[0x8D7] = 0;
    w[0x8D8] = 0;
    w[0x448] = 0;
    if (w[0x94D] != 0 || w[0x94E] != 0) {
        w[0xF] = 4;
        w[0x10] = 0;
    } else {
        w[0xF]++;
        w[0x10] = 0;
    }
    w[0x547] = 0;
    func_00548020();
    *(s32 *)(w + 0x954) = 0x3C;
    *(s32 *)(w + 0x958) = 0x14;
    w[0x94F] = 0;
}
#endif

/* a room as snapshot_area_data_block lists it (0x14A5 bytes, from the list's start) */
typedef struct {
    u8 unk0[4];                     /* the first one's holds the list's header */
    char name[0x41];                /* 0x04 */
    u8 unk45;
    u8 count;                       /* 0x46 */
    u8 unk47;
    u8 unk48[0x20];
    char member[0x4F][0x41];        /* 0x68 */
    u8 unk1477[0x14A5 - 0x1477];
} NetSnapRoom;
typedef struct {
    NetSnapRoom room[0x20];
    u8 tail[0x10];
} NetSnapList;
/* the found rooms at D_005FFF40: one every 0x14A8 bytes, from 0x56 */
typedef struct {
    u8 unk0[0x56];
    char name[0x41];                /* 0x56 */
    u8 count;                       /* 0x97 */
    u8 unk98;
    u8 unk99;
    u8 unk9A;
    u8 unk9B[0xBD - 0x9B];
    char member[0x4F][0x41];        /* 0xBD */
} NetFoundRoom;
extern u8 PlazaInfo[], D_005FFF40[], D_005FFF41[], D_005FFF52[], D_005FFF92[], D_005FFF94[];
void func_005B3E70();
void func_005B3F00();
void func_005B3C00();
void func_005B3D30();
void func_005B3DB0();
void func_005B3E10();
void func_005B3C90();
void func_005B3FE0();
void cnLBS_Read_RoomName(u16, void (*)());
void func_0055AB90(u16, void (*)());
void cnLBS_Read_RoomMemberList(u16, void (*)());
void LobbyReq_Level2Name(u16, void (*)());
void func_0055C6A0(u16, void (*)());
void func_0055F0E0(u16, void (*)());
void func_0055B090(u16, void (*)());
void cnLBS_Read_RoomRuleAllocation(u16, void (*)());
void snapshot_area_data_block(u16, void *);
void func_00550EC0();
void func_00551170(s32);
s32 cnLbc_CheckInFloorOrder(s32);
void timeout_counter_reset();
char *strcpy(char *, const char *);

/* Searches the plaza's rooms: asks for their names, members and rules, copies the snapshot's rooms and members to
   D_005FFF40 and picks up the chosen plaza's name. */
void func_005B1B30(u8 *b) {
    s32 k;
    NetSnapRoom *s;
    s32 i;
    NetFrontWork *w = (NetFrontWork *)b;
    NetSnapList list;
    NetFoundRoom *r;
    u16 id = cnLbc_CheckInFloorOrder(2);
    u8 *n;

    switch (w->unk10) {
    case 0:
        w->unk10++;
        memset(PlazaInfo, 0, 0x28C8);
        memset(D_005FFF40, 0, 0x29555);
        for (i = 0x1D; i >= 0; i--) {
            ((NetPlazaInfo *)PlazaInfo)[i].unk0 = i + 1;
        }
        timeout_counter_reset();
        cnLBS_Read_RoomName(id, func_005B3E70);
        func_0055AB90(id, func_005B3F00);
        cnLBS_Read_RoomMemberList(id, func_005B3C00);
        LobbyReq_Level2Name(id, func_005B3D30);
        func_0055C6A0(id, func_005B3DB0);
        func_0055F0E0(id, func_005B3E10);
        func_0055B090(id, func_005B3C90);
        w->unk16 = 0x10;
        func_00550EC0(0x76);
        break;
    case 1:
        w->unk10++;
        break;
    case 2:
        w->unk10++;
        break;
    case 3:
        w->unk16--;
        if (w->unk16 < 0) {
            w->unk10++;
            timeout_counter_reset();
            w->unk42B = BY_GAME(0x15, 0x16);
            cnLBS_Read_RoomRuleAllocation(cnLbc_CheckInFloorOrder(2), func_005B3FE0);
        }
        break;
    case 4:
        timeout_counter_tick();
        break;
    case 5:
        w->unk10++;
        snapshot_area_data_block(cnLbc_CheckInFloorOrder(2), &list);
        D_005FFF40[0] = list.room[0].unk0[0];
        D_005FFF41[0] = list.room[0].unk0[1];
        D_005FFF94[0] = list.room[0].unk0[2];
        for (i = 0; i < D_005FFF94[0]; i++) {
            s = &list.room[i];
            r = (NetFoundRoom *)(D_005FFF40 + i * 0x14A8);
            strcpy(r->name, s->name);
            r->unk98 = s->unk45;
            r->count = s->count;
            r->unk99 = r->unk9A = s->unk47;
            for (n = &r->count, k = 0; k < *n; k++) {
                strcpy(r->member[k], s->member[k]);
            }
        }
        break;
    case 6:
        w->unkF = 4;
        w->unk10 = 0;
        w->unk94D = 1;
        i = (u16)(cnLbc_CheckInFloorOrder(2) - 1);
        strcpy((char *)D_005FFF52, (char *)((NetPlazaInfo *)PlazaInfo)[i].unk18);
        D_005FFF92[0] = D_0062960F[i].unk0;
        func_00551170(0x4C);
        break;
    }
}

void screen_advance_step(u8 *o) {
    ((s8 *)o)[0xF]++;
    o[0x10] = 0;
}

s32 func_005A7CE0(void);
s32 func_005A7C90(void);
s32 input_pressed(s32);
s32 cursor_nav_byte(s8 *, s32, s32);
void func_005A8650(s32);
void func_005B3DB0();
void func_0055C6A0(u16, void (*)());
extern u8 D_0062DCC0[];

#ifdef VERSION_F2
void softkbd_try_open(void);
void func_005A3680(s32);
void func_005B1E90(u8 *obj) {
    s8 *w = (s8 *)obj;

    if (w[0x977] != 0) {
        w[0x977] = 0;
        func_0055C6A0(D_0062DCC0[0], func_005B3DB0);
    }
    softkbd_try_open();
    if (func_005A7CE0() == 0) {
        w[0x98A] = 1;
        if (input_pressed(0x20) != 0) {
            w[0xF]++;
            w[0x10] = 0;
            func_001B6F00(1);
            *(s16 *)(w + 0x16) = 8;
            w[0x98A] = 0;
        } else if (input_pressed(0x10) != 0) {
            func_001B6F00(2);
            w[0x8FF] = 1;
            w[0x98A] = 0;
        } else {
            cursor_nav_byte(w + 0x8FF, 1, 3);
        }
    }
    func_005A3680(2);
}
#else
void func_005B1E90(u8 *obj) {
    s8 *w = (s8 *)obj;

    if (w[0x94F] != 0) {
        w[0x94F] = 0;
        func_0055C6A0(D_0062DCC0[0], func_005B3DB0);
    }
    if (func_005A7CE0() == 0) {
        w[0x962] = 1;
        if (func_005A7C90() != 0) {
            return;
        }
        if (input_pressed(0x20) != 0) {
            w[0xF]++;
            w[0x10] = 0;
            func_001B6F00(1);
            *(s16 *)(w + 0x16) = 8;
            w[0x962] = 0;
        } else if (input_pressed(0x10) != 0) {
            func_001B6F00(2);
            w[0x8D6] = 1;
            w[0x962] = 0;
        } else {
            cursor_nav_byte(w + 0x8D6, 1, 3);
        }
    }
    func_005A8650(0);
}
#endif

void func_005B1F70(u8 *o) {
    ((s8 *)o)[0xF]++;
    o[0x10] = 0;
    o[0x443] = 2;
    timeout_counter_reset();
    o[0x42B] = BY_GAME(0x16, 0x17);
    func_0055FA80(1, func_005B4060);
}

void func_005B2AD0();
void func_005B2B70();
void func_005B2C10();
void func_005B31B0();
void func_005B3B30();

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

void func_0055FA80(s32, void (*)());
void func_005B40E0();
void func_005B2800(s8 *, s32);

void func_005B3DB0();
void func_0055C6A0(u16, void (*)());
extern u8 D_0062DCC0[];
void func_005B4430(NetFrontWork *);
void func_005B45B0(NetFrontWork *);
void func_005B5420();
void func_005B2380();
s32 func_005A7CE0();
s32 func_005A7C90();
s32 func_005B39B0();
void cnLBS_MatchStart();
s32 input_pressed(s32);
void *memcpy(void *, const void *, int);
extern s8 D_0062EBAA[];
extern s32 D_003065F4[];

/* The room's member screen: asks for the members again when they change (unk94F), lists them, lets the shown entry
   be browsed (0x80 and 0x40 turn its page, unk97B) and starts the match. */
void func_005B2040(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;

    if (w->unk94F != 0) {
        w->unk94F = 0;
        func_0055C6A0(D_0062DCC0[0], func_005B3DB0);
    }
    switch (w->unk10) {
    case 0:
        w->unk10++;
        if (w->unk11 == 0) {
            func_005B4430(w);
        } else {
            func_005B45B0(w);
        }
        w->unk97E = 0;
        l->cur = w->unk448;
        w->unk8D0[8] = 0;
        w->unk16 = 0xA;
        func_005B5420(w);
        break;
    case 1:
        w->unk16--;
        if (w->unk16 < 0) {
            w->unk10++;
            w->unk450 = 1;
        }
        func_005B5420(w);
        memcpy((void *)(D_003065F4[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        break;
    case 2:
        w->unk962 = 1;
        if (w->unk11 == 0) {
            if (func_005A7CE0() != 0 || func_005A7C90() != 0) {
                break;
            }
            func_005B2380(w);
        } else {
            if (func_005B39B0(w) != 0) {
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                memcpy((void *)(D_003065F4[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
            } else if (input_pressed(0x80) != 0) {
                (*(s8 *)&w->unk97B)++;
                *(s8 *)&w->unk97B &= 3;
                w->unk97E = 0;
            } else if (input_pressed(0x40) != 0) {
                (*(s8 *)&w->unk97B)--;
                *(s8 *)&w->unk97B &= 3;
                w->unk97E = 0;
            } else if (D_0062EBAA[0] > 9) {
                if (cursor_nav_byte((s8 *)&w->unk97E, (u8)(D_0062EBAA[0] - 9), 2) == 0) {
                    func_005B2380(w);
                }
            } else {
                func_005B2380(w);
            }
            func_005B5420(w);
        }
        break;
    case 3:
        w->unk16--;
        if (w->unk16 < 0) {
            w->unkF++;
            w->unk10 = 0;
            w->unk443 = 2;
        }
        break;
    case 4:
        w->unk16--;
        if (w->unk16 < 0) {
            w->unk10++;
            w->unk443 = 1;
            w->unk16 = 0x384;
            cnLBS_MatchStart();
        }
        break;
    case 5:
        w->unk16--;
        if (w->unk16 < 0) {
            w->unk10 = 0;
        }
        break;
    }
}

/* a view of the room list's member counts at their address */
typedef struct { u16 v; u8 pad[0x15A]; } NetRoomCount;
extern NetRoomCount D_0062960A[];
s32 cnLbc_CheckInFloorOrder(s32);
s32 input_pressed(s32);
void func_001B6F00(s32);
extern s32 D_003065F4[];

/* The room list's menu (4 entries when unk94E, else 3): joining checks the room has a free place, "turn" swaps the
   member and detail views (unk11) and 0x10 jumps to the back entry. */
void func_005B2380(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    s32 n;

    if ((s8)w->unk94E != 0) {
        cursor_nav_byte(&l->choice, 3, 3);
        if (input_pressed(0x20) != 0) {
            switch (l->choice) {
            case 0:
                n = cnLbc_CheckInFloorOrder(2) - 1;
                if (w->unk452 < D_0062960A[n].v) {
                    func_001B6F00(5);
                    return;
                }
                w->unk10 = 4;
                w->unk962 = 0;
                w->unk450 = 0;
                w->unk962 = 0;
                w->unk443 = 1;
                break;
            case 2:
                w->unk10++;
                w->unk450 = 0;
                w->unk962 = 0;
                break;
            case 1:
                return;
            case 3:
                w->unk10 = 0;
                w->unk11 ^= 1;
                l->unk8D8 = l->choice;
                w->unk962 = 0;
                memcpy((void *)(D_003065F4[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                break;
            }
            func_001B6F00(1);
            w->unk16 = 1;
        } else if (input_pressed(0x10) != 0 && l->choice != 2) {
            func_001B6F00(2);
            l->choice = 2;
            w->unk962 = 0;
        }
    } else {
        cursor_nav_byte(&l->choice, 2, 3);
        if (input_pressed(0x20) != 0) {
            switch (l->choice) {
            case 0:
                func_001B6F00(5);
                break;
            case 1:
                w->unk10++;
                w->unk450 = 0;
                func_001B6F00(1);
                w->unk16 = 1;
                w->unk962 = 0;
                break;
            case 2:
                w->unk10 = 0;
                w->unk11 ^= 1;
                l->unk8D8 = l->choice;
                memcpy((void *)(D_003065F4[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                break;
            }
        } else if (input_pressed(0x10) != 0 && l->choice != 1) {
            func_001B6F00(2);
            l->choice = 1;
            w->unk962 = 0;
        }
    }
}

void func_005B2660(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        timeout_counter_reset();
        w[0x42B] = BY_GAME(0x17, 0x18);
        func_0055FA80(0, func_005B40E0);
        break;
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        w[0x10]++;
        w[BY_GAME(0x8D6, 0x8FF)] = 0;
        *(s16 *)(w + 0x16) = 0xA;
        break;
    case 3:
        (*(s16 *)(w + 0x16))--;
        if (*(s16 *)(w + 0x16) < 0) {
            func_005B2800(w, 0);
        }
        break;
    }
}

void func_005B4150();

void func_005B2730(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        *(s16 *)(w + 0x16) = 0x4C;
        func_005510F0(0x14, w + BY_GAME(0x5C8, 0x5E4));
        break;
    case 1:
        (*(s16 *)(w + 0x16))--;
        if (*(s16 *)(w + 0x16) < 0) {
            w[0x10]++;
        }
        break;
    case 2:
        w[0x10]++;
        timeout_counter_reset();
        w[0x42B] = BY_GAME(0x18, 0x19);
        func_0055B020(func_005B4150);
        break;
    case 3:
        timeout_counter_tick();
        break;
    }
}

#ifdef VERSION_F2
void Lb_mix_init_member();
#endif
void func_005B2800(s8 *w, s32 again) {
    if (again == 0) {
        w[1] = 0;
        w[0xE] = 0;
        w[0xF] = 8;
        w[0x10] = 2;
        w[0x11] = 0;
    } else {
        w[1] = 0;
        w[0xE] = 0;
        w[0xF] = 8;
        w[0x10] = 0;
        w[0x11] = 0;
        w[0x443] = 1;
    }
    func_00542840((u8 *)w);
#ifdef VERSION_F2
    Lb_mix_init_member();
#endif
    clear_task_busy_flag((u8 *)w);
    w[0x43D] = 0x4C;
    w[0x43E] = 0;
    SoftKeyboard_exit();
    w[BY_GAME(0x459, 0x45D)] = 2;
}

extern u8 D_0062EB7D[], D_0062EB7E[];

void func_005B2890(void) {
    D_0062E231[0] = 0;
    D_0062E23E[0] = 0;
    D_0062E230[0] = 4;
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    Lb_mix_init_member();
    func_00542840((u8 *)D_0062E230);
    D_0062E682[0] = 0;
    D_0062E680[0] = 1;
    D_0062E684[0] = 0;
    D_0062EB7D[0] = 0;
    D_0062EB7E[0] = 0;
}

void func_005B2920(void) {
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E230[0] = BY_GAME(0xE, 0xC);
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    Lb_mix_init_member();
    func_00542840((u8 *)D_0062E230);
    D_0062E684[0] = 0;
    D_0062E680[0] = 1;
    D_0062E682[0] = 0;
    D_0062E66A[0] = 0;
}

void func_005B2A30(u8 *);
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

void func_005B41E0();
void cnLBS_Read_TimingValue(void (*)());

void func_005B2AD0(s8 *w) {
    switch (w[0xF]) {
    case 0:
        timeout_counter_reset();
        w[0x42B] = BY_GAME(0x20, 0x21);
        cnLBS_Read_TimingValue(func_005B41E0);
        w[0xF]++;
        memset((u8 *)(D_003065F4[0] + BY_GAME(0xD8588, 0xC3048)), 0, sizeof(u8[0x2080]));
        break;
    case 1:
        timeout_counter_tick();
        break;
    }
}

void func_005B4290();
void func_005B4390();
void func_0055ED40(void (*)());
void func_0055EC20(void (*)());

void func_005B2B70(s8 *w) {
    switch (w[0xF]) {
    case 0:
        timeout_counter_reset();
        func_0055ED40(func_005B4290);
        func_0055EC20(func_005B4390);
        w[0xF]++;
        break;
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        w[0xE]++;
        w[0xF] = 0;
        break;
    }
}

s32 func_005B3900(s32 i, s32 dir);
s32 input_pressed(s32);
void func_001B6F00(s32);
int strcmp(const char *, const char *);

/* Steps through the listed entries with 0x800 and 0x400 (func_005B3900 gives the next one); 1 when the entry shown
   changed or is not the one picked. */
/* a player's character record at D_003065F4 + 0xD8588 (0x820 bytes each) */
typedef struct {
    s8 state;                       /* 0x00 */
    u8 unk1;
    u8 unk2;
    u8 unk3;
    char name[0x10];                /* 0x04 */
    s32 sent;                       /* 0x14: bytes of unk20 sent (func_005B2D90) */
    u8 unk18[4];
    s32 unk1C;                      /* 0x1C */
    u8 unk20[0x800];                /* 0x20: filled by netaq's func_00822DC0 */
} NetPlayerRec;
extern s32 D_003065F4[];
extern s16 D_0023C1C8;
void func_00822DC0(void *);
void ui_sound_play_a(s32, s32);
void func_005B4D60();
int strcmp(const char *, const char *);
char *strcpy(char *, const char *);

/* The room list's choice: finds our own room among the four, fills our player record with its name and match data
   and goes on to the next step. */
void func_005B2C10(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetPlayerRec *p;
    s32 i;

    D_0023C1C8 = 0;
    l->cur = 0;
    for (i = 0; i < 4; i++) {
        if (strcmp(l->rec[i].name, l->own) == 0) {
            l->cur = i;
            l->unk496 = i;
            w->unk15 = i;
            break;
        }
    }
    l->unk448 = l->cur;
    p = (NetPlayerRec *)(D_003065F4[0] + BY_GAME(0xD8588, 0xC3048));
    p += l->cur;
    memset(p, 0, sizeof(NetPlayerRec));
    strcpy(p->name, l->rec[l->cur].name);
    func_00822DC0(p->unk20);
    p->state = 4;
    p->unk1 = 4;
    p->unk3 = 1;
    w->unkE++;
    memcpy((void *)(D_003065F4[0] + BY_GAME(0xDA608, 0xC50C8)), p, sizeof(NetPlayerRec));
    memcpy((void *)(D_003065F4[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
    memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
    ui_sound_play_a(0, 1);
    func_005B4D60(w);
}

s32 func_005B39B0(NetListedView *w) {
    s32 moved = 0;
    s8 cur;
    s32 i;

    if (input_pressed(0x800) != 0) {
        cur = w->cur;
        i = (u8)func_005B3900(cur, 0);
        if ((u8)cur != i) {
            w->cur = i;
            moved = 1;
            func_001B6F00(0);
        } else if (w->rec[w->cur].name[0] == 0) {
            w->cur = func_005B3900(w->cur, 0);
            moved = 1;
        } else if (strcmp(w->picked.name, w->rec[w->cur].name) != 0) {
            moved = 1;
        }
    } else if (input_pressed(0x400) != 0) {
        cur = w->cur;
        i = (u8)func_005B3900(cur, 1);
        if ((u8)cur != i) {
            w->cur = i;
            moved = 1;
            func_001B6F00(0);
        } else if (w->rec[w->cur].name[0] == 0) {
            w->cur = func_005B3900(w->cur, 1);
            moved = 1;
        } else if (strcmp(w->picked.name, w->rec[w->cur].name) != 0) {
            moved = 1;
        }
    }
    if (w->picked.name[0] == 0) {
        w->cur = func_005B3900(w->cur, 0);
    }
    w->unk448 = w->cur;
    return moved;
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

#ifdef VERSION_F2
extern s32 D_0086BDEC[];
void func_00543980();
void Lb_mix_init_member();
void func_005B43E0(CNET_RES res) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == 0x22) {
        D_0062E65B[0] = 0;
        func_00543980(D_0062E230, D_0086BDEC[0]);
        Lb_mix_init_member();
    }
}
#else
void func_005B43E0(CNET_RES res) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == 0x21) {
        D_0062E65B[0] = 0;
        func_005407B0(D_0062E230);
    }
}
#endif

void func_00548020(void);
void func_005AB360(void);
void func_0054F080(s32, s32, void *);
void func_005A8AA0(u8);
void func_00552740(void);
void func_005B4890();
void func_005B5330();
void func_005B4780();
void func_005B6540();
void func_005B5000();
void func_005B6760();
void func_005B6670();

void func_00548020(void);
void func_005AB360(void);
void func_0054F080(s32, s32, void *);
void func_005A8AA0(u8);
void func_00552740(void);
void func_005B4890();
void func_005B5330();
void func_005B4780();
void func_005B6540();
void func_005B5000();
void func_005B6760();
void func_005B6670();

/* The room menu (member view): its text, the 4 or 3 entry menu and the cursors. */
void func_005B4430(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;
    NetWidget *menu;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    func_00548020();
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x33;
    o->unk30 = 1;
    o->unk2 = 0;
    o->unkC = (void *)func_005B4890;
    func_005AB360();
    if ((menu = (NetWidget *)func_00548050()) == NULL) {
        return;
    }
    menu->unk0 = 1;
    menu->unk1 = 1;
    if ((s8)w->unk94E != 0) {
        menu->unk22 = 0x51;
        func_0054F080(9, 2, &l->choice);
    } else {
        menu->unk22 = 0x52;
        func_0054F080(0xA, 2, &l->choice);
    }
    menu->unk30 = 1;
    if ((s8)w->unk94E != 0) {
        l->choice = 1;
        spawn_menu_widgets_from_table(0xE, 0, (u8 *)&l->choice, 4);
    } else {
        l->choice = 0;
        spawn_menu_widgets_from_table(0xD, 0, (u8 *)&l->choice, 3);
    }
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x35;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->unkC = (void *)func_005B5330;
    o->unk3 = 0;
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unkC = (void *)func_005B4780;
    func_005A8AA0(0);
    func_00552740();
}

void func_00548020(void);
void func_005AB360(void);
void func_0054F080(s32, s32, void *);
void func_005A8AA0(u8);
void func_00552740(void);
void func_005B4890();
void func_005B5330();
void func_005B4780();
void func_005B6540();
void func_005B5000();
void func_005B6760();
void func_005B6670();

/* The room menu (detail view): as func_005B4430 with the two detail pages. */
void func_005B45B0(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;
    NetWidget *menu;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    func_00548020();
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x63;
    o->unk30 = 1;
    o->unk2 = 1;
    o->unkC = (void *)func_005B4890;
    func_005AB360();
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x65;
    o->unk30 = 1;
    o->unk2 = 0;
    o->unkC = (void *)func_005B6540;
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x66;
    o->unk30 = 1;
    o->unk2 = 1;
    o->unkC = (void *)func_005B6540;
    if ((menu = (NetWidget *)func_00548050()) == NULL) {
        return;
    }
    menu->unk0 = 1;
    menu->unk1 = 1;
    if ((s8)w->unk94E != 0) {
        menu->unk22 = 0x51;
        func_0054F080(7, 2, &l->choice);
    } else {
        menu->unk22 = 0x52;
        func_0054F080(8, 2, &l->choice);
    }
    menu->unk30 = 1;
    if ((s8)w->unk94E != 0) {
        l->choice = 1;
        spawn_menu_widgets_from_table(0x1E, 0, (u8 *)&l->choice, 4);
    } else {
        l->choice = 0;
        spawn_menu_widgets_from_table(0x1D, 0, (u8 *)&l->choice, 3);
    }
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x64;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unkC = (void *)func_005B4780;
    func_00552740();
}

/* The room detail page after choosing a room: its text, our menu and the two side panels. */
void func_005B4D60(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    func_00548020();
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x81;
    o->unk30 = 1;
    o->unk2 = 0;
    o->unkC = (void *)func_005B5000;
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk30 = 1;
    o->unk2 = 0;
    o->unkC = (void *)func_005B6760;
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x81;
    func_0054F080(0xC, 3, &l->choice);
    l->choice = 0;
    spawn_menu_widgets_from_table(0x1B, 0, (u8 *)&l->choice, 3);
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x35;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->unkC = (void *)func_005B5330;
    o->unk3 = 1;
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->unkC = (void *)func_005B6670;
    o->unk3 = 1;
    func_005A8AA0(1);
    func_00552740();
}

void func_00548020(void);
void func_005AB360(void);
void func_0054F080(s32, s32, void *);
void func_005A8AA0(u8);
void func_00552740(void);
void func_005B4890();
void func_005B5330();
void func_005B4780();
void func_005B6540();
void func_005B5000();
void func_005B6760();
void func_005B6670();

/* The match details page: its text, the two panels and the 3 entry menu. */
void func_005B4EB0(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;
    NetWidget *menu;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    func_00548020();
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x63;
    o->unk30 = 1;
    o->unk2 = 1;
    o->unkC = (void *)func_005B4890;
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x65;
    o->unk30 = 1;
    o->unk2 = 0;
    o->unkC = (void *)func_005B6540;
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x66;
    o->unk30 = 1;
    o->unk2 = 1;
    o->unkC = (void *)func_005B6540;
    if ((menu = (NetWidget *)func_00548050()) == NULL) {
        return;
    }
    menu->unk0 = 1;
    menu->unk1 = 1;
    menu->unk22 = 0x52;
    func_0054F080(0xD, 2, &l->choice);
    menu->unk30 = 1;
    l->choice = 0;
    spawn_menu_widgets_from_table(0x1C, 0, (u8 *)&l->choice, 3);
    o = (NetWidget *)func_00548050();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x64;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    func_00552740();
}

void func_005B5330(u8 *o) {
    if (D_0062E777[0] != 0) {
        if (((s8 *)o)[3] == 0) {
            *(s16 *)(o + 0x22) = BY_GAME(0x36, 0x38);
        } else {
            *(s16 *)(o + 0x22) = BY_GAME(0x38, 0x3A);
        }
    } else {
        if (((s8 *)o)[3] == 0) {
            *(s16 *)(o + 0x22) = BY_GAME(0x35, 0x37);
        } else {
            *(s16 *)(o + 0x22) = BY_GAME(0x37, 0x39);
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

/* match: static in the same file, so its callers keep the step pointer in a1 across the call. */
static s8 func_005B68A0() {
    return D_0062F1D7[0];
}

void func_005B7530(u8 *, s8 *);
void func_005B7590(u8 *, s8 *);

void func_00542E70(void);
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

/* a friend screen's menu state */
typedef struct {
    s8 screen;                      /* 0x00 */
    s8 step;                        /* 0x01 */
    s8 sub;                         /* 0x02 */
    u8 unk3[3];
    s8 cursor;                      /* 0x06 */
    u8 unk7[4];
    u8 unkB;
    u8 unkC;
    u8 unkD[0x18 - 0xD];
    s32 wait;                       /* 0x18 */
} NetFriendMenu;
s32 func_005B8930();
s32 input_pressed(s32);
void func_001B6F00(s32);
extern s8 D_0062E673[];

/* The friend screen's four-entry menu: 0x20 opens the chosen entry after 8 frames (the third and fourth only when
   func_005B8930 allows), 0x10 leaves with -2; -1 meanwhile. */
s32 func_005B6B00(u8 *w, NetFriendMenu *m) {
    switch (m->step) {
    case 0:
        m->unkC = 0;
        cursor_nav_byte(&m->cursor, 3, 3);
        if (input_pressed(0x20) != 0) {
            if ((m->cursor == 2 || m->cursor == 3) && func_005B8930(w) == 0) {
                func_001B6F00(5);
            } else {
                m->step++;
                m->sub = 0;
                m->unkB = 1;
                m->wait = 8;
                func_001B6F00(1);
            }
        } else if (input_pressed(0x10) != 0) {
            func_001B6F00(2);
            return -2;
        }
        break;
    case 1:
        m->wait--;
        if (m->wait < 0) {
            switch (m->cursor) {
            case 0:
                m->screen = 2;
                m->step = 0;
                m->sub = 0;
                break;
            case 1:
                m->screen = 3;
                m->step = 0;
                m->sub = 0;
                break;
            case 2:
                m->screen = 4;
                m->step = 0;
                m->sub = 0;
                D_0062E673[0] = 1;
                break;
            case 3:
                m->screen = 5;
                m->step = 0;
                m->sub = 0;
                break;
            }
        }
        break;
    }
    return -1;
}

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
        func_005B7530(w, p);
        break;
    case 1:
        func_005B7590(w, p);
        break;
    }
    return -1;
}

void SoftKeyboard_pos_set(f32, s16);
void func_00553470(s32, u8, u16, char *);

void func_005B7530(u8 *w, s8 *step) {
    step[1]++;
    step[2] = 0;
    SoftKeyboard_pos_set(76.0f, 0x118);
    func_00553470(1, 6, 6, (char *)w + 0xF0A);
}

void func_005B7720();
void func_005B7750();
void func_005B7880();
void func_005B7970();
void func_005B7D30();

s32 func_00553820();

void func_005B7590(u8 *w, s8 *step) {
    s32 i;
    NetPadState *pad = &D_0062DCD0;
    s32 r = func_00553820(w + 0xF0A, pad->unk0, pad->unk8 | pad->unk10);

    switch ((s8)r) {
    case 0:
        break;
    case 1:
        memset(w + 0xF12, 0, 0x14);
        i = func_005BA240((NetListName *)tmp_friend_data, 0x32, (char *)w + 0xF0A);
        if (i != -1) {
            strncpy((char *)w + 0xF12, (char *)&((NetListName *)tmp_friend_data)[i].name[8], 0x10);
        }
    case -1:
        step[0] = 1;
        step[1] = 0;
        step[2] = 0;
        SoftKeyboard_exit();
        break;
    }
}

s32 func_005B7680(void *w, s8 *p) {
    switch (p[1]) {
    case 0:
        func_005B7720();
        break;
    case 1:
        func_005B7750();
        break;
    case 2:
        func_005B7880();
        break;
    case 3:
        func_005B7970();
        break;
    case 4:
        func_005B7D30();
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

s32 input_pressed_L(void);
s32 input_pressed_R(void);
void func_00550F40();
void func_005B8970(NetFrontWork *);
extern u8 D_0062DCEA[], D_0062DCEB[];

void func_005B7970(s8 *w, s8 *p) {
    switch (p[2]) {
    case 0:
        p[2]++;
        w[0x43C] = 1;
        w[0x43F] = 0;
        *(s32 *)(p + 0x18) = 0x10;
        func_00550F40(-0x7A, w + 0x43C);
        break;
    case 1:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[2]++;
        }
        break;
    case 2:
        if (input_pressed(0x40004) != 0 || D_0062DCEA[0] == 'P' || (D_0062DCEA[0] == '+' && (D_0062DCEB[0] & 0x22) != 0)) {
            if (w[0x43C] != 0) {
                func_001B6F00(0);
            }
            w[0x43C] = 0;
        } else if (input_pressed(0x80008) != 0 || D_0062DCEA[0] == 'O' || D_0062DCEA[0] == '+') {
            if (w[0x43C] == 0) {
                func_001B6F00(0);
            }
            w[0x43C] = 1;
        } else if (input_pressed_L() != 0) {
            p[2]++;
            w[0x43F] = 1;
            *(s32 *)(p + 0x18) = 8;
            func_001B6F00(1);
        } else if (input_pressed_R() != 0) {
            p[1] = 1;
            p[2] = 0;
            func_001B6F00(2);
            func_00551170(0x4C);
        }
        break;
    case 3:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) < 0) {
            p[2]++;
            w[0x43F] = 0;
            *(s32 *)(p + 0x18) = 6;
            func_00551170(0x4C);
        }
        break;
    case 4:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) < 0) {
            if (w[0x43C] != 0) {
                p[1] = 1;
                p[2] = 0;
            } else {
                p[2] = 5;
                *(s32 *)(p + 0x18) = 0x4C;
                func_00550EC0(0x5C);
            }
        }
        break;
    case 5:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[2]++;
            func_005B8970((NetFrontWork *)w);
        }
        break;
    case 6:
        switch ((s8)func_005B68A0(0)) {
        case 0:
            break;
        case 1:
            p[2] = 7;
            *(s32 *)(p + 0x18) = 6;
            func_00551170(0x4C);
            break;
        case 2:
            p[2] = 8;
            *(s32 *)(p + 0x18) = 6;
            func_00551170(0x4C);
            break;
        }
        break;
    case 7:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[2] = 9;
            *(s32 *)(p + 0x18) = 0x4C;
            func_005510F0(0x14, w + 0x5C8);
        }
        break;
    case 8:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[2]++;
            *(s32 *)(p + 0x18) = 0x4C;
            func_00550EC0(0x73);
        }
        break;
    case 9:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[2]++;
            *(s32 *)(p + 0x18) = 6;
            func_00551170(0x4C);
        }
        break;
    case 10:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[1] = 1;
            p[2] = 0;
        }
        break;
    }
}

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

void func_005B7EC0(u8 *w, s8 *p) {
    switch ((s8)func_005B68A0(0)) {
    case 0:
        break;
    case 1:
        p[1] = 3;
        p[2] = 0;
        *(s32 *)(p + 0x18) = 6;
        func_00551170(0x4C);
        func_001B6F00(5);
        break;
    case 2:
        p[1] = 2;
        p[2] = 0;
        *(s32 *)(p + 0x18) = 6;
        func_00551170(0x4C);
        func_001B6F00(4);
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

typedef struct { s8 unk0; s8 unk1; s8 unk2; u8 unk3[0x15]; s32 unk18; } NetStepT;

void func_005B7F80(u8 *w, s8 *step) {
    NetStepT *p = (NetStepT *)step;

    switch (p->unk2) {
    case 0:
        p->unk18--;
        if (p->unk18 <= 0) {
            p->unk2++;
            p->unk18 = 0x4C;
            /* match: w is passed as a third argument, which func_005510F0 does not read */
            func_005510F0(0x14, (s32)w + 0x5C8, w);
        }
        break;
    case 1:
        p->unk18--;
        if (p->unk18 <= 0) {
            p->unk0 = 1;
            p->unk1 = 0;
            p->unk2 = 0;
            func_00551170(0x4C);
        }
        break;
    }
}

void func_005B8150();
void func_005B81C0();
void func_005B82F0();
void func_005B8340();
void func_005B8380();
void func_005B8400();
void func_005B8510();

s32 func_005B8030(void *w, s8 *p) {
    switch (p[1]) {
    case 0:
        func_005B8150();
        break;
    case 1:
        func_005B81C0();
        break;
    case 2:
        func_005B82F0();
        break;
    case 3:
        func_005B8340();
        break;
    case 4:
        func_005B8380();
        break;
    case 5:
        func_005B8400();
        break;
    case 6:
        func_005B8510();
        break;
    }
    return -1;
}

/* match: static in the same file, so func_005B8150 keeps the step pointer in a2 across the call. The step is
 * passed but not read. */
static s32 func_005B80E0(NetFrontWork *w, s8 *step) {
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

void func_005B8150(NetFrontWork *w, s8 *step) {
    step[1]++;
    step[2] = 0;
    step[6] = 0;
    step[0xC] = 1;
    if (func_005B80E0(w, step) == 0) {
        spawn_menu_widgets_from_table(0x15, 1, (u8 *)step + 6, 2);
    } else {
        spawn_menu_widgets_from_table(0x13, 1, (u8 *)step + 6, 2);
    }
}

void func_005B81C0(NetFrontWork *w, s8 *step) {
    if (step[6] == 0) {
        if (input_pressed(0x80008) != 0) {
            step[6] = 1;
            func_001B6F00(0);
        }
    } else {
        if (input_pressed(0x40004) != 0) {
            step[6] = 0;
            func_001B6F00(0);
        }
    }
    if (input_pressed_L() != 0) {
        if (step[6] == 0) {
            if (func_005B80E0(w, step) != 0) {
                step[1]++;
                step[2] = 0;
                func_001B6F00(1);
                *(s32 *)(step + 0x18) = 8;
            } else {
                func_001B6F00(5);
            }
        } else {
            step[1] = 5;
            step[2] = 2;
            func_001B6F00(1);
            *(s32 *)(step + 0x18) = 8;
        }
    } else if (input_pressed_R() != 0) {
        if (step[6] == 0) {
            step[6] = 1;
            func_001B6F00(2);
        }
    }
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

void cnLBS_Get_ServerMessage(void *);

void func_005B8380(u8 *w, s8 *p) {
    switch ((s8)func_005B68A0(0)) {
    case 0:
        break;
    case 1:
        p[1] = 5;
        p[2] = 0;
        *(s32 *)(p + 0x18) = 6;
        func_00551170(0x4C);
        break;
    case 2:
        p[1] = 6;
        p[2] = 0;
        break;
    }
}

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

/* match: the count read through a byte view, so the stores through w reload it */
extern u8 D_0062EB05[];
extern s8 D_0062EB06[];
extern s16 D_005E9C1C[], D_005E9C20[];

/* The friend list's cursor widgets (w->unk3 0: the arrow, 1: the lit arrow, 2 and up: the row marks), while the list
   has entries (D_0062EB05); D_0062EB06 is the row chosen. */
extern void *D_005DDD14[];
extern s8 D_0062EB06[];
extern s16 D_005E9C10[];
extern char **D_005DE1FC[], **D_005DE200[];
extern char D_005FA7D8[], D_005FA7E0[], D_005FA7E8[];
void draw_displaylist_entry(void *, char *);
int sprintf(char *, const char *, ...);
void *memset(void *, s32, u32);
char *strncpy(char *, const char *, int);
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void func_00542BF0(s32, s32, s8, void *);

/* The friend list: its title (D_005DDD14) and up to 7 rows of name, comment, number and the friend's s32 at 0x18,
   from row D_0062EB00[7], the chosen one (D_0062EB06) lit. */
void func_005B9040(void) {
    u8 *title = D_005DDD14[0];
    char buf[0x80];
    s32 i;
    s8 *list = (s8 *)D_0062EB00;
    s16 *y;

    draw_displaylist_loop(title);
    sprintf(buf, D_005FA7D8, *(char **)(title + 0x38), list[5], *(char **)(title + 0x44));
    draw_displaylist_entry(title + 0x30, buf);
    ui_draw_set_size(0x12);
    ui_draw_set_color(0);
    if (list[5] == 0) {
        func_00542BF0(0xF8, 0xC8, 0, D_005DE1FC[0][0]);
        return;
    }
    for (i = 0; i < 7; i++) {
        if (list[5] >= 7 || i < list[5]) {
            ui_draw_set_color(0x10);
            memset(buf, 0, 0x40);
            strncpy(buf, ((NetFriendRow *)tmp_friend_data)[i + list[7]].name, 8);
            y = &D_005E9C10[i];
            func_00542BF0(0x70, *y, 0, buf);
            ui_draw_set_color(0x11);
            memset(buf, 0, 0x40);
            strncpy(buf, ((NetFriendRow *)tmp_friend_data)[i + list[7]].comment, 0x10);
            func_00542BF0(0xD8, *y, 0, buf);
            if (D_0062EB06[0] == i) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
            sprintf(buf, D_005FA7E0, i + 1 + list[7]);
            func_00542BF0(0x40, *y, 0, buf);
            sprintf(buf, D_005FA7E8, ((NetFriendRow *)tmp_friend_data)[i + list[7]].unk18, (s8 *)D_005DE200[0][0]);
            func_00542BF0(0x1F2, *y, 0, buf);
        }
    }
}

void func_005B9290(NetWidget *w) {
    if (*(s8 *)D_0062EB05 != 0) {
        switch (w->unk3) {
        case 0:
            w->unk28 = D_005E9C20[D_0062EB06[0]];
            w->unk1 = 1;
            break;
        case 1:
            if (w->unk4 == 0) {
                w->unk24 |= 0x400;
                w->unk2C = 0xFF804000;
                w->unk3A = 1;
                w->unk4++;
            }
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->unk40 = w->unk40 - w->unk3A;
            w->unk40 &= 0x3F;
            w->unk28 = D_005E9C20[D_0062EB06[0]];
            w->unk1 = 1;
            break;
        default:
            w->unk28 = D_005E9C1C[w->unk3];
            if (w->unk3 - 2 == D_0062EB06[0]) {
                w->unk1 = 0;
            } else {
                w->unk1 = 1;
            }
            if (w->unk3 - 2 >= *(s8 *)D_0062EB05) {
                w->unk1 = 0;
            }
            break;
        }
        w->unk26 = 0x28;
        w->unk42 = 0;
    } else {
        w->unk1 = 0;
    }
}

void func_005B93E0(s8 *w) {
    s8 *sel = (s8 *)D_0062EB00;
    s32 n;

    if (w[4] == 0) {
        *(s32 *)(w + 0x2C) = 0x32003CFF;
        w[4]++;
    }
    w[1] = 0;
    n = w[3];
    if (n == 0) {
        if (sel[0] == 3 && sel[1] == 1) {
            w[1] = 1;
        }
    } else if ((s8)n == 2) {
        if (sel[0] == 4 && sel[1] == 2 && sel[2] == 1) {
            w[1] = 1;
        }
    }
}

void func_005B9490(void) {
    D_0023C1D0 = 0;
    D_0023C1CC = 0;
}

extern s32 D_0023C1D0, D_0023C1CC;
void func_005B9680();

s32 func_005B94A0(s8 *w) {
    switch (D_0023C1D0) {
    case 0:
        w[0x456] = 0;
        if (w[0] == 4) {
            timeout_counter_reset();
            w[0x42B] = 0x17;
            func_0055FA80(0, func_005B9680);
            D_0023C1D0++;
        } else {
            w[0x456] = 1;
            return 2;
        }
        break;
    case 1:
        timeout_counter_tick((NetFrontWork *)w);
        break;
    case 2:
        return D_0023C1CC;
    }
    return 0;
}

void func_005B9610();

s32 func_005B9550(s8 *w) {
    switch (D_0023C1D0) {
    case 0:
        if (w[0] == 4) {
            timeout_counter_reset();
            w[0x42B] = 0x16;
            func_0055FA80(1, func_005B9610);
            D_0023C1D0++;
        } else {
            w[0x456] = 1;
            return 2;
        }
        break;
    case 1:
        timeout_counter_tick((NetFrontWork *)w);
        break;
    case 2:
        w[0x456] = 1;
        return D_0023C1CC;
    }
    return 0;
}

/* The answer to request 0x16: counts it, noting whether it worked. */
void func_005B9610(NetResult res) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == 0x16) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0023C1D0++;
            D_0023C1CC = 1;
        } else {
            D_0023C1D0++;
            D_0023C1CC = -1;
        }
    }
}

/* The answer to request 0x17, counted the same way. */
void func_005B9680(NetResult res) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == 0x17) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0023C1D0++;
            D_0023C1CC = 1;
        } else {
            D_0023C1D0++;
            D_0023C1CC = -1;
        }
    }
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

#ifdef VERSION_F2
void func_005B9750(s8 *w) {
    if (w[0] == 0xC) {
        w[0xE] = 3;
        w[0xF] = 0;
        w[0x10] = 0;
        w[0x11] = 0;
        w[0x8FF] = 0;
        w[0x900] = w[0x44C];
        w[0x901] = 0;
        func_00548020();
    } else if (w[0] == 4) {
        w[0xE] = 0;
        w[0xF] = 6;
        w[0x10] = 0;
        w[0x11] = 0;
    } else {
        if (w[0x1043] != 0) {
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
#else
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
#endif

extern char D_0062FC0C[];
s32 strncmp(const char *, const char *, u32);
s32 strcmp(const char *, const char *);

void func_005B98C0(u8 *);
s32 func_005B9B20(u8 *);

void func_005B97E0(u8 *w) {
    switch (*(s8 *)(w + 0xE)) {
    case 0:
        w[0xE] = 1;
        func_005B98C0(w);
        break;
    case 1:
        if (func_005B9B20(w) == 0) {
            w[1] = 0;
            if (*(s8 *)w == 0xE) {
                w[0xE] = 3;
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x11] = 0;
                w[0x8D6] = 0;
                w[0x8D7] = *(s8 *)(w + 0x448);
                w[0x8D8] = 0;
            } else if (*(s8 *)w == 4) {
                w[0xE] = 0;
                w[0xF] = 6;
                w[0x10] = 0;
                w[0x11] = 0;
            } else {
                if (*(s8 *)(w + 0xFA6) != 0) {
                    w[0xE] = 4;
                } else {
                    w[0xE] = 0;
                }
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x11] = 0;
            }
        }
        break;
    }
}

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

extern u8 D_31F843[];
void cnLBS_Get_GameServerAddress(u32 *, u16 *);
s32 connect_ps2(u32, u16, s32);

void func_005BBCD0(void) {
    u32 addr;
    u16 port;

    if (--D_0023C1F8.b <= 0) {
        D_0023C1F8.c++;
        D_0023C1F8.b = 0;
        if (D_0023C1F8.c > 3) {
            D_0023C1F8.a = 0x63;
            D_0023C1F8.b = 0;
            D_31F843[0] = 5;
            D_0023C1F8.c = 0;
        } else {
            cnLBS_Get_GameServerAddress(&addr, &port);
            if ((D_0031E814[0] = connect_ps2(addr, port, 0)) < 0) {
                D_0023C1F8.b = 0x12C;
            } else {
                D_0023C1F8.a++;
                D_0023C1F8.b = 0x12C;
            }
        }
    }
}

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

/* one entry of the connection settings' account list (0x14 bytes) */
typedef struct {
    char name[0x10];
    u16 used;                       /* 0x10 */
    u8 unk12[2];
} NetAccount;
extern NetAccount D_008B8FD0[];
extern u8 D_008B8EE0[], D_008B90A4[], D_008B90A6[], D_008B90AC[], D_0068BA70[];
int strncmp(const char *, const char *, u32);

/* Takes the account D_008B90A4 picks: 0 when it is unused or (with D_008B90A6) already in the list at D_008B8F00, else
   copies it (to D_008B8EE0) and its settings (to D_008B90AC) and returns 1. */
s32 func_005BC860(void) {
    s32 i;

    if (D_008B8FD0[D_008B90A4[0]].used != 0) {
        if (D_008B90A6[0] != 0) {
            for (i = 0; i < (u8)D_0023C1E0; i++) {
                if (strncmp(((NetAccount *)D_008B8F00)[i].name, D_008B8FD0[D_008B90A4[0]].name, 0xC) == 0) {
                    return 0;
                }
            }
        }
        memcpy(D_008B8EE0, &D_008B8FD0[D_008B90A4[0]], sizeof(NetAccount));
        memcpy(D_008B90AC, D_0068BA70 + D_008B90A4[0] * 0x104 + 0xD, 0x40);
        return 1;
    }
    return 0;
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

#ifdef VERSION_F2
extern s32 D_0062E34C[];
#endif
void func_005BCE10(s8 *arg0) {
    *arg0 += 1;
#ifdef VERSION_F2
    D_0023C1E4 = D_0062E34C[0];
#else
    D_0023C1E4 = 0x4650;
#endif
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
#ifndef VERSION_F2
        func_00542DD0();
#endif
        func_00548020();
        func_005BCA60();
        break;
    }
}

typedef struct { s16 id; u8 unk2[6]; void (*fn)(void); } NetNodeDef;
extern NetNodeDef D_005E9C90[];
void spawn_room_header_widget(s32);

extern s8 D_006A7CD0[][2];
extern s8 D_0023C1DC;
extern char D_008B5BB0[];
extern s8 D_008B90A3[];
s32 atoi(const char *);
s32 input_pressed(s32);
void func_001B6F00(s32);

/* The mail folder menu (D_0023C1DC folders listed in D_006A7CD0): 0x20 opens the chosen one when it holds mail
   (its count at D_008B5BB0 + 0x266C), 0x10 goes back; answers 0 once opened, -2 on leaving, -1 meanwhile. */
s32 func_005BD590(s8 *screen, s8 *state) {
    NetFrontWork *w = (NetFrontWork *)screen;
    NetFriendMenu *m = (NetFriendMenu *)state;

    (*(s16 *)(state + 0x14))++;
    switch (m->step) {
    case 0:
        cursor_nav_byte(&m->cursor, (u8)(*(s32 *)&D_0023C1DC - 1), 1);
        if (input_pressed(0x20) != 0) {
            if (atoi(D_008B5BB0 + D_006A7CD0[m->cursor][1] * 0x21 + 0x266C) != 0) {
                m->step++;
                D_008B90A3[0] = D_006A7CD0[m->cursor][0];
                func_001B6F00(1);
                w->unk450 = 0;
                m->wait = 8;
            } else {
                func_001B6F00(2);
            }
        } else if (input_pressed(0x10) != 0) {
            m->screen = 4;
            m->step = 0;
            func_001B6F00(2);
        }
        break;
    case 1:
        m->wait--;
        if (m->wait < 0) {
            return 0;
        }
        break;
    case 2:
        m->wait--;
        if (m->wait < 0) {
            return -2;
        }
        break;
    }
    return -1;
}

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

void func_823FD0(void);
void func_823FF0(s8, u8, s8, u8 *, u8 *);
extern s16 D_008B90A8[];
extern s8 D_008B90AA[], D_008B90A7[], D_008B90AB[];

void func_005BE060(u8 *w) {
    s32 i;

    func_823FD0();
    for (i = 0; i < w[0x960]; i++) {
        u8 *e = w + i * 0x3A8;

        func_823FF0(i, e[0x1E68], *(s8 *)(e + 0x1E6A), e + 0x1D84, e + 0x1D8C);
    }
    D_008B90A8[0] = *(s16 *)(w + 0x1AC0);
    D_008B90AA[0] = *(s16 *)(w + 0x1AC2);
    D_008B90A7[0] = *(s16 *)(w + 0x1AC4);
    D_008B90AB[0] = *(s16 *)(w + 6);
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
    memset(D_0023C050 + BY_GAME(0x148, 0x14C), 0, 0x514);
    memset(kouhogun, 0, 0x300);
    Kbd_OpenConv();
}

// src: MH1 0x0020C840 (the code of cmd_henkan; calls func_005BE190, func_005BE2A0)
void func_005BE3D0(void) {
    u8 *p = lpSKey + SKO(BY_GAME(0x158, 0x160));
    s8 c;

    if (SKS8(BY_GAME(0x36, 0x3A)) != 0) {
        strcpy((char *)p, D_005FAA90);
        SKS8(BY_GAME(0x458, 0x460)) = 0;
        SKS8(BY_GAME(0x558, 0x560)) = 0;
        SKS32(BY_GAME(0x150, 0x158)) = func_005BE2A0();
    } else {
        if (SKB(BY_GAME(0x2F, 0x33)) == 0 && SKB(BY_GAME(0x158, 0x160)) == 0) {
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
        Han2zen(lpSKey + SKO(BY_GAME(0x158, 0x160)), lpSKey + SKO(BY_GAME(0x258, 0x260)));
        SKS32(BY_GAME(0x150, 0x158)) = apiask_19_Henkan(lpSKey + SKO(BY_GAME(0x258, 0x260)), lpSKey + SKO(BY_GAME(0x458, 0x460)), lpSKey + SKO(BY_GAME(0x558, 0x560)));
    }
    func_005BE190();
    SKS8(BY_GAME(0x358, 0x360)) = 0;
    SKB(BY_GAME(0x2F, 0x33)) = 1;
    SKS8(BY_GAME(0x26, 0x2A)) = 1;
}

int apiask_21_NextKouho();
int apiask_38_FirstHenkanToHira();
void func_005BEA10(void);

// src: MH1 0x0020C980 (the code of cmd_muhenkan; calls func_005BE190, func_005BE2A0, func_005BEA10)
void func_005BE500(void) {
#ifdef VERSION_MH2
    if (SKS8(BY_GAME(0x36, 0x3A)) == 0 && lpSKey[BY_GAME(0x150, 0x158)] == 0) {
#else
    if (SKS8(BY_GAME(0x36, 0x3A)) == 0) {
#endif
        if (SKS32(BY_GAME(0x150, 0x158)) > 1) {
            apiask_38_FirstHenkanToHira(lpSKey + SKO(BY_GAME(0x458, 0x460)), lpSKey + SKO(BY_GAME(0x558, 0x560)));
            func_005BE190();
            SKS32(BY_GAME(0x150, 0x158)) = func_005BE2A0();
            func_005BEA10();
            return;
        }
        if (SKS32(BY_GAME(0x14C, 0x154)) == 1) {
            SKS32(BY_GAME(0x14C, 0x154)) = apiask_21_NextKouho(lpSKey + SKO(BY_GAME(0x458, 0x460)), lpSKey + SKO(BY_GAME(0x558, 0x560)));
            SKS32(BY_GAME(0x150, 0x158)) = func_005BE2A0();
            func_005BEA10();
        }
    }
}

#define SKU16(o) (*(u16 *)(lpSKey + SKO(o)))
int kbd_insert();
#define SKS16(o) (*(s16 *)(lpSKey + SKO(o)))

s32 sk_yn_check(void);
void func_005544F0(void);
void func_005BE3D0(void);
s32 func_005BE2A0(void);

void func_005BE590(void) {
    if (sk_yn_check() == 1 && *(s8 *)(D_0023C050 + 0x3A) == 0) {
        func_005544F0();
        func_001B6F00(1);
    } else {
        func_005BE3D0();
        *(s32 *)(D_0023C050 + BY_GAME(0x154, 0x158)) = func_005BE2A0();
        func_005BEA10();
        func_001B6F00(0);
    }
}

// src: MH1 0x0020CAA0 (the code of kbd_yn_kigou_kakutei)
void func_005BE610(void) {
    int r;

    if (SKS8(BY_GAME(0x458, 0x460)) != 0 && SKB(BY_GAME(0x2F, 0x33)) != 0) {
        r = kbd_insert(lpSKey + SKO(BY_GAME(0x44, 0x4C)), lpSKey + SKO(BY_GAME(0x458, 0x460)), SKU16(BY_GAME(0x2A, 0x2E)), SKU16(BY_GAME(0x3A, 0x3E)));
        SKU16(BY_GAME(0x2A, 0x2E)) = SKU16(BY_GAME(0x2A, 0x2E)) + r;
        memset(lpSKey + SKO(BY_GAME(0x158, 0x160)), 0, 0x100);
        SKB(BY_GAME(0x2F, 0x33)) = 0;
        SKS8(BY_GAME(0x26, 0x2A)) = 0;
        SKS16(BY_GAME(0x2C, 0x30)) = 0;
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

extern s8 D_0062EB7B[];
extern s16 D_0062E774[];
extern s8 D_0062E242[];
extern u8 D_008B90A6[];
void func_005BCAB0(u8 *state);
void func_005BCC70(u8 *state);
void func_005BCE10(s8 *state);
void func_005BCE30(u8 *state);
void func_005BCF80(s8 *state);
void func_005BD010(u8 *state);
void func_005480E0(void);
s32 func_005BD3A0(s8 *screen, s8 *state);
s32 func_005BD4D0(s8 *screen, s8 *state);
s32 func_005BD590(s8 *screen, s8 *state);
s32 txn_state3_recover_resend(s8 *screen, s8 *state);
s32 func_005BD7F0(s8 *screen, s8 *state);
void func_005A8BF0(char *text);

void roomlist_screen_tick(void) {
    u8 *s = D_006A7D60;

    switch ((s8)s[0]) {
    case 0:
        func_005BCAB0(s);
        break;
    case 1:
        func_005BCC70(s);
        break;
    case 2:
        func_005BCE10((s8 *)s);
        break;
    case 3:
        func_005BCE30(s);
        break;
    case 4:
        func_005BCF80((s8 *)s);
        break;
    case 5:
        func_005BD010(s);
        break;
    }
    func_005480E0();
}

s32 txn_substate_dispatch(s8 *state) {
    s8 *screen = D_0062E230;

    switch (state[0]) {
    case 0:
        return func_005BD3A0(screen, state);
    case 1:
        return func_005BD4D0(screen, state);
    case 2:
        return func_005BD590(screen, state);
    case 3:
        return txn_state3_recover_resend(screen, state);
    case 4:
        return func_005BD7F0(screen, state);
    }
    return -1;
}

void enter_screen_mode(int mode) {
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E240[0] = mode;
    D_0062E230[0] = 6;
    D_0062EB7B[0] = mode;
    D_0062E774[0] = -1;
    D_0062E241[0] = 0;
    D_0062E242[0] = 0;
    SoftKeyboard_exit();
    clear_task_busy_flag((u8 *)D_0062E230);
    if ((u8)mode == 7) {
        D_008B90A6[0] = 1;
        cnLbc_Set_NgServerId();
    } else {
        cnLbc_Init_NgServerId();
    }
}

/* 1, after func_005A8BF0 on the text, unless it holds only full-width spaces. */
s32 func_005A8E20(char *text) {
    u16 c;
    s32 i;
    s32 found;
    s32 length;

    length = strlen(text);
    found = 0;
    i = 0;
    for (length /= 2; i < length; i++) {
        c = (u16)((u8)text[i * 2] << 8) | (u8)text[i * 2 + 1];
        if (c != 0x8140) {
            found |= 1;
        }
    }
    if (!found) {
        return 0;
    }
    func_005A8BF0(text);
    return 1;
}

extern s8 D_0023C1DC;
/* Waits about five seconds, cut short by the confirm button after half a second. */
s32 txn_state3_recover_resend(s8 *screen, s8 *state) {
    switch (state[1]) {
    case 0:
        state[1]++;
        *(s32 *)(state + 0x18) = 0x13C;
        func_00550EC0(-0x65);
        break;
    case 1:
        (*(s32 *)(state + 0x18))--;
        if (*(s32 *)(state + 0x18) < 0x11E && input_pressed(0x20) != 0) {
            func_001B6F00(1);
            state[0] = 2;
            state[1] = 0;
            func_00551170(0x4C);
        } else if (*(s32 *)(state + 0x18) < 0) {
            state[0] = 2;
            state[1] = 0;
            func_00551170(0x4C);
        }
        break;
    }
    return -1;
}

s32 func_005BD4D0(s8 *screen, s8 *state) {
    switch (state[1]) {
    case 0:
        state[1]++;
        *(s16 *)(state + 0x14) = 0;
        *(s16 *)(state + 0x16) = 0x15;
        spawn_menu_widgets_from_table(0x20, 0, (u8 *)state + BY_GAME(6, 7), D_0023C1DC);
        break;
    case 1:
        (*(s16 *)(state + 0x14))++;
        if (*(s16 *)(state + 0x16) == 0) {
            screen[BY_GAME(0x450, 0x454)] = 1;
            if (state[4] == 0) {
                state[0]++;
                state[1] = 0;
            } else {
                state[0] = 3;
                state[1] = 0;
                state[4] = 0;
            }
        } else {
            (*(s16 *)(state + 0x16))--;
        }
        break;
    }
    return -1;
}

extern u8 D_0023C0C0;
extern u8 D_0068BA70[];
extern s16 D_005E9C80[][2];
/* Splits the room list into the rooms of kind 1 and kind 2 (kind 3 counts as both) for the two-column list. */
#ifdef VERSION_F2
void build_menu_node_list();
void register_render_callback();
s32 func_005BD3A0(s8 *screen, s8 *state) {
    state[0]++;
    state[7] = 0;
    state[8] = 0;
    screen[0x454] = 0;
    func_00548020();
    build_menu_node_list();
    register_render_callback();
    return -1;
}
#else
s32 func_005BD3A0(s8 *screen, s8 *state) {
    s32 count = 0;
    s32 i;
    s32 kind;
    u8 total;

    state[0]++;
    state[6] = 0;
    state[7] = 0;
    screen[0x450] = 0;
    *(s32 *)&D_0023C1DC = 0;
    for (i = 0; i < D_0023C0C0; i++) {
        kind = *(s32 *)(D_0068BA70 + i * 0x104 + 0x100);
        if (kind == 1 || kind == 3) {
            D_006A7CD0[count][0] = 0;
            D_006A7CD0[count][1] = i;
            count++;
        }
    }
    total = D_0023C0C0;
    for (i = 0; i < total; i++) {
        kind = *(s32 *)(D_0068BA70 + i * 0x104 + 0x100);
        if (kind == 2 || kind == 3) {
            D_006A7CD0[count][0] = 1;
            D_006A7CD0[count][1] = i;
            count++;
        }
    }
    *(s32 *)&D_0023C1DC = count;
    func_00548020();
    build_menu_node_list();
    register_render_callback();
    return -1;
}
#endif

/* Places the cursor beside the player in slot w[2]. */
void func_005BB280(s8 *w) {
    u8 *slot;
    u8 *row;

    switch (w[4]) {
    case 0:
        w[4]++;
    case 1:
        if (D_00630E54[(u8)w[2] * 0x3A8] == 0) {
            w[1] = 0;
        } else {
            w[1] = 1;
            slot = (u8 *)D_0062E230 + (u8)w[2] * 0x3A8;
            row = slot + BY_GAME(0x2C40, 0x2E88);
            if (*(s16 *)(slot + BY_GAME(0x2D0A, 0x2F52)) == 0) {
                *(s16 *)(w + 0x22) = *(s16 *)(row + 0xC8) + BY_GAME(0xB9, 0xCE);
            } else {
                *(s16 *)(w + 0x22) = BY_GAME(0xC1, 0xD6);
            }
        }
        *(s16 *)(w + 0x26) = D_005E9C80[(u8)w[2]][0];
        *(s16 *)(w + 0x28) = D_005E9C80[(u8)w[2]][1];
        break;
    }
}

extern s8 D_0062EBAE[];
void func_005B8400(u8 *screen, s8 *state) {
    switch (state[2]) {
    case 0:
        (*(s32 *)(state + 0x18))--;
        if (*(s32 *)(state + 0x18) <= 0) {
            state[2]++;
            *(s32 *)(state + 0x18) = 0x88;
            func_005510F0(0x14, screen + 0x5C8);
        }
        break;
    case 1:
        (*(s32 *)(state + 0x18))--;
        if (*(s32 *)(state + 0x18) <= 0) {
            state[2] = 2;
            func_00551170(0x4C);
        }
        break;
    case 2:
        (*(s32 *)(state + 0x18))--;
        if (*(s32 *)(state + 0x18) <= 0) {
            state[2]++;
            D_0062E673[0] = 1;
        }
        break;
    case 3:
        state[0] = 1;
        state[1] = 0;
        state[2] = 0;
        state[6] = 3;
        spawn_menu_widgets_from_table(0x10, 0, state + 6, 4);
        break;
    }
}

extern s16 D_0023C1C4;
extern s16 D_0023C1C8;
extern u8 *D_0023B7F8[2];
extern s16 D_005E9BE0[][2];
/* Sizes and places a scroll bar for D_0023C1C4 entries, six to a page, scrolled to D_0023C1C8. */
void func_005B6670(u8 *w) {
    s32 count;
    s32 over;
    f32 length;
    f32 step;

    *(s16 *)(w + 0x26) = 0x240;
    *(s16 *)(w + 0x28) = 0xEE;
    *(s16 *)(w + 0x22) = BY_GAME(0x66, 0x6A);
    *(u16 *)(w + 0x24) |= 0x200;
    *(s16 *)(w + 0x3C) = 0x10;
    count = D_0023C1C4;
    length = 84.0f * (count < 6 ? 1.0f : 5.0f / count);
    over = count - 5;
    if (over <= 0) {
        step = 0.0f;
    } else {
        step = (84.0f - length) / over;
    }
    *(s16 *)(w + 0x28) = (s16)(step * D_0023C1C8) + 0xEE;
    *(s16 *)(w + 0x3E) = length;
    if (*(s16 *)(w + 0x3E) < 2) {
        *(s16 *)(w + 0x3E) = 2;
    }
}

/* Types a name with the soft keyboard; confirming or cancelling closes it. */
void func_005B7880(u8 *screen, s8 *state) {
    switch (state[2]) {
    case 0:
        state[2]++;
        SoftKeyboard_pos_set(76.0f, 0x118);
        func_00553470(0, 0, 0x60, (char *)screen + 0xF26);
        break;
    case 1:
        switch ((s8)func_00553820(screen + 0xF26, D_0062DCD0.unk0, D_0062DCD0.unk8 | D_0062DCD0.unk10)) {
        case 0:
            break;
        case 1:
        case -1:
            state[1] = 0;
            state[2] = 0;
            D_0062E673[0] = 1;
            SoftKeyboard_exit();
            func_001B6F00(1);
            break;
        }
        break;
    }
}

/* Makes the room header's widgets from the list of its kind, which ends with a negative entry. */
void func_005B8CE0(u8 *unused, int kind) {
    u8 *entry = D_0023B7F8[kind];
    u8 *w;

    while (*(s16 *)entry >= 0) {
        w = func_00548050();
        if (w == 0) {
            return;
        }
        w[0] = 1;
        w[1] = 1;
        *(s16 *)(w + 0x22) = *(s16 *)entry;
        *(s32 *)(w + 0xC) = *(s32 *)(entry + 8);
        w[3] = *(s8 *)(entry + 5);
        *(s16 *)(w + 0x26) = D_005E9BE0[*(s16 *)(entry + 2)][0];
        *(s16 *)(w + 0x28) = D_005E9BE0[*(s16 *)(entry + 2)][1];
        entry += 0xC;
    }
    switch (kind) {
    case 0:
        spawn_room_header_widget(0x12);
        break;
    case 1:
        spawn_room_header_widget(9);
        break;
    }
    func_00552740();
}

void *memcpy(void *, const void *, int);
void func_00543AC0();
void func_005BBD90(void);
void func_005BBEC0(void);
void apiask_37_FirstHenkanToKata();
extern u8 *D_005E9F60[];
extern s16 D_005E9F78[][2];
u8 *alloc_menu_widget_obj();
/* Appends a received chunk to the slot with this name, starting the slot's state by whether more follows. */
void func_005B30A0(u8 *msg) {
    u8 *row = (u8 *)(D_003065F4[0] + BY_GAME(0xD8588, 0xC3048));
    s32 i = 0;
    s32 found = -1;
    u8 *body;
    s32 length;
    u8 *to;

    for (; i < 4; i++, row += 0x820) {
        if (strcmp((char *)row + 4, (char *)msg) == 0) {
            found = i;
            break;
        }
    }
    if (found >= 0) {
        body = msg + 8;
        if (*(s32 *)(msg + 0xC) != 0) {
            row[1] = 2;
        } else {
            row[1] = 4;
            row[3] = 1;
        }
        length = *(s32 *)(body + 8);
        *(s32 *)(row + 0x1C) += length;
        to = row + 0x20;
        to += *(s32 *)(row + 0x18);
        *(s32 *)(row + 0x18) += length;
        memcpy(to, body + 0xC, length);
    }
}

void func_005B6DB0(u8 *screen, s8 *state) {
    if (state[5] != 0) {
        func_00543AC0(state + 7, state + 6, (u8)state[5], 7, 0);
        cursor_nav_byte(state + 8, 1, 3);
    }
    if (state[5] != 0 && input_pressed(0x20) != 0) {
        state[1]++;
        state[2] = 0;
        state[0xB] = 1;
        *(s32 *)(state + 0x18) = 8;
        func_001B6F00(1);
    } else if (input_pressed(0x10) != 0) {
        func_001B6F00(2);
        state[0] = 1;
        state[1] = 0;
        state[2] = 0;
        state[6] = 0;
        func_00548020();
        func_005B8CE0(screen, 0);
        spawn_menu_widgets_from_table(0x10, 0, state + 6, 4);
    }
}

/* A three-way choice: confirm picks one, cancel jumps to the third. */
void func_005B7750(u8 *screen, s8 *state) {
    switch (state[2]) {
    case 0:
        cursor_nav_byte(state + 6, 2, 3);
        if (input_pressed(0x20) != 0) {
            state[2]++;
            state[0xB] = 1;
            *(s32 *)(state + 0x18) = 8;
            func_001B6F00(1);
        } else if (input_pressed(0x10) != 0) {
            if (state[6] != 2) {
                func_001B6F00(2);
                state[6] = 2;
            }
        }
        break;
    case 1:
        (*(s32 *)(state + 0x18))--;
        if (*(s32 *)(state + 0x18) < 0) {
            switch (state[6]) {
            case 1:
                state[1] = 2;
                state[2] = 0;
                state[3] = 0;
                break;
            case 0:
                state[1] = 3;
                state[2] = 0;
                state[3] = 0;
                break;
            case 2:
                state[1] = 4;
                state[2] = 0;
                state[3] = 0;
                break;
            }
        }
        break;
    }
}

/* The step named by D_0023C1F8: 1 once the sixth has finished. */
s32 func_005BBB90(void) {
    switch (*(s16 *)&D_0023C1F8) {
    case 0:
        func_005BBC90();
        break;
    case 1:
        func_005BBCD0();
        break;
    case 2:
        func_005BBD90();
        break;
    case 3:
        func_005BBE70();
        break;
    case 4:
        func_005BBEC0();
        break;
    case 5:
        func_005BC0B0();
        break;
    case 6:
        func_005BC0C0();
        return 1;
    case 99:
        func_005BC0D0();
        return 0;
    }
    return 0;
}

/* After a kana-to-katakana conversion, steps through the candidates until one reads differently. */
void func_005BE190(void) {
    char typed[0x100];
    char converted[0x100];
    s32 i;

    if ((s8)D_0023C050[0x3A] != 0) {
        return;
    }
    strcpy(typed, (char *)D_0023C050 + BY_GAME(0x45C, 0x460));
    apiask_37_FirstHenkanToKata(D_0023C050 + BY_GAME(0x45C, 0x460), D_0023C050 + BY_GAME(0x55C, 0x560));
    *(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) = apiask_21_NextKouho(D_0023C050 + BY_GAME(0x45C, 0x460), D_0023C050 + BY_GAME(0x55C, 0x560));
    strcpy(converted, (char *)D_0023C050 + BY_GAME(0x45C, 0x460));
    if (strcmp((char *)D_0023C050 + BY_GAME(0x45C, 0x460), typed) != 0 && *(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) != 0) {
        for (i = 0; i < 0x100; i++) {
            *(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) = apiask_21_NextKouho(D_0023C050 + BY_GAME(0x45C, 0x460), D_0023C050 + BY_GAME(0x55C, 0x560));
            if (strcmp((char *)D_0023C050 + BY_GAME(0x45C, 0x460), typed) == 0) {
                break;
            }
            if (*(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) == 0) {
                break;
            }
            if (strcmp((char *)D_0023C050 + BY_GAME(0x45C, 0x460), converted) == 0) {
                *(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) = 0;
                break;
            }
        }
    }
}

/* Makes screen kind's widgets from its list, which ends with a negative entry. */
void func_005BFC60(s32 unused, s32 kind) {
    u8 *entry;
    u8 *w;
    s32 place;

    func_00548020();
    for (entry = D_005E9F60[kind]; *(s16 *)entry >= 0; entry += 0xC) {
        w = alloc_menu_widget_obj(entry);
        if (w == 0) {
            return;
        }
        w[2] = kind;
        place = *(s16 *)(entry + 2);
        if ((place & 0x80) == 0) {
            *(s16 *)(w + 0x26) = D_005E9F78[place][0];
            *(s16 *)(w + 0x28) = D_005E9F78[*(s16 *)(entry + 2)][1];
        } else {
            w[0x38] = place & 0x7F;
        }
    }
    if (kind == 0) {
        spawn_room_header_widget(0x16);
    } else {
        spawn_room_header_widget(kind + 0x16);
    }
    func_00552740();
}

extern s32 D_0062EB80[];
int sprintf(char *, const char *, ...);
extern char D_005FA5D0[];
extern void **D_005DE2D4[];
extern void **D_005DE2D0[];
extern s16 D_0023B7E8[2][2];
extern s16 D_0023B7F0;
/* Draws the time left, up to 99:59, with its label while more than ten seconds remain and another after. */
void func_005B4780(s8 *w) {
    char text[0x40];
    s32 time;
    s32 minutes;

    switch (w[4]) {
    case 0:
        w[1] = 0;
        w[4]++;
    case 1:
        time = D_0062EB80[0];
        minutes = time / 60;
        if (minutes > 99) {
            minutes = 99;
        }
        sprintf(text, D_005FA5D0, minutes, time % 60);
        ui_draw_set_color(0);
        ui_draw_set_size(0x10);
        if (D_0062EB80[0] > 10) {
            func_00542BF0(0x1E8, 0x20, 1, text);
            func_00542BF0(0x1B8, 0x20, 1, *D_005DE2D4[0]);
        } else if (D_0062EB80[0] <= 10 && D_0062EB80[0] != 0) {
            func_00542BF0(0x1B8, 0x20, 1, *D_005DE2D0[0]);
        }
        break;
    }
}

/* Places a mark beside slot w[2], and for slot 1 sizes its scroll bar, nine entries to a page. */
void func_005B6540(u8 *w) {
    s32 count;
    s32 over;
    f32 length;
    f32 step;

    *(s16 *)(w + 0x26) = D_0023B7E8[w[2]][0];
    *(s16 *)(w + 0x28) = D_0023B7E8[w[2]][1];
    if (w[2] != 0) {
        *(u16 *)(w + 0x24) |= 0x200;
        *(s16 *)(w + 0x3C) = D_0023B7F0;
        count = D_0062EBAA[0];
        length = (s32)(160.0f * (count < 10 ? 1.0f : 9.0f / count));
        over = count - 9;
        if (over <= 0) {
            step = 0.0f;
        } else {
            step = (160.0f - length) / over;
        }
        *(s16 *)(w + 0x28) = (s16)(step * D_0062EBAE[0]) + 0x90;
        *(s16 *)(w + 0x3E) = length;
        if (*(s16 *)(w + 0x3E) < 2) {
            *(s16 *)(w + 0x3E) = 2;
        }
    }
}

/* After a short wait, takes the picked friend's ID and name, or goes on to the next step. */
void func_005B6EB0(u8 *screen, s8 *state) {
    (*(s32 *)(state + 0x18))--;
    if (*(s32 *)(state + 0x18) < 0) {
        switch (state[8]) {
        case 0:
            memset(screen + 0xF09, 0, 0x9D);
            strncpy((char *)screen + 0xF0A, (char *)tmp_friend_data + (state[7] + state[6]) * 0x30, 8);
            strncpy((char *)screen + 0xF12, (char *)tmp_friend_data + (state[7] + state[6]) * 0x30 + 8, 0x10);
            state[0] = 1;
            state[1] = 0;
            state[2] = 0;
            state[6] = 0;
            func_00548020();
            func_005B8CE0(screen, 0);
            spawn_menu_widgets_from_table(0x10, 0, state + 6, 4);
            break;
        case 1:
            state[1] = 3;
            state[2] = 0;
            state[3] = 0;
            break;
        }
    }
}

s32 func_005B69D0(s8 *, s8 *);
s32 CpInetTcpGetStatus(s32, void *);
extern s16 D_0031E834[];
/* Counts the conversion candidates until they come round to the first; for a kana row the count is fixed. */
s32 func_005BE2A0(void) {
    char typed[0x100];
    char second[0x100];
    char converted[0x100];
    char reading[0x100];
    s32 i;
    s32 count;

    if ((s8)D_0023C050[0x3A] != 0) {
        if (D_0023C050[0x21] == 8) {
            count = 0x23;
        } else {
            count = 0x1F;
        }
    } else {
        strcpy(typed, (char *)D_0023C050 + BY_GAME(0x45C, 0x460));
        count = 0;
        *(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) = apiask_21_NextKouho(converted, reading);
        strcpy(second, converted);
        count++;
        if (strcmp(converted, typed) != 0 && *(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) != 0) {
            for (i = 0; i < 0x100; i++) {
                *(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) = apiask_21_NextKouho(converted, reading);
                count++;
                if (strcmp(converted, typed) == 0) {
                    break;
                }
                if (*(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) == 0) {
                    break;
                }
                if (strcmp(converted, second) == 0) {
                    count = 1;
                    *(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) = 0;
                    break;
                }
            }
        }
    }
    if (count == 0) {
        count = 1;
    }
    return count;
}

void func_005B68B0(u8 *o) {
    s8 *w = (s8 *)o;

    switch (w[0xE]) {
    case 0:
        w[0xE] = 1;
        memset(w + 0x8D0, 0, 0x20);
        func_005B69D0(w, w + 0x8D0);
        break;
    case 1:
    case 2:
        switch (func_005B69D0(w, w + 0x8D0)) {
        case -2:
            w[1] = 0;
            if (w[0] == 4) {
                w[0xE] = 0;
                w[0xF] = 6;
                w[0x10] = 0;
                w[0x11] = 0;
            } else if (w[0] == 0xE) {
                w[0xE] = 3;
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x11] = 0;
                w[0x8D6] = 0;
                w[0x8D7] = w[0x448];
                w[0x8D8] = 0;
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
            break;
        case -1:
            break;
        }
        break;
    }
}

/* Waits for the TCP connection to open, stepping back to retry after a pause when it fails or takes too long. */
void func_005BBD90(void) {
    if (--D_0023C1F8.b <= 0) {
        D_0023C1F8.a--;
        D_0023C1F8.b = 0xA;
        CpInetTcpAbort(D_0031E814[0]);
        CpInetTcpDelete(D_0031E814);
    } else if (CpInetTcpGetStatus(D_0031E814[0], D_0031E834) < 0) {
        D_0023C1F8.a--;
        D_0023C1F8.b += 0xA;
        CpInetTcpAbort(D_0031E814[0]);
        CpInetTcpDelete(D_0031E814);
    } else if (D_0031E834[0] == 4) {
        D_0023C1F8.b = 0;
        D_0023C1F8.c = 0;
        D_0023C1F8.a++;
    }
}

extern s8 *D_005DDFD8[];

/* Draws the lines of the kind's caption; a lit one scrolls a shine across it. */
void func_005BAF50(s8 *w) {
    s8 *line;

    switch (w[4]) {
    case 0:
        w[4]++;
        if (w[3] != 0) {
            *(u16 *)(w + 0x24) |= 0x400;
            *(s32 *)(w + 0x2C) = 0xFF804000;
            *(s16 *)(w + 0x3A) = 1;
        }
    case 1:
        line = D_005DDFD8[(u8)w[2]];
        while (1) {
            ui_draw_set_size(line[1]);
            ui_draw_set_color(line[2]);
            func_00542BF0(*(s16 *)(line + 4), *(s16 *)(line + 6), line[3], *(void **)(line + 8));
            if (line[0] != 0) {
                break;
            }
            line += 0xC;
        }
        if (w[3] != 0) {
            *(s16 *)(w + 0x42) = 0;
            *(s16 *)(w + 0x44) = 0x40;
            *(s16 *)(w + 0x46) = 0x40;
            *(s16 *)(w + 0x40) = *(s16 *)(w + 0x40) - *(s16 *)(w + 0x3A);
            *(s16 *)(w + 0x40) &= 0x3F;
        }
        break;
    }
}

extern s16 D_005E9760[];
extern s8 D_0062EB06[];
extern char D_005FA1B0[];
extern char D_005FA1D0[];
/* Places the row's cursor for choice D_0062EB06 and scrolls its shine. */
void func_005AAB20(s8 *w) {
    if (w[4] == 0) {
        w[4]++;
        if (w[3] != 0) {
            *(u16 *)(w + 0x24) |= 0x400;
            *(s32 *)(w + 0x2C) = 0xFF804000;
            *(s16 *)(w + 0x3A) = 1;
        }
    }
    if (D_0062EBB0[0] == 0) {
        w[1] = 0;
    } else {
        w[1] = 1;
        *(s16 *)(w + 0x22) = 0x69;
        *(s16 *)(w + 0x26) = 0x28;
        *(s16 *)(w + 0x28) = D_005E9760[D_0062EB06[0]];
    }
    if (w[3] != 0) {
        *(u16 *)(w + 0x22) += 1;
        *(s16 *)(w + 0x42) = 0;
        *(s16 *)(w + 0x44) = 0x40;
        *(s16 *)(w + 0x46) = 0x40;
        *(s16 *)(w + 0x40) = *(s16 *)(w + 0x40) - *(s16 *)(w + 0x3A);
        *(s16 *)(w + 0x40) &= 0x3F;
    }
}

/* The caption beside the chosen button. */
void func_005A9570(s32 other, u8 kind) {
    f32 y;

    if (other == 0) {
        switch (kind) {
        case 1:
        case 3:
            y = 0x11B;
            break;
        case 5:
            y = 352.0f;
            break;
        default:
            return;
        }
        ui_draw_set_color(4);
        func_00542BF0(0xBE, y, 2, D_005FA1B0);
    } else {
        switch (kind) {
        case 1:
        case 3:
            y = 0x11B;
            break;
        case 5:
            y = 352.0f;
            break;
        default:
            return;
        }
        ui_draw_set_color(4);
        func_00542BF0(0xDC, y, 2, D_005FA1D0);
    }
}

extern u8 D_0068C5F1[];
void func_0058D720();
void func_0058D730();
void func_0058D680();
extern u8 D_0068C600[];
void func_005C8890();
s32 func_005C88C0();
extern u8 D_0068C618[];
/* Opens the netcnf library and reads the settings list; -1 on failure, 1 once done. */
s32 func_005982C0(void) {
    s32 result = 0;

    switch (D_0068C5F1[0]) {
    case 0:
        D_0068C5F1[0]++;
        func_0058D720(0);
        func_0058D730();
        func_0058D680();
        break;
    case 1:
        D_0068C5F1[0]++;
        func_005C8890(D_0068C600[0]);
        break;
    case 2:
        switch (func_005C88C0()) {
        case 0:
            break;
        case 2:
            D_0068C618[0] = 1;
        case 1:
            D_0068C5F1[0] = 3;
            break;
        case -1:
            D_0068C5F1[0] = 4;
            break;
        }
        break;
    case 3:
        result = 1;
        break;
    case 4:
        result = -1;
        break;
    }
    return result;
}

extern s8 D_0062EB40[];
extern s16 D_0062EB50[];
/* Shows the row's button beside it, lower for the second kind, while the pad hint is up. */
void func_005A8B20(s8 *w) {
    if (D_0062EB40[w[3]] == 0) {
        w[1] = 0;
    } else if (func_005432C0() != 0) {
        w[1] = 1;
        *(s16 *)(w + 0x28) = ((u8)w[2] != 0 ? 0x60 : BY_GAME(0x6D, 0x54)) + w[3] * 20;
        *(s16 *)(w + 0x26) = D_0062EB50[w[3]] + 4;
        *(s16 *)(w + 0x22) = D_0062EB40[w[3]] + BY_GAME(0x5F, 0x63);
    } else {
        w[1] = 0;
    }
}

/* Clears a line that starts with a full-width space; keeps any other. */
void text_censor_entry(u8 *text, s32 size) {
    if (text[0] == 0x81 && text[1] == 0x40) {
        memset(text, 0, size);
    } else {
        func_005A8BF0((char *)text);
    }
}

void func_0058D740();
extern s8 D_0068C601[];
s32 func_005898A0();
extern s32 D_0068C61C[];
s32 net_ready_flag_get();
extern u8 D_0068C5F2[];
extern u8 D_0068C5F3[];
extern u8 D_0068C602[];
extern u8 D_0068C605[];
extern u8 D_0068C5FC[];
extern s32 D_0023C0B0;
extern char D_0068C678[];
extern char D_005F8090[];
void func_005897E0();
void func_00599E40();
void func_001B87F0(s32, s32, s32);
/* Closes the netcnf screens and, once the network is ready, resets the sequence's state. */
s32 func_00597410(void) {
    s32 result = 0;

    switch (D_0068C5F1[0]) {
    case 0:
        D_0068C5F1[0]++;
        func_0058D720(0);
        func_0058D730();
        func_0058D740(0);
        D_0068C601[0] = 1;
        break;
    case 1:
        if (func_005898A0() != 0) {
            D_0068C61C[0] = 0;
            D_0068C5F1[0]++;
        }
        break;
    case 2:
        if (net_ready_flag_get() != 0) {
            D_0068C5F1[0] = 0;
            D_0068C5F2[0] = 0;
            D_0068C5F3[0] = 0;
            D_0068C602[0] = 0;
            D_0068C618[0] = 0;
            D_0068C605[0] = 0;
            D_0068C5FC[0] = 0;
            D_0023C0B0 = 0;
            if (D_0068C678[0] == 0) {
                memset(D_0068C678, 0, 0x80);
                sprintf(D_0068C678, D_005F8090);
            }
            func_0058D730();
            func_0058D740(0);
            result = 1;
            func_005897E0();
            func_00599E40();
            func_001B87F0(0, 0x3B, 0);
        }
        break;
    }
    return result;
}

void ui_sound_play_b(s32, s32);
s32 func_005B6B00();

s32 func_005B69D0(s8 *screen, s8 *state) {
    switch (state[0]) {
    case 0:
        return func_005B6A80((u8 *)screen, state);
    case 1:
        return func_005B6B00(screen, state);
    case 2:
        return func_005B6C90((u8 *)screen, state);
    case 3:
        return func_005B74E0(screen, state);
    case 4:
        return func_005B7680(screen, state);
    case 5:
        return func_005B7DB0((u8 *)screen, state);
    case 6:
        return func_005B8030(screen, state);
    }
    return -1;
}
