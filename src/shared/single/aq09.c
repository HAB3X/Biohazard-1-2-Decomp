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
