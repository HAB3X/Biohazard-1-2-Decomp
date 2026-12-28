/* FILE 1 JP/US + FILE 2 ONLY | online > game session > aq09.c */
/* NETAQ.BIN: what a console does with a message another player's console sent during an online game. Each message comes
   on a numbered channel (0 to 9) and starts with a kind byte (m[0]); byte 2 says which player sent it. Gameplay
   messages (dispatch_received_gameplay_message) move characters, enemies, items and rooms; control messages
   (dispatch_received_control_channel) are requests for the host, the console that keeps the session.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/main/aq/aq09.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "capcom/types_4.h"

#include "control_message.h"
#include "gamedecl.h"
#include "netwk_lobby_screens.h"
#include "engine_starting_up_decls.h"
#include "aq09_decls.h"
#include "game.h"
#include "online_game_session_decls.h"

#define OTHER_DATA_MAX 0x20     /* the most bytes of another player's data a message carries */

/* Acts on one gameplay message m that came in on channel n from player m[2]: this is how you see the other players
   move, pick things up, change rooms and fight. Runs for every gameplay message that arrives during an online game
   (process_received_messages). SINGLE.BIN has the same switch for the offline game (dispatch_single_gameplay_message).

   Step map (by channel):
     1-4  a bundle of another player's character updates (unpack_bundled_messages).
     5    a scenario flag message (Net_RecvFlagMsg).
     6    before play (gGame.state 7), the game's set-up: random seed, characters, the difficulty and a random byte;
          during play, items, members and player marks.
     7    item request answers, the host's time, players' places, flags, and rooms entered or left.
     8    room marks (a sender with bit 0x80) or enemy news (Enemy_ApplyMessage).
     9    an NPC's news (apply_auxiliary_actor_descriptor).
   Several kinds are skipped when they come from this console's own player (from == gGame.playerNo, our number).
   A channel is one of the nine numbered lines the consoles' messages travel on.
   The notes it writes, by their place in gGame where they have no name yet: unk62 a count of players still in (one
   less as each leaves); unkB6 one mark per player (seen in set-up step 3, or gone from the game); unkBF the count of
   characters in the game; unkB7, unkBB and unkC5 marks that a set-up message came. While gGame.unkA6 is set (what
   sets it is not known yet), scenario flags and enemy and NPC news are ignored. D_00825D28 holds one "still in the
   game" mark per player, D_00825CF5 is 1 on the host and D_00825CF8 is the session's time count.
   Name: worked out from what it does.

   How the games differ: in set-up, File 1's kind 5 sets the difficulty; File 2 has no difficulty message and treats
   kind 5 as the random seed (kind 0). During play File 1's kind 1 sets a member's bit (mark_member_bit); File 2 passes
   kinds 1 and 2 to func_661020 and kinds 8 and 9 to func_001AC0B0, which does nothing. File 2 has its own room-entry
   function (func_007D3170) in place of File 1's func_00821130.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void dispatch_received_gameplay_message(s32 n, u8 *m) {
    s32 from;
    s32 bit;
    u8 *p;
    u8 slot;

    /* A leftover debug display: it would write the channel's number on screen. disabled_feature_query_zero always
       answers 0 in the finished game, so it never shows. */
    if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
        draw_debug_text_at_cursor(n % 4 * 6 + 0xD, n / 4 + 7, D_008246E8, n);
    }
    if (n < 0) {
        return;
    }
    /* Who sent the message (player 0 to 3). */
    from = m[2];
    switch (n) {
    case 0:
        break;
    /* Channels 1-4: another console's bundle of character updates. */
    case 1:
    case 2:
    case 3:
    case 4:
        if (from != gGame.playerNo) {
            unpack_bundled_messages(n, m, 0);
        }
        break;
    case 5:
        /* Channel 5: a scenario flag, unless gGame.unkA6 is set. */
        if (gGame.unkA6 == 0 && from != gGame.playerNo) {
            Net_RecvFlagMsg(m);
        }
        break;
    case 6:
        /* Channel 6 before play (state 7): the game's set-up. */
        if (gGame.state == 7) {
            switch (m[0]) {
            case 0:
                /* Kind 0: the random seed (two bytes), then on to the next set-up step. */
                gRandomSeed = m[6] | (m[7] << 8);
                gGame.step2++;
                break;
            case 1:
                /* Kind 1: which character player m[4] plays, in three bytes. */
                gPeerCharacters[m[4]][0] = m[5];
                gPeerCharacters[m[4]][1] = m[6];
                gPeerCharacters[m[4]][2] = m[7];
                break;
            case 2:
                /* Kind 2: the count of players taking part (gGame.unk62; kind 4 counts it down as players leave). */
                gGame.unk62 = m[4];
                break;
            case 3:
                /* Kind 3: notes the message came (gGame.unkB7). */
                gGame.unkB7 = 1;
                break;
            case 5:
                /* Kind 5: File 2 takes it as the random seed again; File 1 as the difficulty another player chose. */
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
#ifdef VERSION_F2_PAL
                gRandomByte = m[4];
                gRandomSeed = *(u16 *)&m[6];
                gGame.unkC5 = 1;
#else
                if (from != gGame.playerNo) {
                    /* Kind 6: a random byte from another player; gGame.unkC5 notes it came. */
                    gRandomByte = m[4];
                    gGame.unkC5 = 1;
                }
#endif
                break;
            case 7:
                /* Kind 7: in set-up step 3, marks the sender in gGame.unkB6 (a bit per player). */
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
            /* Channel 6 during play. */
            switch (m[0]) {
            case 0:
                if (from != gGame.playerNo) {
                    /* Kind 0: another player got an item. */
                    Item_ApplyReceivedAck(m);
                }
                break;
            case 1:
                /* Kind 1 (and 2 in File 2): a member's news; File 1 sets their bit (mark_member_bit). */
#ifdef VERSION_F2
            case 2:
                func_661020(m);
#else
                mark_member_bit(m);
#endif
                break;
            case 4:
                /* Kind 4: player m[4] has gone from the game: mark their bit in gGame.unkB6 once and count down the
                   characters in the game (unkBF); clear their "still in" mark (D_00825D28) and count down the players
                   taking part (unk62). */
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
            /* Kinds 8 and 9 (File 2): func_001AC0B0 does nothing with them. */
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
        /* Channel 7: answers and news meant for one player. */
        switch (m[0]) {
        case 0:
            if (m[4] == gGame.playerNo + 1) {
                /* Kind 0: the host's answer to our item request (m[4] is our player number plus 1). */
                Item_SetRequestReply(m[4], m[5], m[6]);
            }
            break;
        case 1:
            /* Kind 1: the host's time; kept when this console is not the host and the answer is ours. */
            if (D_00825CF5[0] == 0 && ((AnswerTimeMsg *)m)->to == gGame.playerNo) {
                D_00825CF8[0] = ((AnswerTimeMsg *)m)->time;
            }
            break;
        case 2:
            /* Kind 2: a player's place and the way they face. */
            apply_addressed_peer_actor_transform(m);
            break;
        case 3:
            /* Kind 3: a scenario flag message passed on; its own kind is in byte 3. */
            m[0] = m[3];
            Net_RecvFlagMsg(m);
            break;
        case 4:
            /* Kind 4: player m[5] entered (0) or left (1) room m[6]. */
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
        /* Channel 8: a room mark (sender bit 0x80), else an enemy's news. */
        if ((u8)from & 0x80) {
            RoomMark_ReadMessage(n, m, 0);
        } else if (gGame.unkA6 == 0) {
            Enemy_ApplyMessage(n, m, 0);
        }
        break;
    case 9:
        /* Channel 9: an NPC's news. */
        if (gGame.unkA6 == 0) {
            apply_auxiliary_actor_descriptor(m, 0);
        }
        break;
    }
}

/* Copies the data in control message m (a request from another console for the host: an item, the time, a place, a flag
   or a room change; at most 32 bytes) into a message in sync_host_sub's form and, when flag is 0, hands it to
   sync_host_sub, which answers it for the player who sent it (counted from 0 there, from 1 in m). Runs for control
   channels 1 to 4 and 7 (dispatch_received_control_channel), each frame of an online game; the player sees the answers,
   such as an item they asked for being theirs.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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
    /* The data's length is its second byte; at most 0x20 (32) bytes. */
    n = m->payload[1];
    if (n > OTHER_DATA_MAX) {
        n = OTHER_DATA_MAX;
    }
    memcpy(b->data, src, n);
    if (flag == 0) {
        sync_host_sub(b, pl - 1);
    }
}

/* Acts on one control message d that came in on channel id during an online game: channels 1 to 4 and 7 carry a request
   for the host (an item, the time, a place, a flag or a room change), handed to set_other_data. A control message is
   one about the session itself rather than a character's moves; a channel is one of the nine numbered lines the
   messages travel on. Channels 0, 5, 6 and 8 do nothing here. You see nothing directly; it keeps the consoles in step.
   Runs for every control message that arrives (process_received_messages).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. File 1's European disc has no online play. */
void dispatch_received_control_channel(s32 id, ControlMsg *d) {
    /* A leftover from development: it would write the channel's number on screen, in a grid four across, if two
       developer switches (0 and 0x68) were on. disabled_feature_query_zero always answers 0 in the finished game, so
       this never runs. D_00824748 is the text pattern it would use. */
    if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
        draw_debug_text_at_cursor((id % 4) * 6 + 0xD, id / 4 + 7, D_00824748, id);
    }
    /* Channels 1-4 and 7: a request; the rest are ignored. */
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
