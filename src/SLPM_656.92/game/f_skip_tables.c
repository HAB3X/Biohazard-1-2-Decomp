#include "common.h"
#include "ver.h"
#include "thing.h"

/* Writes the two texture scroll positions of the item message window background. */
void write_item_message_background_uv_scroll_pair_candidate(Thing *t, s64 *out) {
    s32 u;
    s32 u2;
    s32 a;
    s32 b;

    u = FIELD(t, s32, 0x78);
    a = 0;
    b = 0x200;
    u2 = u + 0x200;
    if (*(s32 *)0x28FF74 == 0) {
        a >>= 1;
        b >>= 1;
    }
    out[0] = (s64)u | ((s64)a << 16);
    out[2] = (s64)u2 | ((s64)b << 16);
}
