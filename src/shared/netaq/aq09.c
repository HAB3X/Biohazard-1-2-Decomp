/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/aq/aq09.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/types.h"

typedef struct OTHBUF {
    s32 a;
    s32 b;
    u8 data[0x28];
} OTHBUF;

void *memcpy(void *, const void *, int);
void sync_host_sub(u8 *d, int idx);

/* Copies another player's data out of message d (at most 0x20 bytes) and, unless flag is set, passes it to the host
   sync for that player. */
// src: MH1 0x0022D740
void set_other_data(u8 *d, int flag) {
    OTHBUF buf;
    u8 *src = d + 8;
    OTHBUF *b = &buf;
    int pl = *(u16 *)(d + 4);
    int n;

    {
        s32 t = *(s32 *)d;
        b->a = 1;
        b->b = t;
    }
    n = d[9];
    if (n > 0x20) {
        n = 0x20;
    }
    memcpy(b->data, src, n);
    if (flag == 0) {
        sync_host_sub((u8 *)b, pl - 1);
    }
}

s32 return_disabled_resident_feature_query_zero_candidate(s32);
void format_and_draw_white_debug_text_at_grid_cursor(s32, s32, const char *, s32);
extern char D_00824748[];
void set_other_data(u8 *d, int flag);

/* Handles a control message by its channel: channels 1 to 4 and 7 set another player's data; the rest need nothing. */
void dispatch_received_control_channel(s32 id, u8 *d) {
    if (return_disabled_resident_feature_query_zero_candidate(0) != 0 && return_disabled_resident_feature_query_zero_candidate(0x68) != 0) {
        format_and_draw_white_debug_text_at_grid_cursor((id % 4) * 6 + 0xD, id / 4 + 7, D_00824748, id);
    }
    switch (id) {
    case 1:
    case 2:
    case 3:
    case 4:
        set_other_data(d, 0);
        break;
    case 7:
        set_other_data(d, 0);
        break;
    case 0:
    case 5:
    case 6:
    case 8:
        break;
    }
}
