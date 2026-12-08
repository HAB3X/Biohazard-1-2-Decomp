// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* mcs session steps: starting and waiting for the other players to attend.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/mcsls_r01.c. */
#include "mh1/types.h"
#include "mh1/mcsls.h"

void mcsls_send_command_syncfrag(int flag);

int mcsls_check_syncflag(int flag);

void mcsls_set_status(int st);
void mcsls_send_command_ping(int id);
void *memset(void *, int, u32);

/* Moves the online session to status 1. */
// src: MH1 0x00230C10
void mcsls_r0_init(void) {
    mcsls_set_status(1);
}

/* Sends the attendance sync command every 30 frames until all players have joined. */
// src: MH1 0x00230C20
void mcsls_r0_wait_attend(void) {
    switch (mcsls_w.x07) {
    case 0:
        mcsls_w.x07++;
    case 1:
        if (mcsls_w.x0A % 30 == 0) {
            mcsls_send_command_syncfrag(0);
        }
        mcsls_w.x0A++;
        if (mcsls_check_syncflag(1) != 0) {
            mcsls_set_status(2);
        }
        break;
    }
}

/* Eight rounds of pings with every player, then each player's best, worst and average round trip (ours: over the
   others). */
// src: mh1-xbox mcsls_r0_pingpong
void mcsls_r0_pingpong(void) {
    int i;
    int j;
    int ok;
    u32 mn;
    u32 mx;
    u32 sum;

    switch (mcsls_w.x07) {
    case 0:
        for (i = 0; i < mcsls_w.num; i++) {
            mcsls_w.pl[i].ping_id = 0;
            memset(mcsls_w.pl[i].ping, 0, 0x10);
        }
        mcsls_w.ping_cur = 0;
        mcsls_w.x07++;
    case 1:
        mcsls_send_command_ping(mcsls_w.ping_cur);
        mcsls_w.x07++;
    case 2:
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
                mcsls_w.x07++;
                return;
            }
            mcsls_w.x07 = 1;
            return;
        }
        return;
    case 3:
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
        mcsls_set_status(3);
        break;
    }
}
