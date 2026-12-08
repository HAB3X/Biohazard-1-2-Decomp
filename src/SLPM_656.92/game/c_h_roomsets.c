// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
#include "common.h"
#include "options.h"
#include "item.h"
#include "object.h"
#include "gamedecl.h"

typedef struct {
    f32 color[4];       /* 0x00 */
    f32 unk10[4];       /* 0x10 */
    f32 pos[3];         /* 0x20 */
    f32 range;          /* 0x2C */
    f32 reach;          /* 0x30 */
} LightDef;
typedef struct {
    u16 unk0;           /* 0x000: (non-zero: present) */
    u16 n;              /* 0x002 */
    LightDef entries[32]; /* 0x004 */
    u32 lit;            /* 0x684: the entries made lights */
} RoomSet;
typedef struct {
    f32 pos[3];         /* 0x000 */
    s32 unkC;           /* 0x00C */
    s32 unk10;          /* 0x010 */
    u8 a[0x480];        /* 0x014 */
    u8 b[0x480];        /* 0x494 */
    u32 flags[8];       /* 0x914: bit 0 on, bits 16-22 and 24-30 */
} RoomExtraDef;
typedef struct {
    f32 pos[3];         /* 0x000 */
    s16 unkC;           /* 0x00C */
    s16 unkE;           /* 0x00E */
    u8 a[0x480];        /* 0x010 */
    u8 b[0x480];        /* 0x490 */
    struct {
        u8 on;
        u8 x;
        u8 y;
        s8 unk3;
    } e[8];             /* 0x910 */
} RoomExtra;
typedef struct {
    s8 used;
    u8 room;            /* 0x01 */
    u8 unk2[2];
    u16 kind;           /* 0x04 */
    u8 unk6[2];
    f32 pos[3];         /* 0x08 */
    u16 dir;            /* 0x14 */
    u8 unk16[0xA];
    s32 flags;          /* 0x20 */
    u8 unk24[0x1C];
} RoomExtraSlot;
extern RoomSet D_003AD380[4];
extern s8 D_3134CE[];
extern void *D_00712320[32];
extern u8 D_24B1A8;
extern s8 D_24B1AC;
extern RoomExtraSlot D_00395720[16];
extern RoomExtra D_397210;
void *memcpy(void *d, const void *s, u32 n);
void RoomLightSet_LightOff(u8 i);
void *allocate_lighting_primary_record(void *def, u8 group, u8 kind);
s32 func_00680CA0(void *l);
void build_room_grid_object_pair_of_offset_quads_candidate(RoomExtraSlot *s, s32 (*a)[2], s32 (*b)[2]);
void RoomObj_AddCollision(RoomExtraSlot *s);
void RoomObj_AddCollision(RoomExtraSlot *s);
void RoomLightSet_LightOn(u8 i);
void RoomObj_LoadGrid(RoomExtraDef *d);
void RoomLightSet_LightOff(u8 i);
void RoomObj_AddAllCollision(void);
void RoomLightSet_Select(u8 n);

void RoomLightSet_LightOn(u8 i) {
    RoomSet *s = &D_003AD380[D_3134CE[0]];
    LightDef l;

    if (D_3134CE[0] < 0 || s->unk0 == 0) {
        return;
    }
    if (s->entries[i].range <= 0.0f) {
        return;
    }
    RoomLightSet_LightOff(i);
    memcpy(l.color, s->entries[i].color, 0x10);
    memcpy(l.unk10, s->entries[i].unk10, 0x10);
    memcpy(l.pos, s->entries[i].pos, 0xC);
    l.range = s->entries[i].range;
    l.reach = s->entries[i].reach;
    D_00712320[i] = allocate_lighting_primary_record(&l, 0, 1);
    s->lit |= 1 << i;
}

/* Loads a room's extra grid definition into the work area and builds its blocked-cell grid. */
void RoomObj_LoadGrid(RoomExtraDef *d) {
    s32 i;
    RoomExtraSlot *s;
    s32 j;
    u16 room;

    if (D_24B1AC != 0) {
        room = D_00306590.unk1C;
        for (s = D_00395720, i = 0; i < 16; i++, s++) {
            if (s->used != 0 && s->room == room) {
                *(Vec3 *)D_397210.pos = *(Vec3 *)d->pos;
                D_397210.unkC = d->unkC;
                D_397210.unkE = d->unk10;
                memcpy(D_397210.a, d->a, sizeof(d->a));
                memcpy(D_397210.b, d->b, sizeof(d->b));
                for (j = 0; j < 8; j++) {
                    if (d->flags[j] & 1) {
                        D_397210.e[j].on = 1;
                        D_397210.e[j].x = (d->flags[j] >> 16) & 0x7F;
                        D_397210.e[j].y = (d->flags[j] >> 24) & 0x7F;
                    }
                    D_397210.e[j].unk3 = -1;
                }
                D_24B1A8 = 1;
                break;
            }
        }
        RoomObj_BuildBlockedGrid();
    }
}

/* Puts out light i of the selected room light set. */
void RoomLightSet_LightOff(u8 i) {
    RoomSet *s = &D_003AD380[D_3134CE[0]];

    if (D_00712320[i] != NULL) {
        func_00680CA0(D_00712320[i]);
    }
    s->lit &= ~(1 << i);
}

void RoomObj_AddAllCollision(void) {
    s32 i;
    RoomExtraSlot *s;

    func_005E8600();
    for (s = D_00395720, i = 0; i < 16; i++, s++) {
        if (s->used != 0 && (s->flags & 1) && s->room == D_00306590.unk1C) {
            RoomObj_AddCollision(s);
        }
    }
}

/* Selects room light set n when it exists. */
void RoomLightSet_Select(u8 n) {
    if (n < 4 && D_003AD380[n].unk0 != 0) {
        D_3134CE[0] = n;
    }
}
