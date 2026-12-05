/* NETWK.BIN: short functions at the end of the overlay (File 1 only). */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "netwk_ver.h"

extern s8 D_0062E230[];
extern s8 D_0062E240[];
extern u8 D_0062E65B[];
int func_001AD470();
int func_001B39B0();
int free_channel_slots_4200_and_flush();

void func_005D27F0(void);
void func_00551170(s32);
void func_005D0110();

extern s8 D_0062E230[], D_0062E23E[], D_0062E23F[], D_0062E240[], D_0062E241[];
extern u8 D_0062DCBC[], D_0062DCC0[];
extern NetPlazaInfo PlazaInfo[];
void func_00542840(u8 *);
void *memset(void *, int, unsigned int);

extern s16 D_0062E23C[];
extern s8 D_0062E238[];
extern u8 D_00306645[], D_005FFF42[];
void timeout_counter_reset(void);
void timeout_counter_tick(void);
void func_00822A30(void *);
void cnLBS_Send_UserMiniData();
void func_005D2E90(NetResult);
s32 cnLbc_CheckInFloorOrder(s32);
void cnLBS_RoomEntry();
void func_005D2F00(NetResult);
void func_005D2860(void);
void func_0055B020(void (*)(NetResult));
void func_005D2F90(NetResult);
s32 cnLBS_Read_RoomAllocation();
void func_005D2D10(NetResult);

/* Step 2 of the quick entry (screen 13): sends our short record, enters the chosen room (up to 0x708 frames for the
   answer in unk979), asks for func_0055B020's answer and reads the plaza list again. */
void func_005D1AE0(u8 *b) {
    NetFrontWork *w = (NetFrontWork *)b;
    NetMiniData *d;

    switch (w->unk10) {
    case 0:
        timeout_counter_reset();
        w->unk42B = 0xC;
        d = (NetMiniData *)(b + 0x19F8);
        memset(d, 0, sizeof(NetMiniData));
        func_00822A30(d);
        d->id = D_0062E23C[0];
        d->sub = D_0062E238[0];
        d->kind = 0;
        d->scenario = D_00306645[0];
        cnLBS_Send_UserMiniData(d, sizeof(NetMiniData), func_005D2E90);
        w->unk10++;
        w->unk456 = 0;
        break;
    case 1:
    case 3:
    case 6:
    case 8:
        timeout_counter_tick();
        break;
    case 2:
        timeout_counter_reset();
        w->unk42B = 0x10;
        w->unk979 = -1;
        cnLBS_RoomEntry((u16)cnLbc_CheckInFloorOrder(2), D_005FFF42, func_005D2F00);
        w->unk10++;
        w->unk974 = 0x708;
        break;
    case 4:
        w->unk974--;
        if (!w->unk979) {
            func_005D2860();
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
        func_0055B020(func_005D2F90);
        break;
    case 7:
        w->unk10++;
        timeout_counter_reset();
        w->unk42B = 8;
        cnLBS_Read_RoomAllocation(0, 0xB7, func_005D2D10);
        break;
    }
}

void func_005D2780(void) {
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E230[0] = 0xD;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_00542840((u8 *)D_0062E230);
    D_0062DCBC[0] = 0;
    D_0062DCC0[0] = 0;
    memset(PlazaInfo, 0, 0x28C8);
}

void func_005D27F0(void) {
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E230[0] = 0xD;
    D_0062E23E[0] = 1;
    D_0062E241[0] = 0;
    func_00542840((u8 *)D_0062E230);
    D_0062DCC0[0] = 0;
    memset(PlazaInfo, 0, 0x28C8);
}

void clear_task_busy_flag(u8 *);
void SoftKeyboard_exit(void);

void func_005D2940(s8 *w, s32 reopen) {
    if (reopen == 0) {
        w[1] = 0;
        w[0xE] = 2;
        w[0xF] = 3;
        w[0x10] = 0;
        w[0x11] = 0;
    } else {
        w[1] = 0;
        w[0xE] = 2;
        w[0xF] = 3;
        w[0x10] = 0;
        w[0x11] = 0;
        w[0x443] = 1;
        w[0x49C] = 1;
    }
    func_00542840((u8 *)w);
    clear_task_busy_flag((u8 *)w);
    w[0x43D] = -1;
    w[0x43E] = 0;
    SoftKeyboard_exit();
    w[0x459] = 2;
}

void func_005D2AF0(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 5) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            func_005D27F0();
        } else {
            func_00551170(0x4C);
            func_005D0110(D_0062E230);
        }
    }
}

extern s8 D_0062E230[], D_0062E23F[], D_0062E240[];
extern u8 D_0062E65B[];
extern s32 D_0062EBA0[];
extern u8 D_0062E7F8[], D_0062DCC2[];
void cnLBS_Get_AllocationProgressCount(s32 *);
void func_0055A630(u16 *);
void cnLBS_Read_PlazaName(u16, u8 *);
void func_0055A700(u16, u8 *);
void func_0055A980(u16, u8 *);
void cnLBS_Get_RoomJoinInfo(u16, u16 *, u16 *, u16 *, u16 *, u16 *);
void cnLBS_Get_LobbyStatus(u16, u8 *);
void cnLBS_Get_RoomProperty(u16, s32 *);
void cnLBS_Get_ServerMessage(void *);

/* As func_005AF700, for the plaza list shown with a wait: done or failed, it goes on to the next screen step
   (D_0062E23F) with D_0062EBA0 at 0x708. */
void func_005D2B60(NetResult res) {
    s8 sub = res.unk1[0];

    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(8, 9)) {
        if (res.val == 2) {
            switch ((s8)sub) {
            case 10: {
                s32 count;

                cnLBS_Get_AllocationProgressCount(&count);
                break;
            }
            case 11:
                break;
            }
        } else if (res.val == 0) {
            s32 i;

            func_0055A630((u16 *)D_0062DCC2);
            for (i = 0; i < *(u16 *)D_0062DCC2; i++) {
                NetPlazaInfo *p = &PlazaInfo[i];

                p->unk0 = i + 1;
                cnLBS_Read_PlazaName(i + 1, &p->unkE);
                func_0055A700(i + 1, (u8 *)&p->unk2);
                func_0055A980(i + 1, p->unk18);
                cnLBS_Get_RoomJoinInfo(i + 1, &p->unk4, &p->unk6, &p->unk8, &p->unkA, &p->unkC);
                cnLBS_Get_LobbyStatus(i + 1, &p->unkF);
                cnLBS_Get_RoomProperty(i + 1, &p->unk14);
            }
            D_0062E65B[0] = 0;
            D_0062E23F[0] = 1;
            D_0062EBA0[0] = 0x708;
            D_0062E240[0] = 0;
        } else {
            D_0062E65B[0] = 0;
            D_0062E23F[0] = 1;
            D_0062EBA0[0] = 0x708;
            D_0062E240[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

extern s8 D_0062E230[], D_0062E23F[], D_0062E240[], D_0062E241[];
extern u8 D_0062E65B[];
extern s32 D_0062EBA0[];
extern u8 D_0062E7F8[], D_0062DCC2[];
void cnLBS_Get_AllocationProgressCount(s32 *);
void func_0055A630(u16 *);
void cnLBS_Read_PlazaName(u16, u8 *);
void func_0055A700(u16, u8 *);
void func_0055A980(u16, u8 *);
void cnLBS_Get_RoomJoinInfo(u16, u16 *, u16 *, u16 *, u16 *, u16 *);
void cnLBS_Get_LobbyStatus(u16, u8 *);
void cnLBS_Get_RoomProperty(u16, s32 *);
void cnLBS_Get_ServerMessage(void *);

/* As func_005D2B60, reading less of each plaza's entry, and clearing D_0062E241 too. */
void func_005D2D10(NetResult res) {
    s8 sub = res.unk1[0];

    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(8, 9)) {
        if (res.val == 2) {
            switch ((s8)sub) {
            case 10: {
                s32 count;

                cnLBS_Get_AllocationProgressCount(&count);
                break;
            }
            case 11:
                break;
            }
        } else if (res.val == 0) {
            s32 i;

            func_0055A630((u16 *)D_0062DCC2);
            for (i = 0; i < *(u16 *)D_0062DCC2; i++) {
                NetPlazaInfo *p = &PlazaInfo[i];

                p->unk0 = i + 1;
                cnLBS_Read_PlazaName(i + 1, &p->unkE);
                cnLBS_Get_LobbyStatus(i + 1, &p->unkF);
                cnLBS_Get_RoomProperty(i + 1, &p->unk14);
            }
            D_0062E65B[0] = 0;
            D_0062E23F[0] = 1;
            D_0062EBA0[0] = 0x708;
            D_0062E240[0] = 0;
            D_0062E241[0] = 0;
        } else {
            D_0062E65B[0] = 0;
            D_0062E23F[0] = 1;
            D_0062EBA0[0] = 0x708;
            D_0062E240[0] = 0;
            D_0062E241[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

void func_005D2E90(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0xC, 0xD)) {
        if (res.val == 0 || res.val == -1) {
            D_0062E65B[0] = 0;
            D_0062E240[0]++;
        }
    }
}

extern s8 D_0062E241[];
extern u8 D_0062E7F8[];
void cnLBS_Get_ServerMessage(void *);

void func_005D2F00(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x10, 0x11)) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E240[0]++;
        } else {
            cnLBS_Get_ServerMessage(D_0062E7F8);
            D_0062E241[0] = 0;
            D_0062E240[0] = 5;
        }
    }
}

extern s8 D_0062EBA9[];
void enter_screen_mode(s32);

void func_005D2F90(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x13, 0x14)) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E241[0] = 0;
            D_0062E240[0] = 7;
            D_0062EBA9[0] = -1;
        } else {
            enter_screen_mode(4);
        }
    }
}

extern s8 D_0062E23F[];
extern u8 D_0062EB7E[];
extern s32 D_0062EBA0[];

void func_005D3010(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(9, 10)) {
        if (res.val == 0) {
            D_0062E65B[0] = 0;
            D_0062EB7E[0] = 1;
            D_0062E240[0]++;
        } else if (res.val == -1) {
            D_0062E65B[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
            D_0062E240[0] = 0;
            D_0062E23F[0] = 1;
            D_0062EBA0[0] = 0x708;
            D_0062E241[0] = 0;
        }
    }
}

void func_005D30D0(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0xA, 0xB)) {
        if (res.val == 0) {
            D_0062E65B[0] = 0;
            D_0062E240[0]++;
        } else if (res.val == -1) {
            D_0062E65B[0] = 0;
            D_0062E23F[0] = 1;
            D_0062EBA0[0] = 0x708;
            D_0062E240[0] = 0;
            D_0062E241[0] = 0;
        }
    }
}

void func_005D3170(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xB)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

void func_005D31C0(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xD)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

extern u16 D_0062E682[], D_0062E684[];
void cnetGet_Room_LastRecvNumber(u16 *);
void cnLBS_Get_MatchEntryJoinUser(u16, u16 *, u16 *);

extern u8 D_0062DCC0[];
typedef struct { u16 unk0; u8 unk2[0x15A]; } NetPlazaMark;
extern NetPlazaMark D_006294A6[];
void func_0055A700(u16, u8 *);

extern u8 D_00630BD4[];
typedef struct { u8 unk0[0x2C24]; u8 unk2C24[8]; u8 unk2C2C[0x14]; u8 unk2C40[0x3A8 - 0x1C]; } NetFrontRoom;
void func_0055BA20(u16, u8 *, u8 *, u8 *);

void func_005D3210(NetResult res) {
    s32 i;

    if (D_0062E230[0] != 6) {
        memset(D_00630BD4, 0, 0xEA0);
        if (res.val == 0) {
            for (i = 0; i < 4; i++) {
                u8 *r = (u8 *)D_0062E230 + i * 0x3A8;

                func_0055BA20(i, r + BY_GAME(0x2C24, 0x2E6C), r + BY_GAME(0x2C2C, 0x2E74), r + BY_GAME(0x2C40, 0x2E88));
            }
        }
    }
}

void func_005D32A0(NetResult res) {
    if (D_0062E230[0] != 6) {
        s32 n = D_0062DCC0[0];

        if (res.val == 0) {
            func_0055A700(n, (u8 *)&PlazaInfo[n - 1].unk2);
        } else {
            D_006294A6[n].unk0 = 0;
        }
    }
}

void func_005D3380(NetResult res) {
    if (res.val == 0) {
        cnetGet_Room_LastRecvNumber((u16 *)((u8 *)&res + 6));
        cnLBS_Get_MatchEntryJoinUser(res.unk6, D_0062E682, D_0062E684);
    } else {
        D_0062E682[0] = 0;
        D_0062E684[0] = 0;
    }
}

void func_005D33E0(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x16, 0x17)) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E240[0]++;
        } else {
            D_0062E240[0] = 0;
            D_0062E23F[0] = 3;
        }
    }
}

void func_005D3450(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x18, 0x19)) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E241[0] = 0;
            D_0062E240[0]++;
        } else {
            enter_screen_mode(4);
        }
    }
}

void func_005D3700(void) {
    func_001AD470();
    free_channel_slots_4200_and_flush(0x1B);
    func_001B39B0(7);
}

void func_001AE430(s32 a, s32 b);
void func_001AE290(void);
void func_0019CD60(s32 n, s32 *handles);
typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;
s32 func_001AAB10(Sprite2D *s);
void flSetRenderState(s32 cmd, u32 arg);

typedef struct { u8 pad0[0xBE]; s16 unkBE; u8 unkC0; } ObRowView;

extern u8 D_002F88B8[];
typedef struct { s16 x; s16 y; } NetSlotPos;
extern NetSlotPos D_005ED2C0[];
/* The eight room slots: which one is first and their drawing order. */
typedef struct { u8 unk0[4]; s32 first; u8 unk8[0x22A4 - 8]; s32 order[8]; } NetSlotWork;

extern s16 D_005ED2C2[], D_005ED2C8[], D_005ED2CA[];
/* Sets the mark's shown flag (w + 2) and place (w + 0x3C) for row n; rows 23 and 24 only set its size. */
void func_005D3880(u8 *w, s32 n) {
    switch (n) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        *(s16 *)(w + 2) = 0;
        *(s16 *)(w + 0x3C) = D_005ED2C8[0];
        *(s16 *)(w + 0x3E) = D_005ED2CA[0];
        break;
    case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        n -= 9;
        *(s16 *)(w + 2) = 1;
        *(s16 *)(w + 0x3C) = ((s16 *)D_005ED2C0)[n * 2];
        *(s16 *)(w + 0x3E) = D_005ED2C2[n * 2];
        break;
    case 18:
        *(s16 *)(w + 2) = 1;
        break;
    case 23: case 24:
        *(s16 *)(w + 0x40) = 0x1E;
        *(s16 *)(w + 0x42) = 0x1E;
        break;
    case 19: case 20: case 21: case 22:
    case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35: case 36:
    case 37: case 38: case 39: case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47: case 48:
    case 49: case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59:
        *(s16 *)(w + 2) = 1;
        break;
    default:
        *(s16 *)(w + 2) = 0;
        break;
    }
}

void func_005D3DA0(NetSlotWork *w) {
    s32 i;
    s32 k;
    s32 first;

    w->first = D_002F88B8[0];
    first = w->first;
    for (i = 0; i < 8; i++) {
        w->order[i] = (i - first) & 7;
    }
    k = w->first;
    for (i = 0; i < 8; i++) {
        *(s16 *)((u8 *)w + (k + 9) * 0x48 + 0xF8) = D_005ED2C0[i].x;
        k = (k + 1) & 7;
    }
}

void func_005D4060(u8 *w) {
    s32 i;

    w[0x738] = 0;
    w[0x780] = 0;
    *(s16 *)(w + 0x736) = 0;
    *(s16 *)(w + 0x77E) = 0;
    for (i = 0; i < 8; i++) {
        ((ObRowView *)(w + i * 0x48))->unkC0 = 0;
        ((ObRowView *)(w + i * 0x48))->unkBE = 0;
    }
}

extern u8 *D_003065FC[];
void func_001D5400(void *);

void func_005D4A10(s32 v) {
    u8 *w = D_003065FC[0];

    memset(w, 0, 0x218);
    *(s32 *)(w + 0x214) = v;
    if (*(s32 *)(w + 0x214) == 0) {
        func_001D5400(w + 0x1D4);
    }
}

/* The same code as func_005415E0, other symbols. */
void func_005D4BD0(s32 tex, Sprite2D *s) {
    if (tex != 0) {
        func_001AE290();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        func_0019CD60(1, &tex);
        flSetRenderState(4, tex);
        func_001AE430(4, 5);
        func_001AAB10(s);
    }
}

void func_005D5B30(u8 v) {
    D_0023C08C->unk68E85 = 4;
    D_0023C08C->unk68E87 = v;
}

extern u8 D_006BF0E0[];
extern u8 tmp_friend_data[];
s32 func_005AB210(u8 *, u8 *, u8 *);
void func_005AB2F0(u8 *, u8 *);

#ifdef VERSION_F2
void func_005CB8F0(void);
s32 func_005D5DF0(u8 *w, s8 *s) {
    s32 i;
    s32 found = 0;

    for (i = 0; i < s[5]; i++) {
        u8 *e = &D_006BF0E0[i * 0x30];

        if (func_005AB210(tmp_friend_data, e, e + 8) != -1) {
            found = 1;
            func_005AB2F0(tmp_friend_data, e);
        }
    }
    if (found == 0) {
        s[0]++;
    } else {
        s[0]++;
        func_005CB8F0();
    }
    return 0;
}
#else
s32 func_005D5DF0(u8 *w, s8 *s) {
    s32 i;

    for (i = 0; i < s[5]; i++) {
        u8 *e = &D_006BF0E0[i * 0x30];

        if (func_005AB210(tmp_friend_data, e, e + 8) != -1) {
            func_005AB2F0(tmp_friend_data, e);
        }
    }
    s[0]++;
    return 0;
}
#endif

void func_00542E30(void);
void func_00542E50(void);
void func_00542E70(void);
s32 func_00595450(void);

/* Waits for func_00595450 and closes the window as it answered; 1 once done. */
s32 presence_list_net_tick(s32 unused, s8 *state) {
    s32 result;

    switch (state[1]) {
    case 0:
        func_00542E30();
        state[1]++;
        break;
    case 1:
        result = func_00595450();
        if (result != 0) {
            state[1]++;
            if (result < 0) {
                func_00542E70();
            } else {
                func_00542E50();
            }
        }
        break;
    case 2:
        return 1;
    }
    return 0;
}

void func_00550EC0(s32);
/* Plays a sound, waits a second, plays another and moves on. */
s32 presence_list_delay_sfx(s32 unused, s8 *state) {
    switch (state[1]) {
    case 0:
        func_00550EC0(0x7A);
        state[1]++;
        *(s32 *)(state + 0x18) = 0x3C;
        break;
    case 1:
        if (--*(s32 *)(state + 0x18) < 0) {
            *(s32 *)(state + 0x18) = 0;
            state[1]++;
        }
        break;
    case 2:
        func_00551170(0x4C);
        state[1]++;
        break;
    case 3:
        state[0]++;
        state[1] = 0;
        break;
    }
    return 0;
}

void func_00559E90();
extern s8 D_0062DCBE[];
extern u8 D_0062BED0[];
void func_0055A1D0(u16, u8 *);
void func_0055A090(u16, u8 *);
void func_0055A310(u16, u8 *);
/* The lobby list's reply: asks for each lobby's status, name and explanation, or shows the server's message. */
void func_005D29E0(NetResult res) {
    s32 i;
    u8 *lobby;

    if (D_0062E230[0] != 6 && D_0062E65B[0] == 7 && res.val != 2) {
        if (res.val == 0) {
            func_00559E90(D_0062DCBE);
            for (i = 0; i < *(u16 *)D_0062DCBE; i++) {
                lobby = D_0062BED0 + i * 0x15C;
                *(u16 *)lobby = i + 1;
                func_0055A1D0(i + 1, lobby + 0xE);
                func_0055A090(i + 1, lobby + 2);
                func_0055A310(i + 1, lobby + 0x59);
            }
            D_0062E65B[0] = 0;
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        } else {
            D_0062E65B[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

void func_001AF7B0(void);
void timeout_counter_reset(void);
void func_00559DC0();
void func_0034AAE0(void);
void func_00548020(void);
void func_00544090(void);
void ui_sound_play_a(s32, s32);
void timeout_counter_tick();
s32 func_00552B40(s32);
s32 cnLbc_CheckInFloorOrder(s32);
int cnLBS_LobbyEntry();
int cnLBS_Read_RoomAllocation();
void func_005D2B60();
/* The lobby list screen: asks for the lobbies, waits, then enters the chosen one. */
void func_005D1670(s8 *w) {
    func_001AF7B0();
    w[0x44A] = 1;
    switch (w[0xF]) {
    case 0:
        timeout_counter_reset();
        w[0x42B] = 7;
        func_00559DC0(0, 0xB, func_005D29E0);
        w[0xF]++;
        func_0034AAE0();
        func_00548020();
        func_00544090();
        ui_sound_play_a(0, 1);
        break;
    case 1:
    case 3:
        timeout_counter_tick();
        break;
    case 2:
        D_0062DCBC[0] = func_00552B40(w[6]);
        timeout_counter_reset();
        w[0x42B] = 5;
        cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), func_005D2AF0);
        w[0xF]++;
        w[0x49C] = 0;
        *(s32 *)(w + 0x970) = 0x708;
        break;
    }
}

/* Opens the plaza list: clears the 30 entries, numbers them and asks the server for them. */
void func_005D1830(s8 *w) {
    s32 i;

    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        w[0x445] = 0;
        w[0x444] = 0;
        w[0x94C] = 0;
        w[0x456] = 0;
        func_00548020();
        func_00544090();
        break;
    case 1:
        w[0x10]++;
        memset(PlazaInfo, 0, 0x28C8);
        for (i = 0x1D; i >= 0; i--) {
            PlazaInfo[i].unk0 = i + 1;
        }
        timeout_counter_reset();
        w[0x42B] = 8;
        cnLBS_Read_RoomAllocation(0, 0xB7, func_005D2B60);
        break;
    case 2:
        timeout_counter_tick();
        break;
    }
}
