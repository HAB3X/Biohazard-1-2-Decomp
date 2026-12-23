/* FILE 1 JP/US + FILE 2 ONLY | online > game session > aq_msg.c */
/* NETAQ.BIN: in-game messages of the AQ session layer: what a received record asks for, the messages this console
   sends, the session's start and step, and the text of result records. */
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
void *memcpy(void *, const void *, int);
char *strcpy(char *, const char *);
void send_room_table_changes(void);
char D_00824818[] = "S=%3d / R=%3d";
char D_00824830[] = "FLAG %d , SIZE %d";
char D_00824850[] = "FLAG %d , SIZE %d (%d)";
char D_00824868[] = "%d %d %d %d";
char D_00824880[] = "MCSLS_ERR %08X";
void Player_BecomeZombie(void *);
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

/* Handles one received message: its byte 0xB says what it carries (0 a request about a shared room object, 1 asks for
   an answer, 2 a position request, 3 a flag message for the game overlay, 4 a room table update).
   File 1 JP/US + File 2 only. */
void sync_host_sub(ForwardMsg *d, int idx) {
    if (d->kind != 0) {
        switch (d->data[3]) {
        case 0:
            if (D_00825CF5[0] != 0) {
                handle_shared_object_request((u8 *)d, idx, 0);
            }
            break;
        case 1:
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
            if (idx != gGamePlayerNo[0]) {
                send_my_position(idx);
            }
            break;
        case 3:
            Net_RecvFlagMsg(d->data);
            break;
        case 4:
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

/* Sends this console's message on channel chan (1-9, 0xA sent as 8): channels 1-4 go to
   coalesce_outgoing_peer_message unless mode is set; else it is queued with enqueue_outgoing_net_message while the
   buffers have room (0x200 bytes a step), with warnings.
   While no step has run yet only channels 6 and 7 are sent.
   File 1 JP/US + File 2 only. */
void route_outgoing_gameplay_message(int chan, u8 *msg, int mode, u8 seq) {
    AQSTATE *s = &gAqState;
    AQPENDING *t;
    s32 n;

    if (D_00825CF4[0] != 0) {
        if (s->unk_0x8 == 0 && chan != 6 && chan != 7) {
            return;
        }
        if (chan == 0xA) {
            chan = 8;
        } else if (chan > 0 && chan < 0xA) {
            msg[2] = gGamePlayerNo[0];
        } else {
            return;
        }
        if (chan > 0 && chan < 5 && mode == 0) {
            coalesce_outgoing_peer_message(chan, msg, mode);
            return;
        }
        if (s->unk_0x3 < 2) {
            if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
                draw_debug_text_colored(0xF, 3, 0xFFFF0000, D_00824780, s->unk_0x3);
            }
            return;
        }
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
        enqueue_outgoing_net_message(chan, msg, mode, seq);
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(chan % 4 * 6 + 0xD, chan / 4 + 0xC, 0xFFFF0000, D_008247B8, chan);
        }
    }
}

/* Adds a message for channel chan (1-9) to that player's pending data (0xAC bytes, sent together by
   flush_peer_message_accumulators); while the data waits for another channel the message is sent at once. With
   get_session_mode_byte giving 1,
   only this console's own channel is taken.
   File 1 JP/US + File 2 only. */
void coalesce_outgoing_peer_message(int chan, u8 *msg, int mode) {
    s32 size;
    AQPENDING *t;
    s32 len;

    if (chan == 0) {
        return;
    }
    if (get_session_mode_byte() == 1 && chan - 1 != gGamePlayerNo[0]) {
        return;
    }
    len = msg[1];
    t = &D_00825CC0[chan - 1];
    if (len == 0) {
        return;
    }
    size = (len + 3) / 4 * 4;
    if (t->channel != -1 && t->channel != chan) {
        enqueue_outgoing_net_message(chan, msg, mode, 4);
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(chan % 4 * 6 + 0xD, chan / 4 + 0xC, 0xFFFF0000, D_008247B8, chan);
        }
        return;
    }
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
    t->channel = chan;
    mode = t->size + size;
    if (mode >= 0xAC) {
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(0xF, 3, 0xFFFF0000, D_008247C0, mode);
        }
        return;
    }
    t->size = mode;
    memcpy(t->cur, msg, len);
    t->cur += size;
}

/* Sends each player's pending data (only this console's own while get_session_mode_byte gives 1) as message 0 on its
   channel, then empties all four. Stops early, with a warning, while D_00825CF3 is below 2.
   File 1 JP/US + File 2 only. */
void flush_peer_message_accumulators(void) {
    AQPENDING *t;
    s32 i;

    for (i = 0; i < 4; i++) {

        if (get_session_mode_byte() == 1 && i != gGamePlayerNo[0]) {
            continue;
        }
        t = &D_00825CC0[i];
        if (t->channel != -1 && t->size != 0) {
            u8 m[176];

            if (D_00825CF3[0] < 2) {
                if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
                    draw_debug_text_colored(0xF, 3, 0xFFFF0000, D_00824780, D_00825CF3[0]);
                }
                break;
            }
            m[0] = 0;
            m[1] = (u8)t->size + 4;
            m[2] = i;
            m[3] = 0;
            memcpy(m + 4, t->top, t->size);
            enqueue_outgoing_net_message(t->channel, m, 0, 4);
            if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
                draw_debug_text_colored(t->channel % 4 * 6 + 0xD, t->channel / 4 + 0xC, 0xFFFF0000, D_008247B8,
                                        t->channel);
            }
        }
    }
    {
        s32 j;

        for (j = 0; j < 4; j++) {
            D_00825CC0[j].cur = D_00825CC0[j].top;
            D_00825CC0[j].size = 0;
            D_00825CC0[j].channel = -1;
        }
    }
}

/* The host's room table update: message 4, with an entry (room and four players) for each of the 0x80 rooms of
   D_00825410 that differs from D_00825610 (then copied). Sent only if one differs. More than eight entries hang
   the game on purpose: an endless loop, as in the original.
   File 1 JP/US + File 2 only. */
void send_room_table_changes(void) {
    u8 m[48];
    u8 *p;
    s32 i;
    s32 count;
    u8 *len;                /* match: m[1] through a pointer */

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
        for (i = 0; i < 128; i++) {
            u8 *a = D_00825610[i];
            u8 *b = D_00825410[i];
            u8 *y = b;              /* match: this order */
            u8 *x = a;
            s32 k;

            for (k = 0; k < 4; k++, x++, y++) {
                if (*x != *y) {
                    p[0] = i;
                    p[1] = b[0];
                    p[2] = b[1];
                    p[3] = b[2];
                    p[4] = b[3];
                    count++;
                    p += 5;
                    memcpy(a, b, 4);
                    break;
                }
            }
        }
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

/* Moves player `player` (0-3) into room `row` (File 2 has its own copy of this in aq_items_f2.c). With `mode` zero
   it tells the other consoles: when `player` is this console's player and its room value is under 0x80, it sends
   message 4 (8 bytes) with that value. Otherwise, on the host only, it puts the player in the room's first free
   place of the room table D_00825410 and takes him out of every other room, closing the gap.
   File 1 JP/US only. */
void func_00821130(int player, int row, int mode) {
    if (player < 4) {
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
            s32 i;
            s32 j;
            u8 *e;
            u8 *p;
            u8 *q;

            for (i = 0, p = e = D_00825410[row]; i < 4; i++, p++) {
                if (*p == (u8)player) {
                    return;
                }
            }
            for (i = 0; i < 4; i++, e++) {
                if (*e == 0xFF) {
                    *e = player;
                    break;
                }
            }
            p = D_00825410[0];
            for (i = 0; i < 512; i++, p++) {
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

/* Player `player` (0-3) leaving room a1: with a2 zero, this console's player tells the others (message 4 with its
   room value); otherwise the host takes the player out of the room table D_00825410's list for room a1.
   File 1 JP/US + File 2 only. */
void func_008212F0(int player, int a1, int a2) {
    if (player < 4) {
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

/* Tells the other consoles that player `player` (0-3) leaves its room, when a2 is zero: sends message 4 with
   sub-type 1 (8 bytes: byte 0 type, 1 size, 2 sender, 3 type again, 4 the sub-type, 5 player, 6 its room value
   unk_0x1E2, 7 0). func_008212F0 sends the same message for this console's own player.
   File 1 JP/US + File 2 only. */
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

/* Takes the player (0-3) out of the room table gRoomPlayers's list for the player's room value unk_0x1E2: later
 * entries move up and the last becomes 0xFF.
 * File 1 JP/US + File 2 only. */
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

/* A received item or event record for player idx: byte 8 says which kind, bytes 0xC and 0xE what; with x nonzero
   only the player in this console's room (byte 0xD against unk_0x1E2) may take it. Answers the sender with
   message 0 (1 taken, 2 not).
   File 1 JP/US + File 2 only. */
void handle_shared_object_request(u8 *d, int idx, int x) {
    s32 kind = d[8];
    s32 host;
    s32 item = d[0xC];
    s32 state = d[0xD];
    s32 arg = d[0xE];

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
        ItemSlot_Release(item, idx);
        break;
    case 3: {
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
        Grid_ClearSecondaryClaim(item AQ_FOR(idx));
        send_peer_action_result_message(idx, 1, arg);
        break;
    case 5:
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
        Grid_DecrementCount(item AQ_FOR(idx));
        break;
    }
}

/* Sends message 2 (0x18 bytes): this console's player's position and unk_0x92, with v.
   File 1 JP/US + File 2 only. */
/* match: K&R definition, so that sync_host_sub passes its int unextended. */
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

/* Message 2 for this console: places the player it names.
   File 1 JP/US + File 2 only. */
void apply_addressed_peer_actor_transform(AQMSG_POS *m) {
    if (m->unk_0x12 == gGamePlayerNo[0]) {
        AQPLAYER *p = &gPlayers[m->player];

        p->pos = m->pos;
        p->unk_0x92 = m->unk_0x10;
        D_00825D24[m->player] = 0;
        gPlayers[m->player].unk_0x1 |= 0x80;
    }
}

/* Starts the AQ library and its buffers; with `host` nonzero sets the host's address, entry `host` of
   D_0023B9B0. */
/* @bug: with host 0 the address string is passed without having been written.
   File 1 JP/US + File 2 only. */
void func_00821B50(int host) {
    char ip[32];
    int i;

    D_0048C029[0] = 0;
    CngNetAQInit(gAqHandle);
    if (D_0023C270 == 0) {
        configure_network_backend();
        D_0023C270 = 1;
    }
    reset_aq_session_state();
    CngNetAQBuffInit(gAqHandle, D_00825F50, 0x6000, 0xC0);
    CngNetAQSendBuffInit(gAqHandle, D_00825D50, 0x200);
    if (host != 0) {
        u8 *a = &D_0023B9B0[host * 4];

        gAqState.ip[0] = a[0];
        gAqState.ip[1] = a[1];
        gAqState.ip[2] = a[2];
        gAqState.ip[3] = a[3];
        sprintf(ip, D_00824800, gAqState.ip[0], gAqState.ip[1], gAqState.ip[2], gAqState.ip[3]);
        CngNetAQHostIPSet(gAqHandle, ip);
    } else {
        CngNetAQHostIPSet(gAqHandle, ip);
    }
    CngNetAQDropOutSet(gAqHandle, 0xFFFF);
    CngNetAQSendBuffReset(gAqHandle);
    for (i = 0; i < 10; i++) {
        init_AQWork(i);
    }
    empty_adjacent_archive_startup_hook();
    gOptionsSessionReady[0] = 1;
}

/* The session's step with its debug display: while the debug switch of disabled_feature_query_zero (always off) is
   on, shows the traffic counters, the current room's table rows and the first set bit of unk_0x10. Then it polls
   while joining. Once running it has its own copy of func_00822180's step (traffic counters, net time, poll,
   buffer check, receive), and then handles the messages: copies the room table, processes the received messages
   (as control, then as data), sends the room table changes and, in File 2, repeats the room announcement.
   File 1 JP/US + File 2 only. */
void func_00821D60(void) {
    AQSTATE *s;
    s32 i;
    s32 n;
    s32 bits;

    if (is_session_submode_1_or_2() != 0 && gOptionsSessionReady[0] != 0 && D_003065A2[0] == 0) {
        s = &gAqState;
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
                if (D_00825CF4[0] == 0) {
                    break;
                }
            }
            if (D_003065A2[0] == 0) {
                memcpy(D_00825410, D_00825610, 0x200);
                process_received_messages(1);
                process_received_messages(0);
                send_room_table_changes();
#ifdef VERSION_F2
                repeat_room_announcement();
#endif
            }
            if (gGame[0] != 0 && gGame[0] != 7) {
                func_64EE00();
                func_64E9F0();
            }
            break;
        case 3:
            reset_aq_session_state();
            D_0048BF89[0] = 1;
            break;
        }
    }
}

/* The session's step, once per new value of read_vblank_counter: polls while joining; once running, adds up the traffic
   counters (per 0xE10 of that value), takes the net time, polls, checks the buffers and receives. Then sends.
   File 1 JP/US + File 2 only. */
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

/* Receives once: marks the host's table once, then handles what the library reports: 1 packets (each handed to its
   sender's work, stopping if one cannot be), 4 a user gone (drops the player, or ends the session while
   gGame is 7), 0x40 the session lost, which ends it.
   File 1 JP/US + File 2 only. */
void receive_session_packets(void) {
    u8 *r;
    int id;

    if ((u8)CngNetAQIsHost(gAqHandle) != 0 && D_00825CF5[0] == 0) {
        D_00825CF5[0] = 1;
        copy_room_table_to_snapshots();
    }
    D_00825D34[0] = 0;
    D_00825D00[0] = CngNetAQPacketReceive(gAqHandle);
    switch (D_00825D00[0]) {
    case 1:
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
        leave_online_session();
        D_00825CF4[0] = 0;
        D_0048C029[0] = -1;
        gGameOwnCharOut[0] = 1;
        D_0023C290 = 1;
        D_0048C006[0] = 1;
        break;
    }
}

/* Takes one queued block for each of the nine senders (aqwork[0..8]) and hands it on: with mode 1 whole, to
   dispatch_received_control_channel, else its data (8 bytes in) to dispatch_received_gameplay_message. The halfword
   at 4 of a block is its sender.
   File 1 JP/US + File 2 only. */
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

/* Queues a message on a channel (1-9): a 0x10-byte head and the message. Mode 0 sends it as the channel's own,
   mode 1 on channel 7 from this console (this player + 1, flag 0x80). A message too big for the channel is dropped
   with a warning.
   File 1 JP/US + File 2 only. */
void enqueue_outgoing_net_message(int chan, u8 *msg, int mode, u8 seq) {
    AQPACKET pkt;
    AQPACKET *p;

    if (chan <= 0 || chan >= 10) {
        return;
    }
    if (msg[1] > (u32)(aq_max_size[chan] - 0x10)) {
        draw_debug_text_colored(0xD, 5, 0xFFFF0000, D_008248C0);
    } else {
        p = &pkt;
        p->seq = seq;
        p->size = msg[1];
        p->time = D_00825CF8[0];
        p->type = msg[0];
        switch (mode) {
        case 0:
            p->channel = chan;
            p->to = p->channel;
            p->flag = 0;
            break;
        case 1:
            p->channel = 7;
            p->to = gGamePlayerNo[0] + 1;
            p->flag = 0x80;
            break;
        }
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
#ifdef NON_MATCHING   /* 3 instructions: the last loop's record pointer and the 0x3C element pointer swap registers.
   Also tried: the two pointers declared and set in the other order, no pointers (30 words), compilers 3.0b38 and
   3.0b50.
   2026-12-23: the game has &out->unk_0x3C[i] in t1, the record address the compiler hoists (t + i * 0x90) in t3 and
   &out->unk_0x1C[i] in t2; here the first two are swapped. Tried 240 declaration orders, a record pointer local in
   72 declaration and assignment orders (one instruction longer), one pointer or none (two shorter), block-scope
   pointers with and without initial values, the clears through the pointers: 5 at best. */
#pragma push
#pragma optimization_level 4
/* File 2's version of build_play_statistics (func_007D4B30): fills the summary sent for the tally at gSystemSave.
   File 2 only. */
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
    u16 *p3;
    u16 *p1;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            total += t->rec[i].unk_0x0[j];
            cleared += t->rec[i].unk_0x8[j];
        }
    }
    sum = 0;
    for (i = 0; i < 4; i++) {
        sum += t->unk_0xA0C[i];
    }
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
    out->unk_0xC2 = 0;
    if (total != 0) {
        out->unk_0xC2 = cleared * 100 / total;
    }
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
        out->unk_0x3C[i] = 0;
        out->unk_0x1C[i] = 0;
        p3 = &out->unk_0x3C[i];
        p1 = &out->unk_0x1C[i];
        for (j = 0; j < 4; j++) {
            *p1 += t->rec[i].unk_0x0[j];
            *p3 += t->rec[i].unk_0x8[j];
        }
    }
}
#pragma pop
#endif
#else
/* match: only -O4 puts the last loop's record offset and output offset in the original's registers. */
#pragma push
#pragma optimization_level 4
/* Fills the summary sent for the tally at gSystemSave: totals, percentages and the best (lowest nonzero) time of
   each of the first 16 records.
   File 1 JP/US only. */
void build_play_statistics(AQSUMMARY *out) {
    AQTALLY *t = &gSystemSave;
    s32 total = 0;
    s32 cleared = 0;
    s32 sum;
    s32 i;
    s32 j;
    s32 k;
    u32 best;

    for (i = 0; i < 48; i++) {
        total += t->rec[i].unk_0x0;
        cleared += t->rec[i].unk_0x2;
    }
    sum = 0;
    for (i = 0; i < 4; i++) {
        sum += t->unk_0x2378[i];
    }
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
    out->unk_0xC2 = 0;
    if (total != 0) {
        out->unk_0xC2 = cleared * 100 / total;
    }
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
        out->unk_0x9C[i] = t->rec[i].unk_0x94;
    }
    for (i = 0; i < 16; i++) {
        out->unk_0x1C[i] = t->rec[i].unk_0x0;
        out->unk_0x3C[i] = t->rec[i].unk_0x2;
    }
}
#pragma pop
#endif

/* Writes line `n` of the text of the results at r: walks the records, counting each one's lines, until the line is
   reached; an unknown record kind gives an empty line.
   File 1 JP/US + File 2 only. */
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
            format_aq_record_text(p, first);
            count++;
            if (left > 0) {
                left--;
            }
            break;
        case 2: {
            s32 k;

            Result_FormatRecordLines(p, first, second, third);
            k = D_00824640[p->id];
            count += k;
            if (left >= k) {
                left -= k;
            }
            break;
        }
        default:
            out[0] = 0;
            return;
        }
        p++;
    } while (want > count - 1);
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
