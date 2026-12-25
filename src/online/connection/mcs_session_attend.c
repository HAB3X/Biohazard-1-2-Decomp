// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | online > connection > mcs_session_attend.c */
/* The online game session's (MCS: the code that keeps the players' consoles in step during a game) first steps: getting
   ready, waiting for every player to attend (join), then measuring the link to each player with pings (a message sent
   and answered, timed on the way back). The session runs the step its status picks, from a table (_jump_tbl), each time
   it is polled; the step counter is mcsls_w.step.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/main/net/mcsls_r01.c.

   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/mcsls.h"
#include "collection_f2.h"
#include "online_connection_decls.h"
#include "mcs_session_attend_decls.h"

/* Moves the session on to waiting for the players to attend (status 1, MCSLS_ST_WAIT_ATTEND).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   The session's state table runs it once, the first frame of a new online session (a session is the online game's
   group of players kept in step).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230C10
void mcsls_r0_init(void) {
    mcsls_set_status(MCSLS_ST_WAIT_ATTEND);
}

/* Waits for every player to attend: sends this console's attend mark (sync flag 0) on its first poll and then every
   30th (step 0 runs on into step 1), until every player still in has sent sync flag 1; then the session goes on to the
   pings (MCSLS_ST_PINGPONG).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   The session's state table runs it every frame while the players join. A poll is one look at the replies; every
   30th poll is once a second at 30 frames a second.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230C20
void mcsls_r0_wait_attend(void) {
    switch (mcsls_w.step) {
    case 0:
        mcsls_w.step++;
    case 1:
        if (mcsls_w.stepTimer % 30 == 0) {
            mcsls_send_command_syncfrag(0);
        }
        mcsls_w.stepTimer++;
        if (mcsls_check_syncflag(1) != 0) {
            mcsls_set_status(MCSLS_ST_PINGPONG);
        }
        break;
    }
}

/* Sends eight rounds of pings, one round at a time, each when every player still in has answered the last. Then it
   keeps each other player's best, worst and average round trip, and for this console the best and worst of those and
   the average of the averages, and moves on to waiting for the start (MCSLS_ST_WAIT_START).
   Name: worked out from what it does.
   The session's state table runs it every frame while the link is measured (a ping is a short message the other
   side answers at once; the round trip is how long the answer takes).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230CD0
void mcsls_r0_pingpong(void) {
    int i;
    int j;
    int ok;
    u32 mn;
    u32 mx;
    u32 sum;

    switch (mcsls_w.step) {
    case 0:
        /* Step 0: clear the ping records, then run on into step 1. */
        for (i = 0; i < mcsls_w.num; i++) {
            mcsls_w.pl[i].ping_id = 0;
            memset(mcsls_w.pl[i].ping, 0, 0x10);
        }
        mcsls_w.ping_cur = 0;
        mcsls_w.step++;
    case 1:
        /* Step 1: send ping round ping_cur, then run on into step 2. */
        mcsls_send_command_ping(mcsls_w.ping_cur);
        mcsls_w.step++;
    case 2:
        /* Step 2: wait until everyone still in has answered this round; after round 8, go on. */
        ok = 1;
        for (i = 0; i < mcsls_w.num; i++) {
            if (mcsls_w.pl[i].alive != 0 && mcsls_w.pl[i].ping_id != mcsls_w.ping_cur) {
                ok = 0;
                break;
            }
        }
        if (ok != 0) {
            mcsls_w.ping_cur++;
            if (mcsls_w.ping_cur >= 8) {
                mcsls_w.step++;
                return;
            }
            mcsls_w.step = 1;
            return;
        }
        return;
    case 3:
        /* Step 3: each other player's best, worst and average of the eight times. */
        for (i = 0; i < mcsls_w.num; i++) {
            if (i != mcsls_w.me && mcsls_w.pl[i].alive != 0) {
                mn = 0xFFFF;
                mx = 0;
                sum = 0;
                for (j = 0; j < 8; j++) {
                    u16 v = mcsls_w.pl[i].ping[j];

                    if (v < mn) {
                        mn = v;
                    }
                    mx = (mx < v) ? v : mx;
                    sum += v;
                }
                mcsls_w.pl[i].ping_min = mn;
                mcsls_w.pl[i].ping_max = mx;
                mcsls_w.pl[i].ping_ave = sum >> 3;
            }
        }
        /* This console's own: over all the others. */
        if (mcsls_w.alive > 1) {
            u32 mn2 = 0xFFFF;
            u32 mx2 = 0;
            u32 sum2 = 0;

            for (i = 0; i < mcsls_w.num; i++) {
                if (i != mcsls_w.me && mcsls_w.pl[i].alive != 0) {
                    mn2 = (mcsls_w.pl[i].ping_min < mn2) ? mcsls_w.pl[i].ping_min : mn2;
                    mx2 = (mx2 < mcsls_w.pl[i].ping_max) ? mcsls_w.pl[i].ping_max : mx2;
                    sum2 += mcsls_w.pl[i].ping_ave;
                }
            }
            mcsls_w.pl[mcsls_w.me].ping_min = mn2;
            mcsls_w.pl[mcsls_w.me].ping_max = mx2;
            mcsls_w.pl[mcsls_w.me].ping_ave = sum2 / (mcsls_w.alive - 1);
        }
        mcsls_set_status(MCSLS_ST_WAIT_START);
        break;
    }
}
