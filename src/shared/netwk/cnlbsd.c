/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsd.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on

typedef struct { s16 a, b, c; } CPLACE3;

typedef struct { s8 val; u8 pad[6]; } R7;

int cnLBS_Get_AllocationProgressCount(u16 *arg0);

// src: MH1 0x005A7B20
void _cnet_CallBack_Result_Rule_NumOfRule(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[5].res = 1;
        return;
    }
    CnetSys_w.burst[5].res = 2;
}


// src: MH1 0x005A7B60
void _cnet_CallBack_Result_RoomRuleCaption(void) {
    CNET_RES r;

    r.val = 2;
    r.id = 0xB;
    CnetSys_w.burst[5].cb(r, &r);
}

int func_0055B520(int, int);
int func_0055B590(int, int);
int func_0055BD80(int, u8, void (*)());
int func_0055BE00(int, u8, void (*)());
int func_0055BE80(int, u8, void (*)());
int func_0055C010(int, int, u8, void (*)());
int LobbyReq_Level1SetGroupInfo(int, u8, void (*)());
int LobbyReq_TownMsgTo(int, int, u8, void (*)());

/* Reads the room rules: their count, captions, choice counts and choices, room by room, then reports the result. */
void __cnet_bgProg_ReadRoomRule(void) {
    CNET_BURST *b = &CnetSys_w.burst[5];
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->x21++;
            CNW(u16, 0x1032) = 0;
            CnetSys_w.ruletbl.unk_0x2 = 0;
            memset(&CnetSys_w.ruletbl, 0, sizeof(CnetSys_w.ruletbl));
            b->a08 = 1;
            b->a0C = 1;
            b->res = 0;
            func_0055B520((u16)b->x14, (int)_cnet_CallBack_Result_Rule_NumOfRule);
            break;
        case 1:
            if (b->res == 1) {
                b->x21++;
                b->res = 0;
                if (CnetSys_w.ruletbl.unk_0x2 == 0) {
                    b->x21 = 5;
                }
            } else if (b->res == 2) {
                b->x21 = 0x10;
            }
            break;
        case 2:
            b->x21++;
            b->a08 = 0;
            b->a0C = 0;
        case 3: {
            int k = b->a0C;
            if (__cnetSub_Get_RestBgWork() > 0) {
                func_0055BE00((u16)b->x14, k, _cnet_CallBack_Result_RoomRuleCaption);
                b->a0C++;
                if (k + 1 >= CnetSys_w.ruletbl.unk_0x2) {
                    b->x21++;
                }
            }
            break;
        }
        case 4: {
            int i;
            int n = CnetSys_w.ruletbl.unk_0x2;
            int ok = 1;
            for (i = 0; i < n; i++) {
                if ((CnetSys_w.ruletbl.e[i].flags & 0xF) != 4) {
                    ok = 0;
                    break;
                }
            }
            if (ok != 0) {
                b->x21++;
                b->a08 = 0;
                for (i = 0x1F; i >= 0; i--) {
                    CnetSys_w.ruletbl.e[i].flags = 0;
                }
            }
            break;
        }
        case 5: {
            int n;
            int sum;
            int i;
            b->x21++;
            sum = 0;
            n = CnetSys_w.ruletbl.unk_0x2;
            for (i = 0; i < n; i++) {
                sum += CnetSys_w.ruletbl.e[i].numof;
            }
            CNW(u16, 0x1032) = n * 3 + 2 + sum * 2;
            res.val = 2;
            res.id = 0xA;
            b->cb(res, &res);
            func_0055B590((u16)b->x14, (int)_cnet_CallBack_Result_Rule_NumOfRule);
            break;
        }
        case 6:
            if (b->res != 0) {
                b->x21++;
                b->res = 0;
                res.val = 2;
                res.id = 0xB;
                b->cb(res, &res);
            }
            break;
        case 7:
            b->x21++;
            cnLBS_Read_RoomPasswordPermission(b->x14, (int)_cnet_CallBack_Result_Rule_NumOfRule);
            break;
        case 8:
            if (b->res != 0) {
                b->res = 0;
                if (CnetSys_w.ruletbl.unk_0x2 == 0) {
                    b->x21 = 0xF;
                } else {
                    b->x21++;
                    res.val = 2;
                    res.id = 0xB;
                    b->cb(res, &res);
                }
            }
            break;
        case 9:
            b->x21++;
            b->a08 = 0;
            b->a0C = 0;
        case 10: {
            int k = b->a0C;
            if (__cnetSub_Get_RestBgWork() >= 3) {
                func_0055BD80((u16)b->x14, k, _cnet_CallBack_Result_RoomRuleCaption);
                func_0055BE80((u16)b->x14, k, _cnet_CallBack_Result_RoomRuleCaption);
                LobbyReq_Level1SetGroupInfo((u16)b->x14, k, _cnet_CallBack_Result_RoomRuleCaption);
                b->a0C++;
                if (k + 1 >= CnetSys_w.ruletbl.unk_0x2) {
                    b->x21++;
                }
            }
            break;
        }
        case 11: {
            int n = CnetSys_w.ruletbl.unk_0x2;
            int ok = 1;
            int i;
            for (i = 0; i < n; i++) {
                if ((CnetSys_w.ruletbl.e[i].flags & 0xF) != 0xB) {
                    ok = 0;
                    break;
                }
            }
            if (ok != 0) {
                b->x21++;
                b->a08 = 0;
                for (i = 0; i < 0x20; i++) {
                    memset(CnetSys_w.ruletbl.e[i].cflag, 0, 0x20);
                }
            }
            break;
        }
        case 12:
            b->x21++;
            b->a0C = 0;
            break;
        case 13: {
            int r = b->a08;
            int k = b->a0C;
            if (CnetSys_w.ruletbl.e[r].numof == 0) {
                b->x21++;
                break;
            }
            if (__cnetSub_Get_RestBgWork() >= 2) {
                LobbyReq_TownMsgTo((u16)b->x14, (u8)b->a08, k, _cnet_CallBack_Result_RoomRuleCaption);
                func_0055C010((u16)b->x14, (u8)b->a08, k, _cnet_CallBack_Result_RoomRuleCaption);
                b->a0C++;
                if (k + 1 >= CnetSys_w.ruletbl.e[b->a08].numof) {
                    b->x21++;
                }
            }
            break;
        }
        case 14: {
            int ok = 1;
            int i;
            for (i = 0; i < CnetSys_w.ruletbl.e[b->a08].numof; i++) {
                if ((CnetSys_w.ruletbl.e[b->a08].cflag[i] & 3) != 3) {
                    ok = 0;
                }
            }
            if (ok != 0) {
                b->a08++;
                if ((u32)b->a08 >= CnetSys_w.ruletbl.unk_0x2) {
                    b->x21++;
                } else {
                    b->x21 = 0xC;
                }
            }
            break;
        }
        case 15:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        case 16:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        }
    }
}
