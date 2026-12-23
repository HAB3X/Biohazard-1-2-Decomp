/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > lbs_send_rule.c */
/* NETWK.BIN: lobby server client: the record of the match just played, for the server (0x6138). */
#include "common.h"
#include "netwk_ver.h"
#include "lbs_send_rule_decls.h"
#include "capcom/lobby_cmd.h"

/* The match just played, as SubtitlePack_Append (netwk) fills it when the game ends: the fields the message sends. */

#ifdef VERSION_F2
extern u8 D_0066A802[], D_0066A803[];
void Request_SetResult(void *, s32);
#define SetSendResult(w, r) Request_SetResult(w, r)
#else
void SetSendResult(void *, s32);
#endif

void SetSendCommand(void *, s32);
u32 strlen(const char *);

#pragma push
#pragma opt_propagation off
/* Lbs_AnswerMatchRecord: lobby server answer match record.
   Answers the server's 0x6138 with the match record, or with result 0xFF when there is none.
   match: with copy propagation on, mwcc reads the first field by address instead of through r
   File 1 JP/US + File 2 only. */
void Lbs_AnswerMatchRecord(void) {
    NetMatchRecord *r = D_0064CA94;

    SetSendCommand(send_work, LOBBY_CMD_MATCH_RECORD);
    if (r->unk6D != 0) {
        SetSendData16(send_work, BY_GAME(0x3456, 0x4567));
        SetSendStringData2(send_work, r->unk5D, 0xF);
#ifdef VERSION_F2
        SetSendData8(send_work, D_0066A802[0]);
        SetSendData8(send_work, D_0066A803[0]);
#else
        SetSendData8(send_work, 0);
        SetSendData8(send_work, 0);
#endif
        SetSendData8(send_work, r->unk6D);
        SetSendData8(send_work, r->unk0);
        SetSendData8(send_work, r->unk1);
        SetSendData8(send_work, r->unk2);
        SetSendData8(send_work, r->unk3);
        SetSendData32(send_work, r->unk4);
        SetSendData32(send_work, r->unk8);
        SetSendData8(send_work, r->unkC);
        SetSendData8(send_work, r->unkF);
        SetSendStringData2(send_work, r->id0, 6);
        SetSendStringData2(send_work, r->name0, (u16)strlen(r->name0));
        SetSendData8(send_work, r->unkD);
        SetSendData8(send_work, r->unk10);
        SetSendStringData2(send_work, r->id1, 6);
        SetSendStringData2(send_work, r->name1, (u16)strlen(r->name1));
        SetSendData8(send_work, r->unkE);
        SetSendData8(send_work, r->unk11);
        SetSendStringData2(send_work, r->id2, 6);
        SetSendStringData2(send_work, r->name2, (u16)strlen(r->name2));
        SetSendData16(send_work, r->unk70[0]);
        SetSendData16(send_work, r->unk70[1]);
        SetSendData16(send_work, r->unk70[2]);
        SetSendData16(send_work, r->unk70[3]);
        SetSendData16(send_work, r->unk70[4]);
        SetSendData16(send_work, r->unk70[5]);
        SetSendData16(send_work, r->unk70[6]);
        SetSendData16(send_work, r->unk70[7]);
    } else {
        SetSendResult(send_work, 0xFF);
    }
    SetSendCommandLen(send_work);
    Write_Socket(send_work);
}
#pragma pop
