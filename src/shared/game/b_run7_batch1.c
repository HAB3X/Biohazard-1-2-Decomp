/* GAME.BIN (both games) */

#include "common.h"
#include "ver.h"
#include "thing.h"

/* Writes the drawing packet of an item message sprite from its geometry and returns the end of the packet. */
void *append_item_message_sprite_geometry(u8 *p, s32 *s, void **uv) {
    ((u64 *)p)[0] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[1] = 0x535310;
    ((u64 *)p)[2] = 0x156;
    ((u64 *)p)[3] = (u32)s[9];
    if (uv != NULL) {
        *uv = p + 0x20;
    }
    ((u64 *)p)[4] = (s64)(s[4] + 8) | ((s64)(s[5] + 8) << 16);
    ((u64 *)p)[5] = ((u64)(u32)s[8] << 32) | (s[0] | ((s64)s[1] << 16));
    ((u64 *)p)[6] = (s64)(s[6] + 8) | ((s64)(s[7] + 8) << 16);
    ((u64 *)p)[7] = ((u64)(u32)s[8] << 32) | (s[2] | ((s64)s[3] << 16));
    return p + 0x40;
}

typedef struct {
    u8 pad[0x78];
    u8 *tbl;
} MapView;
extern s32 D_00720B18[];
extern MapView D_00720AA0;
/* Projects a world position into the map view's units; returns 0 when the map view is off. */
s32 project_integer_world_xz(u8 *a, s32 x, s32 z, f32 *out) {
    MapView *m = &D_00720AA0;
    u8 *e;
    s16 t;
    u8 i;

    if (D_00720B18[0] == 0) {
        return 0;
    }
    i = FIELD(a, u8, 0x14);
    e = m->tbl;
    e += i * 0x5C;
    FIELD(a, f32, 0x1C) = (f32)FIELD(e, s16, 0x48);
    t = FIELD(e, s16, 0x4A);
    if (t == -1 && FIELD(e, s16, 0x4C) == -1 && FIELD(e, s16, 0x4E) == -1) {
        return 0;
    }
    out[0] = FIELD(a, f32, 0x20) * (FIELD(a, f32, 0x1C) * (((f32)x - (f32)t) / 100.0f));
    out[1] = FIELD(a, f32, 0x20) * (FIELD(a, f32, 0x1C) * (((f32)z - (f32)FIELD(e, s16, 0x4E)) / 100.0f));
    return 1;
}

