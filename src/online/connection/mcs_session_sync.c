/* BOTH GAMES | online > connection > mcs_session_sync.c */
/* The online game session (MCS, the code that keeps the players' consoles in step during a game): checking and sending
   sync flags (marks a console sends when it reaches a point all consoles must reach together, such as joining or the
   start), pings (a message that measures how long the link takes) and game data. Each message the session sends starts
   with its length or command number, then a tag byte: the kind in its top half and the sender's player number in its
   bottom half. Messages go out through tcp_send_buff.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/main/net/mcsls_t02.c.

   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/mcsls.h"
#include "mcs_session_sync_decls.h"

int CCnNetMsg_CnWrite();

#ifdef VERSION_F2

/* Answers 1 when every player still in the session has reached start-up point `flag`, else 0. Each console tells the
   others as it reaches a numbered point (mcsls_send_command_syncfrag); each point is one on/off mark in that player's
   notes. Point 4 is counted instead: each player keeps how many times it has sent point 4 (sync_lv). For point 4 the
   answer is 1 when the players still in, heard from, and with a count of at least sync_need number exactly the player
   count less sync_need (where sync_need is set is not known yet). Runs while the session waits for the players to join
   and to start (mcsls_r0_wait_attend, mcsls_r0_wait_start).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   How the games differ: File 2 also passes the counts to the debug log (compiled out of the game); File 1 does not.

   Code note: the two counts are copied first, sync_need before the player count, and read again after the print, as
   in the original.

   Games: File 2 only.
   Versions: Japanese. */
// src: MH1 0x00232680
int mcsls_check_syncflag(int flag) {
    int i;
    int ret = 1;
    int cnt;
    int num;
    int need;

    /* Point 4: count the players in, heard from and with enough point-4 messages. */
    if ((flag & 0xFF) == 4) {
        cnt = 0;
        need = mcsls_w.sync_need;
        num = mcsls_w.num;
        for (i = 0; i < num; i++) {
            if (mcsls_w.pl[i].alive != 0 && mcsls_w.pl[i].sync_lv >= need && mcsls_w.pl[i].nrecv != 0) {
                cnt++;
            }
        }
        InetDbgPrint(1, 7, 0, D_00243950, num, need, cnt, num - need);
        if (cnt != mcsls_w.num - mcsls_w.sync_need) {
            ret = 0;
        }
    } else {
        /* Any other point: every player still in must have its mark. */
        for (i = 0; i < mcsls_w.num; i++) {
            if (mcsls_w.pl[i].alive != 0 && (mcsls_w.pl[i].sync & (1 << (flag & 0xFF))) == 0) {
                ret = 0;
                break;
            }
        }
    }
    return ret;
}
#else
/* Answers 1 when every player still in the session has reached start-up point `flag`, else 0. Each console tells the
   others as it reaches a numbered point (mcsls_send_command_syncfrag); each point is one on/off mark in that player's
   notes. Point 4 is counted instead: each player keeps how many times it has sent point 4 (sync_lv). For point 4 the
   answer is 1 when the players still in, heard from, and with a count of at least sync_need number exactly the player
   count less sync_need (where sync_need is set is not known yet). Runs while the session waits for the players to join
   and to start (mcsls_r0_wait_attend, mcsls_r0_wait_start).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   How the games differ: File 2's form also passes the counts to the debug log (compiled out of the game).

   Games: File 1 only.
   Versions: Japanese. */
// src: MH1 0x00232680
int mcsls_check_syncflag(int flag) {
    int i;
    int cnt;
    int ret = 1;

    /* Point 4: count the players in, heard from and with enough point-4 messages. */
    if ((flag & 0xFF) == 4) {
        cnt = 0;
        for (i = 0; i < mcsls_w.num; i++) {
            if (mcsls_w.pl[i].alive != 0 && mcsls_w.pl[i].sync_lv >= mcsls_w.sync_need && mcsls_w.pl[i].nrecv != 0) {
                cnt++;
            }
        }
        if (cnt != mcsls_w.num - mcsls_w.sync_need) {
            ret = 0;
        }
    } else {
        for (i = 0; i < mcsls_w.num; i++) {
            if (mcsls_w.pl[i].alive != 0 && (mcsls_w.pl[i].sync & (1 << (flag & 0xFF))) == 0) {
                ret = 0;
                break;
            }
        }
    }
    return ret;
}
#endif

/* Tells the other players this console has reached sync point `flag` (a point every console must reach before the
   session goes on) and marks the flag as sent for our own player; flag 0 also marks flag 1. The message is three
   bytes: its length (3, which mcsls_recv reads first), a tag byte (0x90 with our player number in its low four
   bits) and the flag. Runs while the session waits for the players to join and to start.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00232780
void mcsls_send_command_syncfrag(int flag) {
    int k;

    CCnNetMsg_CnWriteU8(&tcp_send_buff, 3);
    CCnNetMsg_CnWriteU8(&tcp_send_buff, ((mcsls_w.me & 0xF) | 0x90) & 0xFF);
    CCnNetMsg_CnWriteU8(&tcp_send_buff, flag);
    k = flag & 0xFF;
    mcsls_w.pl[mcsls_w.me].sync |= (1 << k) & 0xFF;
    if (k == 0) {
        mcsls_w.pl[mcsls_w.me].sync |= 2;
    }
}

/* mcsls_send_command_ping: mcsls_ stands for keeping online players in step.
   Sends a ping (a short message the other side answers at once, so the game can time the round trip) with its number
   id and the session's clock (mcsls_w.time), and keeps id to match the answer. The message is 7 bytes: its length
   (7, which mcsls_recv reads first), a tag byte (0x20 with our player number in its low four bits), id, and the
   4-byte clock. Runs while the session measures the link (mcsls_r0_pingpong).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00232850
void mcsls_send_command_ping(int id) {
    CCnNetMsg_CnWriteU8(&tcp_send_buff, 7);
    CCnNetMsg_CnWriteU8(&tcp_send_buff, ((mcsls_w.me & 0xF) | 0x20) & 0xFF);
    CCnNetMsg_CnWriteU8(&tcp_send_buff, id);
    CCnNetMsg_CnWriteNetTime(&tcp_send_buff, mcsls_w.time);
    mcsls_w.pl[mcsls_w.me].ping_id = id;
}

/* Sends n bytes of game data to the other players, and also puts a copy in our own player's line of received
   messages, so this console reads its own data the same way as theirs. Each message is its length (n + 2), one byte
   holding the tag (the kind of message, in the top four bits) and our player number (the low four bits), then the
   data. A message of exactly 40 bytes gets one byte more and 0x30 added to its tag (what that
   marks is not known yet). Runs when the session sends its queued game data (mcsls_app_que_send).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00232900
void mcsls_send_command_app_data(u8 *data, int n, int tag) {
    int len = n;
    int t = tag;

    /* Our own copy first, in our player's received queue. */
    mcsls_w.pl[mcsls_w.me].sent++;
    CCnNetMsg_CnWriteU8(&mcs_recv_que[mcsls_w.me], (len + 2) & 0xFF);
    CCnNetMsg_CnWriteU8(&mcs_recv_que[mcsls_w.me], (u8)((u8)t | (mcsls_w.me & 0xF)));
    if (len != 0) {
        CCnNetMsg_CnWrite(&mcs_recv_que[mcsls_w.me], data, len);
    }
    /* Count the copy as waiting to be read, and count one more message sent (x30: nothing in the code reads it yet). */
    mcsls_w.pl[mcsls_w.me].stock++;
    mcsls_w.x30 = mcsls_w.x30 + 1;
    /* Then the message to send: a 40-byte one is made 41 with its tag marked. */
    if (len + 2 == 0x28) {
        len++;
        t = (t + 0x30) & 0xFF;
    }
    CCnNetMsg_CnWriteU8(&tcp_send_buff, (len + 2) & 0xFF);
    CCnNetMsg_CnWriteU8(&tcp_send_buff, (u8)((u8)t | (mcsls_w.me & 0xF)));
    if (len != 0) {
        CCnNetMsg_CnWrite(&tcp_send_buff, data, len);
    }
}
