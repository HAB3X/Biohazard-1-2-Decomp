/* GAME.BIN (File 2 only): the readers of the scenario's text packs, placements, door records and load messages. The
   placement reader and the pack reader behave like the original but do not rebuild its bytes yet; build with
   -DNON_MATCHING to compile them. */

#include "common.h"
#include "options.h"
#include "actorf2.h"
#include "gamedecl.h"

/* The room's doors (the pack's door entry). */
typedef struct {
    u8 *buf;            /* 0x00 */
    u8 *unk4;           /* 0x04 */
    u8 *unk8;           /* 0x08: the file's body (after a 0x10 header) */
    s32 unkC;           /* 0x0C */
    s32 unk10;
    s32 size;           /* 0x14 */
    u8 *end;            /* 0x18: 0x80 bytes cleared after the file */
} DoorData;

extern DoorData D_00720990;
extern u8 *D_0076A6FC[];
extern s32 D_0076A6BC[];
extern s16 D_0023BB98;
extern u8 D_007209B0[0xE8];
extern s32 D_0023BFC8;
extern s32 D_0023BFCC;
extern s32 D_0076A6C0[];
extern s32 D_0076A6C4[];
extern s32 D_0076A700[];
extern s32 D_0076A704[];
s32 func_0034E530(u16 room);
void load_scene_text_packs(void);
void *memcpy(void *dst, const void *src, u32 n);

/* Points the load message area at its pack entry (mode 0), or at the map entry (mode 1, unless the scenario is the one
   func_0034E530 refuses), once the pack is read. */
void load_loading_messageF2(s32 mode) {
    if (D_0023BB98 != 1) {
        memset(D_007209B0, 0, sizeof(D_007209B0));
        D_0023BFCC = *(s32 *)0x31388C + 0x16000;
        if (mode == 0) {
            if (D_0076A6C4[0] == 0) {
                D_0023BFC8 = 0;
            } else {
                load_scene_text_packs();
                D_0023BFC8 = D_0076A704[0];
            }
        } else if (func_0034E530(*(u16 *)0x3137BA) != 0) {
            D_0023BFC8 = 0;
        } else if (D_0076A6C0[0] == 0) {
            D_0023BFC8 = 0;
        } else {
            D_0023BFC8 = D_0076A700[0];
        }
    }
}

#ifdef NON_MATCHING
/* Copies the pack's door entry into the door buffer and indexes its records, as File 1's door reader does for the
   door%03d.dat file. 2 words off: the original loads the entry's address and size before it stores the buffer. */
void load_door_recordsF2(void) {
    DoorData *d;
    u8 *buf;

    if (D_0076A6FC[0] == NULL) {
        return;
    }
    if (D_00306590.door == NULL) {
        return;
    }
    memset(D_00306590.door, 0, 0x4000);
    memset(&D_00720990, 0, sizeof(D_00720990));
    D_00720990.buf = D_00306590.door;
    memcpy(D_00720990.buf, D_0076A6FC[0], D_0076A6BC[0]);
    d = &D_00720990;
    d->size = D_0076A6BC[0];
    buf = d->buf;
    d->unk4 = ((u8 **)buf)[0];
    d->unkC = ((s32 *)buf)[1];
    d->unk8 = buf + 0x10;
    d->unk4 = (u8 *)((u32)d->unk4 + (u32)d->unk8);
    d->end = d->buf + d->size;
    memset(d->end, 0, 0x80);
}

/* One placement of the room's .sto file (File 2: 20 bytes). */
typedef struct {
    u8 room;        /* 0x00 */
    u8 unk1;        /* 0x01 */
    u8 type;        /* 0x02: not read here */
    s8 unk3;        /* 0x03 */
    s8 unk4;        /* 0x04 */
    u8 unk5;        /* 0x05 */
    u8 unk6;        /* 0x06 */
    s8 size[3];     /* 0x07 */
    s8 unkA;        /* 0x0A */
    s8 unkB;        /* 0x0B */
    u8 unkC;        /* 0x0C */
    u8 unkD;        /* 0x0D */
    u8 unkE;        /* 0x0E */
    u8 unkF;        /* 0x0F */
    u32 flags;      /* 0x10 */
} StoSpotF2;

/* The room object record as the placements fill it in. */
typedef struct {
    u8 pad0[4];
    u8 unk4;        /* 0x04 */
    u8 unk5;        /* 0x05 */
    u8 unk6;        /* 0x06 */
    u8 pad7[0x14 - 7];
    s16 unk14;      /* 0x14 */
    s8 unk16;       /* 0x16 */
    s8 unk17;       /* 0x17 */
    u8 unk18;       /* 0x18 */
    u8 pad19[0x1D - 0x19];
    s8 size[3];     /* 0x1D */
    u32 flags;      /* 0x20 */
    s8 unk24;       /* 0x24 */
    s8 unk25;       /* 0x25 */
    u8 unk26;       /* 0x26 */
    u8 pad27[2];
    s8 unk29;       /* 0x29 */
    s8 unk2A;       /* 0x2A */
} RoomObjView;

extern char D_00753B38[];
extern char D_00753B50[];
extern char D_00753B68[];
void func_00688840(void);
RoomObjView *func_00688890(u8 room, u8 unk2);
s32 load_current_scenario_member_by_name(const char *name, void *buf);
s32 sprintf(char *dst, const char *fmt, ...);

/* Loads the room's placements (r%03d.sto, format 3: {3, n, n spots of 0x14 bytes}) and makes a room object of each, up to
   the 15 the table holds. 17 words off: the delay slot after the first test of the archive flag stays empty in the
   original and the loop's entry test is laid out differently. */
void RoomObj_LoadPlacementsF2(void) {
    char name[0x40];
    s32 *buf;
    RoomObjView *r;
    s32 i;
    s32 n;
    StoSpotF2 *spot;

    func_00688840();
    buf = *(s32 **)0x3137FC;
    if (*(s8 *)0x3137B7 == 0) {
        sprintf(name, D_00753B38, D_00753B50, *(u16 *)0x3137BA);
        if (gfx_decode_image_dispatch(name, buf, 1, 0) <= 0) {
            return;
        }
    } else {
        sprintf(name, D_00753B68, *(u16 *)0x3137BA);
        if (load_current_scenario_member_by_name(name, buf) == 0) {
            return;
        }
    }
    n = buf[1];
    spot = (StoSpotF2 *)(buf + 2);
    if (buf[0] != 3) {
        return;
    }
    i = 0;
    if (n == 0) {
        return;
    }
    for (i = 0; i < n; i++, spot++) {
        r = func_00688890(spot->room, spot->unk1);
        if (r == NULL) {
            return;
        }
        r->unk4 = spot->unkD;
        r->unk5 = spot->unkE;
        r->unk6 = spot->unkF;
        r->unk29 = r->unk16 = spot->unk3;
        r->unk2A = r->unk17 = spot->unk4;
        r->unk14 = spot->unk5 & 3;
        r->unk18 = spot->unk6 & 0xF;
        r->flags = spot->flags | 1;
        r->unk24 = spot->unkA;
        r->unk25 = spot->unkB;
        r->unk26 = spot->unkC;
        r->size[0] = spot->size[0];
        r->size[1] = spot->size[1];
        r->size[2] = spot->size[2];
        if (r->unk6 != 0xFF) {
            r->flags |= 8;
        }
    }
}
extern char D_00755000[];
extern char D_00755030[];
extern u8 *D_0076A6E0[];
extern u8 *D_0076A6F0[];
extern u8 *D_0076A6F4[];
extern u8 *D_0076A6F8[];
extern s32 D_0076A6A0[];
extern s32 D_0076A6B0[];
extern s32 D_0076A6B4[];
extern s32 D_0076A6B8[];
extern s32 D_0076A708[];
extern s32 D_0076A70C[];
extern s32 D_0076A710[];
extern s32 D_0076A714[];
extern s32 D_0076A718[];
extern u8 *D_0023BFB4;
extern u8 *D_0023BFB8;
extern u8 *D_0023BFC0;
extern u8 *D_0023BFC4;
extern u8 *D_0023BFD0;
s32 func_006B53D0(void);
s32 f2_func_006B5440(void);
s32 func_006B5E40(u8 *map);

/* Reads pit_comn.dat and the scenario's pit_s%03d.dat (packs of the item messages, documents, doors, map and load
   messages) into one buffer, indexes their ten entries in D_0076A6E0 (pointers) and D_0076A6A0 (sizes), and points the
   item message, document and special item readers at their entries. 2 words off: the delay slot after the first read
   stays empty in the original. */
void load_scene_text_packs(void) {
    char name[0x100];
    u8 **ptr;
    s32 *e;
    s32 *size;
    u8 *buf;
    s32 count;
    s32 n;
    u8 *scene;
    s32 i;

    *(u8 *)0x49134C = 2;
    *(u8 *)0x49134D = 1;
    *(u8 *)0x49134E = 1;
    memset(D_0076A6E0, 0, 0x3C);
    buf = (u8 *)(*(s32 *)0x3137FC + 0xA0000);
    n = gfx_decode_image_dispatch(D_00755000, buf, 1, 0);
    if (n != 0) {
        ptr = D_0076A6E0;
        size = D_0076A6A0;
        e = (s32 *)(buf + 8);
        count = ((s32 *)buf)[1];
        for (i = 0; i < count; i++) {
            *ptr++ = buf + e[0];
            *size++ = e[1];
            e += 2;
        }
    }
    scene = (u8 *)(((s32)buf + n + 0x3F) & ~0x3F);
    sprintf(name, D_00755030, *(u16 *)0x3137BA);
    n = gfx_decode_image_dispatch(name, scene, 0x10001, 0);
    if (n != 0) {
        e = (s32 *)(scene + 8);
        count = ((s32 *)scene)[1];
        for (i = 0; i < count; i++) {
            *ptr++ = scene + e[0];
            *size++ = e[1];
            e += 2;
        }
    }
    n = ((s32)scene + n + 0x3F) & ~0x3F;
    D_0076A708[0] = n;
    D_0076A718[0] = n;
    D_0076A70C[0] = D_0076A718[0];
    D_0076A718[0] = func_006B53D0();
    D_0076A710[0] = D_0076A718[0];
    D_0076A718[0] = f2_func_006B5440();
    D_0076A714[0] = D_0076A718[0];
    D_0076A718[0] = func_006B5E40(D_0023BFB8);
    D_0023BFC0 = NULL;
    D_0023BFC4 = NULL;
    D_0023BFD0 = NULL;
    D_0023BFB4 = NULL;
    if (D_0076A6B0[0] != 0) {
        D_0023BFC0 = D_0076A6F0[0];
    }
    if (D_0076A6B4[0] != 0) {
        D_0023BFC4 = D_0076A6F4[0];
    }
    if (D_0076A6A0[0] != 0) {
        D_0023BFD0 = D_0076A6E0[0];
    }
    if (D_0076A6B8[0] != 0) {
        D_0023BFB4 = D_0076A6F8[0];
    }
    {
        u8 *t = D_0023BFD0;
        *(u8 *)0x49134C = 0;
        *(u8 *)0x49134D = 0;
        *(u8 **)0x313874 = t;
    }
}
#endif
