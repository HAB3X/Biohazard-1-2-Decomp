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

void *memcpy(void *, const void *, int);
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

/* Tells the other consoles the result of an action this player took: message 0, 7 bytes, with the three values a + 1, b
   and c.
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
   console's character. After its 4-byte header the bundle holds the updates one after another, each padded to a whole
   word (4 bytes).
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

/* Answers 1 once this console is the session's host (receive_session_packets sets D_00825CF5 on the first frame the
   library says so). options.c's is_session_up asks it in online play.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s8 func_00820F20(void) {
    return D_00825CF5[0];
}

/* Does nothing.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_00820F30(void) {
}

/* Takes a room table update another console sent: each 5-byte entry names a room and the four players now in it.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void apply_room_table_update(u8 *msg) {
    u8 *p = msg + 6;
    s32 i;
    s32 n = (msg[1] - 6) / 5;

    /* Copy each entry's four players into that room's row. */
    for (i = 0; i < n; i++) {
        u8 *e = gRoomPlayers[p[0]];
        e[0] = p[1];
        e[1] = p[2];
        e[2] = p[3];
        e[3] = p[4];
        p += 5;
    }
}

/* Answers 1 when player i (0 to 3) is the first player listed in the room this console is in (gOptionsRoom), 0
   otherwise or when i or the room is out of range.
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

/* Answers 1 when player i (0 to 3) is one of the four players listed in the room this console is in, else 0.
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

/* Answers whether player i is in the session (D_00825D28[i]; aq_msg.c clears it when that console drops out).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
u8 func_00821570(int i) {
    return D_00825D28[i];
}

/* Answers the first player listed in room i, or -1 when the room is empty or i is out of range.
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

/* Counts the players in the match: the entries of gPeerCharacters (of 4) in use (not 0xFF).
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
   costume and model; the other places are cleared.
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
   Clears the AQ session before a match: its state, the room table and its two copies (0xFF: nobody) and each player's
   list of messages still to run.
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

/* Asks the library to join the online session and counts the attempt.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void start_online_session(void) {
    CngNetAQSessionInit_online(gAqHandle);
    gAqState[0]++;
}

/* Checks each frame whether the session is up yet. Once it is, it notes this console's player number (its connection
   id), whether it hosts, and the time it came up. Returns 1 when up, else 0.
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

/* Copies the room table into its two copies: D_00825410, which joins and leaves change, and D_00825610, which holds
   what was last sent (send_room_table_changes sends only what differs).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void copy_room_table_to_snapshots(void) {
    memcpy(D_00825610, gRoomPlayers, 0x200);
    memcpy(D_00825410, gRoomPlayers, 0x200);
}

/* Gets the next message from another console that is due by now (from its second list when bit 7 of mode is set); 0
   when none is due. It runs nothing itself.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
u8 *get_next_received_command(void *sender, int mode, int now) {
    return CngNetAQcommandExec(sender, mode, now);
}

/* Sends this frame's packet to the other consoles: when the session runs and this frame queued anything, it first adds
   the bundled messages, then sends.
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

/* Notes which of the four players have joined (the AQ state's bytes 0x38 to 0x3B: 1 joined, 0 not) and returns how many
   have.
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

/* Leaves the session through the library's plain exit (leave_online_session uses its online exit) and clears the
   "session ready" flags.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_008229C0(void) {
    CngNetAQSessionExit(gAqHandle);
    gOptionsSessionReady[0] = 0;
    gOptionsSessionReady[1] = 0;
}

/* Leaves the online session and clears the "session ready" flags.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void leave_online_session(void) {
    CngNetAQSessionExit_online(gAqHandle);
    gOptionsSessionReady[0] = 0;
    gOptionsSessionReady[1] = 0;
}

/* Starts the PlayStation 2's network module.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void configure_network_backend(void) {
    CngNetPS2ModuleBootInitialize(1, 11);
}

/* Stores the time t in gSessionTime, kept between 0 and 0x405F76F8 (which time it is has not been proven).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void set_session_time_clamped(s32 t) {
    s32 v;

    /* match: gSessionTime is a u32, so the s32 read back is not forwarded from t */
    gSessionTime = t;
    v = gSessionTime;
    v = v < 0 ? 0 : v > 0x405F76F8 ? 0x405F76F8 : v;
    gSessionTime = v;
}

/* Copies the 0x800 bytes at D_008B4C40 to dst (the joined room screen copies them into its page).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void func_00822DC0(void *dst) {
    memcpy(dst, D_008B4C40, 0x800);
}

/* Stores t in gClampedTime, at most 999,999,999 (which time it is has not been proven).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void clamp_time_value(u32 t) {
    if (t > 999999999) {
        t = 999999999;
    }
    gClampedTime = t;
}

/* Gives the two stored times: gSessionTime in *a, gClampedTime in *b.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void get_stored_times(s32 *a, u32 *b) {
    *a = gSessionTime;
    *b = gClampedTime;
}

/* Counts the lines of text the result records need, over up to 128 records of 16 bytes: a record of kind 1 takes one
   line, one of kind 2 the number D_00824640 gives for its id; any other kind ends the list.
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
            n += D_00824640[*(u16 *)(e + 4)];
            break;
        default:
            i = 0x80;           /* any other kind ends the list */
            break;
        }
    }
    return n;
}

/* format_aq_record_text: aq stands for online packet queue.
   Writes a record as one line of text: the hours (at most 99) and minutes it happened at, and the name of the event.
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
/* Writes the three lines of text the results screen shows for record r: when it happened (hours, at most 99, and
   minutes), and what happened, by the record's kind (r->id). Most kinds name an item (by its label) or a player (their
   character's name, or no name for a computer player, "coded") and the place (the map label). Kinds 12, 13 and those
   with no text (15 to 30 and others) leave the lines alone.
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
    /* Each kind has its own text; kinds 1 to 4 name an item (func_599D00 is File 1's lookup_item_label). */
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
   is empty when there is no such label.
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

/* Answers 1 when the match player whose id byte is id is a computer player ("coded": in use, with its coded byte set),
   else 0.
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
/* match: -O3 swaps the table base and temporary registers */
#pragma optimization_level 4
/* Fills match player slot id (0 to 3): in use, state 1, its code, the user id (8 bytes) and handle (0x14 bytes). Its id
   byte is the code; for a computer player (coded set) it is the byte gNpcIdRecords lists for code - 1.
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
        memcpy(e->name, name, 8);
        memcpy(e->handle, second, 0x14);
    }
}
#pragma pop

/* Copies match player slot id's code, coded byte, user id and handle out, and returns its flag.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 MatchPlayer_Get(s8 id, s8 *a, s8 *b, void *name, void *second) {
    *a = lbShop[id].code;
    *b = lbShop[id].coded;
    memcpy(name, lbShop[id].name, 8);
    memcpy(second, lbShop[id].handle, 0x10);
    return lbShop[id].flag;
}

/* Copies the user id and handle of the match player whose id byte is id out. Returns 1, or 0 when no slot in use has
   that id.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 MatchPlayer_GetNames(s8 id, void *a, void *b) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == lbShop[i].id && lbShop[i].used != 0) {
            memcpy(a, lbShop[i].name, 8);
            memcpy(b, lbShop[i].handle, 0x10);
            return 1;
        }
    }
    return 0;
}

/* Sets the state of the match player in use whose id byte is id.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void MatchPlayer_SetState(s32 kind, s32 id) {
    s32 i;
    s8 k = kind;
    s32 want = (u8)id;

    for (i = 0; i < 4; i++) {
        if (want == lbShop[i].id && lbShop[i].used != 0) {
            lbShop[i].state = (s8)k;     /* match: without the cast five instructions use other registers */
        }
    }
}

/* Answers the state of the match player in use whose id byte is id, or 0 when there is none.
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

/* Stores v in gNetAuxFlag (only get_network_auxiliary_flag_byte reads it; what it is for is not proven).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void set_network_auxiliary_flag_byte(u8 v) {
    gNetAuxFlag = v;
}

/* Answers the byte set_network_auxiliary_flag_byte stored.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
u8 get_network_auxiliary_flag_byte(void) {
    return gNetAuxFlag;
}

/* Clears slot list i of the top menu (12 bytes each at 0x4154 in the system save, gSystemSave).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void clear_saved_session_record(u8 i) {
    memset(gSystemSave + i * 12 + 0x4154, 0, 12);
}

/* Counts the free rows of the settings file's table of 50 names (CNFile).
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

/* Looks a player up in the table of 50 names by their user id (8 bytes). Answers 1 when their handle (16 bytes) matches
   too, 2 when it differs, 0 when the user id is not there.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 lookup_session_name(const char *name, const char *second) {
    s32 i;
    AQSLOT *p = CNFile;

    for (i = 0; i < 50; i++, p++) {
        if (p->used != 0 && strncmp((char *)p, name, 8) == 0) {
            return strncmp((char *)p + 8, second, 0x10) != 0 ? 2 : 1;
        }
    }
    return 0;
}

/* Sets the flag of the match player whose id byte is id.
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
