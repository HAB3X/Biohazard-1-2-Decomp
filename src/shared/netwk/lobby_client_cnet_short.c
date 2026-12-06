/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: capcom, lobby client (cnet)). */
#include "mh1/lbnet.h"
#include "netwk_ver.h"

int func_00556C90();
int cnLBS_Init_LobbyBgProcess();
int cnLBS_Init_LobbyBgBurstProcess();
int _cnet_Return_CallBack();
int __cnet_SetEntryFloorInfo();
int __cnet_ClearEntryFloorInfo();
int __cnet_Recv_Byte();

void func_00556C60(void) {
    if (CNET_F1(u8, 0xE38) != 0) {
        func_00556C90();
    }
}

void SetSendCommand(void *, s32);
void SetSendData8(void *, s32);
void SetSendCommandLen(void *);
void Write_Socket(void *);

extern u8 D_006876D9[];
extern u8 D_006876D8[];
extern u8 D_0067E7C4[];
extern u8 D_0064C608[];
extern u8 D_0064C609[];
extern s32 D_0064C5EC[];
extern void (*D_0064C5E8[])(void);
void func_00557740(void);
void *memset(void *, int, unsigned int);

/* Starts a request for up to 0x30 users' records (their ids go to CnetSys_w 0x3C029), reporting to cb; -1 while one
   is already running. */
s32 func_00556F20(u8 n, u8 *ids, s32 cb) {
    s32 i;

    if (D_0064C608[0] == 0) {
    memset(D_006876D9, 0, BY_GAME(0x30, 0xB));
    memset(D_0067E7C4, 0, BY_GAME(0x690C, 0xC0C));
    if (n > BY_GAME(0x30, 0xB)) {
        n = BY_GAME(0x30, 0xB);
    }
    D_006876D8[0] = n;
    D_0067E7C4[0] = n;
    for (i = 0; i < n; i++) {
        ((u8 *)&CnetSys_w + i)[BY_GAME(0x3C029, 0x36755)] = ids[i];
    }
    D_0064C5EC[0] = cb;
    D_0064C608[0] = 1;
    D_0064C5E8[0] = func_00557740;
    D_0064C609[0] = 0;
    return 0;
    }
    return -1;
}

void func_00557020(s32 a, s32 b) {
    SetSendCommand(&send_work, BY_GAME(0x25, 0x29));
    SetSendData8(&send_work, a);
    SetSendData8(&send_work, b);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

s32 reset_net_session_state(void) {
    CNET_F1(s32, 0x0) = 0;
    CNET_F1(s8, 0x14) = 0;
    CNET_F1(s32, 0x4) = 0;
    CNET_F1(s32, 0x8) = 0;
    CNET_F1(s16, 0x10) = 0;
    CNET_F1(s16, 0x12) = 0;
    CNET_F1(s32, 0xC) = 0;
    CNET_F1(s8, 0x1469) = 0;
    cnLBS_Init_LobbyBgProcess();
    cnLBS_Init_LobbyBgBurstProcess();
    return 0;
}

void func_00559D40(void) {
    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_SetEntryFloorInfo(0);
    }
    _cnet_Return_CallBack(0);
}

void func_00559D80(void) {
    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_ClearEntryFloorInfo(0);
    }
    _cnet_Return_CallBack(0);
}

void func_0055A470(void) {
    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_SetEntryFloorInfo(1);
    }
    _cnet_Return_CallBack(0);
}

void func_0055AE20(void) {
    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_SetEntryFloorInfo(2);
    }
    _cnet_Return_CallBack(0);
}

typedef struct { s8 b[0x6A]; } NetSlotName;
extern NetSlotName D_0064CA2A[];
extern u8 D_0064C5C0[], D_0064C5C1[];
extern s32 D_0064C5A4[];
extern void (*D_0064C5A0[])(void);
void func_0055DB40(void);

s32 create_slot_sm_arm(NetSlotName *name, s32 arg) {
    D_0064CA2A[0] = *name;
    if (D_0064C5C0[0] == 0) {
        D_0064C5A4[0] = arg;
        D_0064C5C0[0] = 1;
        D_0064C5A0[0] = func_0055DB40;
        D_0064C5C1[0] = 0;
        return 0;
    }
    return -1;
}

void func_0055AFE0(void) {
    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_SetEntryFloorInfo(2);
    }
    _cnet_Return_CallBack(0);
}

void func_0055B600(void) {
    u8 sp1F;

    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_Recv_Byte(&sp1F);
        CNET_F1(u8, 0x9254) = sp1F;
    }
    _cnet_Return_CallBack(0);
}

void func_0055B730(void) {
    u8 sp1F;

    if (CNET_F1(s8, 0xFEC) == 0) {
        __cnet_Recv_Byte(&sp1F);
        CNET_F1(u8, 0x9255) = sp1F;
    }
    _cnet_Return_CallBack(0);
}

typedef struct {
    s32 unk0;
    void (*done)(CNET_RES, s8 *);        /* 0x04: what was asked for reports to it */
    u8 unk8[4];
    s32 next;                       /* 0xC: the next of the listed users to ask about */
    u8 unk10[0x10];
    u8 active;                      /* 0x20 */
    u8 phase;                       /* 0x21 */
    u8 wait;                        /* 0x22 */
} NetUserQuery;
#define QUERY ((NetUserQuery *)D_0064C5E8)

/* The step of the request func_00556F20 starts: asks about each listed user in turn (phase 1; File 2 asks only once
   per user, with a byte counter), waits until as many frames have passed as there are users, twice as many in File 1
   (phase 2), then reports to its callback (phase 3). */
void func_00557740(void) {
    CNET_RES reply;
    s32 i;
    u8 *id;
    u8 k;
    NetUserQuery *q = (NetUserQuery *)D_0064C5E8;

    if (q->active != 0) {
        switch (q->phase) {
        case 0:
            q->phase++;
            q->wait = 0;
            q->next = 0;
            break;
        case 1:
#ifdef VERSION_F2
            k = q->next;
            func_00557020(0, k);
            q->next++;
            k++;
            if (k >= D_006876D8[0]) {
                q->phase++;
            }
#else
            i = q->next;
            id = &D_006876D9[i];
            func_00557020(0, *id);
            func_00557020(1, *id);
            q->next++;
            if (i + 1 >= D_006876D8[0]) {
                q->phase++;
            }
#endif
            break;
        case 2:
            if (q->wait >= BY_GAME(D_006876D8[0] * 2, D_006876D8[0])) {
                q->phase++;
            }
            break;
        case 3:
            q->active = 0;
            q->phase = 0;
            reply.val = 0;
            q->done(reply, &reply.val);
            break;
        }
    }
}
