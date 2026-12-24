/* FILE 1 JP/US + FILE 2 ONLY | online > game session > aq_leaf.c */
/* NETAQ.BIN: small functions of the AQ session layer: the room player table (up to four players for each of 128
   rooms), the four match player slots, the stored times and the text of result records. */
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

/* Sends message 0 (7 bytes) from this console's player: three values.
   File 1 JP/US + File 2 only. */
void send_peer_action_result_message(int a, u8 b, u8 c) {
    u8 m[16];

    m[1] = 7;
    m[4] = a + 1;
    m[5] = b;
    m[6] = c;
    m[0] = 0;
    m[3] = 0;
    m[2] = gGamePlayerNo[0];
    enqueue_outgoing_net_message(7, m, 0, 4);
}

/* Hands each gameplay update bundled in msg (after its 4-byte header, each padded to a whole word) to
   Char_ReceiveUpdate.
   File 1 JP/US + File 2 only. */
void unpack_bundled_messages(s32 a, u8 *msg) {
    s32 n;
    u8 *p;

    p = msg + 4;
    n = msg[1] - 4;

    while (n > 0) {
        s32 len = p[1];

        Char_ReceiveUpdate(a, p, 0);
        len = (len + 3) / 4 * 4;
        n -= len;
        p += len;
    }
}

/* 1 when this console is the session's host: receive_session_packets sets D_00825CF5 when the library says so.
   File 1 JP/US + File 2 only. */
s8 func_00820F20(void) {
    return D_00825CF5[0];
}

/* Empty.
   File 1 JP/US + File 2 only. */
void func_00820F30(void) {
}

/* Applies the room table update a message carries: each 5-byte entry names a room and gives its four players.
   File 1 JP/US + File 2 only. */
void apply_room_table_update(u8 *msg) {
    u8 *p = msg + 6;
    s32 i;
    s32 n = (msg[1] - 6) / 5;

    for (i = 0; i < n; i++) {
        u8 *e = gRoomPlayers[p[0]];
        e[0] = p[1];
        e[1] = p[2];
        e[2] = p[3];
        e[3] = p[4];
        p += 5;
    }
}

/* Whether player i (0 to 3) is the first player listed for the current room (gOptionsRoom).
   File 1 JP/US + File 2 only. */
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

/* Whether player i (0 to 3) is one of the four players listed for the current room.
   File 1 JP/US + File 2 only. */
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
    p = gRoomPlayers[r];
    for (k = 0; k < 4; k++, p++) {
        if (*p == (u8)i) {
            return 1;
        }
    }
    return 0;
}

/* Byte i of D_00825D28.
   File 1 JP/US + File 2 only. */
u8 func_00821570(int i) {
    return D_00825D28[i];
}

/* The first player listed for room i, or -1 (none, or i out of range).
   File 1 JP/US + File 2 only. */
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

/* Counts the entries of gPeerCharacters (of 4) that are in use (not 0xFF).
   File 1 JP/US + File 2 only. */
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

/* Copies the first n of the three-byte entries gPeerCharacters into gBootInfo's players (character, costume, model),
   clears the other slots.
   File 1 JP/US + File 2 only. */
void save_players_to_boot_info(s32 n) {
    BootInfo *s = &gBootInfo;
    s32 i;

    for (i = 0; i < n; i++) {
        s->playerCharacter[i] = gPeerCharacters[i][0];
        s->playerCostume[i] = gPeerCharacters[i][1];
        s->playerModel[i] = gPeerCharacters[i][2];
    }
    for (; i < 4; i++) {
        s->playerCharacter[i] = 0;
        s->playerCostume[i] = 0;
        s->playerModel[i] = 0;
    }
    s->playerCount = n;
}

/* reset_aq_session_state: reset online packet queue session state.
   Clears the AQ session's state, the room player tables (0xFF for no player) and the pending message lists.
   File 1 JP/US + File 2 only. */
void reset_aq_session_state(void) {
    s32 i;

    memset(gAqState, 0, 0x60);
    memset(D_0023C278, 0, 8);
    memset(gRoomPlayers, 0xFF, 0x200);
    memset(D_00825610, 0xFF, 0x200);
    memset(D_00825410, 0xFF, 0x200);
    for (i = 0; i < 4; i++) {
        D_00825CC0[i].unk4 = D_00825CC0[i].unk8 = D_00825A10[i];
        D_00825CC0[i].unk2 = 0;
        D_00825CC0[i].unk0 = -1;
    }
}

/* Joins the online session and counts the attempt.
   File 1 JP/US + File 2 only. */
void start_online_session(void) {
    CngNetAQSessionInit_online(gAqHandle);
    gAqState[0]++;
}

/* Once the session is up, takes its connection id and whether this console hosts it; 1 when up.
   File 1 JP/US + File 2 only. */
s32 poll_session_up(void) {
    s32 r = 0;
    AQSession *s = (AQSession *)gAqState;

    D_00825CF4[0] = CngNetAQSessionCheck(gAqHandle);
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

/* Copies the room player table gRoomPlayers (128 rooms of four players) into its two copies: D_00825410, which joins
   and leaves change, and D_00825610, which holds what was last sent (send_room_table_changes sends the difference).
   File 1 JP/US + File 2 only. */
void copy_room_table_to_snapshots(void) {
    memcpy(D_00825610, gRoomPlayers, 0x200);
    memcpy(D_00825410, gRoomPlayers, 0x200);
}

/* Fetches the next received command due by now from a sender's lists (the second list when bit 7 of mode is set);
   0 when none is due. It runs nothing itself.
   File 1 JP/US + File 2 only. */
u8 *get_next_received_command(void *sender, int mode, int now) {
    return CngNetAQcommandExec(sender, mode, now);
}

/* When the session runs and this frame queued anything: sends the peers' buffers and then the frame's packet.
   File 1 JP/US + File 2 only. */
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

/* Marks the joined players (the AQ state's bytes 0x38 + i), clears the rest of the four; returns the number
   joined.
   File 1 JP/US + File 2 only. */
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

/* Leaves the offline session and clears the session flags.
   File 1 JP/US + File 2 only. */
void func_008229C0(void) {
    CngNetAQSessionExit(gAqHandle);
    gOptionsSessionReady[0] = 0;
    gOptionsSessionReady[1] = 0;
}

/* Leaves the online session and clears the session flags.
   File 1 JP/US + File 2 only. */
void leave_online_session(void) {
    CngNetAQSessionExit_online(gAqHandle);
    gOptionsSessionReady[0] = 0;
    gOptionsSessionReady[1] = 0;
}

/* Sets the network device module up.
   File 1 JP/US + File 2 only. */
void configure_network_backend(void) {
    CngNetPS2ModuleBootInitialize(1, 11);
}

/* Sets the time gSessionTime, clamped to 0 .. 0x405F76F8 (which time it is has not been proven).
   File 1 JP/US + File 2 only. */
void set_session_time_clamped(s32 t) {
    s32 v;

    /* match: gSessionTime is a u32, so the s32 read back is not forwarded from t */
    gSessionTime = t;
    v = gSessionTime;
    v = v < 0 ? 0 : v > 0x405F76F8 ? 0x405F76F8 : v;
    gSessionTime = v;
}

/* Copies the 0x800 bytes at D_008B4C40 to dst.
   File 1 JP/US + File 2 only. */
void func_00822DC0(void *dst) {
    memcpy(dst, D_008B4C40, 0x800);
}

/* Stores t in gClampedTime, at most 999,999,999 (it returns nothing; which value it is has not been proven).
   File 1 JP/US + File 2 only. */
void clamp_time_value(u32 t) {
    if (t > 999999999) {
        t = 999999999;
    }
    gClampedTime = t;
}

/* Returns the two stored times (gSessionTime, then gClampedTime).
   File 1 JP/US + File 2 only. */
void get_stored_times(s32 *a, u32 *b) {
    *a = gSessionTime;
    *b = gClampedTime;
}

/* Counts over up to 0x80 entries of 16 bytes: 1 for each of kind 1 and the table D_00824640's value for each of
   kind 2; any other kind ends the list.
   File 1 JP/US + File 2 only. */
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

/* format_aq_record_text: format online packet queue record text.
   Writes a record as text: hours (at most 99), minutes of the rest, and the name decode_event_list_text gives.
   File 1 JP/US + File 2 only. */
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
/* Writes the three lines of text of result record r: the time (hours, at most 99, and minutes) and what happened,
   by its id, with the names and map label it carries. Ids 12 and 13 and unknown ones write nothing.
   File 1 JP/US only. */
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
    min = t / 1800;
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

/* Copies the record label of id into dst with its line breaks turned into spaces; empty when there is none.
   File 1 JP/US + File 2 only. */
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

/* 1 if the match player slot (of 4) whose id byte is id is in use and coded.
   File 1 JP/US only. */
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
/* Fills match player slot id (0 to 3): marks it used, with state 1, its code, the user id and the handle (0x14 bytes).
   Its id byte is the code, or, with `coded` set, the byte gNpcIdRecords lists for code - 1.
   File 1 JP/US + File 2 only. */
void MatchPlayer_Set(int id, int code, int coded, void *name, void *second) {
    s32 n = (s8)id;
    u16 i;
    AQSHOPSLOT *e;

    if (n < 4) {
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

/* Copies match player slot id's code and coded bytes, its user id and handle out; returns its flag.
   File 1 JP/US + File 2 only. */
s32 MatchPlayer_Get(s8 id, s8 *a, s8 *b, void *name, void *second) {
    *a = lbShop[id].code;
    *b = lbShop[id].coded;
    memcpy(name, lbShop[id].name, 8);
    memcpy(second, lbShop[id].handle, 0x10);
    return lbShop[id].flag;
}

/* Finds the match player slot (of 4) in use by id and copies its user id and handle out; 0 when there is none.
   File 1 JP/US only. */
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

/* Writes the state of the in-use match player slot (of 4) whose id byte is id.
   File 1 JP/US only. */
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

/* The state of the in-use match player slot whose id byte is id, or 0 when there is none.
   File 1 JP/US only. */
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
   File 1 JP/US only. */
void set_network_auxiliary_flag_byte(u8 v) {
    gNetAuxFlag = v;
}

/* The byte set_network_auxiliary_flag_byte stored in gNetAuxFlag.
   File 1 JP/US only. */
u8 get_network_auxiliary_flag_byte(void) {
    return gNetAuxFlag;
}

/* Clears entry i of the 12-byte records at 0x4154 in gSystemSave.
   File 1 JP/US only. */
void clear_saved_session_record(u8 i) {
    memset(gSystemSave + i * 12 + 0x4154, 0, 12);
}

/* Counts the free rows of the table of 50 names.
   File 1 JP/US + File 2 only. */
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

/* Looks a name up in the table of 50: 1 if its entry's second string matches too, 2 if not, 0 if the name is
   absent.
   File 1 JP/US + File 2 only. */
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

/* Sets the flag of the match player slot (of 4) whose id byte is id.
   File 1 JP/US + File 2 only. */
void MatchPlayer_SetFlag(s32 id) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == lbShop[i].id) {
            lbShop[i].flag = 1;
            return;
        }
    }
}

/* Stores v in D_008B910C (game_start.c sets it to 1 and the results code to 3; what it stands for is not proven).
   File 1 JP/US + File 2 only. */
void func_008244F0(s32 v) {
    D_008B910C[0] = v;
}
