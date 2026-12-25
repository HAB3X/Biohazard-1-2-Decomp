/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > cnlbsd.c */
/* NETWK.BIN: reading one lobby room's rules from the server, for the room screens (the rules a room's maker chose: each
   rule has a caption, a list of choices and the choice set now). It runs as burst job 5: a "burst job" is one of the
   lobby client's background jobs, run one step each frame, which sends many requests to the server and collects their
   answers (CnetSys_w.burst). From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and
   the mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbsd.c.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "capcom/lbnet_proto.h"
#pragma readonly_strings on

/* _cnet_CallBack_Result_Rule_NumOfRule: _cnet_ stands for lobby client, Num for count.
   The server's answer to one of burst job 5's single requests (the rule count, the name and password permissions):
   marks the job's answer 1 when it worked (res.val 0), else 2. The job's next step reads it. Runs when the server
   answers that request.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A7B20
void _cnet_CallBack_Result_Rule_NumOfRule(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[5].res = 1;
        return;
    }
    CnetSys_w.burst[5].res = 2;
}

/* The server's answer to one of burst job 5's rule requests: tells the job's caller (its callback) that one more answer
   came (val 2, id 0xB), so the room screen can update. Runs when the server answers that request.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A7B60
void _cnet_CallBack_Result_RoomRuleCaption(void) {
    CNET_RES r;

    r.val = 2;
    r.id = 0xB;
    CnetSys_w.burst[5].cb(r, &r);
}

int RoomRule_RequestCaption(int, u8, void (*)());
int RoomRule_RequestChoiceCount(int, u8, void (*)());
int RoomRule_RequestChoice(int, u8, void (*)());
int RoomRule_RequestChoiceValues(int, int, u8, void (*)());
int RoomRule_RequestEditable(int, u8, void (*)());
int RoomRule_RequestChoiceName(int, int, u8, void (*)());

/* Burst job 5, one step each frame: reads all of one room's rules (the job keeps which room) into the client's rule
   table, then tells the caller's answer function it is done (result 0) or failed (result -1).
   cnLBS_Read_RoomRuleAllocation starts it when a room screen asks for a room's rules. Requests go out only while the
   lobby client has room for them (__cnetSub_Get_RestBgWork); two counters in the job count the rules and choices as it
   goes. Each rule and each choice has received marks (one bit for each of its answers) that show which answers have
   come. Runs every frame while its burst job is on (__cnetSub_Run_BgProcess).
   Step map (the job's step): 0 ask how many rules; 1 wait (no rules: go to 5); 2-3 ask each rule's choice count; 4 wait
   for them all; 5 tell the caller the progress bar's total, ask the name permission; 6 wait; 7 ask the password
   permission; 8 wait (no rules: done); 9-10 ask each rule's caption, choice and whether it can be changed; 11 wait for
   them all; 12-13 ask each choice's name and values, rule by rule; 14 wait, then the next rule (back to 12) or done; 15
   done; 16 failed. Steps 2 and 9 run on into steps 3 and 10 (no break).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void __cnet_bgProg_ReadRoomRule(void) {
    CNET_BURST *b = &CnetSys_w.burst[5];
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            /* Step 0: clear the rule table and ask the server how many rules the room has. */
            b->x21++;
            CNW(u16, 0x1032) = 0;
            CnetSys_w.ruletbl.unk_0x2 = 0;
            memset(&CnetSys_w.ruletbl, 0, sizeof(CnetSys_w.ruletbl));
            b->a08 = 1;
            b->a0C = 1;
            b->res = 0;
            cnLBS_Read_RoomRuleCount((u16)b->x14, (int)_cnet_CallBack_Result_Rule_NumOfRule);
            break;
        case 1:
            /* Step 1: the count came (no rules: skip to step 5), or the request failed (step 16). */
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
            /* Step 2: start at the first rule, then run on into step 3. */
            b->x21++;
            b->a08 = 0;
            b->a0C = 0;
        case 3: {
            /* Step 3: ask each rule's choice count, one rule a frame while there is room. */
            int k = b->a0C;
            if (__cnetSub_Get_RestBgWork() > 0) {
                RoomRule_RequestChoiceCount((u16)b->x14, k, _cnet_CallBack_Result_RoomRuleCaption);
                b->a0C++;
                if (k + 1 >= CnetSys_w.ruletbl.unk_0x2) {
                    b->x21++;
                }
            }
            break;
        }
        case 4: {
            /* Step 4: wait until every rule's choice count has come (flags 4), then clear the flags. */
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
                for (i = 31; i >= 0; i--) {
                    CnetSys_w.ruletbl.e[i].flags = 0;
                }
            }
            break;
        }
        case 5: {
            /* Step 5: tell the caller the progress bar's total, the number of answers still to come (2, plus 3 for each
               rule and 2 for each choice; a progress note, result 2 with id 0xA), and ask the name permission. */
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
            cnLBS_Read_RoomNamePermission((u16)b->x14, (int)_cnet_CallBack_Result_Rule_NumOfRule);
            break;
        }
        case 6:
            /* Step 6: wait for it, then tell the caller. */
            if (b->res != 0) {
                b->x21++;
                b->res = 0;
                res.val = 2;
                res.id = 0xB;
                b->cb(res, &res);
            }
            break;
        case 7:
            /* Step 7: ask the password permission. */
            b->x21++;
            cnLBS_Read_RoomPasswordPermission(b->x14, (int)_cnet_CallBack_Result_Rule_NumOfRule);
            break;
        case 8:
            /* Step 8: wait for it; a room with no rules is done here (step 15). */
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
            /* Step 9: start at the first rule again, then run on into step 10. */
            b->x21++;
            b->a08 = 0;
            b->a0C = 0;
        case 10: {
            /* Step 10: ask each rule's caption, choice and whether it can be changed (three requests a rule). */
            int k = b->a0C;
            if (__cnetSub_Get_RestBgWork() >= 3) {
                RoomRule_RequestCaption((u16)b->x14, k, _cnet_CallBack_Result_RoomRuleCaption);
                RoomRule_RequestChoice((u16)b->x14, k, _cnet_CallBack_Result_RoomRuleCaption);
                RoomRule_RequestEditable((u16)b->x14, k, _cnet_CallBack_Result_RoomRuleCaption);
                b->a0C++;
                if (k + 1 >= CnetSys_w.ruletbl.unk_0x2) {
                    b->x21++;
                }
            }
            break;
        }
        case 11: {
            /* Step 11: wait until all three answers of every rule have come (flags 0xB), then clear the choice flags.
               */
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
                for (i = 0; i < 32; i++) {
                    memset(CnetSys_w.ruletbl.e[i].cflag, 0, 0x20);
                }
            }
            break;
        }
        case 12:
            /* Step 12: start at the first choice of rule b->a08. */
            b->x21++;
            b->a0C = 0;
            break;
        case 13: {
            /* Step 13: ask each choice's name and values (two requests a choice); a rule with no choices goes on. */
            int r = b->a08;
            int k = b->a0C;
            if (CnetSys_w.ruletbl.e[r].numof == 0) {
                b->x21++;
                break;
            }
            if (__cnetSub_Get_RestBgWork() >= 2) {
                RoomRule_RequestChoiceName((u16)b->x14, (u8)b->a08, k, _cnet_CallBack_Result_RoomRuleCaption);
                RoomRule_RequestChoiceValues((u16)b->x14, (u8)b->a08, k, _cnet_CallBack_Result_RoomRuleCaption);
                b->a0C++;
                if (k + 1 >= CnetSys_w.ruletbl.e[b->a08].numof) {
                    b->x21++;
                }
            }
            break;
        }
        case 14: {
            /* Step 14: once both answers of every choice have come, the next rule (step 12), or done after the last. */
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
            /* Step 15: done: tell the caller (val 0) and free the job. */
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        case 16:
            /* Step 16: failed: tell the caller (val -1) and free the job. */
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        }
    }
}
