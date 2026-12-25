/* BOTH GAMES | offline mode > aq09.c */
/* SINGLE.BIN: another player's data out of a control message, as NETAQ.BIN's aq09.c. The one function wraps a message
   the host receives for another player as a kind 1 record (the message's first word, then up to OTHER_DATA_MAX bytes
   of its data) and hands it to the host sync for that player. single.c calls it for control channels 1 to 4 and 7.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/aq/aq09.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "control_message.h"
#include "netwk_lobby_screens.h"

#define OTHER_DATA_MAX 32   /* the most bytes of another player's data a message carries */


/* Single_ForwardControlMsg: passes on another player's data when this console is the host.

   In an online game one console (the host) relays what each player does to the others. This takes a message that
   arrived for a player, repacks it as a "kind 1" record (the message's first word, then up to 32 bytes of its
   data; the message's second byte says how many), and hands it to the host's syncing code for that player. The
   code sits in SINGLE.BIN, the program for the offline game, which also carries this part of the online code. In: m,
   the message; flag, 0 to hand it on, anything else to repack only. The game calls it for control channels 1 to 4 and 7
   (single.c).

   Games: Both games.
   Versions: Japanese. */
/* The message's data and player are read first, and the record is filled through rec, a second name for buf.
   match: the original reads those two first and reaches the record through a pointer; written straight through
   buf, the same code compiles to other instructions.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022D740
void Single_ForwardControlMsg(ControlMsg *m, int flag) {
    ForwardMsg buf;
    u8 *payload = m->payload;
    ForwardMsg *rec = &buf;
    int player = m->player;
    int n;
    s32 first = m->first;

    rec->kind = 1;
    rec->first = first;
    n = m->payload[1];
    if (n > OTHER_DATA_MAX) {
        n = OTHER_DATA_MAX;
    }
    memcpy(rec->data, payload, n);
    if (flag == 0) {
        sync_host_sub(rec, player - 1);
    }
}
