/* GAME.BIN: object pair rows, item window scroll, map view search */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad0[0x14];
    u8 cur;
    u8 pad15[0x37 - 0x15];
    u8 curId;
    u8 pad38[0x58 - 0x38];
    u8 ids[0x10];
} MapViews;

extern MapViews *D_0023BFB8;

/* Script command: clears every pair of a row that has the given model; returns 0. */
s32 script_op_remove_object_pairs_row(u32 *args) {
    s32 row = args[0];
    u16 id = *(u16 *)&args[1];
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == D_0048A010[row][i].model) {
            D_0048A010[row][i].model = 0xFFFF;
            D_0048A010[row][i].unk2 = 0xFFFF;
        }
    }
    return 0;
}

/* Writes the scrolling texture coordinates of the item message background. */
void write_item_message_background_uv_scroll(Thing *t, s64 *out) {
    s32 u;
    s32 u2;
    s32 a;
    s32 b;

    u = FIELD(t, s32, 0x78);
    a = 0;
    b = 0x200;
    u2 = u + 0x200;
    if (*(s32 *)0x281DB4 == 0) {
        a >>= 1;
        b >>= 1;
    }
    out[0] = (s64)u | ((s64)a << 16);
    out[2] = (s64)u2 | ((s64)b << 16);
}

/* Returns the index of the next map view that is set and differs from the current one, or -1. */
s32 find_next_map_view(void) {
    s32 idx;
    s32 i;
    u8 *curId;
    MapViews *m;

    m = D_0023BFB8;
    idx = m->cur;
    curId = &m->curId;
    for (i = 0; i < 0x10; i++) {
        idx++;
        if (idx >= 0x10) {
            idx -= 0x10;
        }
        if (m->ids[idx] != *curId && m->ids[idx] != 0xFF) {
            return idx;
        }
    }
    return -1;
}
