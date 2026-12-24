/* FILE 1 JP/US + FILE 2 ONLY | online > game session > aq09.c */
/* NETAQ.BIN: the AQ session's control messages.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/aq/aq09.c. */
#include "capcom/types_4.h"

#include "control_message.h"
#include "gamedecl.h"
#include "netwk_lobby_screens.h"
#include "engine_starting_up_decls.h"
#include "aq09_decls.h"
#include "game.h"
#include "online_game_session_decls.h"

#define OTHER_DATA_MAX 0x20     /* the most bytes of another player's data a message carries */

/* Acts on a gameplay message that arrived on channel n (1 to 9) from player m[2]: bundles (1 to 4), flags (5), game
   setup while the game starts (6, state 7) and item and member news after it, item, position and room-entry news
   (7), room marks and actor updates (8) and actor descriptors (9). SINGLE.BIN has the same dispatcher for the offline
   game (dispatch_single_gameplay_message). File 2 has no difficulty message: its type 5 repeats type 0.
   File 1 JP/US + File 2 only. */
void dispatch_received_gameplay_message(s32 n, u8 *m) {
    s32 from;
    s32 bit;
    u8 *p;
    u8 slot;

    if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
        draw_debug_text_at_cursor(n % 4 * 6 + 0xD, n / 4 + 7, D_008246E8, n);
    }
    if (n < 0) {
        return;
    }
    from = m[2];
    switch (n) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        if (from != gGame.playerNo) {
            unpack_bundled_messages(n, m, 0);
        }
        break;
    case 5:
        if (gGame.unkA6 == 0 && from != gGame.playerNo) {
            Net_RecvFlagMsg(m);
        }
        break;
    case 6:
        if (gGame.state == 7) {
            switch (m[0]) {
            case 0:
                gRandomSeed = m[6] | (m[7] << 8);
                gGame.step2++;
                break;
            case 1:
                gPeerCharacters[m[4]][0] = m[5];
                gPeerCharacters[m[4]][1] = m[6];
                gPeerCharacters[m[4]][2] = m[7];
                break;
            case 2:
                gGame.unk62 = m[4];
                break;
            case 3:
                gGame.unkB7 = 1;
                break;
            case 5:
#ifdef VERSION_F2
                gRandomSeed = m[6] | (m[7] << 8);
                gGame.step2++;
#else
                if (from != gGame.playerNo) {
                    gGame.difficulty = m[4];
                    gGame.unkBB = 1;
                }
#endif
                break;
            case 6:
                if (from != gGame.playerNo) {
                    gRandomByte = m[4];
                    gGame.unkC5 = 1;
                }
                break;
            case 7:
                if (gGame.step == 3) {
                    bit = 1 << from;
                    if (!(gGame.unkB6 & bit)) {
                        gGame.unkB6 |= bit;
                    }
                }
                break;
            case 8:
                break;
            }
        } else {
            switch (m[0]) {
            case 0:
                if (from != gGame.playerNo) {
                    Item_ApplyReceivedAck(m);
                }
                break;
            case 1:
#ifdef VERSION_F2
            case 2:
                func_661020(m);
#else
                mark_member_bit(m);
#endif
                break;
            case 4:
                slot = m[4];
                bit = 1 << slot;
                if (!(gGame.unkB6 & bit)) {
                    gGame.unkB6 |= bit;
                    if (gGame.unkBF != 0) {
                        gGame.unkBF--;
                    }
                }
                p = &D_00825D28[slot];
                if (*p != 0) {
                    *p = 0;
                    if (gGame.unk62 != 0) {
                        gGame.unk62--;
                    }
                }
                break;
#ifdef VERSION_F2
            case 8:
                func_001AC0B0(8, from);
                break;
            case 9:
                func_001AC0B0(9, from);
                break;
#endif
            }
        }
        break;
    case 7:
        switch (m[0]) {
        case 0:
            if (m[4] == gGame.playerNo + 1) {
                Item_SetRequestReply(m[4], m[5], m[6]);
            }
            break;
        case 1:
            if (D_00825CF5[0] == 0 && ((AnswerTimeMsg *)m)->to == gGame.playerNo) {
                D_00825CF8[0] = ((AnswerTimeMsg *)m)->time;
            }
            break;
        case 2:
            apply_addressed_peer_actor_transform(m);
            break;
        case 3:
            m[0] = m[3];
            Net_RecvFlagMsg(m);
            break;
        case 4:
            switch (m[4]) {
            case 0:
#ifdef VERSION_F2
                func_007D3170(m[5], m[6], 1);
#else
                func_00821130(m[5], m[6], 1);
#endif
                break;
            case 1:
                func_008212F0(m[5], m[6], 1);
                break;
            case 2:
                break;
            }
            break;
        }
        break;
    case 8:
        if ((u8)from & 0x80) {
            RoomMark_ReadMessage(n, m, 0);
        } else if (gGame.unkA6 == 0) {
            Enemy_ApplyMessage(n, m, 0);
        }
        break;
    case 9:
        if (gGame.unkA6 == 0) {
            apply_auxiliary_actor_descriptor(m, 0);
        }
        break;
    }
}

/* Copies another player's data out of message d (at most 0x20 bytes) and, unless flag is set, passes it to the host
   sync for that player.
   File 1 JP/US + File 2 only. */
// src: MH1 0x0022D740
void set_other_data(ControlMsg *m, int flag) {
    ForwardMsg buf;
    u8 *src = m->payload;
    ForwardMsg *b = &buf;
    int pl = m->player;
    int n;

    {
        s32 t = m->first;
        b->kind = 1;
        b->first = t;
    }
    n = m->payload[1];
    if (n > OTHER_DATA_MAX) {
        n = OTHER_DATA_MAX;
    }
    memcpy(b->data, src, n);
    if (flag == 0) {
        sync_host_sub(b, pl - 1);
    }
}

/* dispatch_received_control_channel: deals with one message that came from another player during an online game.

   What the player sees: nothing directly; this keeps each console's picture of the other players up to date.
   When the game runs it: for every "control" message that arrives while a game is being played online.
   How it works: each message comes on a numbered channel. Channels 1 to 4 and 7 carry a player's data, which is
   copied into that player's record (set_other_data). Channels 0, 5, 6 and 8 need nothing done here; what they
   carry is not known yet.
   In: id, the channel's number; d, the message. Out: nothing.

   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. File 1's European disc has no online play. */
void dispatch_received_control_channel(s32 id, ControlMsg *d) {
    /* A leftover from development: it would write the channel's number on screen, in a grid four across, if two
       developer switches (0 and 0x68) were on. disabled_feature_query_zero always answers 0 in the finished game, so
       this never runs. D_00824748 is the text pattern it would use. */
    if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
        draw_debug_text_at_cursor((id % 4) * 6 + 0xD, id / 4 + 7, D_00824748, id);
    }
    switch (id) {
    case 1:
    case 2:
    case 3:
    case 4:
        set_other_data(d, 0);
        break;
    case 7:
        set_other_data(d, 0);
        break;
    case 0:
    case 5:
    case 6:
    case 8:
        break;
    }
}
