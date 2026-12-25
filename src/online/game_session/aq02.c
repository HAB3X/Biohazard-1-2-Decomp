/* FILE 1 JP/US + FILE 2 ONLY | online > game session > aq02.c */
/* NETAQ.BIN: setting up the AQ session's queues of received commands.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/aq/aq02.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "aq02_decls.h"

/* One sender's received commands (main's AQUNIT, packet_queue_commands.c): two command lists with the same layout. */

s32 aq_max_size[11] = {
    0, 0xC0, 0xC0, 0xC0, 0xC0, 0x40, 0x20, 0x40, 0x60, 0xC0, 0,
};

#ifdef VERSION_F2
/* Games: File 2 only.
   Versions: Japanese. */
s32 recv_buf_adrs[11] = {
    0, 0x8511D0, 0x83B8D0, 0x825FD0, 0x8106D0, 0x8093D0, 0x805A50, 0x7FE750, 0x7F3AD0, 0x7DE1D0, 0,
};
#else
/* Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 recv_buf_adrs[11] = {
    0, 0x89EF50, 0x889650, 0x873D50, 0x85E450, 0x857150, 0x8537D0, 0x84C4D0, 0x841850, 0x82BF50, 0,
};
#endif

s32 recv_buf_one[11] = {
    0, 0xAC80, 0xAC80, 0xAC80, 0xAC80, 0x3980, 0x1CC0, 0x3980, 0x5640, 0xAC80, 0,
};

/* init_AQWork: empties the lists of commands received from one other player, before an online game starts (AQ: online
   packet queue).

   Each player has two lists of commands that have arrived and wait to be acted on. This sets both lists for player n
   to empty and tells each how many commands it may hold (aq_max_size) and where its memory is (recv_buf_adrs for the
   first; the second follows it, recv_buf_one bytes on). In: n, the player, counted from 1; 0 does nothing. The
   fields named by their place (x00, x11 and so on: x and the byte they sit at) are not understood yet; x11 and x21
   are set to 230 (0xE6).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0022CD60
void init_AQWork(int n) {
    AQU *p;

    if (n != 0) {
        p = &aqwork[n - 1];
        p->x00 = 0;
        p->pl = n;
        p->x06 = 0;
        p->x08 = 0;
        p->x0C = 0;
        p->x10 = 0;
        p->x11 = 0xE6;
        p->x12 = aq_max_size[n];
        p->x14 = recv_buf_adrs[n];
        p->x18 = 0;
        p->x1C = 0;
        p->x20 = 0;
        p->x21 = 0xE6;
        p->x22 = aq_max_size[n];
        p->x24 = p->x14 + recv_buf_one[n];
    }
}
