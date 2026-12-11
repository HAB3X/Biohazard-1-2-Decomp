/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level1_list.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define LobbyPkt_ListCount __cnet_SendReq_PieceExit
#define NetReq_Alloc __cnetSub_Set_BgProcess
#define gLobbyNet CnetSys_w

#include "mh2/common.h"
#include "mh2/lobby_net.h"
#include "mh2/libc.h"

void NetList_Leave(u8 level);

void NetList_Enter(u8 level);

s32 LobbyNet_GetListReplies(u16 *nReplies);

s32 NetLevel1ListTask_Start(s32 unused, s32 flags, void (*onDone)(NetMsg, NetMsg *));

void NetLevel1ListTask_Run(s32 task);

void NetLevel1ListTask_Steps(NetTask *task);

void NetLevel1ListTask_Done(NetTask *task);

void NetLevel1ListTask_Failed(NetTask *task);

void NetLevel1ListTask_Step0(NetTask *task);

void NetLevel1ListTask_Step1(NetTask *task);

void NetLevel1ListTask_Step2(NetTask *task);

void NetLevel1ListTask_Step3(NetTask *task);

void NetLevel1ListTask_Step4(NetTask *task);

void NetLevel1ListTask_Step5(NetTask *task);

void NetLevel1ListTask_Step1Reply(NetMsg msg, NetMsg *msgRef);

void NetLevel1ListTask_Step4Reply(NetMsg msg, NetMsg *msgRef);

/*
 * Sends 6301 as a request; onReply gets its reply. Returns the request's
 * slot, -1 if none is free.
 */
// src: MH2 0x00703410
s32 LobbyReq_Level1Count(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = LobbyPkt_ListCount(1);
        return i;
    }
    return -1;
}

s32 NetList1_GetCount(u16 *count1);

void LobbyReply_Level1Count(void);

s32 LobbyReq_Level1Name(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList1_GetName(u16 id, char *dst);

void LobbyReply_Level1Name(void);

s32 LobbyReq_Level1Values(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList1_GetUsers(u16 id, u16 *users, u16 *questUsers);

s32 NetList1_GetMaxUsers(u16 id, u16 *out);

void LobbyReply_Level1Values(void);

s32 LobbyReq_Level1State(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList1_GetByte(u16 id, u8 *out);

void LobbyReply_Level1State(void);

s32 LobbyReq_Level1Text(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList1_GetText(u16 id, char *dst);

void LobbyReply_Level1Text(void);

s32 LobbyReq_Level1Color(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList1_GetColor(u16 id, s32 *out);

s32 LobbyPkt_Level1Color(u16 id);

void LobbyReply_Level1Color(void);

s32 LobbyReq_630B(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_630B(u16 id);

void LobbyReply_630B(void);

s32 LobbyReq_Level1GroupInfo(u16 id, void (*onReply)(NetMsg, NetMsg *));

extern u8 D_008530C8[];

s32 NetList1_GetGroupInfo(u16 id, u8 *out);

s32 LobbyPkt_Level1GroupInfo(u16 id);

void LobbyReply_Level1GroupInfo(void);

#include "netwk_browser.h"

/* Walks the page list after the last type 0x13 item before item n, and cuts the string of each type 6 and 7 item back to its start. */
void func_0056B5B0(s32 n);
#ifdef NON_MATCHING   /* 2 words more than the original: the list base and the item pointer swap registers (t0/a3) and the found path does not fill the branch delay slot with start + 1 */
void func_0056B5B0(s32 n) {
    s32 i;
    s32 j;
    s32 start;
    NetBsItem *item;
    u8 *p;

    for (i = 0; i < 0x1F4; i++) {
        item = (NetBsItem *)D_0023C08C->unk5FFC0[i];
        if (item == NULL || item->used == 0) {
            break;
        }
        switch (item->type) {
        case 0x13:
            start = i;
            break;
        case 4:
            if (i == n) {
                goto found;
            }
            break;
        }
    }
found:
    for (j = start + 1; j < 0x1F4; j++) {
        item = (NetBsItem *)D_0023C08C->unk5FFC0[j];
        if (item == NULL || item->used == 0 || item->type == 0x13) {
            break;
        }
        if (item->type == 7 || item->type == 6) {
            p = item->text;
            if (*p != 0) {
                do {
                    p--;
                } while (*p != 0);
                p++;
                *p = 0;
                ((NetBsItem *)D_0023C08C->unk5FFC0[j])->text = p;
            }
        }
    }
}
#endif
extern u8 *D_0023C050;
extern u8 *D_0023C090;
extern u8 D_0023BD3C;
extern s8 D_0023C0C4;
extern u8 D_0023C0C8;
void func_0058D440(void);
void To_QuitMain_Init(s32);
void To_ReqCancelWait(s32);

/* Quit page: on the quit request, plays the sound, then leaves or waits for the open requests to stop. */
void func_00567780(void) {
    u16 i;
    s32 n;
    NetBrowserWork *w;
    u8 *node;

    D_0023C08C->unk68E85 = 0xB;
    if ((D_0023C08C->unk4F8A4 & 0x20) || D_0023C050[0x65C] == 0x28) {
        func_0058D440();
        switch (D_0023BD3C) {
        case 0:
        case 2:
            D_0023C08C->unk60DCA = 2;
            if (D_0023C0C8 == 0) {
                n = 0;
                w = D_0023C08C;
                for (i = 0; i < 0x1F4; i++) {
                    node = (u8 *)w->unk5FFC0[i];
                    if (node == NULL || node[0] == 0) {
                        break;
                    }
                    if (node[2] == 0xD && node[5] == 1) {
                        n = (n + 1) & 0xFFFF;
                    }
                }
                if (n != 0) {
                    D_0023C090[0x2E] = 8;
                    To_ReqCancelWait(0xB);
                    return;
                }
            }
            D_0023C0C4 = 0;
            To_QuitMain_Init(0);
            break;
        case 1:
            if (D_0023C090[0x2E] == 8) {
                while (1) {
                }
            }
            To_QuitMain_Init(0);
            break;
        }
    }
}

extern char *D_0023C098;
extern char D_005F2F68[], D_005F2F70[], D_005F3240[];
s32 func_0056E070(char *, char *);
void func_0056E280(void);
void func_0056DFE0(void *);
void To_BodyMain_RcvSrc(void);
void SetNextURL(char *);

/* Opens the page for the current browser mode: checks the record's tag, stores the account id and address, then starts the page (1),
   goes to the quit page for the other modes (0), or returns 2 for modes 6 and 7. -1 and -2 are failures, -9 an unknown mode. */
s32 func_0056C450(void);
#ifdef NON_MATCHING   /* the pointer to the first record (D_0023C090) is held in a1 in the original but in a0 here, so the strcmp argument set-up loses its delay-slot fill: 2 instructions more, same control flow and jump table */
s32 func_0056C450(void) {
    s8 i;
    u8 *p;

    switch (D_0023C090[0x30]) {
    case 1:
    case 2:
    case 4:
        if (strncmp(D_0023C098 + 0x21E, D_005F3240, 2) != 0) {
            return -1;
        }
        break;
    case 5:
        strncmp(D_0023C098 + 0x21E, D_005F3240, 2);
        break;
    }
    p = D_0023C090;
    switch (p[0x30]) {
    case 1:
    case 2:
        func_0056E280();
        if (func_0056E070(D_005F2F70, D_0023C098 + 0x11) < 0) {
            return -2;
        }
        p = D_0023C090;
        switch (p[0x30]) {
        case 1:
            if (p[0x55D] != 0 && strcmp((char *)p + 0x55D, D_0023C098) != 0) {
                if (func_0056E070(D_005F2F68, (char *)D_0023C090 + 0x55D) < 0) {
                    return -2;
                }
            } else if (func_0056E070(D_005F2F68, D_0023C098) < 0) {
                return -2;
            }
            break;
        case 2:
            if (func_0056E070(D_005F2F68, D_0023C098) < 0) {
                return -2;
            }
            break;
        }
        SetNextURL(D_0023C098 + 0x1C);
        func_0056DFE0(D_0023C08C->unk4F97C);
        D_0023C08C->unk60DCD++;
        To_BodyMain_RcvSrc();
        *(s32 *)(D_0023C090 + 0x14) = 0xFF000000;
        return 1;
    case 4:
    case 5:
        if (p[0x55D] != 0 && strcmp((char *)p + 0x55D, D_0023C098) != 0) {
            strcpy(D_0023C098, (char *)D_0023C090 + 0x55D);
        }
        for (i = 0; i < 10; i++) {
            if (D_0023C098[0x22F + i * 14] == 0) {
                break;
            }
        }
        To_QuitMain_Init(5);
        return 0;
    case 6:
    case 7:
        return 2;
    default:
        return -9;
    }
}
#endif
