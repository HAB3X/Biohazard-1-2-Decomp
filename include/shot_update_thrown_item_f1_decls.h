/* FILE 1 ONLY | include > shot_update_thrown_item_f1_decls.h */
#ifndef SHOT_UPDATE_THROWN_ITEM_F1_DECLS_H
#define SHOT_UPDATE_THROWN_ITEM_F1_DECLS_H

#include "common.h"
#include "options.h"
#include "object.h"
#include "shot.h"
#include "thing.h"
#include "vu0.h"

/* Three angles, copied together. */
typedef struct {
    s16 x, y, z, w;
} Rot3s;

typedef struct {
    u8 unk0[0x36];
    u16 itemId;         /* 0x36 */
    u8 unk38[0x200 - 0x38];
    Vec3 pos;           /* 0x200 */
    Vec3 initVel;       /* 0x20C */
    u8 unk218[4];
    s16 rot[3];         /* 0x21C */
    u8 unk222[2];
    Rot3s rotVel;       /* 0x224 */
    u8 unk22C[0x23C - 0x22C];
    u32 flags;          /* 0x23C */
} HeldItemObj;

typedef struct {
    HeldItemObj *obj;
    u8 pad[0x3C - 4];
} HeldItemSlot;

typedef struct {
    s8 active;
    s8 visible;         /* 0x01 */
    u8 pad2;
    u8 slot;            /* 0x03 */
    u8 pad4[4];
    u8 state;           /* 0x08 */
    u8 pad9[3];
    s16 timer;          /* 0x0C */
    u8 padE[4];
    s16 life;           /* 0x12: frames left */
    u8 pad14[0x28 - 0x14];
    void *owner;        /* 0x28 */
    u8 pad2C[0x38 - 0x2C];
    Vec3 pos;           /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 heading;        /* 0x92 */
    u8 pad94[4];
    Rot3s rotVel;       /* 0x98 */
    u8 padA0[0xC0 - 0xA0];
    Vec3 vel;           /* 0xC0 */
    u8 padCC[0x114 - 0xCC];
    u8 hitInfo[8];      /* 0x114: [1]=flags, [2]=hit, [3..6]=parts */
    u8 pad11C[0x160 - 0x11C];
    Vec3 normal;        /* 0x160 */
} ThrownHeldWork;

extern HeldItemSlot D_003967EC[];
/* match: volatile so the contact byte is reloaded after clearing bit 0 of hitInfo[1]. */
extern volatile u8 D_006D55F0[][3];
extern f32 D_00239CF0;
extern f32 D_00239D54;

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void construct_actor_surface_tagged_orange(Thing *owner, f32 *pos);
void route_packed_sound_byte(DrawObjFull *w, u8 snd);
void Attack_StartFromList(void *w, u8 a, s32 b);
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
Shot *create_shot(DrawObjFull *owner, s32 mode, s32 kind, s32 item, f32 *matrix, f32 *pos, s32 life);

void Shot_UpdateThrownItem(Shot *shot);

#endif
