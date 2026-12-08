#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"

typedef struct {
    s8 active;
    u8 unk1[0x1B];
    u8 unk1C;
    u8 unk1D[3];
    s32 flags;
    u8 unk24[4];
    u8 unk28;
    u8 unk29[0x17];
} Slot40;
typedef struct {
    s32 loaded;
    u8 unk4[0x14];
    u8 *seen;
} MapSeen;
extern Slot40 D_00395720[16];
extern MapSeen D_00720990;
void func_0068B8E0(void);
void func_0068BBD0(u8 i);
s32 func_006BB080(s32 a, s32 room);

/* Clears two counters of every active room object. */
void func_0068B8E0(void) {
    s32 i;
    Slot40 *s;

    for (i = 0, s = D_00395720; i < 16; i++, s++) {
        if (s->active != 0) {
            s->unk1C = 0;
            s->unk28 = 0;
        }
    }
}

/* Sets flag 0x80 on an active room slot. */
void func_0068BBD0(u8 i) {
    Slot40 *s = &D_00395720[i & 0x1F];

    if (s->active != 0) {
        s->flags |= 0x80;
    }
}

/* Tells whether the map is loaded and has seen the given room. */
s32 func_006BB080(s32 a, s32 room) {
    MapSeen *m = &D_00720990;

    if (D_00720990.loaded == 0) {
        return 0;
    }
    return m->seen[room] != 0;
}
