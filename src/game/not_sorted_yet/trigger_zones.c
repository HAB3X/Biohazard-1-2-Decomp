// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > not sorted yet > trigger_zones.c */
/* The room's trigger zones: areas where something happens when a character steps in (doors, items, messages,
 * flags, lifts).
 *
 * A zone has a kind (0 to 13 from the room's data; 0x80 to 0x86 for the ones the game makes itself) and 128 bytes of
 * settings whose layout depends on the kind. At most 128 zones exist (the pool). Zone_LoadRoomZones makes the room's
 * zones when it loads; Zone_Alloc and Zone_Free take them from the pool and give them back.
 *
 * The game's own zones: create_active_type80_proxy (an item you can pick up), create_active_type81_proxy,
 * create_active_type82_proxy and create_active_type83_proxy (a room object's area, its sides and its top),
 * create_type84_proxy (where you stand to use a door), create_inactive_type85_proxy, Zone_CreateKind86 (the
 * typewriter). Zone_RunKindCallback runs a zone kind's handler; the handlers here are Zone_SetFlagOnEntry (kind 3)
 * and Zone_ShowMessageOnEntry (kind 5). The lift zones (kind 6) place and check characters on lifts.
 *
 * Games: Both games.
 * Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "item.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "gamedecl.h"
#include "vu0.h"
#include "lift_zone.h"
#include "batch_gameplay_step.h"
#include "collection_f2.h"
#include "prompt_wait_step.h"
#include "room_change_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "room_model_turn.h"
#include "trigger_zones_decls.h"
#include "enums/actor_type.h"
#include "world_state.h"

typedef struct {
    s32 type;           /* 0x00 */
    s32 unk4;           /* 0x04 */
    u8 unk8[0x20];      /* 0x08 */
    u8 unk28[8];        /* 0x28 */
    u8 params[0x80];    /* 0x30 */
} AotDef;

typedef struct {
    s32 unk0;
    u32 n;              /* 0x4 */
    s32 offs[1];        /* 0x8 */
} AotFile;

/* (part of D_00470090) */
typedef struct {
    u8 unk0[0xB20];
    f32 mats[0x80][16];         /* 0xB20: per model (Aot p.w[3]) its matrix */
    u8 unk2B20[0x2E80 - 0x2B20];
    u8 flags[0x4730 - 0x2E80];  /* 0x2E80 */
    u8 entries[0x10][0x60];     /* 0x4730 */
} AotWork;

/* A kind-5 zone (a message where a player steps in) as Zone_ShowMessageOnEntry sees it. */
typedef struct {
    u8 unk0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 unk38[4];
    u8 on;              /* 0x3C */
    u8 unk3D[0x50 - 0x3D];
    u16 msg;            /* 0x50 */
    u16 flag;           /* 0x52: 0xFFFF none; 0x8000 | flag, 0x4000 | item, or an event flag */
    u16 msg2;           /* 0x54: when the flag is set */
    u16 arg;            /* 0x56: passed to Camera_ForceRoomCamera with snd */
    u8 snd;             /* 0x58: the room camera to force; 0xFF none */
    u8 mask;            /* 0x59: characters with their own message */
    u16 msgBy[8];       /* 0x5A */
    s16 max;            /* 0x6A: messages that follow on each time (0: one) */
    s16 count;          /* 0x6C */
    u8 once;            /* 0x6E */
    u8 unk6F;
    s32 val;            /* 0x70 */
    s32 mode;           /* 0x74: -1 none, 0 EvFlag_PutAsOurs, 1 PlayerFlag_Put */
} ZoneMsg;

/* A kind-3 zone (a flag set where a player steps in) as Zone_SetFlagOnEntry sees it. */
typedef struct {
    u8 unk0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 unk38[0x40 - 0x38];
    s32 snd;            /* 0x40: the flag to set (its low 9 bits) */
    s32 mode;           /* 0x44: 0 EvFlag_PutAsOurs, 1 PlayerFlag_Put (ours, or for all), 2 and a message, 3 both */
    s32 unk48;
    s32 test;           /* 0x4C: 1 the player number is (or isn't) val, 2 the character, 3 online and not
                           ours, 4 ours */
    s32 val;            /* 0x50 */
    s32 not;            /* 0x54 */
    u16 msg;            /* 0x58: 0xFFFF none */
} ZoneSnd;

extern Aot *D_00386410[0x80];   /* the free ones */
extern Aot *D_0023BD8C;         /* the list's first */
extern Aot *gZoneList;         /* its last */
extern AotWork D_00470090;
extern f32 D_006D6CF0[];        /* draw distances */
extern void (*D_006D6D00[])(Aot *a);   /* per type */
extern void (*D_006D6D40[])(Aot *a);   /* per type & 0x7F, for types with 0x80 */
extern void (*D_006D67BC[])(Job *j);
extern void (*D_006D67C0[])(Job *j);

Aot *create_type84_proxy(Aot *a);
Aot *create_inactive_type85_proxy(Aot *a);
void Zone_ResetKind5(Aot *a);
void reproject_only_proxy_corners_one(Aot *a);
void Zone_LoadRoomZones(AotFile *f);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void install_job(u8 slot, u8 kind,
        void (*fn)(Job *j), u8 player);
void EvFlag_PutAsOurs(s32 id, s32 arg);
void Zone_SetFlagOnEntry(ZoneSnd *z);
void Zone_ShowMessageOnEntry(ZoneMsg *z);
void set_missing_session_flag(s32 a, s32 b);
Aot *Zone_Alloc(s32 a);

/* Gives zone a back to the free pool and unlinks it from the room's zone list. Answers 1, or 0 when the pool already
   holds all 128. Runs when an item is picked up or removed and when a room object's areas are taken away.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Zone_Free(Aot *a) {
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    D_00386410[gFreeZoneCount] = a;
    gFreeZoneCount++;
    if (gZoneList == a) {
        if (a->prev == NULL) {
            D_0023BD8C = NULL;
            gZoneList = NULL;
        } else {
            a->prev->next = NULL;
            gZoneList = a->prev;
        }
        return 1;
    }
    if (D_0023BD8C == a) {
        if (a->next == NULL) {
            D_0023BD8C = NULL;
            gZoneList = NULL;
        } else {
            a->next->prev = NULL;
            D_0023BD8C = a->next;
        }
        return 1;
    }
    a->next->prev = a->prev;
    a->prev->next = a->next;
    return 1;
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Answers 1 when a point (lifted 100 game units) is nearer the camera than the draw distance picked by range (20,
   80, 180 or 300 game units). Always 0 while the byte D_0048BF88 is set. The drawing of enemies, room items and
   other characters calls it each frame, to skip what is too far away to see.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s8 Zone_IsNearCamera(f32 *pos, s8 range) {
    Vec3 p;

    if (D_0048BF88[0] != 0) {
        return 0;
    }
    p = *(Vec3 *)pos;
    p.y += 100.0f;
    return flvecCalcDistance(&p.x, gCameraPos) < D_006D6CF0[range];
}

/* Takes a cleared zone from the free pool and links it into the room's zone list: as the newest when at is 0, else
   as the oldest. Answers NULL when all 128 are in use. Every zone maker here calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
Aot *Zone_Alloc(s32 at) {
    Aot *a;

    if (gFreeZoneCount == 0) {
        return NULL;
    }
    gFreeZoneCount--;
    a = D_00386410[gFreeZoneCount];
    memset(a, 0, sizeof(Aot));
    if (gZoneList == NULL) {
        D_0023BD8C = a;
        gZoneList = a;
        a->next = NULL;
        a->prev = NULL;
    } else if (at == 0) {
        a->prev = gZoneList;
        a->next = NULL;
        gZoneList->next = a;
        gZoneList = a;
    } else {
        a->prev = NULL;
        a->next = D_0023BD8C;
        D_0023BD8C->prev = a;
        D_0023BD8C = a;
    }
    return a;
}

#define SCRIPT_FIRST_TABLE 0x8000 /* where the room script keeps the pointer to its first table */
/* Makes the room's trigger zones from its zone data when the room loads (the room loader calls it from its table of
   room parts, part 10). Each zone gets its kind, corners, heights and 128 bytes of parameters; then each kind gets
   its start: door zones (kind 0) and kind-2 zones take their room model from the room script's first table and get a
   helper zone beside them (kinds 0x84 and 0x85), kind-5 message zones are reset, lift zones (kind 6) are moved with
   their model, and some kinds start off. Not finished: a first draft that does not rebuild the original yet (123 of
   its 216 instructions differ), so the game uses the original's code.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING /* first draft; 123 instructions differ (original: 216) */
void Zone_LoadRoomZones(AotFile *f) {
    u32 i = 0;
    u32 n = f->n;
    u8 *st = *(u8 **)(gOptions.script + SCRIPT_FIRST_TABLE);
    s32 *off = f->offs;
    AotDef *d;
    Aot *a;

    /* For each zone in the room's data: take a zone from the pool and copy in its kind, corners, heights and
       settings. */
    for (; i < n; i++, off++) {
        d = (AotDef *)((u8 *)f + *off);
        a = Zone_Alloc(0);
        a->type = d->type;
        a->unk31 = d->unk4;
        a->unk3D = 0;
        a->num = i + 1;
        a->unk32 = D_006D6D60[d->type];
        memcpy(a->corner, d->unk8, 0x20);
        memcpy(a->unk20, d->unk28, 8);
        memcpy(&a->p, d->params, 0x80);
        /* Then the start each kind needs. */
        switch (d->type) {
        /* A door: its room model from the script's table, its state into the room work, and its "stand here" zone
           (0x84). */
        case 0:
            a->p.w[3] = st[a->p.w[0]];                  /* 0x4C */
            D_00470090.flags[a->p.w[3]] = a->p.w[7];    /* 0x5C */
            a->p.h[0x14] = 0xFFFF;                      /* 0x68 */
            a->on = 1;
            a->p.w[0xB] = -1;                           /* 0x6C */
            D_00470090.entries[a->p.w[0]][0x14] = d->type;
            create_type84_proxy(a);
            break;
        case 1:
            a->on = 1;
            a->p.h[0x23] = 0xFFFF;                      /* 0x86 */
            if (a->p.w[0xB] == 8 || a->p.w[0xB] == 7 || a->p.w[0xB] == 0) {
                a->p.w[0xA] = (u16)(a->p.w[6] - 0x8000);  /* 0x68 from 0x58 */
            }
            break;
        /* Kind 2: the same, with a 0x85 helper zone. */
        case 2:
            a->p.w[1] = st[a->p.w[0]];                  /* 0x44 */
            a->p.h[0x14] = 0xFFFF;
            D_00470090.flags[a->p.w[1]] = a->p.w[5];    /* 0x54 */
            a->p.w[0xB] = -1;
            D_00470090.entries[a->p.w[0]][0x14] = d->type;
            create_inactive_type85_proxy(a);
            a->on = 1;
            break;
        case 3:
            a->on = 0;
            a->p.h[0xC] = 0xFFFF;                       /* 0x58 */
            break;
        case 4:
            a->on = 0;
            a->p.w[0xA] = -1;                           /* 0x68 */
            break;
        case 5:
            Zone_ResetKind5(a);
            break;
        /* A lift: its model from the second half of the table; move its corners with the model. */
        case 6:
            a->on = 1;
            a->p.w[8] = st[a->p.w[0] + 0x20];           /* 0x60 */
            reproject_only_proxy_corners_one(a);
            break;
        case 7:
            a->on = 1;
            if (a->p.w[3] == 0x21) {
                a->p.w[0xE] = st[a->p.w[0]];            /* 0x78 */
            } else {
                a->p.w[0xE] = st[a->p.w[0] + 0x20];
            }
            switch (a->p.w[3]) {
            case 2:
            case 3:
            case 4:
            case 0xD:
            case 0xE:
                D_00470090.flags[a->p.w[0xE]] = a->p.w[0xD];  /* 0x74 */
                break;
            }
            break;
        case 8:
            a->on = 0;
            break;
        case 10:
            D_0047092C[0] = a->unk20[1];
            a->on = 0;
            break;
        case 11:
        case 12:
        case 13:
            a->on = 0;
            break;
        }
    }
}
#endif

/* For a door zone (kind 0), makes the zone of kind 0x84 a character must be in to use the door: the door's box
   turned into the door model's own frame, its two corners nearest the door pushed half the box's depth out and the
   other two four depths in. Zone_LoadRoomZones calls it for each door. Not finished: a first draft that does not
   rebuild the original yet (same length; registers and stack differ), so the game uses the original's code.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* first draft: same length, registers and stack differ */
Aot *create_type84_proxy(Aot *a) {
    f32 r[16];
    f32 loc[4][3];
    f32 p[4];
    f32 v[4];
    f32 t[4];
    Aot *c;
    u32 i;
    u8 i0;
    u8 i1;
    f32 best;
    f32 depth;
    f32 far;
    f32 near;

    c = Zone_Alloc(0);
    if (c == NULL) {
        return c;
    }
    c->type = 0x84;
    c->unk31 = 1;
    c->unk3D = 0;
    c->unk32 = a->unk32;
    /* Turn the door zone's four corners into the door model's own frame (its depth axis is z). */
    flmatGetTrans(t, D_00470090.mats[a->p.w[3]]);
    flmatInvert(r, D_00470090.mats[a->p.w[3]]);
    for (i = 0; i < 4; i++) {
        v[0] = a->corner[i][0];
        v[1] = 0.0f;
        v[2] = a->corner[i][1];
        Vec3_Sub(v, v, t);
        flvecApplyMat33(p, v, r);
        loc[i][0] = p[0];
        loc[i][1] = p[1];
        loc[i][2] = p[2];
    }
    /* Find the two corners nearest the door's plane. */
    i1 = 0xFF;
    i0 = i1;
    best = 10000;
    for (i = 0; i < 4; i++) {
        if (i0 != i) {
            f32 d = flAbs(loc[i][2]);

            if (!(best <= d)) {
                best = d;
                i0 = i;
            }
        }
    }
    best = 10000;
    for (i = 0; i < 4; i++) {
        if (i0 != i && i1 != i) {
            f32 d = flAbs(loc[i][2]);

            if (!(best <= d)) {
                best = d;
                i1 = i;
            }
        }
    }
    /* The box's depth: from the nearest corner to one of the other two (40 game units if none). */
    depth = 40.0f;
    for (i = 0; i < 4; i++) {
        p[0] = loc[i][0];
        p[1] = loc[i][1];
        p[2] = loc[i][2];
        if (i0 != i && i1 != i) {
            depth = p[2] - loc[i0][2];
            break;
        }
    }
    /* Push the two near corners half a depth out and the other two four depths in, then turn them back to the room. */
    far = -4.0f * depth;
    near = 0.5f * depth;
    for (i = 0; i < 4; i++) {
        p[0] = loc[i][0];
        p[1] = loc[i][1];
        p[2] = loc[i][2];
        if (i0 != i && i1 != i) {
            p[2] = far + loc[i0][2];
        } else {
            p[2] = near + loc[i0][2];
        }
        flvecApplyMat33(v, p, D_00470090.mats[a->p.w[3]]);
        Vec3_Add(p, t, v);
        c->corner[i][0] = p[0];
        c->corner[i][1] = p[2];
    }
    c->unk20[0] = a->unk20[0];
    c->unk20[1] = a->unk20[1];
    memset(&c->p, 0, sizeof(c->p));
    c->p.w[0] = (s32)a;
    c->on = 1;
    return c;
}
#endif

/* Written this way so it rebuilds the original exactly; the game plays the same. match: built at optimization level
   4 (103 of 122 words differ without it, checked with tools/try.py). */
#pragma push

#pragma optimization_level 4

/* For a kind-2 zone, makes a zone of kind 0x85 that starts off: the same box, with its corners set 60 game units
   either side of the room model's plane. Answers NULL when the kind-2 zone asks for none (p.w[4] set) or no zone is
   free. Zone_LoadRoomZones calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
Aot *create_inactive_type85_proxy(Aot *a) {
    f32 t[4];
    f32 v[4];
    f32 p[4];
    f32 r[16];
    Aot *c;
    u32 i;

    if (a->p.w[4] != 0) {
        return NULL;
    }
    c = Zone_Alloc(0);
    if (c == NULL) {
        return c;
    }
    c->type = 0x85;
    c->unk31 = 1;
    c->unk3D = 0;
    c->unk32 = a->unk32;
    flmatGetTrans(t, D_00470090.mats[a->p.w[1]]);
    flmatInvert(r, D_00470090.mats[a->p.w[1]]);
    for (i = 0; i < 4; i++) {
        v[0] = a->corner[i][0];
        v[1] = 0.0f;
        v[2] = a->corner[i][1];
        Vec3_Sub(v, v, t);
        flvecApplyMat33(p, v, r);
        if (i == 1 || i == 2) {
            p[2] = 60.0f;
        } else {
            p[2] = -60.0f;
        }
        flvecApplyMat33(v, p, D_00470090.mats[a->p.w[1]]);
        Vec3_Add(p, t, v);
        c->corner[i][0] = p[0];
        c->corner[i][1] = p[2];
    }
    c->unk20[0] = a->unk20[0];
    c->unk20[1] = a->unk20[1];
    memset(&c->p, 0, sizeof(c->p));
    c->p.w[0] = (s32)a;
    c->on = 0;
    return c;
}

#pragma pop

/* Turns a message zone (kind 5) off and clears its settings: no flag, no camera, the count of messages back to 0.
   Room script ops that arm or reset a message zone call it, and Zone_LoadRoomZones at room load.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 keeps the character mask, the run length, the count and the camera byte at other
   places in the zone.
   Games: Both games.
   Versions: Japanese. */
void Zone_ResetKind5(Aot *a) {
    a->on = 0;
    a->p.b[0x2E] = 0;           /* 0x6E */
    a->p.h[8] = 0;              /* 0x50 */
    a->p.h[9] = 0xFFFF;         /* 0x52 */
    a->p.b[VER(0x19, 0x2D)] = 0;           /* 0x59 */
    a->p.h[VER(0x15, 0x14)] = 0;           /* 0x6A */
    a->p.h[VER(0x16, 0x15)] = 0;           /* 0x6C */
    a->p.w[0xD] = -1;           /* 0x74 */
    a->p.b[VER(0x18, 0x2C)] = 0xFF;        /* 0x58 */
    a->p.h[0xB] = 0;            /* 0x56 */
}

/* Moves corners 1 and 2 of a lift zone (kind 6) to follow its room model's matrix. Zone_LoadRoomZones calls it at
   room load.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void reproject_only_proxy_corners_one(Aot *a) {
    f32 t[4];
    f32 v[4];
    f32 p[4];
    f32 r[16];
    u32 i;

    flmatGetTrans(t, D_00470090.mats[a->p.w[8]]);
    flmatInvert(r, D_00470090.mats[a->p.w[8]]);
    for (i = 1; i <= 2; i++) {
        v[0] = a->corner[i][0];
        v[1] = 0.0f;
        v[2] = a->corner[i][1];
        Vec3_Sub(v, v, t);
        flvecApplyMat33(p, v, r);
        flvecApplyMat33(v, p, D_00470090.mats[a->p.w[8]]);
        Vec3_Add(p, t, v);
        a->corner[i][0] = p[0];
        a->corner[i][1] = p[2];
    }
}

/* Makes the zone of kind 0x80 that lets players pick up the item in room item slot index: footprint c, from height
   bottom to top, on from the start. ItemSlot_MakeArea calls it when an item is put down.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
Aot *create_active_type80_proxy(s32 index, s32 (*c)[2], s32 top, s32 bottom) {
    Aot *a = Zone_Alloc(0);

    if (a == NULL) {
        return a;
    }
    a->type = 0x80;
    a->unk31 = 0;
    a->unk3D = 0;
    a->unk32 = 3;
    memcpy(a->corner, c, 0x20);
    a->unk20[0] = top;
    a->unk20[1] = bottom;
    memset(&a->p, 0, sizeof(a->p));
    a->p.w[0] = index;
    a->on = 1;
    a->p.h[5] = 0xFFFF;
    return a;
}

/* Makes the zone of kind 0x81 over a room object (a box or other thing you can push or climb): footprint c, from
   bottom to top, on. Grid_MakeAreas calls it when the room's objects are set up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
Aot *create_active_type81_proxy(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top) {
    Aot *a = Zone_Alloc(0);

    if (a == NULL) {
        return a;
    }
    a->type = 0x81;
    a->unk31 = 7;
    a->unk3D = 0;
    a->unk32 = 1;
    memcpy(a->corner, c, 0x20);
    a->unk20[0] = bottom;
    a->unk20[1] = top;
    memset(&a->p, 0, sizeof(a->p));
    a->p.b[4] = o->index;
    a->p.w[0] = (s32)o;
    a->on = 1;
    return a;
}

/* Makes the zone of kind 0x82 on one side (0 or 1) of a room object, where a player stands to push it.
   Grid_MakeAreas calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
Aot *create_active_type82_proxy(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top, s32 side) {
    Aot *a = Zone_Alloc(0);

    if (a == NULL) {
        return a;
    }
    a->type = 0x82;
    a->unk31 = 0;
    a->unk3D = 0;
    a->unk32 = 1;
    memcpy(a->corner, c, 0x20);
    a->unk20[0] = bottom;
    a->unk20[1] = top;
    memset(&a->p, 0, sizeof(a->p));
    a->p.b[4] = o->index;
    a->p.b[5] = side;
    a->p.w[0] = (s32)o;
    a->on = 1;
    return a;
}

/* Makes the zone of kind 0x83 on top of a room object, where a player climbs onto it. Grid_MakeAreas calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
Aot *create_active_type83_proxy(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top) {
    Aot *a = Zone_Alloc(0);

    if (a == NULL) {
        return a;
    }
    a->type = 0x83;
    a->unk31 = 0;
    a->unk3D = 1;
    a->unk32 = 1;
    memcpy(a->corner, c, 0x20);
    a->unk20[0] = bottom;
    a->unk20[1] = top;
    memset(&a->p, 0, sizeof(a->p));
    a->p.b[4] = o->index;
    a->p.w[0] = (s32)o;
    a->on = 1;
    return a;
}

/* Runs the handler for zone a's kind, when a character steps into it: kinds 0 to 13 from one table, the game's own
   kinds from 0x80 from a second. Zone_Trigger, the floor-switch check and the zone jobs call it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Zone_RunKindCallback(Aot *a) {
    if (a->type & 0x80) {
        D_006D6D40[a->type & 0x7F](a);
        return;
    }
    D_006D6D00[a->type](a);
}

/* The kind-3 zone handler: when a player steps in, sets the flag the zone names (its low 9 bits) for the players it
   is for. Who: test 0 anyone, 1 by player number, 2 by character (each as "is" or, with not set, "is not"), 3 only
   computer partners offline, 4 only our own character. Mode 0 sets an event flag and tells the other players; 1 sets
   a player flag (offline for that player, online only our own); 2 and 3 do the same and show the zone's message for
   60 frames (2 seconds at 30 a second). Not finished: a first draft that does not rebuild the original yet
   (registers z and o swapped), so the game uses the original's code.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* registers: z and o swapped (s1/s2) */
void Zone_SetFlagOnEntry(ZoneSnd *z) {
    DrawObjFull *o = z->who;
    s32 id;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return;
    }
    id = z->snd & 0x1FF;
    /* Is this zone for this player? Leave if not. */
    switch (z->test) {
    case 0:
        break;
    case 1:
        if ((o->kind != z->val) != z->not) {
            return;
        }
        break;
    case 2:
        if ((o->character != z->val) != z->not) {
            return;
        }
        break;
    case 3:
        if (!is_session_offline()) {
            return;
        }
        if (is_locally_controlled_actor(o)) {
            return;
        }
        break;
    case 4:
        if (!is_locally_controlled_actor(o)) {
            return;
        }
        break;
    }
    /* Set the flag (and show the message) as the mode asks. */
    switch (z->mode) {
    case 0:
        EvFlag_PutAsOurs(id, 1);
        break;
    case 1:
        if (is_session_offline() == 1) {
            PlayerFlag_Put(id, 1, o->kind);
        } else if (is_locally_controlled_actor(o)) {
            PlayerFlag_Put(id, 1, 0);
        }
        break;
    case 2:
        EvFlag_PutAsOurs(id, 1);
        if (z->msg != 0xFFFF && is_locally_controlled_actor(o)) {
            TimedText_ShowMode0WithPriority(z->msg, 0x3C, 4);
        }
        break;
    case 3:
        if (is_session_offline() == 1) {
            PlayerFlag_Put(id, 1, o->kind);
        } else if (is_locally_controlled_actor(o)) {
            PlayerFlag_Put(id, 1, 0);
        }
        if (z->msg != 0xFFFF && is_locally_controlled_actor(o)) {
            TimedText_ShowMode0WithPriority(z->msg, 0x3C, 4);
        }
        break;
    }
}
#endif

/* The kind-5 zone handler: when our own player steps in, shows the zone's message for 60 frames (2 seconds). The
   zone can pick another message by a flag: 0x8000 a map floor (the second message once it is shown, else it shows
   that floor on the map), 0x4000 an item file (a job gives it, at most 8), or an event flag (the second message once
   set; the first time a job shows it and sets the flag). It can also give each character their own message, run on
   to the next message each visit (count up to max, setting flag val once it is reached), force a room camera, and
   turn itself off after one use. Not finished: a first draft that does not rebuild the original yet (a dead else, a
   sign extension and the branch layout differ), so the game uses the original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* first draft: the player index's dead else, the count's sign extension, branch layout */
void Zone_ShowMessageOnEntry(ZoneMsg *z) {
    DrawObjFull *o = z->who;
    u16 msg;
    u8 kind;
    s32 p;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return;
    }
    if (is_locally_controlled_actor(o) == 0) {
        return;
    }
    kind = gPlayers[gGame.playerNo].character;
    msg = z->msg;
    p = 0;
    if (is_session_offline() == 1) {
        p = o->kind;
    }
    /* A flag can pick the second message, or hand the zone to a job that gives an item file or shows the message
       once. */
    if (z->flag != 0xFFFF) {
        if (z->flag & 0x8000) {
            if (Map_IsLevelShown(z->flag & 0x3FFF) != 0) {
                msg = z->msg2;
            } else {
                Map_ShowLevel(z->flag & 0x3FFF);
            }
        } else if (z->flag & 0x4000) {
            if (gWorldState.fileCount >= 8) {
                return;
            }
            install_job(8, 8, D_006D67C0[0], o->kind);
            gJobs[p][8].args[0] = z->flag & 0x3FFF;
            gJobs[p][8].args[1] = (s32)z;
            return;
        } else if (FlagBank_Test(z->flag) != 0) {
            msg = z->msg2;
        } else {
            install_job(8, 7, D_006D67BC[0], o->kind);
            gJobs[p][8].args[0] = z->flag;
            gJobs[p][8].args[1] = msg;
            FlagBank_Set(z->flag);
            return;
        }
    }
    /* Characters with their own message: others get nothing. */
    if (z->mask != 0) {
        if (!(z->mask & (1 << kind))) {
            return;
        }
        msg = z->msgBy[kind];
    }
    /* Once the run of messages has reached its end, set the zone's flag. */
    if (z->mode != -1 && z->count >= z->max) {
        if (z->mode == 0) {
            EvFlag_PutAsOurs(z->val, 1);
        } else if (z->mode == 1) {
            if (is_session_offline() == 1) {
                PlayerFlag_Put(z->val, 1, o->kind);
            } else {
                PlayerFlag_Put(z->val, 1, 0);
            }
        }
    }
    /* A run of messages: show the next one each visit, stopping at the last. */
    if (z->max != 0) {
        msg += z->count;
        if (z->count < z->max) {
            z->count++;
        } else {
            z->count = z->max;
        }
    }
    if (z->flag != 0xFFFF) {
        TimedText_ShowMode0WithPriority(msg, 0x3C, 2);
    } else {
        TimedText_ShowMode0WithPriority(msg, 0x3C, 4);
    }
    if (z->snd != 0xFF) {
        Camera_ForceRoomCamera(z->snd, z->arg);
    }
    if (z->once != 0) {
        z->on = 0;
    }
}
#endif

#pragma push
/* Written this way so it rebuilds the original exactly; the game plays the same. match: -O4 for this function (the
   flag number and word index take the original's registers) */
#pragma optimization_level 4
/* Sets flag n if it is not set yet: which 0 is an event flag (told to the other players), anything else a flag of
   player flag block 0. The door zones call it when a character goes through a door.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_missing_session_flag(s32 which, s32 n) {
    u32 w;
    s32 k;
    s32 i;

    if (which == 0) {
        w = gEventFlags[(u32)(u16)n >> 5];
        if (!(w & (1 << ((u16)n & 0x1F)))) {
            EvFlag_PutAsOurs((u16)n, 1);
        }
    } else {
        k = (u16)n;
        i = k >> 5;
        k &= 0x1F;
        if (!(gWorldState.flags[i] & (1 << k))) {
            gWorldState.flags[i] |= 1 << k;
        }
    }
}
#pragma pop

/* Answers the sub-kind (2 or 6) of the first lift zone (kind 6) with this id that has one of those two; -1 when
   none. Zone_CheckLiftFloor uses it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Zone_GetKind6Value(u8 id) {
    Aot *a;
    s32 state;

    if (gFreeZoneCount == 0x80) {
        return -1;
    }
    a = gZoneList;
    while (a != NULL) {
        if (a->type != 6) {
            a = a->prev;
        } else if (a->p.w[5] != id) {
            a = a->prev;
        } else {
            switch (state = a->p.w[3]) {
            case 6:
            case 2:
                return state;
            }
            a = a->prev;
        }
    }
    return -1;
}

/* Makes a zone of kind 0x86 from a copy of footprint src and heights b (bottom) and c (top), on from the start; NULL
   when none is free. Typewriter_Update calls it each frame for the typewriter you save at.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
Aot *Zone_CreateKind86(void *src, s32 b, s32 c) {
    Aot *a = Zone_Alloc(0);

    if (a == NULL) {
        return a;
    }
    a->type = 0x86;
    FIELD(a, u8, 0x31) = 0;
    FIELD(a, u8, 0x3D) = 0;
    FIELD(a, u8, 0x32) = 0;
    memcpy(a, src, 0x20);
    FIELD(a, s32, 0x20) = b;
    FIELD(a, s32, 0x24) = c;
    memset((u8 *)a + 0x40, 0, 0x80);
    a->on = 1;
    return a;
}

/* Places a character at the lift zone whose id is the low 7 bits of arg (the high bit picks the high end, sub-kind
   5, else the low end, 4): at the zone's model, offset by the character's motion group and turned to the zone's
   facing, standing on the zone's floor height. Kind-6 zones are lift and ladder spots; their sub-kind 4 is the low
   end, 5 the high end. Char_StartDoorOrPose (mode 4) calls it when a character starts on a lift.
   @bug: its callers pass a full 32-bit number where it takes one byte (an old-style definition, so the compiler does
   not check it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zone_PlaceActorAtLift(arg, actor)
    u8 arg;
    void *actor;
{
    LiftActor *o = (LiftActor *)actor;
    f32 trans[3];
    f32 off[3];
    Mat44 rot;
    Aot *z;
    Aot *found;
    s32 id;
    s32 hi;
    s32 kind;

    if (gFreeZoneCount == 0x80) {
        return;
    }
    z = gZoneList;
    id = arg & 0x7F;
    hi = arg & 0x80;
    found = NULL;
    /* Look through the zone list for the lift zone with this id and end. */
    while (z != NULL) {
        if (z->type != 6) {
            z = z->prev;
        } else {
            kind = z->p.w[3];
            if (!(kind == 4 || kind == 5)) {
                z = z->prev;
            } else if (z->p.w[5] != id) {
                z = z->prev;
            } else if (kind == 4 && hi != 0) {
                z = z->prev;
            } else if (kind == 5 && hi == 0) {
                z = z->prev;
            } else {
                found = z;
                z = z->prev;
            }
        }
    }
    /* Stand the character at that end: the zone model's place plus the character's offset, at the floor height,
       facing the zone's way. */
    if (found != NULL) {
        Mtx_SetAngles(0, found->p.w[2], 0, (f32 *)&rot);
        flvecApplyMat33(off, &D_006D77F0[(u8)o->motionGroup].x, &rot);
        flmatGetTrans(trans, D_00470090.mats[found->p.w[8]]);
        Vec3_Add(o->pos, off, trans);
        o->pos[1] = (f32)found->unk20[0];
        *(LiftStandVec *)o->standPos = *(LiftStandVec *)o->pos;
        o->rot[1] = o->standHeading = found->p.w[2];
        o->walkOn = 200.0f;
        o->unkABB = found->p.w[8];
        o->doorPending = 1;
    }
}

/* As Zone_PlaceActorAtLift, and also sets the character's door action: 0x10 at the low end (sub-kind 4), 0x0F at the
   high end. Actor_PlaceFromRoomData calls it when a character is placed from the room's data.
   @bug: a caller passes a pointer where it takes the byte side.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Zone_PlaceActorAtSide(void *actor, u8 side) {
    Character *o = (Character *)actor;
    f32 trans[3];
    f32 off[3];
    Mat44 rot;
    Aot *z;
    Aot *found;
    s32 id;
    s32 hi;
    s32 kind;

    if (gFreeZoneCount == 0x80) {
        return;
    }
    z = gZoneList;
    id = side & 0x7F;
    hi = side & 0x80;
    found = NULL;
    /* Look through the zone list for the lift zone with this id and end. */
    while (z != NULL) {
        if (z->type != 6) {
            z = z->prev;
        } else {
            kind = z->p.w[3];
            if (!(kind == 4 || kind == 5)) {
                z = z->prev;
            } else if (z->p.w[5] != id) {
                z = z->prev;
            } else if (kind == 4 && hi != 0) {
                z = z->prev;
            } else if (kind == 5 && hi == 0) {
                z = z->prev;
            } else {
                found = z;
                z = z->prev;
            }
        }
    }
    /* Stand the character at that end, as Zone_PlaceActorAtLift does, and pick the door action for that end. */
    if (found != NULL) {
        Mtx_SetAngles(0, found->p.w[2], 0, (f32 *)&rot);
        flvecApplyMat33(off, &D_006D77F0[(u8)o->motionGroup].x, &rot);
        flmatGetTrans(trans, D_00470090.mats[found->p.w[8]]);
        Vec3_Add(o->pos, off, trans);
        o->pos[1] = (f32)found->unk20[0];
        *(LiftStandVec *)o->standPos = *(LiftStandVec *)o->pos;
        o->rot[1] = o->standHeading = found->p.w[2];
        o->walkOn = 200.0f;
        o->doorModel = found->p.w[8];
        o->doorPending = 1;
        if (found->p.w[3] == 4) {
            o->doorAction = 0x10;
        } else {
            o->doorAction = 0x0F;
        }
    }
}

/* Each frame while a character rides a lift, tells whether it has reached the end of the lift zone of its model.
   Going up (upper 0): reached within 25 game units of the zone's top; going down: within 75 units of the model's
   base. Answers 0 when there is no such zone or that end is blocked, 1 not there yet, 2 reached, and 3 reached at a
   top whose zone has sub-kind 6. Char_StepLiftZones and the lift steps call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Zone_CheckLiftFloor(s32 upper, DrawObjFull *actor) {
    f32 trans[3];
    Aot *z;
    Aot *found;

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    found = NULL;
    /* Find the lift zone (sub-kind 3) of the character's lift model. */
    while (z != NULL) {
        if (z->type != 6) {
            z = z->prev;
        } else if (z->p.w[3] != 3) {
            z = z->prev;
        } else if (z->p.w[8] != (u8)actor->unkABB) {
            z = z->prev;
        } else {
            found = z;
            z = z->prev;
        }
    }
    if (found == NULL) {
        return 0;
    }
    flmatGetTrans(trans, D_00470090.mats[found->p.w[8]]);
    /* Going up: near the top yet? Going down: near the bottom yet? */
    if ((u8)upper == 0) {
        if ((f32)found->unk20[1] - actor->unk38[1] < 25.0f) {
            if (found->p.w[4] & 1) {
                return 0;
            }
            if (6.0f == (f32)Zone_GetKind6Value(found->p.b[20])) {
                return 3;
            }
            return 2;
        }
    } else {
        if (actor->unk38[1] - trans[1] < 75.0f) {
            return (found->p.w[4] & 2) ? 0 : 2;
        }
    }
    return 1;
}
