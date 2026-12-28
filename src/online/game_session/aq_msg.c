/* FILE 1 JP/US + FILE 2 ONLY | online > game session > aq_msg.c */
/* NETAQ.BIN: the online game's messages between the consoles. "AQ" is Capcom's library that passes them over the
   network (the CngNetAQ functions). In the order of the file: acting on a message another console passed on
   (sync_host_sub); sending ours (route_outgoing_gameplay_message, the small per-player buffers, the room list
   changes, a player entering or leaving a room); the host's answers to item requests; the session's start
   (func_00821B50) and its step each frame (func_00821D60: receive, act, send); the player's play summary for the lobby;
   and the lines of the results text. SINGLE.BIN (offline_mode/single.c) stands in for this file offline, with the
   same messages kept on one console.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "capcom/types_4.h"
#include "control_message.h"
#include "actor_step.h"
#include "gamedecl.h"
#include "push_zone.h"
#include "ui_page_cb.h"
#include "engine_files_and_disc_decls.h"
#include "engine_starting_up_decls.h"
#include "game_items_decls.h"
#include "menus_character_select_decls.h"
#include "online_game_session_decls.h"
#include "shared_decls.h"
#include "cri/stdio_2.h"
#include "tentacle_tip.h"
#include "aq_msg_externs.h"
#include "capcom/em.h"
#define NULL 0

#ifdef VERSION_F2
#define AQPLAYER_SIZE 0x1100
#else
#define AQPLAYER_SIZE 0x10E0
#endif


/* a player's work in the game overlay: 0x10E0 bytes each from 0x476DD0 (File 2: 0x1100 from 0x47BD30) */
typedef struct {
    u8 unk_0x0;
    u8 unk_0x1;             /* 0x01 */
    u8 unk_0x2[0x36];
    VEC3 pos;               /* 0x38 */
    u8 unk_0x44[0x92 - 0x44];
    s16 unk_0x92;           /* 0x92 */
    u8 unk_0x94[0x1E2 - 0x94];
    u16 unk_0x1E2;          /* 0x1E2 */
    u8 unk_0x1E4[AQPLAYER_SIZE - 0x1E4];
} AQPLAYER;

/* the AQ session's state at gAqState (0x60 bytes) */

/* a player's pending data (MH1's PLPUT): 12 bytes each from D_00825CC0 */

/* a packet as the AQ layer queues it: 0x100 bytes (MH1's AQPKT layout) */
typedef struct {
    u16 channel;            /* 0x00 */
    s8 seq;                 /* 0x02 */
    u8 size;                /* 0x03 the message's size */
    s32 time;               /* 0x04 */
    u16 to;                 /* 0x08 */
    u8 type;                /* 0x0A the message's type */
    u8 flag;                /* 0x0B */
    u8 data[0xF4];          /* 0x0C the message */
} AQPACKET;

/* message 1 (10 bytes): an answer to player `player` */
typedef struct {
    u8 type;
    u8 size;
    u8 unk_0x2;
    u8 unk_0x3;
    s32 time;               /* 0x04 */
    u8 player;              /* 0x08 */
    u8 unk_0x9[3];
} AQMSG_ANS;

/* message 2 (0x18 bytes): a player's position */
typedef struct {
    u8 type;
    u8 size;
    u8 unk_0x2;
    u8 unk_0x3;
    VEC3 pos;
    s16 unk_0x10;
    s16 unk_0x12;           /* 0x12 */
    s16 player;             /* 0x14 */
} AQMSG_POS;


extern AQPLAYER gPlayers[];
extern u8 D_00476FB2[][AQPLAYER_SIZE];   /* the low byte of unk_0x1E2 of each player */
char D_00824780[] = "AQ buff full (%d)";
char D_008247A0[] = "!!Send data full (%d)!!";
char D_008247C0[] = "!!PL DATA full (%d)!!";
char D_00824800[] = "%d.%d.%d.%d:8653";
char D_00824890[] = "OTHER AQ EXEC (%d)";
char D_008248B0[] = "MY AQ EXEC (%d)";

int CngNetAQBuffCheck(int);
int CngNetAQBuffInit(int, void *, int, int);
u8 *CngNetAQDataSearch(int);
int CngNetAQDataTrans2Work(int, void *, u8);
int CngNetAQDisconnectUserIDGet(int);
int CngNetAQDropOutSet(int, int);
int CngNetAQHostIPSet(int, char *);
int CngNetAQInit(int);
int CngNetAQIsHost(int);
f32 CngNetAQNetTimeGet(int);
int CngNetAQPacketReceive(int);
int CngNetAQPoll(int);
int CngNetAQSendBuffInit(int, void *, int);
int CngNetAQSendBuffReset(int);
void CngReceiveBuffAdjust(int);
void *memcpy(void *dst, const void *src, u32 n);
char *strcpy(char *, const char *);
void send_room_table_changes(void);
char D_00824818[] = "S=%3d / R=%3d";
char D_00824830[] = "FLAG %d , SIZE %d";
char D_00824850[] = "FLAG %d , SIZE %d (%d)";
char D_00824868[] = "%d %d %d %d";
char D_00824880[] = "MCSLS_ERR %08X";
void Player_BecomeZombie();
void coalesce_outgoing_peer_message(int chan, u8 *msg, int mode);
void remove_player_from_room(s32 player);
void handle_shared_object_request(u8 *d, int idx, int x);
void receive_session_packets(void);
void process_received_messages(int mode);
/* sends a message on a channel (1-9); the packet is a 0x10-byte head (AQPACKET) and the message (map/online.md) */
void enqueue_outgoing_net_message(int chan, u8 *msg, int mode, u8 seq);
void format_aq_record_text(AQRESULT *r, char *out);
/* the game overlay's item functions; File 2's also take the player */
#ifdef VERSION_F2
int Grid_HasCapacity(u8, u8);
void Grid_IncrementCount(u8, u8);
void Grid_DecrementCount(u8, u8);
int Grid_ClaimSecondaryDirection(u8, u16, u8);
void Grid_ClearSecondaryClaim(u8, u8);
#define AQ_FOR(player) , (player)
#else
int Grid_ClaimSecondaryDirection(u8, u16);
#define AQ_FOR(player)
#endif

/* Acts on a message another console passed on, by its type (data[3]): 0 an item request (answered), 1 a time request
   (answered with the time), 2 a request for our place (sent back), 3 a scenario flag message, 4 a room list change.
   Types 0 and 1 are answered only on the host (the console that keeps the session; D_00825CF5 is 1 there). In: d, the
   message; idx, the player who sent it. Runs for each control message that comes in from another console during an
   online game (set_other_data). SINGLE.BIN's sync_host_sub is the offline twin.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void sync_host_sub(ForwardMsg *d, int idx) {
    if (d->kind != 0) {
        switch (d->data[3]) {
        case 0:
            /* Type 0: answer the item request. */
            if (D_00825CF5[0] != 0) {
                handle_shared_object_request((u8 *)d, idx, 0);
            }
            break;
        case 1:
            /* Type 1: answer with the time: the host's own time count (D_00825CF8, the time the host's answers set on
               every console) plus 6 (the unit is not known yet). While the answer is queued the count holds the
               asker's time (d->first), so the answer is stamped with it; then the host's own is put back. */
            if (D_00825CF5[0] != 0) {
                AQMSG_ANS m;
                s32 time = D_00825CF8[0];

                m.size = 0xA;
                m.player = idx;
                m.type = 1;
                m.unk_0x3 = 1;
                m.unk_0x2 = 0;
                m.time = time + 6;
                D_00825CF8[0] = d->first;
                enqueue_outgoing_net_message(7, (u8 *)&m, 0, 4);
                D_00825CF8[0] = time;
            }
            break;
        case 2:
            /* Type 2: send our place to the player who asked. */
            if (idx != gGamePlayerNo[0]) {
                send_my_position(idx);
            }
            break;
        case 3:
            /* Type 3: a scenario flag changed. */
            Net_RecvFlagMsg(d->data);
            break;
        case 4:
            /* Type 4: sub-kind 2 carries new room lists; 0 and 1 (enter, leave) are not acted on here. */
            switch (d->data[4]) {
            case 0:
                break;
            case 1:
                break;
            case 2:
                apply_room_table_update(d->data);
                break;
            }
            break;
        }
    }
}

/* Sends a message from this console to the others. When the game runs it: whenever the game's online code sends a
   message (options.c's Session_SendMessage calls it by its address, func_00820860, in online play). In: chan, the
   receiver (1 to 9; 10 is sent as 8); msg, the message; mode, 0 to one player; seq, a number that goes with the message
   to say what kind of traffic it is (its use on the other side is not known yet). Nothing is sent while the session is
   not running (D_00825CF4) or, before its first frame (the session's frame count, gAqState's 0x08, still 0), to anyone
   but channels 6 and 7. It also refuses when the library's send room is low (gAqState's 0x03 below 2) or this frame has
   512 bytes (0x200) or more to send (gAqState's 0x28, plus our waiting bundle, D_00825CC0). SINGLE.BIN's func_00821170
   is the offline twin.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void route_outgoing_gameplay_message(int chan, u8 *msg, int mode, u8 seq) {
    AQSTATE *s = &gAqState;
    AQPENDING *t;
    s32 n;

    /* Only while the session runs (D_00825CF4); before the first frame only channels 6 and 7. */
    if (D_00825CF4[0] != 0) {
        if (s->unk_0x8 == 0 && chan != 6 && chan != 7) {
            return;
        }
        /* 0xA goes to channel 8; 1 to 9 get our number as the sender; anything else is dropped. */
        if (chan == 0xA) {
            chan = 8;
        } else if (chan > 0 && chan < 0xA) {
            msg[2] = gGamePlayerNo[0];
        } else {
            return;
        }
        /* To players 1 to 4, one at a time: add it to that player's small buffer instead. */
        if (chan > 0 && chan < 5 && mode == 0) {
            coalesce_outgoing_peer_message(chan, msg, mode);
            return;
        }
        /* Not ready to send (the library's buffer check below 2): "AQ buff full" on the debug display. */
        if (s->unk_0x3 < 2) {
            if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
                draw_debug_text_colored(0xF, 3, 0xFFFF0000, D_00824780, s->unk_0x3);
            }
            return;
        }
        /* Our waiting bundle (plus its 16-byte heading) and the bytes sent this frame: 512 (0x200) or more is too much
           ("Send data full"). */
        t = &D_00825CC0[gGamePlayerNo[0]];
        n = s->unk_0x28;
        if (t->size != 0) {
            n += (s16)(s32)t->size + 0x10;
        }
        if (n >= 0x200) {
            if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
                draw_debug_text_colored(0xF, 3, 0xFFFF0000, D_008247A0, n);
            }
            return;
        }
        /* Send it; the debug display shows the receiver. */
        enqueue_outgoing_net_message(chan, msg, mode, seq);
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(chan % 4 * 6 + 0xD, chan / 4 + 0xC, 0xFFFF0000, D_008247B8, chan);
        }
    }
}

/* Adds a message to player chan's small outgoing buffer (D_00825CC0), so several small messages go as one at the end of
   the frame (flush_peer_message_accumulators). When the buffer is already for another player, the message is sent at
   once instead. In online play (session mode 1; 0 is offline) only messages for our own player's buffer are kept: one
   for any other player is dropped, not sent. Each buffer holds under 172 bytes (0xAC), and the frame's total must stay
   under 512. Runs each time the online game sends a message to one player (route_outgoing_gameplay_message). In: chan,
   the receiver (1 to 4); msg, the message; mode, 0 (reused inside to hold byte counts).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void coalesce_outgoing_peer_message(int chan, u8 *msg, int mode) {
    s32 size;
    AQPENDING *t;
    s32 len;

    if (chan == 0) {
        return;
    }
    /* Online (session mode 1), only our own player's messages are kept; others are dropped. */
    if (get_session_mode_byte() == 1 && chan - 1 != gGamePlayerNo[0]) {
        return;
    }
    len = msg[1];
    t = &D_00825CC0[chan - 1];
    if (len == 0) {
        return;
    }
    /* The message's length, rounded up to 4 bytes. */
    size = (len + 3) / 4 * 4;
    /* The buffer holds another player's messages: send this one on its own. */
    if (t->channel != -1 && t->channel != chan) {
        enqueue_outgoing_net_message(chan, msg, mode, 4);
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(chan % 4 * 6 + 0xD, chan / 4 + 0xC, 0xFFFF0000, D_008247B8, chan);
        }
        return;
    }
    /* Too many bytes this frame (512, 0x200): "Send data full". mode now holds the frame's byte count (D_00825D18). */
    mode = D_00825D18[0];
    if (t->size != 0) {
        mode += (s16)(s32)t->size + 0x10;
    }
    if (mode >= 0x200) {
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(0xF, 3, 0xFFFF0000, D_008247A0, mode);
        }
        return;
    }
    /* The buffer is for this player now; 172 bytes (0xAC) or more do not fit ("PL DATA full"). */
    t->channel = chan;
    mode = t->size + size;
    if (mode >= 0xAC) {
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(0xF, 3, 0xFFFF0000, D_008247C0, mode);
        }
        return;
    }
    /* Add the message to the buffer. */
    t->size = mode;
    memcpy(t->cur, msg, len);
    t->cur += size;
}

/* Sends what the four small outgoing buffers collected this frame, each as one message with a 4-byte heading (its kind,
   length, sender and channel), then empties them. In online play (session mode 1) only our own player's buffer is sent.
   When the game runs it: once a frame, just before the frame's packet goes out (func_00822760). Stops with "AQ buff
   full" when the library's send room (D_00825CF3, as CngNetAQBuffCheck gave it) is below 2.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void flush_peer_message_accumulators(void) {
    AQPENDING *t;
    s32 i;

    for (i = 0; i < 4; i++) {

        /* Online, only our own buffer. */
        if (get_session_mode_byte() == 1 && i != gGamePlayerNo[0]) {
            continue;
        }
        t = &D_00825CC0[i];
        /* A buffer with a receiver and something in it. */
        if (t->channel != -1 && t->size != 0) {
            u8 m[176];
#ifdef VERSION_F2_PAL
            u8 *q;
#endif

            if (D_00825CF3[0] < 2) {
                if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
                    draw_debug_text_colored(0xF, 3, 0xFFFF0000, D_00824780, D_00825CF3[0]);
                }
                break;
            }
#ifdef VERSION_F2_PAL
            m[0] = 0;
            m[1] = (u8)t->size + 4;
            q = m;
            q++;
            q++;
            *q++ = i;
            *q++ = 0;
            memcpy(q, t->top, t->size);
#else
            /* Wrap the buffer's bytes in one message (4-byte header) and send it to its receiver. */
            m[0] = 0;
            m[1] = (u8)t->size + 4;
            m[2] = i;
            m[3] = 0;
            memcpy(m + 4, t->top, t->size);
#endif
            enqueue_outgoing_net_message(t->channel, m, 0, 4);
            if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
                draw_debug_text_colored(t->channel % 4 * 6 + 0xD, t->channel / 4 + 0xC, 0xFFFF0000, D_008247B8,
                                        t->channel);
            }
        }
    }
    {
        s32 j;

        /* Empty all four buffers. */
        for (j = 0; j < 4; j++) {
            D_00825CC0[j].cur = D_00825CC0[j].top;
            D_00825CC0[j].size = 0;
            D_00825CC0[j].channel = -1;
        }
    }
}

/* The host tells the other consoles which rooms' player lists changed. Each room has four player bytes (0xFF for an
   empty place); this compares the current lists (D_00825410, the copy joins and leaves change) with the copies last
   sent (D_00825610). When the game runs it: once a frame on the host. More than eight changed rooms hang the game (an
   endless loop, as in the original). SINGLE.BIN's emit_single_room_owner_deltas is the offline twin.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void send_room_table_changes(void) {
    u8 m[48];
    u8 *p;
    s32 i;
    s32 count;
    u8 *len;                /* the message's length byte, m[1]; Code note: written through this, as the original does */

    /* Only the host: start a room list message (type 4, sub-kind 2) from us. */
    if (D_00825CF5[0] != 0) {
        len = &m[1];
        m[0] = 4;
        *len = 0;
        m[3] = 4;
        m[4] = 2;
        m[5] = 0;
        m[2] = gGamePlayerNo[0];
        p = m + 6;
        count = 0;
        /* For each of the 128 rooms: when any of its four players changed, add the room's number and its four player
           bytes (5 bytes), and remember them as sent. */
        for (i = 0; i < 128; i++) {
            u8 *a = D_00825610[i];
            u8 *b = D_00825410[i];
            u8 *y = b;              /* Code note: kept in this order to rebuild the original */
            u8 *x = a;
            s32 k;

            for (k = 0; k < 4; k++, x++, y++) {
                if (*x != *y) {
#ifdef VERSION_F2_PAL
                    *p++ = i;
                    *p++ = b[0];
                    *p++ = b[1];
                    *p++ = b[2];
                    *p++ = b[3];
                    count++;
#else
                    p[0] = i;
                    p[1] = b[0];
                    p[2] = b[1];
                    p[3] = b[2];
                    p[4] = b[3];
                    count++;
                    p += 5;
#endif
                    memcpy(a, b, 4);
                    break;
                }
            }
        }
        /* Something changed: more than 8 hangs; else send it to everyone. */
        if (count != 0) {
            if (count > 8) {
                for (;;) {
                }
            }
            *len = count * 5 + 6;
            enqueue_outgoing_net_message(7, m, 1, 4);
        }
    }
}

/* A player enters a room. In: player (0 to 3); row, the room; mode, 0 to tell the others, else to change the room lists
   here. With mode 0 it sends the "entered a room" message (type 4, sub-kind 0) for our own player, naming the room our
   player is in (the character's room number, gPlayers' 0x1E2). Else, on the host, it adds the player to the room's four
   places and takes them out of every other room's list. Runs when a player walks into a room (options.c's
   route_session_op_two_zero_args) and when that message comes in from another console
   (dispatch_received_gameplay_message). File 2 has its own copy in aq_items_f2.c; SINGLE.BIN's func_00821950 is the
   offline twin.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void func_00821130(int player, int row, int mode) {
    if (player < 4) {
        /* Tell the others: our player is in room v. */
        if (mode == 0) {
            u16 v = gPlayers[player].unk_0x1E2;

            if (v < 0x80) {
                u8 me = gGamePlayerNo[0];

                if (player == me) {
                    u8 m[16];

                    m[1] = 8;
                    m[6] = v;
                    m[0] = 4;
                    m[2] = me;
                    m[5] = me;
                    m[3] = 4;
                    m[4] = 0;
                    m[7] = 0;
                    enqueue_outgoing_net_message(7, m, 0, 4);
                }
            }
        } else if (D_00825CF5[0] != 0) {
            /* The host changes the lists here. */
            s32 i;
            s32 j;
            u8 *e;
            u8 *p;
            u8 *q;

            /* Already in this room's list: nothing to do. */
            for (i = 0, p = e = D_00825410[row]; i < 4; i++, p++) {
                if (*p == (u8)player) {
                    return;
                }
            }
            /* Put the player in the first empty place (0xFF). */
            for (i = 0; i < 4; i++, e++) {
                if (*e == 0xFF) {
                    *e = player;
                    break;
                }
            }
            /* Look through every room's four places (512 bytes). */
            p = D_00825410[0];
            for (i = 0; i < 512; i++, p++) {
                /* In another room's list: close the gap over the player and free the last place. */
                if (i / 4 != row && *p == (u8)player) {
                    q = D_00825410[i / 4];
                    for (j = 0; j < 4; j++, q++) {
                        if (*q == (u8)player) {
                            break;
                        }
                    }
                    for (; j < 3; j++, q++) {
                        q[0] = q[1];
                    }
                    *q = 0xFF;
                }
            }
        }
    }
}

/* A player leaves a room. In: player (0 to 3); the room (second number); the third, 0 to tell the others, else to
   change the room list here. With 0 it sends the "left a room" message (type 4, sub-kind 1) for our own player. Else,
   on the host, it takes the player out of the room's four places. Runs when our player walks out of a room (options.c's
   announce_own_player_left_room) and when that message comes in (dispatch_received_gameplay_message).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_008212F0(int player, int a1, int a2) {
    if (player < 4) {
        /* Tell the others which room our player was in. */
        if (a2 == 0) {
            u16 v = gPlayers[player].unk_0x1E2;

            if (v < 0x80) {
                u8 me = gGamePlayerNo[0];

                if (player == me) {
                    u8 m[16];

                    m[1] = 8;
                    m[6] = v;
                    m[0] = 4;
                    m[4] = 1;
                    m[2] = me;
                    m[5] = me;
                    m[3] = 4;
                    m[7] = 0;
                    enqueue_outgoing_net_message(7, m, 0, 4);
                }
            }
        } else if (D_00825CF5[0] != 0) {
            /* The host changes the list: close the gap over the player and free the last place. */
            s32 i;
            s32 j;
            u8 *e = D_00825410[a1];
            u8 *p;

            for (i = 0; i < 4; i++, e++) {
                if (*e == (u8)player) {
                    for (j = i, p = e; j < 3; j++, p++) {
                        p[0] = p[1];
                    }
                    *p = 0xFF;
                }
            }
        }
    }
}

/* Tells the other consoles that any player (0 to 3) leaves their room, when the third number is 0: the "left a room"
   message (type 4, sub-kind 1, 8 bytes: type, size, sender, type again, sub-kind, player, room, 0). func_008212F0 sends
   the same message for our own player only. Runs when options.c announces a player leaving a room
   (announce_player_left_room).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_00821400(int player, int a1, int a2) {
    u8 m[16];

    if (player < 4 && a2 == 0) {
        u16 v = gPlayers[player].unk_0x1E2;

        if (v < 0x80) {
            m[1] = 8;
            m[4] = 1;
            m[6] = v;
            m[0] = 4;
            m[5] = player;
            m[3] = 4;
            m[7] = 0;
            m[2] = gGamePlayerNo[0];
            enqueue_outgoing_net_message(7, m, 0, 4);
        }
    }
}

/* Takes a player (0 to 3) out of their room's four places in the room lists (gRoomPlayers): the later places move up
   and the last becomes empty (0xFF). When the game runs it: when a player's console drops out.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void remove_player_from_room(s32 player) {
    s32 i;
    s32 j;
    u8 *e;
    u8 *p;
    u16 v;

    if (player < 4) {
        v = gPlayers[player].unk_0x1E2;
        if (v < 0x80) {
            e = gRoomPlayers[v];
            for (i = 0; i < 4; i++, e++) {
                if (*e == (u8)player) {
                    for (j = i, p = e; j < 3; j++, p++) {
                        p[0] = p[1];
                    }
                    *p = 0xFF;
                }
            }
        }
    }
}

/* Answers a request from another console for a shared thing, as the host. When the game runs it: when a player asks to
   reserve an item or to take or put back a place in the game's shared tables (sync_host_sub, type 0). In: d, the
   message; idx, the player asking; x, nonzero to check that the request is for the room our player is in (the request's
   byte 0x0D against our player's room, D_00476FB2) and that our player is listed first in that room (func_008214A0).
   The answer is message 0 (1 yes, 2 no). Kinds: 1 reserve the item (answered), 2 let it go, 3 claim a direction in the
   item's grid entry (answered), 4 clear that claim (answered yes), 5 take one from an entry that has room (answered), 6
   put one back. The Grid_ functions keep these shared tables; what kinds 3 to 6 stand for in play is not known yet.
   Name: worked out from what it does.

   How the games differ: File 2's grid functions also take the player.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void handle_shared_object_request(u8 *d, int idx, int x) {
    /* The request's bytes: 8 the kind, 0x0C the item, 0x0D the room it is for, 0x0E the request's own number. */
    s32 kind = d[8];
    s32 host;
    s32 item = d[0xC];
    s32 state = d[0xD];
    s32 arg = d[0xE];

    /* With the check: the request must be for our player's room and our player first in it; else always allowed. */
    if (x != 0) {
        if ((u8)state == D_00476FB2[gGamePlayerNo[0]][0]) {
            host = func_008214A0(gGamePlayerNo[0]);
        } else {
            host = 0;
        }
    } else {
        host = 1;
    }
    switch (kind) {
    case 0:
        break;
    case 1:
        /* Reserve: yes when nobody else has it reserved. */
        kind = 2;
        if (ItemSlot_IsReservedByOther(item, idx) == 0) {
            if (host) {
                ItemSlot_Reserve(item, idx);
                kind = 1;
            }
        }
        send_peer_action_result_message(idx, kind, arg);
        break;
    case 2:
        /* Let it go: no answer. */
        ItemSlot_Release(item, idx);
        break;
    case 3: {
        /* Claim a direction (byte 0xF, made an angle): yes when free. */
#ifdef VERSION_F2
        u16 n = d[0xF] << 8;
#else
        s32 n = d[0xF] << 8;
#endif
        s32 res = 2;

#ifdef VERSION_F2
        if (host && Grid_ClaimSecondaryDirection(item, n, idx) != 0) {
            res = 1;
        }
#else
        if (Grid_ClaimSecondaryDirection(item, n) != 0) {
            if (host) {
                res = 1;
            }
        }
#endif
        send_peer_action_result_message(idx, res, arg);
        break;
    }
    case 4:
        /* Clear the claim: always yes. */
        Grid_ClearSecondaryClaim(item AQ_FOR(idx));
        send_peer_action_result_message(idx, 1, arg);
        break;
    case 5:
        /* Take one: yes when the pile has room. */
        kind = 2;
        if (Grid_HasCapacity(item AQ_FOR(idx)) != 0) {
            if (host) {
                Grid_IncrementCount(item AQ_FOR(idx));
                kind = 1;
            }
        }
        send_peer_action_result_message(idx, kind, arg);
        break;
    case 6:
        /* Put one back: no answer. */
        Grid_DecrementCount(item AQ_FOR(idx));
        break;
    }
}

/* Sends our player's place and heading to player v (message 2, 24 bytes). When the game runs it: when another console
   asks for our place (sync_host_sub, type 2).
   Name: worked out from what it does.
   Code note: written in the old style of C (the type after the brackets) so the number is passed unchanged, as the
   original does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void send_my_position(v)
s16 v;
{
    AQMSG_POS m;
    u8 me = gGamePlayerNo[0];
    AQPLAYER *p;

    m.size = 0x18;
    m.unk_0x2 = 0;
    m.type = 2;
    m.unk_0x3 = 2;
    p = &gPlayers[me];
    m.pos = p->pos;
    m.unk_0x10 = p->unk_0x92;
    m.unk_0x12 = v;
    m.player = me;
    enqueue_outgoing_net_message(7, (u8 *)&m, 0, 1);
}

/* Takes a place message meant for us (the one send_my_position sends): puts its sender's character there, facing the
   way it gives (gPlayers' 0x92, the heading), clears that player's waiting mark (D_00825D24) and sets the character's
   mark 0x80 (in its byte at 0x01; what it does is not known yet). Runs when such a message comes in during an online
   game (dispatch_received_gameplay_message).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void apply_addressed_peer_actor_transform(AQMSG_POS *m) {
    if (m->unk_0x12 == gGamePlayerNo[0]) {
        AQPLAYER *p = &gPlayers[m->player];

        p->pos = m->pos;
        p->unk_0x92 = m->unk_0x10;
        D_00825D24[m->player] = 0;
        gPlayers[m->player].unk_0x1 |= 0x80;
    }
}
#ifdef VERSION_F2_PAL
extern u8 gSessionEndKind[];            /* 1 or 2 once the session is left */
s32 func_001C7270(void);
s8 get_language_byte(u16 id);           /* the lines of a record's text in the language chosen */
#endif

/* Starts the online game session. When the game runs it: as the online game starts. It starts the AQ library (Capcom's
   library that passes game messages between consoles), its buffers (24 KB in, 512 bytes out) and the network once
   (D_0023C270 marks it done), gives the host console's address (entry host of the address list D_0023B9B0, written
   "a.b.c.d:8653" with the pattern D_00824800), and clears the nine senders' message work. D_0048C029 (cleared first) is
   the session's "up" mark that poll_session_up sets. The last step, empty_adjacent_archive_startup_hook, does nothing.
   Runs when the players leave the lobby for the game (game_start.c's leave_lobby_for_game).

   @bug: with host 0 the address string is passed without having been written.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_00821B50(int host) {
    char ip[32];
    int i;

    D_0048C029[0] = 0;
#ifdef VERSION_F2_PAL
    gSessionEndKind[0] = 0;
#endif
    /* Start the library; set the network up the first time only. */
    CngNetAQInit(gAqHandle);
    if (D_0023C270 == 0) {
        configure_network_backend();
        D_0023C270 = 1;
    }
    reset_aq_session_state();
    /* The receive buffer (24,576 bytes, 0x6000) and the send buffer (512 bytes, 0x200). */
    CngNetAQBuffInit(gAqHandle, D_00825F50, 0x6000, 0xC0);
    CngNetAQSendBuffInit(gAqHandle, D_00825D50, 0x200);
    /* The host's address, written as "a.b.c.d:8653". */
    if (host != 0) {
        u8 *a = &D_0023B9B0[host * 4];

#ifdef VERSION_F2_PAL
        gAqState.ip[0] = *a++;
        gAqState.ip[1] = *a++;
        gAqState.ip[2] = *a++;
        gAqState.ip[3] = *a++;
#else

        gAqState.ip[0] = a[0];
        gAqState.ip[1] = a[1];
        gAqState.ip[2] = a[2];
        gAqState.ip[3] = a[3];
#endif
        sprintf(ip, D_00824800, gAqState.ip[0], gAqState.ip[1], gAqState.ip[2], gAqState.ip[3]);
        CngNetAQHostIPSet(gAqHandle, ip);
    } else {
        CngNetAQHostIPSet(gAqHandle, ip);
    }
    /* Drop a console only after 65,535 session checks without a send (0xFFFF: about 36 minutes at one check a frame,
       30 a second); empty the send buffer. */
    CngNetAQDropOutSet(gAqHandle, 0xFFFF);
    CngNetAQSendBuffReset(gAqHandle);
    /* Clear each player's message work; the session is up. */
    for (i = 0; i < 10; i++) {
        init_AQWork(i);
    }
    empty_adjacent_archive_startup_hook();
    gOptionsSessionReady[0] = 1;
}

/* Runs the online session once a frame, before the game's own work. When the game runs it: each frame of an online
   game. With the debug display on (always off in the released game) it shows the traffic counters, the current room's
   lists and which of 8 marks (gAqState's 0x10) is the first set. Then by the session's mode: 1 joining, poll the
   library; 2 running, take the time, poll, receive, then act on what arrived and send the room list changes; 3 end. It
   runs only while the session is up and D_003065A2 (a mark not known yet) is 0.

   How the games differ: File 2 also repeats the room announcement after the room list changes.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_00821D60(void) {
    AQSTATE *s;
    s32 i;
    s32 n;
    s32 bits;

    if (is_session_submode_1_or_2() != 0 && gOptionsSessionReady[0] != 0 && D_003065A2[0] == 0) {
        s = &gAqState;
        /* The debug display. */
        if (disabled_feature_query_zero(0) != 0
            && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_at_cursor(0x1E, 1, D_00824818, D_00825D48[0], D_00825D4C[0]);
            if (s->unk_0x28 > D_0023C26C) {
                D_0023C26C = s->unk_0x28;
            }
            if (s->unk_0x28 >= 0x200) {
                draw_debug_text_colored(0xF, 4, 0xFFFF0000, D_00824830, D_003065A2[0], s->unk_0x28);
            } else {
                draw_debug_text_colored(0xF, 4, -1, D_00824850, D_003065A2[0], s->unk_0x28, D_0023C26C);
            }
            draw_debug_text_colored(
                0x26, 3, 0xFFFF0000, D_00824868, gRoomPlayers[gOptionsRoom[0]][0], gRoomPlayers[gOptionsRoom[0]][1],
                gRoomPlayers[gOptionsRoom[0]][2], gRoomPlayers[gOptionsRoom[0]][3]);
            if (D_00825CF5[0] != 0) {
                draw_debug_text_colored(
                    0x26, 4, 0xFFFF0000, D_00824868, D_00825610[gOptionsRoom[0]][0], D_00825610[gOptionsRoom[0]][1],
                    D_00825610[gOptionsRoom[0]][2], D_00825610[gOptionsRoom[0]][3]);
            }
            bits = *(s32 *)s->unk_0x10;
            for (i = 0, n = 1; i < 8; i++) {
                if (bits & 1) {
                    break;
                }
                n++;
                bits >>= 1;
            }
            if (i == 8) {
                n = 0;
            }
            draw_debug_text_at_cursor(0x23, 5, D_00824878, D_00824580[n]);
            draw_debug_text_at_cursor(0x23, 6, D_00824880, func_1CAAE0());
        }
        switch (s->mode) {
        case 0:
            break;
        case 1:
            /* Mode 1, joining: poll the library. */
            CngNetAQPoll(gAqHandle);
            break;
        case 2:
            /* Mode 2, running: add this frame's traffic to the counters (gAqState's 0x50 and 0x54; each minute, 3,600
               v-blanks at the TV's 60 a second, they are copied to 0x58 and 0x5C and start again). */
            if (D_00825CF4[0] != 0) {
                s->unk_0x4C = read_vblank_counter();
                s->unk_0x50 += s->unk_0x40;
                s->unk_0x54 += s->unk_0x44;
                s->unk_0x40 = 0;
                s->unk_0x44 = 0;
                if ((u32)(s->unk_0x4C - s->unk_0x48) >= 0xE10) {
                    s->unk_0x48 = s->unk_0x4C;
                    s->unk_0x58 = s->unk_0x50;
                    s->unk_0x5C = s->unk_0x54;
                    s->unk_0x50 = 0;
                    s->unk_0x54 = 0;
                }
                /* The network time; one more frame; poll; check the buffers; receive. */
                D_0023C274 = CngNetAQNetTimeGet(gAqHandle);
                s->time = D_0023C274;
                s->unk_0x8++;
                CngNetAQPoll(gAqHandle);
                s->unk_0x3 = CngNetAQBuffCheck(gAqHandle);
                s->unk_0x24 = 0;
                s->unk_0x28 = 0;
                receive_session_packets();
                if (D_00825CF4[0] == 0) {
                    break;
                }
            }
            /* Start this frame's working room lists from the ones last sent, act on the control messages then the
               gameplay messages (which change the working lists), and send what changed. */
            if (D_003065A2[0] == 0) {
                memcpy(D_00825410, D_00825610, 0x200);
                process_received_messages(1);
                process_received_messages(0);
                send_room_table_changes();
#ifdef VERSION_F2
                repeat_room_announcement();
#endif
            }
            /* In the game (gGame's first byte not 0 or 7): the game program's two network steps (func_64EE00 and
               func_64E9F0, not named yet). */
            if (gGame[0] != 0 && gGame[0] != 7) {
                func_64EE00();
                func_64E9F0();
            }
            break;
        case 3:
            /* Mode 3, end: reset the session and set D_0048BF89 (a mark the game reads; not named yet). */
            reset_aq_session_state();
            D_0048BF89[0] = 1;
            break;
        }
    }
}

/* Keeps the online session going while the game loads a file (archive_files.c's service_online_file_load calls it by
   its address, func_822180): once for each new v-blank count (read_vblank_counter, the TV's 60 a second) that the last
   call (D_00825D2C) has not seen, it does the session's receiving part. Mode 1 polls; mode 2 adds up the traffic, takes
   the time, polls, checks the buffers and receives. Then it sends what was collected (func_00822760).

   How the games differ: File 2 also acts on the control messages that arrived.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_00822180(void) {
    AQSTATE *s;
    s32 t;

    if (is_session_submode_1_or_2() != 0 && gOptionsSessionReady[0] != 0) {
        s = &gAqState;
        t = read_vblank_counter();
        if (t != D_00825D2C[0]) {
            s->unk_0x3C = t;
            switch (s->mode) {
            case 0:
                break;
            case 1:
                CngNetAQPoll(gAqHandle);
                break;
            case 2:
                if (D_00825CF4[0] != 0) {
                    s->unk_0x4C = read_vblank_counter();
                    s->unk_0x50 += s->unk_0x40;
                    s->unk_0x54 += s->unk_0x44;
                    s->unk_0x40 = 0;
                    s->unk_0x44 = 0;
                    if ((u32)(s->unk_0x4C - s->unk_0x48) >= 0xE10) {
                        s->unk_0x48 = s->unk_0x4C;
                        s->unk_0x58 = s->unk_0x50;
                        s->unk_0x5C = s->unk_0x54;
                        s->unk_0x50 = 0;
                        s->unk_0x54 = 0;
                    }
                    D_0023C274 = CngNetAQNetTimeGet(gAqHandle);
                    s->time = D_0023C274;
                    s->unk_0x8++;
                    CngNetAQPoll(gAqHandle);
                    s->unk_0x3 = CngNetAQBuffCheck(gAqHandle);
                    s->unk_0x24 = 0;
                    s->unk_0x28 = 0;
                    receive_session_packets();
#ifdef VERSION_F2
                    if (D_00825CF4[0] != 0) {
                        process_received_messages(1);
                    }
#endif
                }
                break;
            }
            func_00822760();
        }
    }
}

/* Receives what came in over the network. When the game runs it: once a frame in the session's step. The host marks
   itself and copies the room lists the first time. Then by the library's answer: 1 messages came (each goes to its
   sender's work; stop when one does not fit), 4 a console dropped out, 0x40 (64) the connection was lost: the player
   leaves the session and sees the "connection lost" screens (gGameOwnCharOut and the other marks set there).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void receive_session_packets(void) {
    u8 *r;
    int id;

    /* The first frame as host: note it and copy the room lists. */
    if ((u8)CngNetAQIsHost(gAqHandle) != 0 && D_00825CF5[0] == 0) {
        D_00825CF5[0] = 1;
        copy_room_table_to_snapshots();
    }
    /* D_00825D34 keeps the last message's kind (byte 3) and D_00825D00 the library's answer, for the debug display. */
    D_00825D34[0] = 0;
    D_00825D00[0] = CngNetAQPacketReceive(gAqHandle);
    switch (D_00825D00[0]) {
    case 1:
        /* Messages: hand each to its sender's work (players 1 to 9). */
        while ((r = CngNetAQDataSearch(gAqHandle)) != 0) {
            u16 pl;

            D_00825D34[0] = r[3];
            pl = *(u16 *)r;
            if (pl > 0 && pl < 10) {
                if (CngNetAQDataTrans2Work(gAqHandle, aqwork[pl - 1], r[0xB]) == 0) {
                    CngReceiveBuffAdjust(gAqHandle);
                    break;
                }
            }
        }
        break;
    case 0x20:
        break;
    case 4:
        /* A console dropped out: its character turns into a zombie and leaves its room, during play; while gGame is 7
           it ends the session instead (runs on into 0x40). */
        id = CngNetAQDisconnectUserIDGet(gAqHandle);
        if (gGame[0] != 7) {
            Player_BecomeZombie(&gPlayers[id]);
            remove_player_from_room(id);
            if (D_00825D28[id] != 0) {
                D_00825D28[id] = 0;
                if (D_0048BFC2[0] != 0) {
                    D_0048BFC2[0]--;
                }
            }
            break;
        }
    case 0x40:
        /* Connection lost: leave the session. */
        leave_online_session();
        D_00825CF4[0] = 0;
        D_0048C029[0] = -1;
        gGameOwnCharOut[0] = 1;
        D_0023C290 = 1;
        D_0048C006[0] = 1;
#ifdef VERSION_F2_PAL
        if (func_001C7270() == 0x37F) {
            gSessionEndKind[0] = 2;
        } else {
            gSessionEndKind[0] = 1;
        }
#endif
        break;
    }
}

/* Hands on one waiting message from each of the nine senders (the channels 1 to 9 messages travel on: the four players
   and the session's own). In: mode 1 the control messages (whole, to dispatch_received_control_channel), 0 the gameplay
   messages (their data, from byte 8, to dispatch_received_gameplay_message). A message whose sender (the 2-byte number
   at byte 4) is not 1 to 9 is skipped. Runs each frame of an online game (func_00821D60). With the debug display on it
   shows whether one was handed on.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void process_received_messages(int mode) {
    u8 (*w)[0x28] = aqwork;
    s32 i = 1;

    if (mode == 1) {
        do {
            u8 *r = get_next_received_command(w, 0x80, -1);

            if (r != NULL) {
                u16 pl = *(u16 *)(r + 4);
                s32 ok = 0;

                if (pl > 0 && pl < 10) {
                    ok = 1;
                    dispatch_received_control_channel(i, (ControlMsg *)r);
                }
                if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
                    draw_debug_text_at_cursor(0xF, 2, D_00824890, ok);
                }
            }
            i++;
            w++;
        } while (i < 10);
    } else {
        do {
            u8 *r = get_next_received_command(w, 0, -1);

            if (r != NULL) {
                u16 pl = *(u16 *)(r + 4);
                s32 ok = 0;

                if (pl > 0 && pl < 10) {
                    ok = 1;
                    dispatch_received_gameplay_message(i, r + 8);
                }
                if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
                    draw_debug_text_at_cursor(0xF, 1, D_008248B0, ok);
                }
            }
            i++;
            w++;
        } while (i < 10);
    }
}

/* Puts a message in the library's send buffer. In: chan, the receiver (1 to 9); msg, the message; mode 0 to that
   player, 1 to everyone (channel 7, from us, marked 0x80); seq, a number sent with it to say what kind of traffic it
   is. A message too big for the channel (its size, aq_max_size, less the 16-byte heading put in front) is not sent (the
   debug display shows a warning). SINGLE.BIN's wrap_and_append_single_outgoing_message is the offline twin.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void enqueue_outgoing_net_message(int chan, u8 *msg, int mode, u8 seq) {
    AQPACKET pkt;
    AQPACKET *p;

    if (chan <= 0 || chan >= 10) {
        return;
    }
    if (msg[1] > (u32)(aq_max_size[chan] - 0x10)) {
        draw_debug_text_colored(0xD, 5, 0xFFFF0000, D_008248C0);
    } else {
        /* Build the heading: its kind, length, the time it was sent (the session's time count, D_00825CF8) and its
           type. */
        p = &pkt;
        p->seq = seq;
        p->size = msg[1];
        p->time = D_00825CF8[0];
        p->type = msg[0];
        switch (mode) {
        case 0:
            /* To one player. */
            p->channel = chan;
            p->to = p->channel;
            p->flag = 0;
            break;
        case 1:
            /* To everyone. */
            p->channel = 7;
            p->to = gGamePlayerNo[0] + 1;
            p->flag = 0x80;
            break;
        }
        /* Copy the message in, count it and its bytes, and hand it to the library. */
        memcpy(p->data, msg, p->size);
        gAqState.unk_0x24++;
        gAqState.unk_0x28 += p->size + 0x10;
        CngNetAQDataPut(gAqHandle, p);
    }
}

/* one of the 0x30 records of the game's tally at gSystemSave + 0x6D4 */
typedef struct {
    u16 unk_0x0;            /* 0x00 */
    u16 unk_0x2;            /* 0x02 */
    u32 unk_0x4[4][2];      /* 0x04 times */
    u8 unk_0x24[0x70];
    u8 unk_0x94;
    u8 unk_0x95[3];
} AQTALLYREC;               /* 0x98 bytes */
typedef struct {
    u8 unk_0x0[0x6CC];
    u32 unk_0x6CC;
    u32 unk_0x6D0;
    AQTALLYREC rec[0x30];   /* 0x6D4 */
    u8 unk_0x2354[0x20];
    u32 unk_0x2374;
    u32 unk_0x2378[4];
    u16 unk_0x2388;
    u16 unk_0x238A[5];
    u8 unk_0x2394[8];
    u16 unk_0x239C[9];
    u8 unk_0x23AE[0x41B4 - 0x23AE];
    u32 unk_0x41B4;
} AQTALLY;
typedef struct {
    u32 unk_0x0;
    u32 unk_0x4;
    u32 unk_0x8;
    u8 unk_0xC[0x10];
    u16 unk_0x1C[16];
    u16 unk_0x3C[16];
    u32 unk_0x5C[16];
    u8 unk_0x9C[16];
    u16 unk_0xAC[5];
    u16 unk_0xB6;
    u8 unk_0xB8[9];
    u8 unk_0xC1;
    u8 unk_0xC2;
    u8 unk_0xC3;
    u8 unk_0xC4[4];
} AQSUMMARY;
#ifdef VERSION_F2
/* File 2's tally: the 16 records are 0x90 bytes each, from +0xE8, with the four slots' two counts, times and two
   sets of flags in each. */
typedef struct {
    u16 unk_0x0[4];         /* 0x00 */
    u16 unk_0x8[4];         /* 0x08 */
    u32 unk_0x10[4];        /* 0x10 times */
    u8 unk_0x20[0x60];
    u16 unk_0x80[4];        /* 0x80 */
    u16 unk_0x88[4];        /* 0x88 */
} AQTALLYREC2;              /* 0x90 bytes */
typedef struct {
    u32 unk_0x0;
    u8 unk_0x4[0xDC];
    u32 unk_0xE0;
    u32 unk_0xE4;
    AQTALLYREC2 rec[16];    /* 0xE8 */
    u8 unk_0x9E8[0x20];
    u32 unk_0xA08;
    u32 unk_0xA0C[4];
    u16 unk_0xA1C;
    u16 unk_0xA1E[5];
    u8 unk_0xA28[8];
    u16 unk_0xA30[9];
} AQTALLY2;
extern AQTALLY2 gSystemSave;
void func_350770(int, void *);
#else
extern AQTALLY gSystemSave;
#endif

#ifdef VERSION_F2
#pragma push
#pragma optimization_level 4
/* File 2's copy of build_play_statistics: fills the player's play summary from File 2's save (gSystemSave), which the
   lobby sends to the lobby server for other players to see. Each of the 16 scenario records holds four numbers of each
   kind, one per difficulty. It fills: games played and cleared (over every record and difficulty), the clear rate and
   nine other percents of games played, four percents of the four counts at the save's 0xA0C, the average per game, the
   best (lowest nonzero) clear time of each record (in 30ths of a second) and each record's flags. The summary's places
   still have only their position as names (unk_0x...). No caller was found in the C; File 2's lobby calls it by its
   address.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void func_007D4B30(AQSUMMARY *out) {
    AQTALLY2 *t = &gSystemSave;
    s32 total = 0;
    s32 cleared = 0;
    s32 sum;
    s32 i;
    s32 j;
    u32 best;
    u32 v;
    u8 flags;

    /* Games played and cleared, over every record and slot. */
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            total += t->rec[i].unk_0x0[j];
            cleared += t->rec[i].unk_0x8[j];
        }
    }
    sum = 0;
    /* The total of the four counts (for their percents). */
    for (i = 0; i < 4; i++) {
        sum += t->unk_0xA0C[i];
    }
    /* Totals, then the nine percents of games played. */
    out->unk_0x0 = t->unk_0xE0;
    out->unk_0x4 = t->unk_0x0;
    for (i = 0; i < 9; i++) {
        out->unk_0xB8[i] = 0;
    }
    if (total != 0) {
        for (i = 0; i < 9; i++) {
            out->unk_0xB8[i] = t->unk_0xA30[i] * 100 / total;
        }
    }
    out->unk_0x8 = t->unk_0xE4;
    /* The clear rate in percent. */
    out->unk_0xC2 = 0;
    if (total != 0) {
        out->unk_0xC2 = cleared * 100 / total;
    }
    /* A part filled by func_350770; then the average per game, and the four percents. */
    func_350770(0, out->unk_0xC);
    out->unk_0xC3 = 0;
    if (total != 0) {
        out->unk_0xC3 = t->unk_0xA08 / total;
    }
    out->unk_0xB6 = t->unk_0xA1C;
    if (sum != 0) {
        for (i = 0; i < 4; i++) {
            out->unk_0xC4[i] = t->unk_0xA0C[i] * 100 / sum;
        }
    }
    out->unk_0xAC[0] = t->unk_0xA1E[0];
    out->unk_0xAC[1] = t->unk_0xA1E[1];
    out->unk_0xAC[2] = t->unk_0xA1E[2];
    out->unk_0xAC[3] = t->unk_0xA1E[3];
    out->unk_0xAC[4] = t->unk_0xA1E[4];
    for (i = 0; i < 16; i++) {
        /* Each record's best (lowest nonzero) time over its four slots. */
        for (best = 0, j = 0; j < 4; j++) {
            v = t->rec[i].unk_0x10[j];
            if (v != 0) {
                if (best == 0) {
                    best = v;
                } else if (v < best) {
                    best = v;
                }
            }
        }
        out->unk_0x5C[i] = best;
    }
    for (i = 0; i < 16; i++) {
        /* Each record's flags: bit 4 + slot for the first count, bit slot for the second. */
        flags = 0;
        for (j = 0; j < 4; j++) {
            if (t->rec[i].unk_0x80[j] != 0) {
                flags |= (u8)(1 << (j + 4));
            }
            if (t->rec[i].unk_0x88[j] != 0) {
                flags |= (u8)(1 << j);
            }
        }
        out->unk_0x9C[i] = flags;
    }
    for (i = 0; i < 16; i++) {
#ifdef VERSION_F2_PAL
        out->unk_0x3C[i] = 0;
        out->unk_0x1C[i] = 0;
        for (j = 0; j < 4; j++) {
            out->unk_0x1C[i] += t->rec[i].unk_0x0[j];
            out->unk_0x3C[i] += t->rec[i].unk_0x8[j];
#else
        /* Each record's two sums over the four difficulties: games played and games cleared.
           match: the sums are reached through their addresses turned into numbers, the one form that rebuilds the
           original's code. */
        *(u16 *)(u32)&out->unk_0x3C[i] = 0;
        *(u16 *)(u32)&out->unk_0x1C[i] = 0;
        for (j = 0; j < 4; j++) {
            *(u16 *)(u32)&out->unk_0x1C[i] += t->rec[i].unk_0x0[j];
            *(u16 *)(u32)&out->unk_0x3C[i] += t->rec[i].unk_0x8[j];
#endif
        }
    }
}
#pragma pop
#else
/* match: built one optimisation level higher (4), as the original was. */
#pragma push
#pragma optimization_level 4
/* Fills the player's play summary from the save (gSystemSave), which the lobby sends to the lobby server for other
   players to see (at log-in, LoginFinish_RunStep; when the player picks an account, AccountChoice_RunStep; and when a
   room is made or entered, QuickEntry_MakeRoom, QuickEntry_Enter). It fills: games played and cleared over the 48
   records, the clear rate and other percents, the average per game, the best (lowest nonzero) clear time of each of the
   first 16 records (in 30ths of a second) and their flags. The summary's places still have only their position as names
   (unk_0x...).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void build_play_statistics(AQSUMMARY *out) {
    AQTALLY *t = &gSystemSave;
    s32 total = 0;
    s32 cleared = 0;
    s32 sum;
    s32 i;
    s32 j;
    s32 k;
    u32 best;

    /* Games played and cleared, over every record. */
    for (i = 0; i < 48; i++) {
        total += t->rec[i].unk_0x0;
        cleared += t->rec[i].unk_0x2;
    }
    sum = 0;
    /* The total of the four counts (for their percents). */
    for (i = 0; i < 4; i++) {
        sum += t->unk_0x2378[i];
    }
    /* Totals, then the nine percents of games played. */
    out->unk_0x0 = t->unk_0x6CC;
    out->unk_0x4 = t->unk_0x41B4;
    for (i = 0; i < 9; i++) {
        out->unk_0xB8[i] = 0;
    }
    if (total != 0) {
        for (i = 0; i < 9; i++) {
            out->unk_0xB8[i] = t->unk_0x239C[i] * 100 / total;
        }
    }
    out->unk_0x8 = t->unk_0x6D0;
    /* The clear rate in percent. */
    out->unk_0xC2 = 0;
    if (total != 0) {
        out->unk_0xC2 = cleared * 100 / total;
    }
    /* A part filled by func_0034D120; then the average per game, and the four percents. */
    func_0034D120(0, out->unk_0xC);
    out->unk_0xC3 = 0;
    if (total != 0) {
        out->unk_0xC3 = t->unk_0x2374 / total;
    }
    out->unk_0xB6 = t->unk_0x2388;
    if (sum != 0) {
        for (i = 0; i < 4; i++) {
            out->unk_0xC4[i] = t->unk_0x2378[i] * 100 / sum;
        }
    }
    out->unk_0xAC[0] = t->unk_0x238A[0];
    out->unk_0xAC[1] = t->unk_0x238A[1];
    out->unk_0xAC[2] = t->unk_0x238A[2];
    out->unk_0xAC[3] = t->unk_0x238A[3];
    out->unk_0xAC[4] = t->unk_0x238A[4];
    for (i = 0; i < 16; i++) {
        /* Each record's best (lowest nonzero) time over its 4 x 2 times. */
        for (best = 0, j = 0; j < 4; j++) {

            for (k = 0; k < 2; k++) {
                u32 v = t->rec[i].unk_0x4[j][k];

                if (v != 0) {
                    if (best == 0) {
                        best = v;
                    } else if (v < best) {
                        best = v;
                    }
                }
            }
        }
        out->unk_0x5C[i] = best;
    }
    for (i = 0; i < 16; i++) {
        /* Each record's flags, then its two counts. */
        out->unk_0x9C[i] = t->rec[i].unk_0x94;
    }
    for (i = 0; i < 16; i++) {
        out->unk_0x1C[i] = t->rec[i].unk_0x0;
        out->unk_0x3C[i] = t->rec[i].unk_0x2;
    }
}
#pragma pop
#endif

/* Writes line n of the results text into out. It walks the result records, counting each one's lines (a kind 1 record
   has one line, a kind 2 record the number of lines aq_leaf.c's table D_00824640 gives for its event), until line n is
   reached. An unknown record kind gives an empty line. Runs as the room's detail page draws a past game's results
   (RoomDetail_DrawText), once for each line shown.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void get_result_text_line(AQRESULT *r, u16 n, char *out) {
    char first[64];
    char second[64];
    char third[64];
    AQRESULT *p = r;
    s32 count;
    s32 left;
    s32 want;

    count = 0;
    left = n;
    want = left;
    do {
        switch (p->kind) {
        case 1:
            /* Kind 1: one line. */
            format_aq_record_text(p, first);
            count++;
            if (left > 0) {
                left--;
            }
            break;
        case 2: {
#ifdef VERSION_F2_PAL    /* the lines depend on the language */
            Result_FormatRecordLines(p, first, second, third);
            count += get_language_byte(p->id);
            if (left >= get_language_byte(p->id)) {
                left -= get_language_byte(p->id);
#else
            /* Kind 2: up to three lines. */
            s32 k;

            Result_FormatRecordLines(p, first, second, third);
            k = D_00824640[p->id];
            count += k;
            if (left >= k) {
                left -= k;
#endif
            }
            break;
        }
        default:
            /* Any other kind: an empty line. */
            out[0] = 0;
            return;
        }
        p++;
    } while (want > count - 1);
    /* Copy the wanted line of the record reached. */
    switch (left) {
    case 0:
        strcpy(out, first);
        break;
    case 1:
        strcpy(out, second);
        break;
    case 2:
        strcpy(out, third);
        break;
    default:
        out[0] = 0;
        return;
    }
}
