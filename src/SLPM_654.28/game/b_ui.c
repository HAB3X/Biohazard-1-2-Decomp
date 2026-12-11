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
    u8 pad0[0x2C];
    s16 unk2C;
    s16 unk2E;
    u8 pad30[0x44];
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

extern u8 D_0048C00C[];
extern s8 D_0048BF88[];
extern s32 D_0023BFB4;
extern u8 *D_0023BFC0;
extern u8 *D_0023BFC4;
extern u8 D_0070D9B0[];
extern u8 D_0070DAB8[];
extern u8 D_0070DAC8[];
extern u8 D_0070DAE0[];
extern u8 D_0070DAF0[];
extern u8 D_0070DB08[];
extern u8 D_0070DB18[];
extern u8 D_0070DB30[];
extern u8 D_0070DB58[];
extern u8 *D_00306610[];
extern u8 D_003065CD[];
extern s8 D_003065A7[];
extern u16 D_003065AA[];

s32 sprintf(char *dst, const char *fmt, ...);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
s32 load_current_scenario_member_by_name(const char *name, void *buf);
s32 load_map_definition_bind_relative(void *map);
s32 func_006A5BA0(void);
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

/* Loads the map display's pictures (and the map definition when which is 1), clearing the loaded flags first. */
void func_006AB4E0(s32 which) {
    char name[0x100];
    char *p;
    u8 *buf;
    s32 n;

    if (D_0048BF88[0] == 0) {
        for (;;) {
            s32 a;

            switch (which) {
            case 0:
            case 2:
            case 3:
                D_0048C00C[1] = 0;
                break;
            case 1:
                D_0048C00C[0] = 0;
                break;
            case -1:
                a = D_0048C00C[0];
                if (a == 0 && D_0048C00C[1] == 0) {
                    which = 0;
                } else if (a != 0) {
                    which = 0;
                } else {
                    which = 1;
                }
                D_0048C00C[0] = 0;
                D_0048C00C[1] = 0;
                D_0048C00C[2] = 0;
                continue;
            }
            break;
        }
        if (which == 1) {
            if (D_0023BFB8 != NULL) {
                D_0023BFB4 = load_map_definition_bind_relative(D_0023BFB8);
            }
            D_0023BFB8->unk2C = 0;
            D_0023BFB8->unk2E = 0;
            if (D_0023BFB4 == 0) {
                D_0048C00C[1] = 0;
                return;
            }
            D_0023BFC0 = NULL;
            buf = D_00306610[0];
            D_0023BFC4 = NULL;
            if (D_003065CD[0] == 0) {
                sprintf(name, (char *)D_0070DAB8, D_0070D9B0);
            } else {
                sprintf(name, (char *)D_0070DAC8, D_0070D9B0);
            }
            p = name;
            n = gfx_decode_image_dispatch(p, buf, 1, 0);
            if (n != 0) {
                D_0023BFC0 = buf;
            }
            buf += n;
            if (D_003065A7[0] == 0) {
                if (D_003065CD[0] == 0) {
                    sprintf(name, (char *)D_0070DAE0, D_0070D9B0, D_003065AA[0]);
                } else {
                    sprintf(name, (char *)D_0070DAF0, D_0070D9B0, D_003065AA[0]);
                }
                n = gfx_decode_image_dispatch(p, buf, 1, 0);
                if (n != 0) {
                    D_0023BFC4 = buf;
                }
            } else {
                if (D_003065CD[0] == 0) {
                    sprintf(name, (char *)D_0070DB08, D_003065AA[0]);
                } else {
                    sprintf(name, (char *)D_0070DB18, D_003065AA[0]);
                }
                n = load_current_scenario_member_by_name(name, buf);
                if (n != 0) {
                    D_0023BFC4 = buf;
                }
            }
            buf += n;
            n = gfx_decode_image_dispatch((char *)D_0070DB30, buf, 1, 0);
            if (n != 0) {
                D_0023BFD0 = buf;
            }
            D_0048C00C[1] = 1;
            return;
        }
        if (D_0048C00C[0] != 0) {
            D_0023BFB4 = func_006A5BA0();
            return;
        }
        D_0023BFC0 = NULL;
        buf = D_00306610[0];
        D_0023BFC4 = NULL;
        if (D_003065CD[0] == 0) {
            sprintf(name, (char *)D_0070DAB8, D_0070D9B0);
        } else {
            sprintf(name, (char *)D_0070DAC8, D_0070D9B0);
        }
        p = name;
        n = gfx_decode_image_dispatch(p, buf, 1, 0);
        if (n != 0) {
            D_0023BFC0 = buf;
        }
        buf += n;
        if (D_003065A7[0] == 0) {
            if (D_003065CD[0] == 0) {
                sprintf(name, (char *)D_0070DAE0, D_0070D9B0, D_003065AA[0]);
            } else {
                sprintf(name, (char *)D_0070DAF0, D_0070D9B0, D_003065AA[0]);
            }
            n = gfx_decode_image_dispatch(p, buf, 1, 0);
            if (n != 0) {
                D_0023BFC4 = buf;
            }
        } else {
            if (D_003065CD[0] == 0) {
                sprintf(name, (char *)D_0070DB08, D_003065AA[0]);
            } else {
                sprintf(name, (char *)D_0070DB18, D_003065AA[0]);
            }
            n = load_current_scenario_member_by_name(name, buf);
            if (n != 0) {
                D_0023BFC4 = buf;
            }
        }
        buf += n;
        sprintf(name, (char *)D_0070DB58, D_0070D9B0);
        n = gfx_decode_image_dispatch(p, buf, 1, 0);
        if (n != 0) {
            D_0023BFD0 = buf;
        }
        D_0023BFB4 = func_006A5BA0();
    }
}
