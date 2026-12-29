/* FILE 2 ONLY | include > collision_proxies_f2_decls.h */
#ifndef COLLISION_PROXIES_F2_DECLS_H
#define COLLISION_PROXIES_F2_DECLS_H

#include "common.h"
#include "thing.h"
#include "trigger_zones_decls.h"

/* A record of a zone in the room's data. */
typedef struct {
    s32 kind;           /* 0x00 */
    s32 unk4;           /* 0x04 */
    u8 shape[0x20];     /* 0x08 */
    u8 size[8];         /* 0x28 */
    u8 settings[0x80];  /* 0x30 */
} RoomZoneRecord;

/* The list of those records. */
typedef struct {
    u8 unk0[4];
    u32 count;          /* 0x04 */
    s32 at[1];          /* 0x08: where each record is, from the list's start */
} RoomZoneList;

/* A door of the room, as far as the kind of its zone. */
typedef struct {
    u8 unk0[0x14];
    u8 kind;            /* 0x14 */
    u8 unk15[0x60 - 0x15];
} RoomZoneDoor;

/* What the room notes of its zones. */
typedef struct {
    u8 unk0[0x2E80];
    u8 model[0x4F40 - 0x2E80];  /* 0x2E80 */
    RoomZoneDoor door[16];      /* 0x4F40 */
} RoomZoneMarks;

extern RoomZoneMarks D_00470090;
extern f32 D_0047507C[];    /* the height a flying bee keeps to */
extern u8 *gScenarioSoundBanks[]; /* a sound bank id for each scenario */

extern void (*D_00718824[])(void *job);
extern u8 D_00718E30[];     /* per zone kind: its order (Zone.order) */

void EvFlag_PutAsOurs(s32 id, s32 on);
s32 is_locally_controlled_actor(DrawObjFull *o);
void install_job(s32 slot, s32 kind, void (*fn)(void *job), u8 player);
Aot *Zone_Alloc(s32 at);
Aot *create_type84_proxy(Aot *p);
Aot *create_inactive_type85_proxy(Aot *p);
void Zone_ResetKind5(Aot *p);
void reproject_only_proxy_corners_one(Aot *p);

#endif
