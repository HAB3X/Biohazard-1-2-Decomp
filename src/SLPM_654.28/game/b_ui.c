/* GAME.BIN (File 1 only): the map's string table lookups, the saved map state and the far players' markers. */

#include "common.h"
#include "object.h"

typedef struct {
    s32 size;
    void *map;
    void *door;
    void *frame;
} MapSnapshot;

typedef struct {
    s32 loaded;
    u8 *end;
    s32 *rooms;
    u8 unkC[0xC];
    u8 *seen;
} MapData;

/* Where the players that are not ours were last seen: their room, a countdown and their position. */
typedef struct {
    u8 pad0[0x74];
    u8 room[4];
    s32 wait[4];
    f32 x[4];
    f32 y[4];
    f32 z[4];
} FarPlayers;

extern MapData D_00720990;
extern u8 D_00720770[];
extern u8 D_00720680[];
extern u8 *D_0023BFD0;
extern FarPlayers *D_0023BFB8;
extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];

void func_006AB960(s8 *src, s8 *dst);

/* The item message text at index n of the special items' table: src with every byte inverted, in D_00720770. */
u8 *func_006AB9D0(s32 n) {
    if (D_0023BFD0 == NULL) {
        return NULL;
    }
    func_006AB960((s8 *)D_0023BFD0 + n * 0x108 + 4, (s8 *)D_00720770);
    return D_00720770;
}

/* The same for the second string of the entry (at 0x18), in D_00720680. */
u8 *func_006ABA20(s32 n) {
    if (D_0023BFD0 == NULL) {
        return NULL;
    }
    func_006AB960((s8 *)D_0023BFD0 + n * 0x108 + 0x18, (s8 *)D_00720680);
    return D_00720680;
}

/* Records another player's room, position and a 90-frame wait for the map display. */
void func_006AD4C0(s32 p) {
    DrawObjFull *o;

    if (p != D_0048BF7D[0] && D_0023BFB8 != NULL) {
        o = &D_00476DD0[p];
        D_0023BFB8->room[p] = o->unk1E2;
        D_0023BFB8->x[p] = o->unk38[0];
        D_0023BFB8->y[p] = o->unk38[1];
        D_0023BFB8->z[p] = o->unk38[2];
        D_0023BFB8->wait[p] = 0x5A;
    }
}

/* Tells whether the map is loaded and has seen the given room. */
s32 test_map_room_admission_byte(s32 unused, s32 room) {
    MapData *m = &D_00720990;

    if (D_00720990.loaded != 0 && m->seen[room] != 0) {
        return 1;
    }
    return 0;
}
