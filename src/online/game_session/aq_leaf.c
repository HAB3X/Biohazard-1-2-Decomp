/* FILE 1 JP/US + FILE 2 ONLY | online > game session > aq_leaf.c */
/* NETAQ.BIN (the online play program): small functions of the AQ session layer. AQ is Capcom's network library for a
   game in progress: it keeps the four consoles of a match in step (see aq_msg.c). What is here:
     - the room table: for each of the 128 rooms of the map, the four players in it (0xFF: nobody).
     - the four match player slots (lbShop): who each player is, their user id, handle and state.
     - joining and leaving the session, and the two stored times.
     - the result records: the lines of text the results screen shows for what happened in the match.
   Record times count the game's ticks: 30 a second, so 1,800 is a minute and 108,000 an hour.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "common.h"
#include "capcom/types_4.h"
#include "aq_shop.h"
#include "game_setup.h"
#include "enemy_ai.h"
#include "engine_text_decls.h"
#include "online_decls.h"
#include "online_game_session_decls.h"
#include "shared_decls.h"
#include "aq_leaf_decls.h"

/* the AQ session's state at gAqState (aq_msg.c's AQSTATE), as far as these functions reach it */
typedef struct { u8 pad0[0x28]; s32 unk28; u8 pad2C[0x14]; s32 unk40; } AQState;
typedef struct { u8 n; u8 pad1[4]; u8 host; u8 pad6; u8 id; u8 pad8[0x40]; s32 unk48; } AQSession;
/* a player's pending data (aq_msg.c's AQPENDING) */
/* a row of the settings file's table of 50 names (0x30 bytes each) */
/* the item table at gNpcIdRecords (12 bytes, ends at id 999) */
typedef struct {
    u16 id;
    u8 val;
    u8 unk3[9];
} AqItem;

extern AqItem gNpcIdRecords[];
#ifdef VERSION_F2
/* File 2 only. */
s8 D_00824640[64] = {
    0, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 2, 2, 3, 2,
    2, 3, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2,
    3, 2, 2, 2, 3, 3, 2, 3, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
#else
/* File 1 JP/US only. */
s8 D_00824640[64] = {
    0, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 0, 0, 3, 2,
    2, 3, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2,
    3, 2, 2, 2, 3, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
#endif
#ifdef VERSION_F2_PAL
s8 get_language_byte(u16 id);           /* the lines of a record's text in the language chosen */
#endif

void *memcpy(void *dst, const void *src, u32 n);
void *memset(void *, int, int);
char *strcpy(char *, const char *);
int strncmp(const char *, const char *, u32);
void CngNetAQSessionInit_online(int);
void CngNetAQSessionExit(int);
void CngNetAQSessionExit_online(int);
int CngNetAQIsHost();
u8 CngNetAQJoinNumGet(s32);
void CngNetAQPacketSend(s32, s32);
char *Map_FindLabel(u16);

/* Sends the host's answer to another player's request for a shared thing (an item to reserve, a place to take or put
   back): message 0, 7 bytes long. Runs when this console, as the host, answers such a request
   (handle_shared_object_request). In: a, the player who asked (sent as a + 1); b, the answer (1 yes, 2 no); c, the
   request's own number, so the asker can match the answer to its request.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void send_peer_action_result_message(int a, u8 b, u8 c) {
    u8 m[16];

    /* The message: its length (7), the values, its number (0) and the player who sends it. */
    m[1] = 7;
    m[4] = a + 1;
    m[5] = b;
    m[6] = c;
    m[0] = 0;
    m[3] = 0;
    m[2] = gGamePlayerNo[0];
    /* Queue it to go out with this frame's packet. */
    enqueue_outgoing_net_message(7, m, 0, 4);
}

/* Unpacks a bundle of character updates another console sent: hands each one to Char_ReceiveUpdate, which moves that
   console's character on this screen. Runs for each bundle that comes in on channels 1 to 4 (one a player) of
   dispatch_received_gameplay_message, every frame of an online game. After its 4-byte heading (the bundle's kind and
   length) the bundle holds the updates one after another, each made up to a multiple of 4 bytes.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void unpack_bundled_messages(s32 a, u8 *msg) {
    s32 n;
    u8 *p;

    p = msg + 4;
    n = msg[1] - 4;

    /* For each update: pass it on, then step past it (its length rounded up to 4). */
    while (n > 0) {
        s32 len = p[1];

        Char_ReceiveUpdate(a, p, 0);
        len = (len + 3) / 4 * 4;
        n -= len;
        p += len;
    }
}

/* Answers 1 once this console is the session's host. The mark it reads (D_00825CF5) is set by receive_session_packets
   on the first frame the online library (CngNetAQIsHost) reports this console as host. options.c's is_session_up asks
   it in online play.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s8 func_00820F20(void) {
    return D_00825CF5[0];
}

/* Does nothing. options.c calls it by its address in online play (invoke_overlay_810F40_in_mode1); the online program
   needs no work there.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_00820F30(void) {
}

/* Takes a room table update the host sent: which players are in which room. Runs when such a message comes in
   (sync_host_sub). The first 6 bytes of the message are its heading (kind, length and sender); after them each 5-byte
   entry names a room and the four players now in it (0xFF: nobody).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void apply_room_table_update(u8 *msg) {
    u8 *p = msg + 6;
    s32 i;
    s32 n = (msg[1] - 6) / 5;

    /* Copy each entry's four players into that room's row. */
    for (i = 0; i < n; i++) {
#ifdef VERSION_F2_PAL
        u8 *e = gRoomPlayers[*p++];
        *e++ = *p++;
        *e++ = *p++;
        *e++ = *p++;
        *e++ = *p++;
#else
        u8 *e = gRoomPlayers[p[0]];
        e[0] = p[1];
        e[1] = p[2];
        e[2] = p[3];
        e[3] = p[4];
        p += 5;
#endif
    }
}

/* Answers 1 when player i (0 to 3) is the first player listed in the room this console's player is in (gOptionsRoom,
   the room we are in), 0 otherwise, or when i or the room is out of range (the map has 128 rooms, 0 to 127). The host
   uses it to check requests (handle_shared_object_request), and options.c asks it during online play.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 func_008214A0(s32 i) {
    u16 r;

    if (i > 3) {
        return 0;
    }
    r = gOptionsRoom[0];
    if (r >= 0x80) {
        return 0;
    }
    return (u8)i == gRoomPlayers[r][0];
}

/* Answers 1 when player i (0 to 3) is one of the four players listed in the room this console's player is in, else 0
   (also for a room out of range: there are 128). options.c asks it during online play
   (test_any_room_owner_by_session_mode).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 func_008214F0(s32 i) {
    u16 r;
    u8 *p;
    s32 k;

    if (i > 3) {
        return 0;
    }
    r = gOptionsRoom[0];
    if (r >= 0x80) {
        return 0;
    }
    /* Look through the room's four places for the player. */
    p = gRoomPlayers[r];
    for (k = 0; k < 4; k++, p++) {
        if (*p == (u8)i) {
            return 1;
        }
    }
    return 0;
}

/* Answers whether player i is still in the online game: 1 yes, 0 no. The marks it reads (D_00825D28, one a player) are
   cleared by aq_msg.c when that console drops out. options.c asks it during online play (is_player_in_session).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
u8 func_00821570(int i) {
    return D_00825D28[i];
}

/* Answers the first player listed in room i, or -1 when the room is empty or i is out of range (the map has 128 rooms).
   options.c asks it during online play (get_first_room_owner).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 func_00821590(s32 i) {
    s32 v;

    if (i >= 0x80) {
        return -1;
    }
    v = gRoomPlayers[i][0];
    if (v == 0xFF) {
        return -1;
    }
    return v;
}

/* Counts the players in the match: of the four places in the list of players' characters (gPeerCharacters), those in
   use (0xFF marks an empty place). Runs while the game waits for the other players as an online game starts
   (GamePhase_WaitForOnlinePlayers).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 count_nonempty_peer_roster_slots(void) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gPeerCharacters[i][0] != 0xFF) {
            n++;
        }
    }
    return n;
}

/* Writes the match's players into gBootInfo, the record the game is started from: the first n players' character,
   costume and model; the other places are cleared, and the player count is set to n. Runs once every player has joined,
   as an online game starts (GamePhase_WaitForOnlinePlayers).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void save_players_to_boot_info(s32 n) {
    BootInfo *s = &gBootInfo;
    s32 i;

    /* The players in the match. */
    for (i = 0; i < n; i++) {
        s->playerCharacter[i] = gPeerCharacters[i][0];
        s->playerCostume[i] = gPeerCharacters[i][1];
        s->playerModel[i] = gPeerCharacters[i][2];
    }
    /* The empty places. */
    for (; i < 4; i++) {
        s->playerCharacter[i] = 0;
        s->playerCostume[i] = 0;
        s->playerModel[i] = 0;
    }
    s->playerCount = n;
}

/* reset_aq_session_state: aq stands for online packet queue.
   reset_aq_session_state (aq: the message queue between consoles). Clears the online game's session notes before a
   match: its state (gAqState, 0x60 bytes), 8 more bytes of notes (D_0023C278, use not known yet), the room table and
   its two copies (D_00825610, D_00825410; 0xFF: nobody) and each player's list of messages still waiting to be sent
   (D_00825CC0: its start and next places set to that player's store, D_00825A10; nothing in it; -1: no message read
   yet). Runs as the online game's session is set up and when it starts again (func_00821B50, func_00821D60).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void reset_aq_session_state(void) {
    s32 i;

    memset(gAqState, 0, 0x60);
    memset(D_0023C278, 0, 8);
    /* The room table and its copies: every place empty (0xFF). */
    memset(gRoomPlayers, 0xFF, 0x200);
    memset(D_00825610, 0xFF, 0x200);
    memset(D_00825410, 0xFF, 0x200);
    /* Each player's message list: empty, with no message read yet (-1). */
    for (i = 0; i < 4; i++) {
        D_00825CC0[i].unk4 = D_00825CC0[i].unk8 = D_00825A10[i];
        D_00825CC0[i].unk2 = 0;
        D_00825CC0[i].unk0 = -1;
    }
}

/* Asks the online library to join the online session and counts the try. Runs as an online game starts, while the game
   waits for the other players (GamePhase_WaitForOnlinePlayers calls it by its address, func_822300).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void start_online_session(void) {
    CngNetAQSessionInit_online(gAqHandle);
    gAqState[0]++;
}

/* Checks each frame whether the session is up yet, while the game waits for the other players as an online game starts
   (GamePhase_WaitForOnlinePlayers calls it by its address, func_822330). Once it is, it notes this console's player
   number (its connection number), whether it hosts, and when it came up (the v-blank count: the TV's 60 pictures a
   second). It also tells the rest of the game: the "session ready" mark, our player number, and D_0048C029, a mark the
   session code tests. Returns 1 when up, else 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 poll_session_up(void) {
    s32 r = 0;
    AQSession *s = (AQSession *)gAqState;

    D_00825CF4[0] = CngNetAQSessionCheck(gAqHandle);
    /* Up: note who this console is and tell the rest of the game the session is ready. */
    if (D_00825CF4[0] != 0) {
        s->n++;
        s->id = CngNetAQConnectIdGet(gAqHandle);
        s->host = CngNetAQIsHost(gAqHandle);
        s->unk48 = read_vblank_counter();
        r = 1;
        gOptionsSessionReady[1] = r;
        gGamePlayerNo[0] = s->id;
        D_0048C029[0] = r;
    }
    return r;
}

/* Copies the room table (which players are in which of the 128 rooms) into its two copies: D_00825410, which joins and
   leaves change, and D_00825610, which holds what was last sent (send_room_table_changes sends only what differs). Runs
   when the host's room table comes in or a player joins (receive_session_packets).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void copy_room_table_to_snapshots(void) {
    memcpy(D_00825610, gRoomPlayers, 0x200);
    memcpy(D_00825410, gRoomPlayers, 0x200);
}

/* Gets the next message from another console that is due by now (from its second list when mode has its top mark,
   0x80); 0 when none is due. now is the time it counts as "now"; the only caller passes -1, the largest time, so every
   waiting message is due. It runs nothing itself. Runs each frame of an online game as the received messages are
   carried out (process_received_messages).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
u8 *get_next_received_command(void *sender, int mode, int now) {
    return CngNetAQcommandExec(sender, mode, now);
}

/* Sends this frame's packet to the other consoles: when the session runs (D_00825CF4) and this frame queued anything
   (the session's message count, gAqState's 0x28, or our player's waiting bundle count), it first adds the bundled
   messages, notes the total in gAqState's 0x40, then sends. Runs at the end of each frame of an online game
   (options.c's route_session_op_810840_or_812920), and while a file loads (func_00822180).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_00822760(void) {
    AQPlTime *t = &D_00825CC0[gGamePlayerNo[0]];
    AQState *s = (AQState *)gAqState;

    if (D_00825CF4[0] != 0) {
        if (s->unk28 != 0 || t->unk2 != 0) {
            flush_peer_message_accumulators();
            s->unk40 = s->unk28 + t->unk2;
            CngNetAQPacketSend(gAqHandle, 1);
        }
    }
}

/* Notes which of the four players have joined, one mark each in the session notes (gAqState's bytes 0x38 to 0x3B: 1
   joined, 0 not), and returns how many have. Runs while the game waits for the other players as an online game starts
   (GamePhase_WaitForOnlinePlayers).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 refresh_joined_player_flags(void) {
    s32 n = (u8)CngNetAQJoinNumGet(gAqHandle);
    s32 i;

    for (i = 0; i < n; i++) {
        gAqState[0x38 + i] = 1;
    }
    for (; i < 4; i++) {
        gAqState[0x38 + i] = 0;
    }
    return n;
}

/* Leaves the session through the library's plain exit, which leaves the online library switched on, and clears the
   "session ready" marks; leave_online_session uses the online exit, which also switches the library off. Runs when
   options.c ends a session (route_session_op_810AC0_or_812B80).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_008229C0(void) {
    CngNetAQSessionExit(gAqHandle);
    gOptionsSessionReady[0] = 0;
    gOptionsSessionReady[1] = 0;
}

/* Leaves the online session, switches the online library off and clears the "session ready" marks. Runs when the player
   leaves online play or the link breaks (receive_session_packets, BootTask_Connect, init_net_frontend_reentry).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void leave_online_session(void) {
    CngNetAQSessionExit_online(gAqHandle);
    gOptionsSessionReady[0] = 0;
    gOptionsSessionReady[1] = 0;
}

/* Starts the PlayStation 2's network programs (the modules for the network hardware) and reads the list of network
   devices. Runs before going online, from the lobby's start (init_front_end_task, Lobby_WaitThenStartOnline) and the
   online session's set-up. It passes 1 and 11 to CngNetPS2ModuleBootInitialize, which takes no inputs and ignores them.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void configure_network_backend(void) {
    CngNetPS2ModuleBootInitialize(1, 11);
}

/* Stores the time t in gSessionTime, kept between 0 and 1,079,998,200 (0x405F76F8: just under 10,000 hours in 30ths of
   a second, the same top the game uses for best clear times). Runs after an online game, as the results go into the
   system save (Results_AddToSystemSave); the callers seen pass 0. get_stored_times reads it back.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void set_session_time_clamped(s32 t) {
    s32 v;

    /* Code note: the time is stored, read back and stored again, as in the original. */
    gSessionTime = t;
    v = gSessionTime;
    v = v < 0 ? 0 : v > 0x405F76F8 ? 0x405F76F8 : v;
    gSessionTime = v;
}

/* Copies the 2,048 bytes (0x800) at D_008B4C40 to dst. The joined room screen copies them into its page
   (Room_FillOwnRecord); what they hold is not known yet.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_00822DC0(void *dst) {
    memcpy(dst, D_008B4C40, 0x800);
}

/* Stores t in gClampedTime, at most 999,999,999. Despite the name, the value is a score, not a time: after an online
   game Results_AddToSystemSave passes the scenario's score (Score_CalcScenario). get_stored_times reads it back.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void clamp_time_value(u32 t) {
    if (t > 999999999) {
        t = 999999999;
    }
    gClampedTime = t;
}

/* Gives the two stored values: gSessionTime (a time, see set_session_time_clamped) in *a, gClampedTime (the score) in
   *b. Runs when the lobby records an online game's result (record_battle_result, BattleResult_RecordF2).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void get_stored_times(s32 *a, u32 *b) {
    *a = gSessionTime;
    *b = gClampedTime;
}

/* Counts the lines of text the result records need. A result record is one 16-byte note of something that happened in
   the match (an item used, a player helped); the results screen lists them. Over up to 128 records: a record of kind 1
   takes one line, one of kind 2 the number of lines the table at the top of this file (D_00824640) gives for its event,
   0 to 3; any other kind ends the list. File 1's lobby calls it by its address (func_00822DD0) to lay out the results
   page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 count_result_record_lines(u8 *e) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 128; i++, e += 0x10) {
        switch (e[6]) {
        case 1:
            n++;
            break;
        case 2:
#ifdef VERSION_F2_PAL
            n += get_language_byte(*(u16 *)(e + 4));
#else
            n += D_00824640[*(u16 *)(e + 4)];
#endif
            break;
        default:
            i = 0x80;           /* any other kind ends the list */
            break;
        }
    }
    return n;
}

/* format_aq_record_text: aq stands for online packet queue.
   format_aq_record_text (aq: the message queue between consoles). Writes a result record as one line of text: the hours
   (at most 99) and minutes it happened at, and the name of the event, from the scenario's event list
   (decode_event_list_text). The time counts at 30 a second: 108,000 is an hour, 1,800 a minute. D_00824BC8 is the
   line's pattern; D_002F88B6 the scenario being played. Runs when the results screen asks for a record's line
   (get_result_text_line).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void format_aq_record_text(AQRESULT *r, char *out) {
    u16 h;
    u32 t = r->time;

    h = t / 108000;
    t -= h * 108000;
    if (h > 99) {
        h = 99;
    }
    sprintf(out, D_00824BC8, h, (u16)(t / 1800), decode_event_list_text(D_002F88B6[0], r->id));
}

#ifndef VERSION_F2   /* File 2 has its own (stubs_f2.c) */
/* Writes the three lines of text the results screen shows for result record r (one thing that happened in the
   match): when it happened (hours, at most 99, and minutes; the time counts at 30 a second, so 108,000 is an hour and
   1,800 a minute), what happened, by the record's kind (r->id), and where (the place's name from the map's labels).
   A player is named by their character's name; a player marked "coded" (MatchPlayer_IsCoded) is shown as "another
   NPC" (他ＮＰＣ) instead. Runs when the online results screen asks for a record's lines (get_result_text_line).
   The texts are Japanese; in English, by kind: 1 and 2 used an item; 3 cured poison with an item; 4 stopped bleeding
   with an item; 5 lent a shoulder to a player; 6 was lent a shoulder by a player; 7 saved a player an enemy was
   attacking; 8 was saved by a player while an enemy attacked; 9 saved a dying player; 10 gave an item to a player;
   11 got an item from a player; 14 was saved by a player while dying; 15 hid under a bed; 16 hid in a locker; 17 was
   dragged out of a locker by an enemy; 18 unlocked a door with a lock pick; 19 made a recovery drug with an item; 20
   made an antidote from a green herb; 21 made a haemostatic from a red herb; 22 to 24 made a large recovery drug, an
   antiviral drug or a large antiviral drug from mixed herbs; 25 made a Molotov cocktail (newspaper, bottle and
   lighter); 26 made a spear (wooden pole and kitchen knife); 27 made a flame spray (insect spray and lighter); 28 made
   a hammer (iron pipe and lump of concrete); 29 and 30 repaired a handgun or a shotgun with junk parts; 31 gave first
   aid to a player; 32 picked up an item; 33 to 36 the virus reached 50, 70, 90 and 100 percent (36 adds "turned into a
   zombie"); 37 was attacked by a player; 38 died. Kinds 12, 13 and those above 38 leave the lines alone.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Result_FormatRecordLines(AQRESULT *r, char *line1, char *line2, char *line3) {
    char label[64];
    u16 h;
    u16 min;
    u32 t = r->time;

    h = t / 108000;
    t -= h * 108000;
    if (h > 99) {
        h = 99;
    }
    /* The time: hours, then the minutes left over. */
    min = t / 1800;
    /* Each kind has its own text (the D_ names below are the Japanese texts, listed in English in the opening);
       D_00824BF8 is the line with the place's name. Kinds 1 to 4 name an item (func_599D00 is File 1's
       lookup_item_label). */
    switch (r->id) {
    case 1:
        sprintf(line1, D_00824BE0, h, min, func_599D00(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 2:
        sprintf(line1, D_00824BE0, h, min, func_599D00(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 3:
        sprintf(line1, D_00824C10, h, min, func_599D00(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 4:
        sprintf(line1, D_00824C30, h, min, func_599D00(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 5:
        if (MatchPlayer_IsCoded((u8)r->who) != 0) {
            sprintf(line1, D_00824C50, h, min);
        } else {
            sprintf(line1, D_00824C70, h, min, get_default_character_name_unchecked(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 6:
        if (MatchPlayer_IsCoded((u8)r->who) != 0) {
            sprintf(line1, D_00824C90, h, min);
        } else {
            sprintf(line1, D_00824CB0, h, min, get_default_character_name_unchecked(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 7:
        if (MatchPlayer_IsCoded((u8)r->who) != 0) {
            sprintf(line1, D_00824CD0, h, min);
        } else {
            sprintf(line1, D_00824D00, h, min, get_default_character_name_unchecked(r->who));
        }
        sprintf(line2, D_00824D20);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 8:
        sprintf(line1, D_00824D30, h, min);
        if (MatchPlayer_IsCoded((u8)r->who) != 0) {
            sprintf(line2, D_00824D50);
        } else {
            sprintf(line2, D_00824D70, get_default_character_name_unchecked(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 9:
        if (MatchPlayer_IsCoded((u8)r->who) != 0) {
            sprintf(line1, D_00824D90, h, min);
        } else {
            sprintf(line1, D_00824DB0, h, min, get_default_character_name_unchecked(r->who));
        }
        sprintf(line2, D_00824D20);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 10:
        sprintf(line1, D_00824DC8, h, min, func_599D00(r->who));
        if (MatchPlayer_IsCoded(r->other) != 0) {
            sprintf(line2, D_00824DE0);
        } else {
            sprintf(line2, D_00824E00, get_default_character_name_unchecked(r->other));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 11:
        sprintf(line1, D_00824DC8, h, min, func_599D00(r->who));
        if (MatchPlayer_IsCoded(r->other) != 0) {
            sprintf(line2, D_00824E20);
        } else {
            sprintf(line2, D_00824E40, get_default_character_name_unchecked(r->other));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 14:
        sprintf(line1, D_00824E60, h, min);
        if (MatchPlayer_IsCoded((u8)r->who) != 0) {
            sprintf(line2, D_00824D50);
        } else {
            sprintf(line2, D_00824D70, get_default_character_name_unchecked(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 15:
        sprintf(line1, D_00824E80, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 16:
        sprintf(line1, D_00824EA0, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 17:
        sprintf(line1, D_00824EC0, h, min);
        sprintf(line2, D_00824EF0);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 18:
        sprintf(line1, D_00824F10, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 19:
        sprintf(line1, D_00824F40, h, min, func_599D00(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 20:
        sprintf(line1, D_00824F60, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 21:
        sprintf(line1, D_00824F90, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 22:
        sprintf(line1, D_00824FC0, h, min);
        sprintf(line2, D_00824FE0);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 23:
        sprintf(line1, D_00824FC0, h, min);
        sprintf(line2, D_00825000);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 24:
        sprintf(line1, D_00824FC0, h, min);
        sprintf(line2, D_00825020);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 25:
        sprintf(line1, D_00825050, h, min);
        sprintf(line2, D_00825080);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 26:
        sprintf(line1, D_008250A0, h, min);
        sprintf(line2, D_008250C0);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 27:
        sprintf(line1, D_008250E0, h, min);
        sprintf(line2, D_00825110);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 28:
        sprintf(line1, D_00825130, h, min);
        sprintf(line2, D_00825160);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 29:
        sprintf(line1, D_00825180, h, min);
        sprintf(line2, D_008251A0);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 30:
        sprintf(line1, D_00825180, h, min);
        sprintf(line2, D_008251C0);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 31:
        if (MatchPlayer_IsCoded((u8)r->who) != 0) {
            sprintf(line1, D_008251E0, h, min);
        } else {
            sprintf(line1, D_00825210, h, min, get_default_character_name_unchecked(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 32:
        sprintf(line1, D_00824DC8, h, min, func_599D00(r->who));
        sprintf(line2, D_00825230);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 33:
        sprintf(line1, D_00825240, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 34:
        sprintf(line1, D_00825260, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 35:
        sprintf(line1, D_00825280, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 36:
        sprintf(line1, D_008252A0, h, min);
        sprintf(line2, D_008252C0);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 37:
        if (MatchPlayer_IsCoded((u8)r->who) != 0) {
            sprintf(line1, D_008252E0, h, min);
        } else {
            sprintf(line1, D_00825300, h, min, get_default_character_name_unchecked(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 38:
        sprintf(line1, D_00825320, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
    }
}
#endif

/* Copies the map label id (a place name) into dst with its line breaks turned into spaces, so it fits on one line; dst
   is empty when there is no such label. Runs as the online results screen writes each record's lines
   (Result_FormatRecordLines, and File 2's Result_FormatRecordLinesFromTexts).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void copy_record_label_one_line(char *dst, s32 id) {
    char *s = Map_FindLabel((u16)id);
    s32 i;

    if (s == NULL) {
        dst[0] = 0;
        return;
    }
    strcpy(dst, s);
    for (i = 0; dst[i] != 0; i++) {
        if (dst[i] == '\n') {
            dst[i] = ' ';
        }
    }
}

/* Answers 1 when the match player with this id (the number that stands for the player in the match's records) is marked
   "coded" (in use, with its coded mark set; the results screen then shows "another NPC" instead of a name), else 0.
   Runs as the online results screen writes the records' lines (Result_FormatRecordLines).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 MatchPlayer_IsCoded(u8 id) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == lbShop[i].id && lbShop[i].used != 0 && lbShop[i].coded != 0) {
            return 1;
        }
    }
    return 0;
}

#pragma push
/* match: built one optimisation level higher (4), as the original was. */
#pragma optimization_level 4
/* Fills match player slot id (0 to 3) as an online match is set up from the lobby's list of players (File 1's lobby
   calls it by its address, func_823FF0, in lobby_values_for_other_parts.c): in use, state 1, its code, the user id (8
   bytes) and handle (20 bytes copied in; MatchPlayer_Get gives back only 16, the handle's text). The slot's id is the
   code; for a player marked coded it is the value the table gNpcIdRecords pairs with code - 1 (the table ends at 999).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void MatchPlayer_Set(int id, int code, int coded, void *name, void *second) {
    s32 n = (s8)id;
    u16 i;
    AQSHOPSLOT *e;

    if (n < 4) {
        /* A computer player: look its id up in the table (it ends at 999). */
        if (coded != 0) {
            for (i = 0; gNpcIdRecords[i].id != 999; i++) {
#ifdef VERSION_F2
                /* File 2 compares the two as signed bytes */
                if ((s8)code - 1 == (s8)gNpcIdRecords[i].id) {
#else
                if ((u8)code - 1 == gNpcIdRecords[i].id) {
#endif
                    lbShop[n].id = gNpcIdRecords[i].val;
                    break;
                }
            }
        } else {
            lbShop[n].id = code;
        }
        /* Fill in the rest of the slot. */
        e = &lbShop[n];
        e->used = 1;
        lbShop[n].state = 1;
        lbShop[n].coded = coded;
        lbShop[n].code = code;
        memcpy(e->name, name, MATCH_NAME_LEN);
        memcpy(e->handle, second, 0x14);
    }
}
#pragma pop

/* Copies match player slot id's code, coded mark, user id and handle out, and returns its flag (1 when the player was
   marked for the address book on the online results screen, MatchPlayer_SetFlag). Runs when the lobby records an online
   game's result and when it fills the friend list (record_battle_result, BattleResult_RecordF2,
   FriendList_ScanPlayers).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 MatchPlayer_Get(s8 id, s8 *a, s8 *b, void *name, void *second) {
    *a = lbShop[id].code;
    *b = lbShop[id].coded;
    memcpy(name, lbShop[id].name, MATCH_NAME_LEN);
    memcpy(second, lbShop[id].handle, 0x10);
    return lbShop[id].flag;
}

/* Copies the user id and handle of the match player with this id out. Returns 1, or 0 when no slot in use has that id.
   Runs as the online results screen sets up its page of players (ResultScreen_RunOnline).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 MatchPlayer_GetNames(s8 id, void *a, void *b) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == lbShop[i].id && lbShop[i].used != 0) {
            memcpy(a, lbShop[i].name, MATCH_NAME_LEN);
            memcpy(b, lbShop[i].handle, 0x10);
            return 1;
        }
    }
    return 0;
}

/* Sets the state of the match player in use with this id. After an online game Results_AddToSystemSave stores here
   whether each player can still be shown (can_show_player); record_battle_result reads it back.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MatchPlayer_SetState(s32 kind, s32 id) {
    s32 i;
    s8 k = kind;
    s32 want = (u8)id;

    for (i = 0; i < 4; i++) {
        if (want == lbShop[i].id && lbShop[i].used != 0) {
            lbShop[i].state = (s8)k;     /* Code note: the cast is needed to rebuild the original's code */
        }
    }
}

/* Answers the state of the match player in use with this id (see MatchPlayer_SetState), or 0 when there is none. The
   lobby reads it when it records an online game's result (record_battle_result).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 MatchPlayer_GetState(s8 id) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == lbShop[i].id && lbShop[i].used != 0) {
            return lbShop[i].state;
        }
    }
    return 0;
}

/* Stores v in gNetAuxFlag (only get_network_auxiliary_flag_byte reads it; what it is for is not proven). After an
   online game Results_AddToSystemSave stores 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void set_network_auxiliary_flag_byte(u8 v) {
    gNetAuxFlag = v;
}

/* Answers the byte set_network_auxiliary_flag_byte stored. The lobby reads it when it records an online game's result
   (record_battle_result).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
u8 get_network_auxiliary_flag_byte(void) {
    return gNetAuxFlag;
}

/* Clears the system save's 12-byte record for character i (12 bytes each, from byte 0x4154 of gSystemSave); what the
   record holds is not known yet, so the name, a guess, may not fit. Runs when the player picks a character on File 1's
   online character select (CharSelect_RunChoice).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void clear_saved_session_record(u8 i) {
    memset(gSystemSave + i * 12 + 0x4154, 0, 12);
}

/* Counts the free rows of the address book: the settings file's table of 50 players (CNFile), each a user id and a
   handle. The online results screen counts them as it starts (ResultScreen_RunOnline), to know how many of the players
   you met it can still add.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int count_free_name_rows(void) {
    int n = 0;
    int i;
    AQSLOT *p = CNFile;

    for (i = 0; i < 50; i++, p++) {
        if (p->used == 0) {
            n++;
        }
    }
    return n;
}

/* Looks a player up in the address book (the table of 50 players) by their user id (8 bytes). Answers 1 when their
   handle (the name they go by online, 16 bytes) matches too, 2 when it differs, 0 when the user id is not there. The
   online results screen asks it for each other player (ResultScreen_RunOnline).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 lookup_session_name(const char *name, const char *second) {
    s32 i;
    AQSLOT *p = CNFile;

    for (i = 0; i < 50; i++, p++) {
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)    /* the 16-byte name alone is looked up */
        if (strncmp((char *)&p->used, second, 0x10) == 0) {
            return 1;
        }
#else
        if (p->used != 0 && strncmp((char *)p, name, 8) == 0) {
            return strncmp((char *)p + 8, second, 0x10) != 0 ? 2 : 1;
        }
#endif
    }
    return 0;
}

/* Sets the flag of the match player with this id: the player was marked for the address book on the online results
   screen (ResultScreen_RunOnline). MatchPlayer_Get reads it back.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void MatchPlayer_SetFlag(s32 id) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == lbShop[i].id) {
            lbShop[i].flag = 1;
            return;
        }
    }
}

/* Stores v in D_008B910C (game_start.c sets it to 1, lobby_server_connect.c to 3; what it stands for is not proven).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_008244F0(s32 v) {
    D_008B910C[0] = v;
}
