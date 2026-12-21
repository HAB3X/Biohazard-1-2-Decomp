// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > combat > hit shapes > hit_shapes.c */
/* Hit shapes: the sphere or capsule round each character, pushing overlapping characters apart, and the shadow that
   follows the shape. */

#include "common.h"
#include "options.h"
#include "object.h"
#include "model.h"
#include "game.h"
#include "gamedecl.h"
#include "ver.h"
#include "actor_step.h"
#include "vu0.h"
#include "hit_shapes_decls.h"

/* Clears n bytes (the game's inline loop). */
#define CLEAR(p, n)                                                                         \
    {                                                                                       \
        u8 *q_ = (u8 *)(p);                                                                 \
        s32 n_ = (n);                                                                       \
        if (q_ != NULL) {                                                                   \
            do {                                                                            \
                *q_++ = 0;                                                                  \
            } while (--n_ != 0);                                                            \
        }                                                                                   \
    }

/* A character's blob shadow, as its shadow def says: kind 0 under one point between two bones,
   kind 1 stretched between two such points. */
typedef struct {
    s16 kind;           /* 0x00 */
    s16 size;           /* 0x02 */
    u8 b0, b1;          /* 0x04: the first point's bones */
    u8 b2, b3;          /* 0x06: the second's */
    f32 v0[3];          /* 0x08 */
    f32 v1[3];          /* 0x14 */
    f32 v2[3];          /* 0x20 */
    f32 v3[3];          /* 0x2C */
} ShadowDef;

/* A character's hit shape for the frame (from its shadow def): a capsule from a to b. */
typedef struct {
    f32 a[3];           /* 0x00 */
    f32 b[3];           /* 0x0C */
    f32 r;              /* 0x18: its radius */
    f32 d[3];           /* 0x1C: b - a */
    f32 c[3];           /* 0x28: its middle */
    f32 bound;          /* 0x34: the radius of a sphere round it all */
} HitShape;

/* How far a held character was pushed this frame. */
typedef struct {
    f32 x, y, z;
} HitPush;

/* The things held to be hit this frame. */
typedef struct {
    u16 mask;           /* 0x0: the kinds it collides with */
    u16 kind;           /* 0x2: 1, 2: pushed away (push_actor_pair_apart) */
    DrawObjFull *obj;   /* 0x4 */
} HitEntry;

/* A wall the players can't pass while it is on: below y -870 they stay at least 200 before its z. */
typedef struct {
    u8 on;              /* 0x0 */
    u8 kind;            /* 0x1: 0 is the only one */
    u8 unk2[2];
    DrawObjFull *obj;   /* 0x4 */
} PushWall;



/* NOT USED BY FILE 2: its own is not finished yet. */

/* Records the attacker and target actor identities on a hit, increments the attacker's hit serial, and mirrors the
   log to a projectile's owner when present.
   Both games. */
void Hit_RecordActorPair(void *target, void *packet) {
    HitPairActor *t = (HitPairActor *)target;
    HitPairPacket *p = (HitPairPacket *)packet;
    HitRecvLog *recv = &t->recv;
    HitPairActor *atk = p->owner->parent;
    HitPairActor *sub = NULL;
    HitSendLog *send;
    HitPairActor *tp;

    t->recv.hitGroup = p->group;
    switch (p->owner->kind) {
    case 2:
        recv->atkId = p->owner->set;
        recv->atkKind = p->owner->kind;
        break;
    default:
        recv->atkId = p->owner->id;
        recv->atkKind = p->owner->kind;
        break;
    }
    if (atk == NULL) {
        recv->atkParentId = 0xFF;
        recv->atkParentKind = 0xFF;
        atk = p->owner;
    } else {
        switch (atk->kind) {
        case 2:
            recv->atkParentId = atk->set;
            recv->atkParentKind = atk->kind;
            break;
        default:
            recv->atkParentId = atk->id;
            recv->atkParentKind = atk->kind;
            break;
        }
        sub = p->owner;
    }
    atk->send.serial++;
    send = &atk->send;
    switch (t->kind) {
    case 2:
        send->tgtId = t->set;
        send->tgtKind = t->kind;
        break;
    default:
        send->tgtId = t->id;
        send->tgtKind = t->kind;
        break;
    }
    tp = t->parent;
    if (tp == NULL) {
        send->tgtParentId = 0xFF;
        send->tgtParentKind = 0xFF;
    } else {
        /* @bug: checks tp->kind == 2, then records atk's set/id and kind instead of tp's. */
        switch (tp->kind) {
        case 2:
            send->tgtParentId = atk->set;
            send->tgtParentKind = atk->kind;
            break;
        default:
            send->tgtParentId = atk->id;
            send->tgtParentKind = atk->kind;
            break;
        }
    }
    if (sub != NULL) {
        sub->send.serial = send->serial;
        sub->send.tgtParentId = send->tgtParentId;
        sub->send.tgtParentKind = send->tgtParentKind;
        sub->send.tgtId = send->tgtId;
        sub->send.tgtKind = send->tgtKind;
    }
}
