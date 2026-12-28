/* FILE 1 ONLY | game > player > net_recv_flag_msg_f1.c */
/* One function of File 1: Net_RecvFlagMsg. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "doormot.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "world_state.h"
#include "net_recv_flag_msg_f1_decls.h"


/* Takes a message about the game's shared state from another player's machine (online only) and applies it here. By
   the message's kind:
     0  a story flag (an event flag, such as "this door was opened") set or cleared; a set flag also records who set
        it;
     1  one bit of the room state (Net_SendFlagWord's message): a door lock or a switch; a bit set in the room's word 2
        also runs Switch_PlayByFlag here;
     2  a claim (a lock one player takes on a room-script interaction) asked for or let go. Only the machine that
        settles claims (is_session_up answers 1) answers: it gives the claim to the asker when it is free, and tells
        everyone who holds it (route_claim_slot_owner_timer_update);
     3  that answer: a refused claim loses its time; otherwise the holder is stored, and our own claim that is no
        longer the latest is let go;
     4  switch moves (RoomSwitches_BroadcastChanges's message): each switch's counter goes down;
     5  a player left: the machine that settles owners frees that player's room marks;
     6  one byte of a network record (gNetMsg; not known yet);
     7  a door locked or unlocked, with its pose (Door_SetLockedAndBindPose);
     9  an item used from afar (Item_RunRemoteOperation);
     10 three numbers of a player's tables (D_0048BE24 to D_0048BE2C; not known yet).
   Called by dispatch_received_gameplay_message, dispatch_single_gameplay_message, func_00821950 and sync_host_sub.
   Name: worked out from what it does.
   Code note: a draft. It does what the original does, but 105 of the original's 258 machine instructions differ (the
   count on the line below).

   Games: File 1 only.
   Versions: Japanese. */
void Net_RecvFlagMsg(RoomNetMsgF1 *m) {
    s32 i;

    if (is_session_submode_1_or_2() == 0) {
        return;
    }
    switch (m->kind) {
    case 0:
        if (m->u.event.on != 0) {
            gWorldState.flagOwner[m->u.event.flag] = m->from + 1;
            EvFlag_Set(m->u.event.flag);
            return;
        }
        EvFlag_Clear(m->u.event.flag);
        break;
    case 1:
        if (m->u.word.on != 0) {
            FlagWord_Set(m->u.word.row, m->u.word.bit, m->u.word.col);
            if (m->u.word.col == 2) {
                Switch_PlayByFlag(m->u.word.row, m->u.word.bit);
            }
        } else {
            FlagWord_Clear(m->u.word.row, m->u.word.bit, m->u.word.col);
        }
        break;
    case 2: {
        ClaimTakeF1 *b = &m->u.take;

        if (is_session_up() == 0) {
            break;
        }
        if (b->take != 0) {
            if (gWorldState.claimHolder[b->claim] == 0xFF || gWorldState.claimHolder[b->claim] == m->from) {
                gWorldState.claimHolder[b->claim] = m->from;
                gWorldState.claimStamp[b->claim] = b->value;
                route_claim_slot_owner_timer_update(b->claim, m->from, 0, b->value);
            } else {
                route_claim_slot_owner_timer_update(b->claim, m->from, 1, b->value);
            }
        } else if (gWorldState.claimHolder[b->claim] == m->from && gWorldState.claimStamp[b->claim] == b->value) {
            gWorldState.claimHolder[b->claim] = 0xFF;
            gWorldState.claimStamp[b->claim] = -1;
            route_claim_slot_owner_timer_update(b->claim, 0xFF, 0, -1);
        }
        break;
    }
    case 3: {
        ClaimAnswerF1 *b = &m->u.answer;

        if (b->granted != 0) {
            if (gGame.playerNo == b->holder && gWorldState.claimCount[b->claim] == b->value) {
                gWorldState.claimTime[b->claim] = 0;
            }
        } else if (is_session_up() == 0) {
            if (gGame.playerNo == b->holder && gWorldState.claimCount[b->claim] != b->value) {
                Claim_RequestOrRelease(b->claim, 0, 0);
                break;
            }
            gWorldState.claimHolder[b->claim] = b->holder;
            gWorldState.claimStamp[b->claim] = b->value;
        }
        break;
    }
    case 4:
        for (i = 0; i < m->u.doors.count; i++) {
            RoomCounter_Decrease(m->u.doors.hits[i].room, m->u.doors.hits[i].slot, m->u.doors.hits[i].amount);
        }
        break;
    case 5:
        if (is_session_up() != 0) {
            invalidate_registry_owner(m->from);
        }
        break;
    case 6:
        gNetMsg[m->u.released.set][0x5E] = m->u.released.value;
        break;
    case 7:
        Door_SetLockedAndBindPose(m->u.lock.room, m->u.lock.bit, m->u.lock.on);
        break;
    case 9:
        Item_RunRemoteOperation(m->u.item.slot, m->u.item.who, m->u.item.op, m->u.item.pos);
        break;
    case 10:
        gWorldState.timers[m->from].on[m->u.tbl.idx] = m->u.tbl.a;
        gWorldState.timers[m->from].arg[m->u.tbl.idx] = m->u.tbl.b;
        gWorldState.timers[m->from].count[m->u.tbl.idx] = m->u.tbl.c;
        break;
    }
}
