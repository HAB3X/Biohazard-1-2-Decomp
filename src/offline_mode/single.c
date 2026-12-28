/* BOTH GAMES | offline mode > single.c */
/* The offline game (SINGLE.BIN): its room navigation, its session reset and the players in the session. */
#include "common.h"
#include "game.h"
#include "object.h"
#include "control_message.h"

/* SINGLE.BIN: the offline game's code (loaded at 0x820000; NETAQ.BIN takes its place online).
   The game's online code sends messages to the other players; offline there are no other players, so this file
   stands in for the network. It keeps the same message queues and room tables and answers the game's requests the
   way the server would (a player asking for an item or a room object is told yes or no). In the order of the file:
   - the session: reset_offline_session (reset), func_008201D0 (start) and func_00820200 (once a frame, with a debug
     display); func_00820820 sends what the frame collected;
   - the queues: wrap_and_append_single_outgoing_message, coalesce_single_outgoing_peer_message and the
     drain_* functions move messages between the players' queues;
   - the room script (r%03d.sgl): the get_script_* functions read its tables (rooms, links, places, switches),
     func_00825E30 sets the rooms up from it;
   - the messages: dispatch_single_gameplay_message and dispatch_single_control_channel act on what arrives;
     func_00821D60 answers item requests; func_00821B10 and func_00821950 handle a player leaving or entering
     a room (the one message, type 4: sub 0 enters, 1 leaves).
   "Peer" in the names is another player of the session (one of 8 slots). The glossary's "partner" is a
   computer-run character: a different thing, so gPartnerWork (Capcom's name for this work) is not renamed. */

#include "sgl.h"
#include "collection_f2.h"
#include "offline_mode_decls.h"

/* Clears the offline game's table of links between rooms and each room's route notes (memory banks: fixed blocks of
   memory). The game runs it when it clears its parts for a new game or before leaving a room, and func_00825E30 runs
   it before setting the rooms up again.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void clear_single_room_navigation_banks(void) {
    memset(gPartnerRooms, 0, sizeof(gPartnerRooms));
    memset(&gPartnerBufs, 0, sizeof(gPartnerBufs));
}

/* The offline mode's state (it stands in for the online one's session). */
typedef struct {
    u8 state;           /* 0x00 */
    u8 unk1[2];
    s8 unk3;            /* 0x03: free send buffers (5 at the start; under 2 is read as none; not proven) */
    s8 unk4;            /* 0x04: running */
    s8 unk5;            /* 0x05: whether room changes are exchanged this session (set when it starts) */
    u8 unk6;
    u8 unk7;            /* 0x07: our player number */
    s32 frames;         /* 0x08 */
    u32 frames2;        /* 0x0C */
    u8 unk10[0x24 - 0x10];
    s32 unk24;
    s32 unk28;
    u8 unk2C[0x34 - 0x2C];
    u8 unk34[4];        /* 0x34: per player: cleared when its position arrives */
    u8 unk38[8];        /* 0x38: per player: in the session */
    s32 unk40;
    s32 unk44;
    u32 unk48;          /* 0x48: time of the last minute */
    u32 unk4C;          /* 0x4C: time now */
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
} SingleWork;

extern SingleWork gPartnerWork;

/* A queue of 0x100-byte messages (offline, these stand in for the network's). */
typedef struct {
    s16 id;
    s16 count;
    u8 *buf;
    u8 *end;            /* where the next message goes */
} MsgQueue;

typedef struct {
    u16 to;             /* 0x00: 1-9 */
    u8 kind;            /* 0x02 */
    u8 len;             /* 0x03 */
    s32 time;           /* 0x04: the sender's frame */
    u16 from;           /* 0x08 */
    u8 type;            /* 0x0A */
    u8 flags;           /* 0x0B: 0x80 to everyone */
    u8 data[0xF4];
} MsgRec;

extern MsgQueue gOfflineGameplaySlots[10];
extern MsgQueue gOfflineControlSlots[10];
extern MsgQueue D_0083B930[4];

/* Sets up the offline game's stand-in session from nothing. When the game runs it: when an offline game starts
   (func_008201D0) and when the session is reset (func_00820200's step 3). It clears the session's working memory,
   marks the three room tables empty (0xFF: no player in that place) and gives each message queue (a line of messages
   waiting to be handed on) its memory. The three room tables: gOfflineRoomPlayers (who is in each room now),
   D_0083BB60 (the lists as they stand) and D_0083B960 (the copies last sent).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void reset_offline_session(void) {
    s32 i;
    u8 **s;
    MsgQueue *p;
    u8 *t;
    MsgQueue *q;

    /* Clear the work; every room's four places empty. */
    memset(&gPartnerWork, 0, sizeof(gPartnerWork));
    memset(gOfflineRoomPlayers, 0xFF, sizeof(gOfflineRoomPlayers));
    memset(D_0083BB60, 0xFF, sizeof(D_0083BB60));
    memset(D_0083B960, 0xFF, sizeof(D_0083B960));
    /* Give each of the 10 gameplay queues its memory (from the list of memory places D_00838800), skipping missing
       ones. */
    s = D_00838800;
    p = gOfflineGameplaySlots;
    for (i = 0; i < 10; i++, s++) {
        t = *s;
        if (t != NULL) {
            p->end = t;
            p->buf = t;
            p->count = 0;
            p->id = i;
            p++;
        }
    }
    /* The same for the 10 control queues (their memory places listed in D_00838830). */
    s = D_00838830;
    p = gOfflineControlSlots;
    for (i = 0; i < 10; i++, s++) {
        t = *s;
        if (t != NULL) {
            p->end = t;
            p->buf = t;
            p->count = 0;
            p->id = i;
            p++;
        }
    }
    /* The four small outgoing buffers (D_0083B930: memory where small messages wait to be sent together): empty, with
       no receiver (-1). */
    for (i = 0; i < 4; i++) {
        q = &D_0083B930[i];
        q->buf = q->end = D_0083B780[i];
        q->count = 0;
        q->id = -1;
    }
}

#include "options.h"
#include "game_setup.h"
#include "gamedecl.h"
#include "game_items_decls.h"
#include "game_scripts_decls.h"
#include "menus_results_decls.h"
#include "enemy.h"
#include "engine_starting_up_decls.h"

/* Starts the offline game's stand-in session and notes in the options (sessionReady) that it is up. The game's
   session code (options.c) calls it as an offline game starts.
   Games: Both games.
   Versions: Japanese. */
void func_008201D0(void) {
    reset_offline_session();
    gOptions.sessionReady = 1;
}

char gSingleSentReceivedFmt[] = "S=%3d / R=%3d";
char gSingleFlagSizeFmt[] = "FLAG %d , SIZE %d (%d)";
char gSingleFourNumbersFmt[] = "%d %d %d %d";

s32 activate_single_local_peer_zero(void);
void drain_nine_single_local_channels(s32 which);
void emit_single_room_owner_deltas(void);

/* Runs the offline game's stand-in session, once a frame while playing offline. It does what the network would do
   online: passes the messages queued between the players, sends the room changes and counts down the room owners'
   timers. With two debug switches on (always off in the release) it also shows how many bytes were sent.
   The game's session code (options.c) calls it once a frame. It does nothing while gOptions.unk10[2] is set (a mark
   the game sets while a movie is being set up).

   Steps (state): 0 wait a frame; 1 start as player 0; 2 run; 3 reset.

   Games: Both games.
   Versions: Japanese. */
void func_00820200(void) {
    SingleWork *w;

    /* Nothing while a movie is set up. */
    if (gOptions.unk10[2] != 0) {
        return;
    }
    w = &gPartnerWork;
    /* The debug display: bytes sent and received, the biggest frame, and who is in this room. */
    if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
        draw_debug_text_at_cursor(0x1E, 1, gSingleSentReceivedFmt, gPartnerWork.unk58, gPartnerWork.unk5C);
        if (gSingleLargestFrameSize < w->unk28) {
            gSingleLargestFrameSize = w->unk28;
        }
        draw_debug_text_colored(0xF, 4, -1, gSingleFlagSizeFmt, gOptions.unk10[2], w->unk28, gSingleLargestFrameSize);
        draw_debug_text_colored(0x26, 3, 0xFFFF0000, gSingleFourNumbersFmt, gOfflineRoomPlayers[gOptions.room][0],
                      gOfflineRoomPlayers[gOptions.room][1], gOfflineRoomPlayers[gOptions.room][2],
                      gOfflineRoomPlayers[gOptions.room][3]);
        if (gPartnerWork.unk5 != 0) {
            draw_debug_text_colored(0x26, 4, 0xFFFF0000, gSingleFourNumbersFmt, D_0083BB60[gOptions.room][0],
                          D_0083BB60[gOptions.room][1], D_0083BB60[gOptions.room][2],
                          D_0083BB60[gOptions.room][3]);
        }
    }
    switch (w->state) {
    case 0:
        w->state++;
        break;
    case 1:
        activate_single_local_peer_zero();
        break;
    case 2:
        /* Step 2: count this frame's bytes (and each minute's), then pass the queued messages and the room changes. */
        if (gPartnerWork.unk4 != 0) {
            w->unk4C = read_vblank_counter();
            w->unk50 += w->unk40;
            w->unk54 += w->unk44;
            w->unk40 = 0;
            w->unk44 = 0;
            /* Every 3600 v-blanks (the TV's 60 picture changes a second: one minute), keep the minute's totals. The
               work's unk4C is the time now, unk48 the last minute's start, unk50/unk54 the bytes sent and received
               this minute, unk58/unk5C last minute's. */
            if (w->unk4C - w->unk48 >= 3600) {
                w->unk48 = w->unk4C;
                w->unk58 = w->unk50;
                w->unk5C = w->unk54;
                w->unk50 = 0;
                w->unk54 = 0;
            }
            gSingleFrameCounter += 1.0f;
            w->frames2 = gSingleFrameCounter;
            w->frames++;
            w->unk24 = 0;
            w->unk28 = 0;
        }
        if (gOptions.unk10[2] == 0) {
            memcpy(D_0083B960, D_0083BB60, 0x200);
            drain_nine_single_local_channels(1);
            drain_nine_single_local_channels(0);
            emit_single_room_owner_deltas();
        }
        /* During play: count down the room owners' timers. */
        if (gGame.state != 0 && gGame.state != 7) {
            decrement_remote_claim_timers();
            service_disconnected_timed_claim_owners();
        }
        break;
    case 3:
        /* Step 3: start the session again. */
        reset_offline_session();
        gGame.endScenario = 1;
        break;
    }
}


/* Marks the first gCharacterCount players as in the session (gPartnerWork.unk38, one byte per player) and answers how
   many that is. activate_single_local_peer_zero calls it as the offline session starts.
   Name: worked out from what it does.
   @bug: unk38 holds 8 bytes and nothing limits gCharacterCount to 8.
   Code note: written as giving back the count, as the original does.

   Games: Both games.
   Versions: Japanese. */
u32 mark_players_in_session(void) {
    u32 n = gCharacterCount;
    u32 i;

    for (i = 0; i < n; i++) {
        gPartnerWork.unk38[i] = 1;
    }
    return n;
}

/* Starts the offline session with us as player 0: marks it running (unk4), turns on passing room changes (unk5),
   sets the free send buffers to 5 (unk3), notes the start time (unk48) and moves the session to its next step.
   func_00820200 calls it on the session's step 1, the second frame of an offline game.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 activate_single_local_peer_zero(void) {
    gPartnerWork.unk7 = 0;
    gPartnerWork.unk4 = 1;
    gPartnerWork.unk5 = 1;
    gPartnerWork.state++;
    gPartnerWork.unk3 = 5;
    gPartnerWork.unk48 = read_vblank_counter();
    gOptions.unk3B = 2;
    gGame.playerNo = gPartnerWork.unk7;
    mark_players_in_session();
    return 1;
}

#ifdef VERSION_F2
void func_001AC0B0(s32 op, s32 from);   /* (File 2, main: empty) */
#endif

void dispatch_single_control_channel(s32 n, ControlMsg *pkt);
void dispatch_single_gameplay_message(s32 n, u8 *data);

/* Delivers the control messages waiting for player n: each goes to the control message handler, then the queue is
   emptied. Offline there is no network, so this is how a message "arrives". When the game runs it: each frame, for
   players 1 to 9 (drain_nine_single_local_channels). In: n, the player's channel (0: none).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void drain_single_control_packet_slots(s32 n) {
    u32 i;
    u8 *dst;
    ControlMsg *pp;
    ControlMsg pkt;
    u8 *src;
    MsgRec *r;
    MsgQueue *q;

    if (n == 0) {
        return;
    }
    /* The player's queue of 256-byte records. */
    q = &gOfflineControlSlots[n - 1];
    r = (MsgRec *)q->buf;
    pp = &pkt;
    /* For each record: copy its header and its 0xF4 bytes of data into one message, and hand it on. */
    while (q->count != 0) {
        pp->first = r->time;
        pp->player = r->from;
        pp->type = r->type;
        pp->flags = r->flags;
        dst = pp->payload;
        src = r->data;
        /* Copy the 0xF4 bytes (244) one at a time.
           Code note: written with jumps (goto) because only this form rebuilds the original; the usual loop forms
           were tried and do not. */
        i = 0;
        goto check;
    again:
        *dst++ = *src++;
        i++;
    check:
        if (i < 0xF4) {
            goto again;
        }
        /* Hand the message on, then step to the next record. */
        dispatch_single_control_channel(n, pp);
        r++;
        q->count--;
        /* match: the pointers are compared as integers, as the draft that matched has them; not retried with
           pointer compares. */
        /* Past the queue's end: stop. */
        if ((s32)r >= (s32)q->end) {
            q->count = 0;
        }
    }
    /* The queue is empty again. */
    q->end = q->buf;
}

/* Delivers the gameplay messages waiting for player n: each goes to the gameplay message handler, then the queue is
   emptied. The same as drain_single_control_packet_slots for the other queue (a queue is a line of messages waiting
   to be handed on; each message starts with a header, a few bytes saying who sent it and what kind it is). When the
   game runs it: each frame, for players 1 to 9 (drain_nine_single_local_channels). In: n, the player's channel (0:
   none).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void drain_single_gameplay_packet_slots(s32 n) {
    u32 i;
    u8 *dst;
    ControlMsg *pp;
    ControlMsg pkt;
    u8 *src;
    MsgRec *r;
    MsgQueue *q;

    if (n == 0) {
        return;
    }
    q = &gOfflineGameplaySlots[n - 1];
    r = (MsgRec *)q->buf;
    pp = &pkt;
    /* For each record: copy its header and data into one message, and hand it on. */
    while (q->count != 0) {
        pp->first = r->time;
        pp->player = r->from;
        pp->type = r->type;
        pp->flags = r->flags;
        dst = pp->payload;
        src = r->data;
        /* Copy the 0xF4 bytes (244) one at a time. Code note: written with jumps, as in the function above. */
        i = 0;
        goto check;
    again:
        *dst++ = *src++;
        i++;
    check:
        if (i < 0xF4) {
            goto again;
        }
        /* Hand the message on, then step to the next record. */
        dispatch_single_gameplay_message(n, pp->payload);
        r++;
        q->count--;
        /* match: the pointers are compared as integers, as the draft that matched has them; not retried with
           pointer compares. */
        /* Past the queue's end: stop. */
        if ((s32)r >= (s32)q->end) {
            q->count = 0;
        }
    }
    /* The queue is empty again. */
    q->end = q->buf;
}

/* Empties the control queues (which 1) or the gameplay queues (which 0) of players 1 to 9, handing each message on.
   func_00820200 calls it twice each frame of an offline game, control first.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void drain_nine_single_local_channels(s32 which) {
    s32 i;

    if (which == 1) {
        for (i = 1; i < 10; i++) {
            drain_single_control_packet_slots(i);
        }
    } else {
        for (i = 1; i < 10; i++) {
            drain_single_gameplay_packet_slots(i);
        }
    }
}

/* A message: a 4-byte header and up to 0x6C bytes. */
typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    u8 data[0x6C];
} Msg;

void wrap_and_append_single_outgoing_message(s32 to, Msg *m, s32 kind, s32 a3);
char gSingleAqBufferFullFmt[] = "AQ buff full (%d)";

/* Sends what the four small outgoing buffers (one per player, D_0083B930) collected this frame, each as one message,
   then empties them. When the game runs it: once a frame, while the session runs (func_00820820). With the debug
   display on it shows each receiver's number (the text pattern D_0083B188).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void flush_and_reset_single_peer_accumulators(void) {
    s32 j;
    Msg m;
    MsgQueue *q;
    s32 i;
#ifdef VERSION_F2_PAL
    u8 *p;
#endif

    for (i = 0; i < 4; i++) {
        q = &D_0083B930[i];
        /* Skip a buffer with no receiver or nothing in it. */
        if (q->id == -1 || q->count == 0) {
            continue;
        }
        /* The session is not ready to send (unk3 below 2): show "AQ buff full" on the debug display and stop. */
        if (gPartnerWork.unk3 < 2) {
            if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
                draw_debug_text_colored(0xF, 3, 0xFFFF0000, gSingleAqBufferFullFmt, gPartnerWork.unk3);
            }
            break;
        }
#ifdef VERSION_F2_PAL
        p = (u8 *)&m;
        m.type = 0;
        m.len = (u8)q->count + 4;
        p++;
        p++;
        *p++ = i;
        *p++ = 0;
        memcpy(p, q->buf, q->count);
#else
        /* Wrap the buffer's bytes in one message (4-byte header) and send it to its receiver. */
        m.type = 0;
        m.len = (u8)q->count + 4;
        m.idx = i;
        m.unk3 = 0;
        memcpy(m.data, q->buf, q->count);
#endif
        wrap_and_append_single_outgoing_message(q->id, &m, 0, 4);
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            /* With the debug display on: show the receiver's number. */
            draw_debug_text_colored(q->id % 4 * 6 + 0xD, q->id / 4 + 0xC, 0xFFFF0000, D_0083B188, q->id);
        }
    }
    /* Empty all four buffers. */
    for (j = 0; j < 4; j++) {
        D_0083B930[j].end = D_0083B930[j].buf;
        D_0083B930[j].count = 0;
        D_0083B930[j].id = -1;
    }
}

/* While the session runs: sends what the players' buffers hold, and adds the frame's byte count to the total. The
   game's session code (options.c) calls it once a frame, after the frame's messages are made.
   Games: Both games.
   Versions: Japanese. */
void func_00820820(void) {
    if (gPartnerWork.unk4 != 0) {
        flush_and_reset_single_peer_accumulators();
        gPartnerWork.unk40 = gPartnerWork.unk28;
    }
}

/* The offline script (r%03d.sgl, loaded at D_008534C0): word 2 is the offset of a table, a count
   and then 12-byte entries; each entry's block has 16 offsets made pointers when it is loaded. */

typedef struct {
    s16 a;
    s16 b;
    s32 off;            /* 0x04: the entry's block, from the start of the file */
    s32 unk8;
} SglEntry;

extern s32 D_008534C0[];

static s32 get_script_room_count(void);
static SglEntry *get_script_room_entry(s32 i);
static s32 get_script_place_count(s32 i);
static u8 *get_script_places(s32 i);
static u8 *get_script_places_end(s32 i);
static s32 *get_script_room_offset_table(s32 i);
static s32 get_script_switch_count(s32 i);
static u8 *get_script_switches(s32 i);
static u8 *get_script_second_part(s32 i);
static s32 get_script_link_count(void);
static s32 *get_script_links(void);
static u8 *get_script_links_end(void);
static u8 *get_script_link_matrix(void);

typedef struct {
    u8 unk0[0x2A0];
    u8 roomVariant[0x80];   /* 0x2A0 */
} SceneData2A0;

void func_00825E30(s32 mode);
/* Sets up the offline game's rooms from the room script (the r%03d.sgl file). In: mode: 0 also starts the players'
   script threads (scripts that run alongside each other, each with its own place in its script), 1 the partner's,
   2 neither and does not start the rooms' own scripts. It runs when a scenario's script loads, as players start in
   a room, and when a script changes a room's variant. The room script's version number is its b field.
   Games: Both games.
   Versions: Japanese. */
void func_00825E30(s32 mode) {
    s32 i;
    s32 n;
    SglEntry *e;
    SglRoom *r;

    /* Start from empty room and link tables. */
    clear_single_room_navigation_banks();
#ifdef VERSION_F2   /* File 2: nothing without the data has_single_script checks */
    if (!has_single_script()) {
        return;
    }
#endif
    /* For each room entry in the script whose version (b) is the room's current version: note where its places, routes,
       offsets and switches are, and start the room's own script (not in mode 2). */
    n = get_script_room_count();
    for (i = 0; i < n; i++) {
        if ((e = get_script_room_entry(i)) != NULL && gWorldState.roomVariant[e->a] == e->b) {
            r = &gPartnerRooms[e->a];
            r->used = 1;
            r->entry = i;
            r->nplaces = get_script_place_count(i);
            r->places = (SglPlace *)get_script_places(i);
            r->routes = get_script_places_end(i);
            r->unk94 = get_script_room_offset_table(i);
            r->n = get_script_switch_count(i);
            r->sw = (SglSwitch *)get_script_switches(i);
            r->ids = get_script_second_part(i);
            if (mode != 2) {
                Script_RunOwnRoomThread(e->a);
            }
        }
    }
    /* Note the table of links between rooms. */
    gPartnerBufs.size = get_script_link_count();
    gPartnerBufs.links = (SglLink *)get_script_links();
    gPartnerBufs.unk8 = get_script_links_end();
    gPartnerBufs.buf = get_script_link_matrix();
    /* Start the players' (mode 0) or the partner's (mode 1) script threads. */
    if (mode == 0) {
        Script_StartPlayerThreads();
    } else if (mode == 1) {
        Script_StartPartnerThread(gPlayers);
    }
}


/* Where the room script's table of rooms is (word 2 of the script holds its distance from the start).
   Name: worked out from what it does.
   func_00825E30 reads it as the offline game sets its rooms up from the room script (when a scenario's script loads
   and as each room starts).
   Games: Both games.
   Versions: Japanese. */
static s32 *get_script_room_table(void) {
    return (s32 *)((u8 *)D_008534C0 + D_008534C0[2]);
}

/* How many rooms the room script's table lists.
   Name: worked out from what it does.
   func_00825E30 reads it as the offline game sets its rooms up from the room script (when a scenario's script loads
   and as each room starts).
   Games: Both games.
   Versions: Japanese. */
static s32 get_script_room_count(void) {
    return *get_script_room_table();
}

/* Entry i of the room script's table of rooms (NULL past the end).

   @bug: the test is count < i, so i == count passes and gives the record one past the last room.

   Name: worked out from what it does.
   func_00825E30 reads it as the offline game sets its rooms up from the room script (when a scenario's script loads
   and as each room starts).
   Games: Both games.
   Versions: Japanese. */
static SglEntry *get_script_room_entry(s32 i) {
    if (get_script_room_count() < i) {
        return NULL;
    }
    return (SglEntry *)(get_script_room_table() + 1) + i;
}

/* The data block of room entry i (NULL when it has none).
   Name: worked out from what it does.
   The block is the room's own part of the script: its places, routes and switches. The get_script_* readers use it, and
   func_00825E30 reads it as the offline game sets its rooms up from the room script (when a scenario's script loads
   and as each room starts).
   Games: Both games.
   Versions: Japanese. */
static u8 *get_script_room_block(s32 i) {
    SglEntry *e = get_script_room_entry(i);

    if (e == NULL) {
        return NULL;
    }
    return (u8 *)D_008534C0 + e->off;
}

/* The room script's entry for room a, variant b (NULL when there is none).
   Name: worked out from what it does.
   The variant readers below use it when the game saves or chooses a room's variant.
   Games: Both games.
   Versions: Japanese. */
static SglEntry *find_script_room_entry(s32 a, s32 b) {
    s32 n = get_script_room_count();
    s32 i;
    SglEntry *e;

    for (i = 0; i < n; i++) {
        e = get_script_room_entry(i);
        if (e != NULL && e->a == a && e->b == b) {
            return e;
        }
    }
    return NULL;
}

/* The variant chosen for room a's entry b (its unk8), or -1 when there is no such entry. The suspended game saves it.
   Name: worked out from what it does.
   The game reads it when it saves a suspended game and when it picks a room for a character to walk to.
   Games: Both games.
   Versions: Japanese. */
s32 get_single_resource_variant_or_minus_one(s32 a, s32 b) {
    SglEntry *e = find_script_room_entry(a, b);

    if (e != NULL) {
        return e->unk8;
    }
    return -1;
}

void Partner_SetGoal(DrawObjFull *obj, u16 v);
void Partner_SetAction(DrawObjFull *obj, u16 v);

/* Chooses variant n (0-3) for room a's entry b, and has every partner (a computer-run character) think again.

   @bug: there is no test for a missing entry: a room and variant the script does not list write through NULL.

   Name: worked out from what it does.
   A room's variant is which of its set-ups the scenario uses. A script command sets it, and so does loading a
   suspended game.
   Games: Both games.
   Versions: Japanese. */
void select_single_resource_variant(s32 a, s32 b, s32 n) {
    s32 i;
    DrawObjFull *o;

    if (n < 4) {
        find_script_room_entry(a, b)->unk8 = n;
        for (i = 0; i < 8; i++) {
            o = &gPlayers[i];
            if (o->active != 0 && o->isNpc != 0) {
                Partner_SetGoal(o, 0);
                Partner_SetAction(o, 0);
            }
        }
    }
}

/* How many places (64 bytes each) room entry i's block holds.
   Name: worked out from what it does.
   func_00825E30 reads it as the offline game sets its rooms up from the room script (when a scenario's script loads
   and as each room starts).
   Games: Both games.
   Versions: Japanese. */
static s32 get_script_place_count(s32 i) {
    s32 *p = (s32 *)get_script_room_block(i);

    if (p == NULL) {
        return 0;
    }
    return p[2];
}

/* Room entry i's table of 16 distances, from the second word of its block.
   Name: worked out from what it does.
   Words are counted from 0 here as everywhere in this file: the second word is word 1. func_00825E30 and func_008263B0
   read it as the offline game sets its rooms up from the room script (when a scenario's script loads
   and as each room starts).
   Games: Both games.
   Versions: Japanese. */
static s32 *get_script_room_offset_table(s32 i) {
    s32 *p = (s32 *)get_script_room_block(i);

    if (p == NULL) {
        return NULL;
    }
    return (s32 *)((u8 *)p + p[1]);
}

/* Each room's table holds 16 distances: how many bytes from the start of the script each of its parts begins. This
   adds the script's own place in memory to each, so each becomes the part's place in memory and can be used
   straight away. It runs once, when the room script is loaded (load_single_player_script). A distance of 0 is no
   entry and stays 0.
   Games: Both games.
   Versions: Japanese. */
void func_008263B0(void) {
    s32 i;
    s32 j;
    s32 n;
    s32 *p;

    n = get_script_room_count();
    for (i = 0; i < n; i++) {
        p = get_script_room_offset_table(i);
        for (j = 0; j < 16; j++) {
            if (p[j] != 0) {
                p[j] += (s32)p;
            }
        }
    }
}

/* Where the room script's table of links between rooms is (word 1 of the script holds its distance from the start).
   Name: worked out from what it does.
   Words are counted from 0: word 1 is the script's second 4-byte number. func_00825E30 reads it as the offline game
   sets its rooms up from the room script (when a scenario's script loads
   and as each room starts).
   Games: Both games.
   Versions: Japanese. */
static s32 *get_script_link_table(void) {
    return (s32 *)((u8 *)D_008534C0 + D_008534C0[1]);
}

/* How many links the table holds.
   Name: worked out from what it does.
   func_00825E30 reads it as the offline game sets its rooms up from the room script (when a scenario's script loads
   and as each room starts).
   Games: Both games.
   Versions: Japanese. */
static s32 get_script_link_count(void) {
    return *get_script_link_table();
}

/* Where the link records (12 bytes each) start.
   Name: worked out from what it does.
   func_00825E30 reads it as the offline game sets its rooms up from the room script (when a scenario's script loads
   and as each room starts).
   Games: Both games.
   Versions: Japanese. */
static s32 *get_script_links(void) {
    return get_script_link_table() + 1;
}

/* Where the link records end.
   Name: worked out from what it does.
   func_00825E30 reads it as the offline game sets its rooms up from the room script (when a scenario's script loads
   and as each room starts).
   Games: Both games.
   Versions: Japanese. */
static u8 *get_script_links_end(void) {
    s32 n = get_script_link_count();

    return (u8 *)get_script_links() + n * 12;
}

/* What follows the link records: a table of count x count bytes (which room links to which), in whole words.
   Name: worked out from what it does.
   Its size is rounded up to a whole number of 4-byte words. func_00825E30 reads it as the offline game sets its rooms
   up from the room script (when a scenario's script loads
   and as each room starts).
   Games: Both games.
   Versions: Japanese. */
static u8 *get_script_link_matrix(void) {
    s32 n = get_script_link_count();

    return get_script_links_end() + ((n * n + 3) & ~3);
}

/* Where room entry i's places start (12 bytes into its block).
   Name: worked out from what it does.
   func_00825E30 reads it as the offline game sets its rooms up from the room script (when a scenario's script loads
   and as each room starts).
   Games: Both games.
   Versions: Japanese. */
static u8 *get_script_places(s32 i) {
    u8 *p = get_script_room_block(i);

    if (p == NULL) {
        return NULL;
    }
    return p + 0xC;
}

/* Where room entry i's places end (its routes follow).
   Name: worked out from what it does.
   func_00825E30 reads it as the offline game sets its rooms up from the room script (when a scenario's script loads
   and as each room starts).
   Games: Both games.
   Versions: Japanese. */
static u8 *get_script_places_end(s32 i) {
    s32 k = get_script_place_count(i);
    u8 *p = get_script_places(i);

    if (p == NULL) {
        return NULL;
    }
    return p + k * 64;
}

/* How many switches room entry i has. The block's first word is the size in bytes of its first part; the count is
   the second word (4 bytes) of the part after it.
   Name: worked out from what it does.
   func_00825E30 reads it as the offline game sets its rooms up from the room script (when a scenario's script loads
   and as each room starts).
   Games: Both games.
   Versions: Japanese. */
static s32 get_script_switch_count(s32 i) {
    s32 *p = (s32 *)get_script_room_block(i);

    if (p == NULL) {
        return 0;
    }
    return *(s32 *)((u8 *)p + (p[0] / 4) * 4 + 4);
}

/* Where room entry i's switches start: two words (8 bytes) into the second part of its block, just after their
   count.
   Name: worked out from what it does.
   func_00825E30 reads it as the offline game sets its rooms up from the room script (when a scenario's script loads
   and as each room starts).
   Games: Both games.
   Versions: Japanese. */
static u8 *get_script_switches(s32 i) {
    s32 *p = (s32 *)get_script_room_block(i);

    if (p == NULL) {
        return NULL;
    }
    return (u8 *)(p + p[0] / 4 + 2);
}

/* Where the second part of room entry i's block starts (just after the first part, whose size in bytes is the
   block's first word). The switch count is this part's second word; what its first word holds is not known yet.
   Name: worked out from what it does.
   func_00825E30 reads it as the offline game sets its rooms up from the room script (when a scenario's script loads
   and as each room starts).
   Games: Both games.
   Versions: Japanese. */
static u8 *get_script_second_part(s32 i) {
    s32 *p = (s32 *)get_script_room_block(i);

    if (p == NULL) {
        return NULL;
    }
    return (u8 *)(p + p[0] / 4);
}


/* Puts a message record in its receiver's queue: the gameplay queue for flags 0, else the control queue. Offline, every
   message stays on this console. It is static, as in the original: its caller's registers depend on the compiler
   knowing what it uses. In: m, the record (to 0: no receiver, nothing done).
   Name: worked out from what it does.
   wrap_and_append_single_outgoing_message calls it for every message sent offline.
   Games: Both games.
   Versions: Japanese. */
static void append_single_packet_to_fixed_local_slot(MsgRec *m) {
    MsgRec *d;
    MsgQueue *q;
    u8 *dst;
    u8 *src;
    u32 i;

    if (m->to == 0) {
        return;
    }
    if (m->flags == 0) {
        q = &gOfflineGameplaySlots[m->to - 1];
    } else {
        q = &gOfflineControlSlots[m->to - 1];
    }
    /* The next free record at the queue's end: copy the header. */
    d = (MsgRec *)q->end;
    d->to = m->to;
    d->kind = m->kind;
    d->len = m->len;
    d->time = m->time;
    d->from = m->from;
    d->type = m->type;
    d->flags = m->flags;
    /* Copy the 0xF4 data bytes. */
    src = m->data;
    dst = d->data;
    /* match: the original's copy loop is not rotated; the natural forms are listed at the first one above. */
    i = 0;
    goto check;
again:
    *dst++ = *src++;
    i++;
check:
    if (i < 0xF4) {
        goto again;
    }
    /* One more record; the end moves on by one 256-byte record. */
    q->count++;
    q->end += 0x100;
}


/* Sends a message offline: it is put in the receiver's queue and delivered next frame. In: to, the receiver (1 to 9);
   msg, the message; kind, 0 to that one player, 1 to everyone (channel 7); a3, the message's channel kind. A message
   longer than 0xF0 bytes is not sent (the debug display shows stars).
   Name: worked out from what it does.
   Every offline send goes through it, all through the frame.
   Games: Both games.
   Versions: Japanese. */
void wrap_and_append_single_outgoing_message(s32 to, Msg *msg, s32 kind, s32 a3) {
    MsgRec r;
    MsgRec *p;

    /* Only receivers 1 to 9. */
    if (to > 0) {
        if (to >= 10) {
            return;
        }
    } else {
        return;
    }
    if (msg->len > 0xF0U) {
        draw_debug_text_colored(0xD, 5, 0xFFFF0000, gSingleStarsMsg);
    } else {
        /* Build the record: its kind, length, the frame it was sent and its type. */
        r.kind = a3;
        p = &r;
        r.len = msg->len;
        r.time = gPartnerWork.frames;
        r.type = msg->type;
        switch (kind) {
        case 0:
            /* To one player: from and to are both that player. */
            p->to = to;
            /* match: `from` is read back from the halfword just written to `to`, as the matching code has it (the
               two hold the same value here); not retried with `to`. */
            p->from = *(u16 *)&p->to;
            p->flags = 0;
            break;
        case 1:
            /* To everyone: channel 7, from us (our number + 1), marked 0x80. */
            p->to = 7;
            p->from = gGame.playerNo + 1;
            p->flags = 0x80;
            break;
        }
        /* Copy the message in, count it and its bytes (for the session's totals), and queue it. */
        memcpy(p->data, msg, p->len);
        gPartnerWork.unk24++;
        gPartnerWork.unk28 += p->len + 0x10;
        append_single_packet_to_fixed_local_slot(p);
    }
}

/* A Msg with room for the most changes one message carries: 2 header bytes and 8 changes of 5 bytes. */
typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    u8 data[0x2C];
} OwnerDeltaMsg;

/* Tells the other players which rooms' player lists changed since last time. Each room has four player bytes (0xFF for
   an empty place); this compares the current lists (D_0083B960) with the copies last sent (D_0083BB60). When the game
   runs it: once a frame, when room changes are passed on (gPartnerWork.unk5).

   @bug: more than 8 changed rooms in one frame make it loop forever (while (1)); the message has room for 8.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void emit_single_room_owner_deltas(void) {
    u8 *out;
    u8 *b;
    s32 i;
    s32 n;
    u8 *rb;
    u8 *a;
    u8 *ra;
    s32 j;
    OwnerDeltaMsg buf;

    if (gPartnerWork.unk5 == 0) {
        return;
    }
    /* Start a room owner message (type 4, sub-kind 2) from us. */
    buf.type = 4;
    buf.len = 0;
    buf.data[0] = 2;
    out = &buf.data[2];
    buf.idx = gGame.playerNo;
    n = 0;
    buf.unk3 = 4;
    buf.data[1] = 0;
    /* For each of the 128 rooms: when any of its four players changed, add the room's number and its four player bytes
       (5 bytes), and remember them as sent. */
    for (i = 0; i < 128; i++) {
        ra = D_0083BB60[i];
        rb = D_0083B960[i];
        a = ra;
        b = rb;
        for (j = 0; j < 4; j++, a++, b++) {
            if (*a != *b) {
#ifdef VERSION_F2_PAL
                *out++ = i;
                n++;
                *out++ = rb[0];
                *out++ = rb[1];
                *out++ = rb[2];
                *out++ = rb[3];
#else
                out[0] = i;
                n++;
                out[1] = rb[0];
                out[2] = rb[1];
                out[3] = rb[2];
                out[4] = rb[3];
                out += 5;
#endif
                memcpy(ra, rb, 4);
                break;
            }
        }
    }
    /* Nothing changed: no message. */
    if (n == 0) {
        return;
    }
    /* More than 8 changes do not fit: hang (the @bug above). */
    if (n > 8) {
        while (1) {
        }
    }
    /* Send it to everyone. */
    buf.len = n * 5 + 6;
    wrap_and_append_single_outgoing_message(7, (Msg *)&buf, 1, 4);
}

/* Answers whether this session passes room changes between the players (gPartnerWork.unk5).
   The game's session code (options.c, is_session_up) calls it.
   Games: Both games.
   Versions: Japanese. */
s32 func_00821750(void) {
    return gPartnerWork.unk5;
}

/* Answers whether player i is in the session.
   The game's session code (options.c, is_player_in_session) calls it; unk38 is the session's one byte per player.
   Games: Both games.
   Versions: Japanese. */
s32 func_00821D00(s32 i) {
    return gPartnerWork.unk38[i];
}

/* Which player is in a room, or -1 when nobody is.
   It gives only the first player in the room's list. The game's session code (options.c, get_first_room_owner)
   calls it.
   Games: Both games.
   Versions: Japanese. */
s32 func_00821D20(s32 room) {
    u8 p;

    if (room >= 0x80) {
        return -1;
    }
    p = gOfflineRoomPlayers[room][0];
    if (p == 0xFF) {
        return -1;
    }
    return p;
}

/* The message with a player's position (type 2). */
typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    Vec3 pos;           /* 0x04 */
    s16 dir;            /* 0x10 */
    s16 to;             /* 0x12 */
    s16 from;           /* 0x14 */
} PosMsg;

/* Sends our player's place and heading to player to.
   Name: worked out from what it does.
   The message goes to channel 7, which every player reads, with the receiver written inside it. sync_host_sub
   calls it when another player asks for our place.
   Games: Both games.
   Versions: Japanese. */
void enqueue_single_local_actor_transform(s32 to) {
    PosMsg m;
    DrawObjFull *o;

    m.type = 2;
    m.len = 0x18;
    m.idx = 0;
    m.unk3 = 2;
    o = &gPlayers[gGame.playerNo];
    m.pos = *(Vec3 *)o->pos;
    m.dir = o->unk92;
    m.to = to;
    m.from = gGame.playerNo;
    wrap_and_append_single_outgoing_message(7, (Msg *)&m, 0, 1);
}

/* Takes a place message meant for us: puts its sender there.
   Name: worked out from what it does.
   dispatch_single_gameplay_message calls it when a place message arrives on channel 7. It clears the sender's
   byte in gPartnerWork.unk34 (one byte per player, cleared when that player's place arrives) and sets the 0x80 mark
   in the sender's visible byte (what that mark does is not traced here).
   Games: Both games.
   Versions: Japanese. */
void apply_single_addressed_actor_transform(PosMsg *m, s32 from) {
    DrawObjFull *o;

    if (m->to == gGame.playerNo) {
        o = &gPlayers[m->from];
        *(Vec3 *)o->pos = m->pos;
        o->unk92 = m->dir;
        gPartnerWork.unk34[m->from] = 0;
        /* match: the original reaches this byte from &gPlayers->visible, not through o */
        ((u8 *)&gPlayers->visible)[m->from * sizeof(DrawObjFull)] |= 0x80;
    }
}

/* Does nothing: offline there is no player list to take in (channel 6, kind 1, in state 7).
   Name: worked out from what it does.
   dispatch_single_gameplay_message calls it for a channel 6 message of kind 1 that comes before play (game state
   7), the place where the online game takes in its player list.
   Games: Both games.
   Versions: Japanese. */
void Single_IgnoreChannel6Message(u8 a, u8 *p) {
}

/* Ends the offline session: clears the options' sessionReady (the session is up) and unk3B (set to 2 as it starts).
   No call to it by name is found in either game.
   Name: from Monster Hunter's symbols (mh1j: SaveNetFile_init).
   Games: Both games.
   Versions: Japanese. */
void SaveNetFile_init(void) {
    gOptions.sessionReady = 0;
    gOptions.unk3B = 0;
}

/* Answers whether player p (0-3) is the first one in the current room.
   The game's session code (options.c) and the item request answer (func_00821D60) call it.
   Games: Both games.
   Versions: Japanese. */
s32 func_00821C30(s32 p) {
    u16 room;

    if (p > 3) {
        return 0;
    }
    room = gOptions.room;
    if (room >= 0x80) {
        return 0;
    }
    return (u8)p == gOfflineRoomPlayers[room][0];
}

/* Answers whether player p (0-3) is in the current room.
   The game's session code (options.c, test_any_room_owner_by_session_mode) calls it.
   Games: Both games.
   Versions: Japanese. */
s32 func_00821C80(s32 p) {
    u16 room;
    s32 i;
    u8 *q;

    if (p > 3) {
        return 0;
    }
    room = gOptions.room;
    if (room >= 0x80) {
        return 0;
    }
    for (i = 0, q = gOfflineRoomPlayers[room]; i < 4; i++, q++) {
        if (*q == (u8)p) {
            return 1;
        }
    }
    return 0;
}

char gSingleSendDataFullFmt[] = "!!Send data full (%d)!!";
char gSinglePlayerDataFullFmt[] = "!!PL DATA full (%d)!!";
void coalesce_single_outgoing_peer_message(s32 to, Msg *m, s32 kind);

/* Sends message m to player to. When the game runs it: whenever the game's online code sends a message (offline, this
   stands in for the network). In: to, the receiver (1 to 9; 10 is sent as 8); m, the message; kind, 0 to one player;
   a3, the channel kind. Nothing is sent while the session is not running or, before its first frame, to anyone but
   channels 6 and 7.
   Games: Both games.
   Versions: Japanese. */
void func_00821170(s32 to, Msg *m, s32 kind, s32 a3) {
    SingleWork *w = &gPartnerWork;
    s32 n;
    s16 c;
    MsgQueue *q;

    /* The session is not running: drop it. */
    if (gPartnerWork.unk4 == 0) {
        return;
    }
    /* Before the first frame only channels 6 and 7 get messages. */
    if (w->frames == 0 && to != 6 && to != 7) {
        return;
    }
    /* 10 goes to channel 8; 1 to 9 get our number as the sender; anything else is dropped. */
    if (to == 10) {
        to = 8;
    } else if (to > 0 && to < 10) {
        m->idx = gGame.playerNo;
    } else {
        return;
    }
    /* To players 1 to 4, one at a time: add it to that player's small buffer instead. */
    if (to > 0 && to < 5 && kind == 0) {
        coalesce_single_outgoing_peer_message(to, m, kind);
        return;
    }
    /* Not ready to send: the debug display shows "AQ buff full". */
    if (w->unk3 < 2) {
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(0xF, 3, 0xFFFF0000, gSingleAqBufferFullFmt, w->unk3);
        }
        return;
    }
    /* Our buffer and the bytes sent this frame: 0x200 (512) or more is too much ("Send data full"). */
    q = &D_0083B930[gGame.playerNo];
    c = q->count;
    n = w->unk28;
    if (c != 0) {
        n += (s16)(s32)c + 0x10;    /* the buffer and its 16-byte header. Code note: the casts rebuild the original */
    }
    if (n >= 0x200) {
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(0xF, 3, 0xFFFF0000, gSingleSendDataFullFmt, n);
        }
        return;
    }
    /* Send it; the debug display shows the receiver. */
    wrap_and_append_single_outgoing_message(to, m, kind, a3);
    if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
        draw_debug_text_colored(to % 4 * 6 + 0xD, to / 4 + 0xC, 0xFFFF0000, D_0083B188, to);
    }
}

/* Adds message m to player to's small outgoing buffer, so several small messages go as one at the end of the frame
   (flush_and_reset_single_peer_accumulators). When the buffer already holds another player's messages, m is first
   sent on its own at once; then the code goes on, takes the buffer for this player and adds m to it as well, so m
   goes out twice. func_00821170 calls it for each message to one player 1 to 4.
   In: to, the receiver (1 to 4); m, the message; kind, 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void coalesce_single_outgoing_peer_message(s32 to, Msg *m, s32 kind) {
    s32 total;
    s32 len;
    s32 n;
    MsgQueue *q;
    s32 c;

    if (to == 0) {
        return;
    }
    /* The message's length, rounded up to 4 bytes. */
    len = m->len;
    q = &D_0083B930[to - 1];
    if (len == 0) {
        return;
    }
    n = (len + 3) / 4 * 4;
    /* The buffer holds another player's messages: send this one on its own now. */
    if (q->id != -1 && q->id != to) {
        wrap_and_append_single_outgoing_message(to, m, kind, 4);
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(to % 4 * 6 + 0xD, to / 4 + 0xC, 0xFFFF0000, D_0083B188, to);
        }
    }
    /* Too many bytes this frame (0x200): "Send data full". */
    total = gPartnerWork.unk28;
    if (q->count != 0) {
        total += (s16)(s32)q->count + 0x10;    /* Code note: the casts rebuild the original */
    }
    if (total >= 0x200) {
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(0xF, 3, 0xFFFF0000, gSingleSendDataFullFmt, total);
        }
        return;
    }
    /* The buffer is for this player now; more than 0x6C bytes do not fit ("PL DATA full"). */
    q->id = to;
    c = q->count + n;
    if (c >= 0x6C) {
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(0xF, 3, 0xFFFF0000, gSinglePlayerDataFullFmt, c);
        }
        return;
    }
    /* Add the message to the buffer. */
    q->count = c;
    memcpy(q->end, m, len);
    q->end += n;
}

void func_00821950(s32 p, s32 obj, s32 take);

/* Player p enters a room. When the game runs it: as a player walks into a room. In: p, the player (only player 0 gets
   through the first test, as written); obj, the room; take, 0 to tell the others, else to change the room lists here.
   With take 0 it sends the room owner message (type 4, sub-kind 0: enters). Else, when this console keeps the room
   lists (D_0084E045), it adds p to room obj's four players and takes p out of every other room's list. func_00821B10 is
   the leaving side.
   Games: Both games.
   Versions: Japanese. */
void func_00821950(s32 p, s32 obj, s32 take) {
    if (p == 0 && p < 4) {
        /* Tell the others: our player is in room v. */
        if (take == 0) {
            u16 v = gPlayers[p].room;

            if (v < 0x80) {
                u8 me = gGame.playerNo;

                if (p == me) {
                    u8 m[16];

                    m[1] = 8;
                    m[6] = v;
                    m[0] = 4;
                    m[2] = me;
                    m[5] = me;
                    m[3] = 4;
                    m[4] = 0;
                    m[7] = 0;
                    wrap_and_append_single_outgoing_message(7, (Msg *)m, 0, 4);
                }
            }
        } else if (D_0084E045[0] != 0) {
            /* Change the lists here. */
            s32 i;
            s32 j;
            u8 *e;
            u8 *r;
            u8 *q;

            /* Already in this room's list: nothing to do. */
            for (i = 0, r = e = D_0083B960[obj]; i < 4; i++, r++) {
                if (*r == (u8)p) {
                    return;
                }
            }
            /* Put p in the first empty place (0xFF). */
            for (i = 0; i < 4; i++, e++) {
                if (*e == 0xFF) {
                    *e = p;
                    break;
                }
            }
            /* Look through every room's four places (512 bytes). */
            r = D_0083B960[0];
            for (i = 0; i < 512; i++, r++) {
                /* In another room's list: close the gap over p and free the last place. */
                if (i / 4 != obj && *r == (u8)p) {
                    q = D_0083B960[i / 4];
                    for (j = 0; j < 4; j++, q++) {
                        if (*q == (u8)p) {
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

extern s16 gRandomSeed;
void Net_RecvFlagMsg(u8 *m, s32 from);
void Single_IgnoreChannel6Message(u8 a, u8 *p);
void func_00821B10(s32 player, s32 room, s32 gone);
void apply_auxiliary_actor_descriptor(u8 *m, s32 a);

/* Acts on a gameplay message that arrived on channel n (1 to 9), as the online code would; m[2] is who sent it.
   drain_single_gameplay_packet_slots calls it for each message, every frame. Channels 0 to 4 do nothing; 5 takes
   scenario flag messages; 6 set-up and player marks; 7 item replies, places, flags and room changes; 8 room marks
   and enemies; 9 other things.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void dispatch_single_gameplay_message(s32 n, u8 *m) {
    s32 from;
    s32 bit;

    /* The debug display (always off in the release). */
    if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
        draw_debug_text_at_cursor(n % 4 * 6 + 0xD, n / 4 + 7, D_0083B0C0, n);
    }
    if (n < 0) {
        return;
    }
    from = m[2];
    switch (n) {
    case 0:
        /* Channels 0 to 4: nothing. */
    case 1:
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        /* Channel 5: a scenario flag message from another player. */
        if (gGame.unkA6 == 0 && from != gGame.playerNo) {
            Net_RecvFlagMsg(m, from);
        }
        break;
    case 6:
        /* Channel 6: before play (game state 7), the game's set-up: the scenario's numbers and random seed, the
           difficulty; during play, a player's bit in gGame.unkB6. */
        if (gGame.state == 7) {
            switch (m[0]) {
            case 0:
                if (from != gGame.playerNo) {
                    gGame.unk20[0] = m[4];
                    gGame.unk2F = m[5];
                    gRandomSeed = m[6] | (m[7] << 8);
                }
                break;
            case 1:
                if (D_0084E045[0] == 0) {
                    Single_IgnoreChannel6Message(m[4], m + 5);
                }
                break;
            case 2:
                gGame.unk62 = m[4];
                break;
            case 3:
                gGame.unkB7 = 1;
                break;
            case 5:
                if (from != gGame.playerNo) {
                    gGame.difficulty = m[4];
                    gGame.unkBB = 1;
                }
                break;
            case 6:
                if (from != gGame.playerNo) {
                    gRandomByte = m[4];
                    gGame.unkBB = 1;
                }
                break;
            }
        } else {
            switch (m[0]) {
            case 4:
                bit = 1 << m[4];
                if (!(gGame.unkB6 & bit)) {
                    gGame.unkB6 |= bit;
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
        /* Channel 7: item replies, players' places, flags, and rooms entered (sub 0) or left (sub 1). */
        switch (m[0]) {
        case 0:
            Item_SetRequestReply(m[4], m[5], m[6]);
            break;
        case 1:
            if (D_0084E045[0] == 0 && m[8] == gGame.playerNo) {
                D_0084E048[0] = *(s32 *)(m + 4);
            }
            break;
        case 2:
            apply_single_addressed_actor_transform((PosMsg *)m, from);
            break;
        case 3:
            m[0] = m[3];
            Net_RecvFlagMsg(m, from);
            break;
        case 4:
            switch (m[4]) {
            case 0:
                func_00821950(m[5], m[6], 1);
                break;
            case 1:
                func_00821B10(m[5], m[6], 1);
                break;
            case 2:
                break;
            }
            break;
        }
        break;
    case 8:
        /* Channel 8: room marks (sender bit 0x80), else enemy messages. */
        if ((u8)from & 0x80) {
            RoomMark_ReadMessage(n, m, 0);
        } else if (gGame.unkA6 == 0) {
            Enemy_ApplyMessage(n, m, 0);
        }
        break;
    case 9:
        /* Channel 9: other things' messages. */
        if (gGame.unkA6 == 0) {
            apply_auxiliary_actor_descriptor(m, 0);
        }
        break;
    }
}


/* Acts on a control message that arrived on channel n: channels 1 to 4 and 7 go on to Single_ForwardControlMsg; channel
   8 is ignored. With the debug display on, it shows the channel's number. drain_single_control_packet_slots calls it
   for each control message, every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void dispatch_single_control_channel(s32 n, ControlMsg *m) {
    if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
        draw_debug_text_at_cursor(n % 4 * 6 + 0xD, n / 4 + 7, D_0083B118, n);
    }
    switch (n) {
    case 1:
    case 2:
    case 3:
    case 4:
        Single_ForwardControlMsg(m, 0);
        return;
    case 7:
        Single_ForwardControlMsg(m, 0);
        break;
    case 8:
        break;
    }
}

/* A time message (type 1). */
typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    s32 time;           /* 0x04 */
    u8 to;              /* 0x08 */
} TimeMsg;

/* The answer to an item request (8 bytes). */
typedef struct {
    u8 type;
    u8 len;
    u8 from;            /* our player */
    u8 unk3;
    u8 to;              /* the player asking + 1 */
    u8 r;               /* 1 granted, 2 refused */
    u8 req;             /* its number */
    u8 unk7[9];
} ItemReply;

/* Answers another player's item request, as the server would online. In: to, the player asking; r, 1 granted or 2
   refused; req, the request's number. The answer goes to channel 7.
   Name: worked out from what it does.
   The item request answer (func_00821D60) calls it, whenever a player asks for an item.
   Games: Both games.
   Versions: Japanese. */
void send_item_request_reply(s32 to, s32 r, s32 req) {
    ItemReply m;
    /* match: 7 is the length and the target in one variable, as the matching code has it; not retried plain. */
    s32 n = 7;

    m.r = r;
    m.req = req;
    m.len = n;
    m.to = to + 1;
    m.type = 0;
    m.unk3 = 0;
    m.from = gGame.playerNo;
    wrap_and_append_single_outgoing_message(n, (Msg *)&m, 0, 4);
}
s32 func_00821C30(s32 player);
s32 Grid_ClaimSecondaryDirection(u8 item, u16 dir);
void Grid_ClearSecondaryClaim(u8 item);
s32 Grid_HasCapacity(u8 item);
void Grid_IncrementCount(u8 item);
void Grid_DecrementCount(u8 item);

/* The first byte of gPlayers's element unk1E2, which the original reaches through its own symbol D_00476FB2. */
typedef struct {
    u8 v;
#ifdef VERSION_F1_PAL
    u8 pad[0x10EF];
#else
    u8 pad[0x10DF];
#endif
} DrawObjByte;
extern DrawObjByte D_00476FB2[];

/* NOT USED BY FILE 2: its own is in offline_mode/item_request_f2.c. */
/* Answers an item request offline, as the server would online. When the game runs it: when a player asks to pick up,
   use or put back an item (sync_host_sub, message type 0). In: f, the message; to, the player asking; c, nonzero to
   check that the item's holder is us and we are first in the room. Kinds: 1 reserve the item (answered), 2 let it go, 3
   claim a direction on the grid (answered), 4 clear that claim (answered yes), 5 take one from a pile with room
   (answered), 6 put one back.
   Games: File 1 only.
   Versions: Japanese. */
void func_00821D60(ForwardMsg *f, s32 to, s32 c) {
    s32 r;
    s32 kind;
    s32 ok;
    s32 item;
    s32 req;
    u8 who;

    /* The request's bytes: its kind is the first (byte 0), the item the fifth (byte 4), the holder the sixth (byte
       5), the request's number the seventh (byte 6). D_00476FB2 is each player's record byte the original reads
       for the holder check (see its declaration above). */
    kind = f->data[0];
    item = f->data[4];
    who = f->data[5];
    req = f->data[6];

    /* With the check: the holder must be ours and we first in the room; else always allowed. */
    if (c != 0) {
        if (who == D_00476FB2[gGame.playerNo].v) {
            ok = func_00821C30(gGame.playerNo);
        } else {
            ok = 0;
        }
    } else {
        ok = 1;
    }
    switch (kind) {
    case 1:
        /* Reserve: yes when nobody else has it reserved. */
        r = 2;
        if (ItemSlot_IsReservedByOther(item, to) == 0 && ok != 0) {
            ItemSlot_Reserve(item, to);
            r = 1;
        }
        send_item_request_reply(to, r, req);
        break;
    case 2:
        /* Let it go: no answer. */
        ItemSlot_Release(item, to);
        break;
    case 3:
        /* Claim a direction (byte 7, made an angle): yes when free. */
        r = 2;
        if (Grid_ClaimSecondaryDirection(item, f->data[7] << 8) != 0
            && ok != 0) {
            r = 1;
        }
        send_item_request_reply(to, r, req);
        break;
    case 4:
        /* Clear the claim: always yes. */
        Grid_ClearSecondaryClaim(item);
        send_item_request_reply(to, 1, req);
        break;
    case 5:
        /* Take one: yes when the pile has room. */
        r = 2;
        if (Grid_HasCapacity(item) != 0 && ok != 0) {
            Grid_IncrementCount(item);
            r = 1;
        }
        send_item_request_reply(to, r, req);
        break;
    case 6:
        /* Put one back: no answer. */
        Grid_DecrementCount(item);
        break;
    }
}
void enqueue_single_local_actor_transform(s32 to);
/* Takes the rooms' four players from a message: entries of a room number and its 4 player bytes.
   Name: worked out from what it does.
   sync_host_sub calls it when a room list message (type 4, sub-kind 2) arrives. The changes start 6 bytes in;
   data[1] is the length, so (length - 6) / 5 changes follow, each a room number and its four player bytes.
   Games: Both games.
   Versions: Japanese. */
void apply_single_received_owner_deltas(u8 *data) {
    u8 *p = data + 6;
    s32 i;
    s32 n = (data[1] - 6) / 5;

    for (i = 0; i < n; i++) {
        u8 *f = gOfflineRoomPlayers[p[0]];

#ifdef VERSION_F2_PAL
        p++;
        *f++ = *p++;
        *f++ = *p++;
        *f++ = *p++;
        *f++ = *p++;
#else

        f[0] = p[1];
        f[1] = p[2];
        f[2] = p[3];
        f[3] = p[4];
        p += 5;
#endif
    }
}

/* Acts on a message passed on from player to, by its type (data[3]): 0 an item request (answered), 1 a time request
   (answered with the time), 2 a request for our place (sent back), 3 a scenario flag message, 4 a room list change.
   Types 0 and 1 are answered only when this console keeps the session (D_0084E045).
   Name: from Monster Hunter's symbols (mh1j: sync_host_sub).
   Single_ForwardControlMsg (aq09.c) calls it for each control message passed on, every frame.
   Games: Both games.
   Versions: Japanese. */
void sync_host_sub(ForwardMsg *f, s32 to) {
    s32 save;
    TimeMsg m;

    if (f->kind == 0) {
        return;
    }
    switch (f->data[3]) {
    case 0:
        /* Type 0: answer the item request. */
        if (D_0084E045[0] != 0) {
            func_00821D60(f, to, 0);
        }
        break;
    case 1:
        /* Type 1: answer with the time: this console's clock (D_0084E048) plus 6. While the answer is built and
           sent, the clock holds the asker's time (f->first); then it is put back. */
        if (D_0084E045[0] != 0) {
            save = D_0084E048[0];
            m.len = 0xA;
            m.to = to;
            m.type = 1;
            m.unk3 = 1;
            m.idx = 0;
            m.time = save + 6;
            D_0084E048[0] = f->first;
            wrap_and_append_single_outgoing_message(7, (Msg *)&m, 0, 4);
            D_0084E048[0] = save;
        }
        break;
    case 2:
        /* Type 2: send our place to the player who asked. */
        if (to != gGame.playerNo) {
            enqueue_single_local_actor_transform(to);
        }
        break;
    case 3:
        /* Type 3: a scenario flag changed. */
        Net_RecvFlagMsg(f->data, to);
        break;
    case 4:
        /* Type 4: sub-kind 2 carries new room lists; 0 and 1 (enter, leave) are not acted on here. */
        switch (f->data[4]) {
        case 0:
        case 1:
            break;
        case 2:
            apply_single_received_owner_deltas(f->data);
            break;
        }
        break;
    }
}

/* Player 0 leaves a room. In: player, the player (only 0 gets through); room, the room; gone, 0 to tell the others,
   else to change the room lists here. With gone 0 it sends the room owner message (type 4, sub-kind 1: leaves). Else,
   when room changes are passed on (gPartnerWork.unk5), it takes the player out of the room's four places.
   Games: Both games.
   Versions: Japanese. */
void func_00821B10(s32 player, s32 room, s32 gone) {
    struct {
        u8 type;
        u8 len;
        u8 from;
        u8 unk3;
        u8 unk4;
        u8 who;
        u8 room;
        u8 unk7;
        u8 pad[8];
    } m;
    s32 i;
    s32 j;
    u8 *e;
    u16 r;

    if (player != 0) {
        return;
    }
    /* match: the original tests player < 4 after player != 0 (always true) */
    if (player < 4) {
        /* Tell the others which room our player was in. */
        if (gone == 0) {
            r = gPlayers[player].room;
            if (r < 0x80 && player == gGame.playerNo) {
                m.len = 8;
                m.room = r;
                m.type = 4;
                m.unk4 = 1;
                m.from = gGame.playerNo;
                m.who = gGame.playerNo;
                m.unk3 = 4;
                m.unk7 = 0;
                wrap_and_append_single_outgoing_message(7, (Msg *)&m, 0, 4);
            }
        } else if (gPartnerWork.unk5 != 0) {
            /* Change the list here: close the gap over the player and free the last place. */
            for (i = 0, e = D_0083B960[room]; i < 4; i++, e++) {
                if (*e == (u8)player) {
                    u8 *q;
                    for (j = i, q = e; j < 3; j++, q++) {
                        q[0] = q[1];
                    }
                    *q = 0xFF;
                }
            }
        }
    }
}
