// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > combat > hit shapes > hit_shapes.c */
/* Keeping note of who hit whom: the attacker's side and the target's side of each hit. */

#include "common.h"
#include "options.h"
#include "object.h"
#include "model.h"
#include "game.h"
#include "gamedecl.h"
#include "ver.h"
#include "actor_step.h"
#include "vu0.h"
#include "enums/actor_type.h"
#include "hit_shapes_decls.h"

/* Notes on both sides of a hit who the other was. The target keeps who hit it, and who that one belongs to when it is a
   thing such as a shot. The attacker counts one more hit and keeps who it hit; when a shot did the hitting, that note
   is kept by the one who fired it, and copied to the shot. */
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
    case ACTOR_TYPE_ENEMY:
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
        case ACTOR_TYPE_ENEMY:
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
    case ACTOR_TYPE_ENEMY:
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
        /* @bug: checks tp->kind for an enemy, then records atk's set/id and kind instead of tp's. */
        switch (tp->kind) {
        case ACTOR_TYPE_ENEMY:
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
