// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > combat > attacks_in_progress.c */
/* Attacks in progress: the list of them, run once a frame, and the balls each actor can be hit at. An attack has its
   attacker, its record (gAttackDefsMain and the two lists after it), a delay, the frames it lasts, how many hits it may
   make and the frames between them. Damage to the room's doors is added up for each door; on the doors the scenario
   marks, only half of a player's attack counts and a fifth of any other. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"
#include "model.h"
#include "enums/actor_type.h"
#include "attacks_in_progress_decls.h"

typedef struct {
    s32 kind;           /* 0x00: 1-4 */
} HitDef;

typedef struct {
    u8 unk0[0xA];
    u8 hits;            /* 0x0A: how many */
    u8 interval;        /* 0x0B */
    u8 unkC[0xF - 0xC];
    u8 missSound;       /* 0x0F */
    u8 unk10[4];
    u16 damage;         /* 0x14 */
    u8 unk16[0x19 - 0x16];
    u8 hitSound;        /* 0x19 */
} HitDef2;

typedef struct Hit {
    struct Hit *next;   /* 0x00 */
    u8 unk4[4];
    DrawObjFull *owner; /* 0x08: the attacker */
    u8 active;          /* 0x0C */
    u8 unkD;
    u8 delay;           /* 0x0E */
    u8 count;           /* 0x0F: frames left (0xFF: no limit) */
    HitDef *def;        /* 0x10 */
    HitDef2 *def2;      /* 0x14 */
    u8 unk18[3];
    u8 result;          /* 0x1B: 1 hit */
    u8 unk1C[0x28 - 0x1C];
    u8 hits;            /* 0x28 */
    u8 wait;            /* 0x29 */
    u8 unk2A;
    u8 unk2B;           /* 0x2B */
    DrawObjFull *user;  /* 0x2C: (an attack made by a shot) who fired it */
} Hit;

/* Counts a byte down by one frame, by two at 30 frames a second. A byte at 1 that loses 2 runs round to 0xFF, and is
   put at 0. */
#define TICK(x)                                 \
    if (gOptions.halfRate != 0) {                 \
        (x) -= 2;                               \
        if ((x) == 0xFF) {                      \
            (x) = 0;                            \
        }                                       \
    } else {                                    \
        (x)--;                                  \
    }

/* Adds an attack's damage to target k's total (divided on the targets the scenario marks). */
#define ADD_DAMAGE(h, k, div)                                                              \
    do {                                                                                   \
        if ((k) < 0x10 &&                                                                  \
            (gWorldState.rooms[gOptions.room][3] & (1 << (k)))) {          \
            ROOM_HITS.total[k] += (h)->def2->damage / (div);                              \
        } else {                                                                           \
            ROOM_HITS.total[k] += (s16)(h)->def2->damage;                                 \
        }                                                                                  \
    } while (0)

/* Notes that a player of ours damaged door k, unless one we run did (File 2 only). */
#ifdef VERSION_F2
#define NOTE_DOOR_HIT(k)                            \
    if ((k) < 0x10) {                               \
        if (ROOM_HITS.doors[k].send != 0x80) {     \
            ROOM_HITS.doors[k].send = 1;           \
        }                                           \
    }
#else
#define NOTE_DOOR_HIT(k)
#endif

#define MAX_HIT_BALLS 6     /* (File 2) */

/* One of the balls an actor can be hit at (hitShape, a list ended by radius -1): offset from a bone, radius, bone. */
typedef struct {
    f32 off[3];         /* 0x00 */
    f32 r;              /* 0x0C */
    s32 bone;           /* 0x10 */
} HitSphere;

extern Hit *gAttackList; /* the first attack in progress */
/* A door of the room, as far as whether its damage has to be sent: 1 a player of ours did it, 0x80 one we run. */
typedef struct {
    u8 unk0[0x55];
    u8 send;            /* 0x55 */
    u8 unk56[0xA];
} RoomHitDoor;
extern struct {
    u8 unk0[VER(0x4700, 0x4F00)];
    union {
        s16 total[0x10];    /* 0x4700 / 0x4F00: each target's damage so far */
        RoomHitDoor doors[0x10];
    };
} D_00470090;
/* The room's doors and other targets, as this file sees them. */
#define ROOM_HITS D_00470090
extern DrawObjFull *gHitTargets[64];    /* the actors that can be hit this frame */

void Attack_Release(Hit *h);
s32 Contact_SweepSegment(Hit *h, DrawObjFull *o,
        HitDef *d, s32 *k, s32 *done);
s32 Contact_SweepTrackedPoint(Hit *h, DrawObjFull *o, HitDef *d, s32 *k,
        s32 *done);
s32 Contact_SweepSegmentWithMargin();
s32 Contact_SweepCone();
void restore_packet_response_serial(Hit *h);
void route_packed_sound_byte(DrawObjFull *o, u8 sound);

/* Once a frame: runs each attack's hit test, books its damage and ends the spent ones.
   Runs when Game_UpdateFrame calls it. */
void Attacks_UpdateInProgress(void) {
    Hit *h = gAttackList;
    Hit *next;
    DrawObjFull *owner;
    DrawObjFull *user;
    s32 hitDoor;        /* not 0: a door or its like was hit, number doorNo */
    s32 doorNo;
    s32 done;
    u8 contactFlags;
    HitDef *shape;

    while (h != NULL) {
        owner = h->owner;
        if (owner == NULL) {
            next = h->next;
            Attack_Release(h);
            h = next;
            continue;
        }
        if (owner->active == 0) {
            next = h->next;
            Attack_Release(h);
            h = next;
            continue;
        }
        contactFlags = owner->contactFlags;
        if (contactFlags & 1) {
            next = h->next;
            Attack_Release(h);
            h = next;
            continue;
        }
        if (contactFlags & 2) {
            h->unk2B = 0;
            h = h->next;
            continue;
        }
        if (h->active == 0) {
            h->unk2B = 0;
            h = h->next;
            continue;
        }
        if (h->delay != 0) {
            TICK(h->delay);
            h->unk2B = 0;
            h = h->next;
            continue;
        }
        if (h->count != 0) {
            if ((h->count & 0xFF) != 0xFF) {
                TICK(h->count);
            }
        } else {
            next = h->next;
            Attack_Release(h);
            h = next;
            continue;
        }
        if (h->wait != 0) {
            TICK(h->wait);
            h->unk2B = 0;
            h = h->next;
            continue;
        }
        shape = h->def;
        h->result = 0;
        done = 0;
        switch (shape->kind) {
        case 1:
            hitDoor = Contact_SweepSegment(h, owner, shape, &doorNo,
                    &done);
            break;
        case 2:
            hitDoor = Contact_SweepTrackedPoint(h, owner, shape, &doorNo, &done);
            break;
        case 3:
            hitDoor = Contact_SweepSegmentWithMargin(h, owner, shape, &doorNo, &done);
            break;
        case 4:
            hitDoor = Contact_SweepCone(h, owner, shape, &doorNo, &done);
            break;
        default:
            next = h->next;
            Attack_Release(h);
            h = next;
            continue;
        }
        if (h->result != 0) {
            restore_packet_response_serial(h);
        }
        if (done != 0) {
            if (h->result == 1) {
                route_packed_sound_byte(owner, h->def2->hitSound);
            }
            if (hitDoor != 0) {
                if (owner != NULL) {
                    switch (owner->type) {
                    case ACTOR_TYPE_PLAYER:
                        if (owner->kind == gGame.playerNo) {
                            ADD_DAMAGE(h, doorNo, 2.0f);
                            NOTE_DOOR_HIT(doorNo);
                        }
                        break;
                    case 9: /* a shot or a held weapon: it counts as its user's */
                        user = h->user;
                        if (user == NULL) {
                            break;
                        }
                        if (user->type == ACTOR_TYPE_PLAYER) {
                            if (user->kind == gGame.playerNo) {
                                ADD_DAMAGE(h, doorNo, 2.0f);
                                NOTE_DOOR_HIT(doorNo);
                            }
                            break;
                        }
                    default:
                        if (test_first_room_owner_by_session_mode(gGame.playerNo) != 0) {
                            ADD_DAMAGE(h, doorNo, 5.0f);
#ifdef VERSION_F2
                            if (doorNo < 0x10) {
                                ROOM_HITS.doors[doorNo].send = 0x80;
                            }
#endif
                        }
                        break;
                    }
                }
            } else if (h->result == 0 && is_owner_active(owner) != 0) {
                route_packed_sound_byte(owner, h->def2->missSound);
            }
            if (h->def2->hits < h->hits) {
                next = h->next;
                Attack_Release(h);
                h = next;
                continue;
            }
            h->wait = h->def2->interval;
            h = h->next;
            continue;
        }
        h = h->next;
    }
    RoomSwitches_BroadcastChanges();
    gHitTargetCount = 0;
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Once a frame for an actor: forgets the hits of the last frame and lists the actor among those that can be hit, when
   it has balls to be hit at. While its no-hit timer runs it is not listed, and the timer goes down by one (0xFF: it
   never ends). */
void Actor_ClearContactsAndQueueShape(DrawObjFull *o) {
    u8 noHit;

    o->damage = 0;
    o->staggerDamage = 0;
    o->hitStop = 0;
    o->hitPending = 0;
    o->touched = 0;
    noHit = o->noHitTimer;
    if (noHit != 0) {
        if ((noHit & 0xFF) != 0xFF) {
            o->noHitTimer = noHit - 1;
        }
        return;
    }
    if ((u16)gHitTargetCount < 64 && o->hitShape != NULL) {
        gHitTargets[(u16)gHitTargetCount] = o;
        (*(u16 *)&gHitTargetCount)++;
        return;
    }
}

/* Works out where a character's or an enemy's hit balls are this frame, each from the bone it sits on, and how many
   there are. The sweeps of the attacks test them. File 2 takes the first six at most. */
void Char_UpdateContactSpheres(DrawObjFull *o) {
    HitSphere *h = (HitSphere *)o->hitShape;
    f32 *out;
    s32 n;
    f32 *m;
    Vec3 p;

    if (h == NULL) {
        return;
    }
    out = (f32 *)o->hitPlaces;
#ifdef VERSION_F2
    n = 0;
    while (h->r != -1.0f) {
        if (n >= MAX_HIT_BALLS) {
            h++;
        } else {
            m = (f32 *)((Slot1468 *)o->model)->bones[h->bone];
            flvecApplyMat33(&p.x, h->off, m);
            n++;
            h++;
            out[0] = p.x + m[12];
            out[1] = p.y + m[13];
            out[2] = p.z + m[14];
            out += 3;
        }
    }
#else
    for (n = 0; h->r != -1.0f; h++, out += 3) {
        m = (f32 *)((Slot1468 *)o->model)->bones[h->bone];
        flvecApplyMat33(&p.x, h->off, m);
        n++;
        out[0] = p.x + m[12];
        out[1] = p.y + m[13];
        out[2] = p.z + m[14];
    }
#endif
    o->hitPlaceCount = n;
}

/* Works out where an actor's hit balls are this frame when it has no bones, such as an object: all from its own place
   and turn. File 2 takes the first six at most. */
void Actor_UpdateContactSpheres(DrawObjFull *o) {
    HitSphere *h = (HitSphere *)o->hitShape;
    f32 *out;
    f32 *m;
    s32 n;
    Vec3 p;

    if (h == NULL) {
        return;
    }
    out = (f32 *)o->hitPlaces;
#ifdef VERSION_F2
    n = 0;
    while (h->r != -1.0f) {
        if (n >= MAX_HIT_BALLS) {
            h++;
        } else {
            m = (f32 *)o->mtx;
            flvecApplyMat33(&p.x, h->off, m);
            n++;
            h++;
            out[0] = p.x + m[12];
            out[1] = p.y + m[13];
            out[2] = p.z + m[14];
            out += 3;
        }
    }
#else
    for (n = 0; h->r != -1.0f; h++, out += 3) {
        m = (f32 *)o->mtx;
        flvecApplyMat33(&p.x, h->off, m);
        n++;
        out[0] = p.x + m[12];
        out[1] = p.y + m[13];
        out[2] = p.z + m[14];
    }
#endif
    o->hitPlaceCount = n;
}
