/* FILE 2 ONLY | game > talk > conditions > conditions_health_checks_f2.c */
/* GAME.BIN: three of File 2's talk conditions (own health percentage, the listener's, how many enemies are shown),
   run by File 2's condition switch whenever a character asks to talk. conditions.c explains conditions.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "savedtarget.h"
#include "item.h"
#include "talkcond.h"
#include "enemy.h"
extern ActorD *gEnemyList;
extern ActorD gPlayers[];
ActorD *Npc_FindByModel(s16 index);

/* File 2's talk condition 0x13: compares the character's health as a percentage of its full health with c->val, by
   operator c->not (0 equal, 1 different, 2 less, 3 more, 4 at most, 5 at least). (File 1's TalkCond_Health compares
   health points.)
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 check_health_percent_condition(TalkCond *rec, ActorD *a) {
    u16 percent = 100.0f * ((f32)a->hp / (f32)a->maxHp);

    switch (rec->not) {
    case 0:
        return percent == rec->val;
    case 1:
        return percent != rec->val;
    case 2:
        return percent < rec->val;
    case 3:
        return percent > rec->val;
    case 4:
        return percent <= rec->val;
    case 5:
        return percent >= rec->val;
    }
    return 0;
}

/* File 2's talk condition 0x14: compares the health percentage of the one the character talks to (a player, or a
   non-player character found by Npc_FindByModel) with c->val, by operator c->not (0 equal, 1 different, 2 less, 3
   more, 4 at most, 5 at least); 0 when it talks to no one.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 check_target_health_condition(TalkCond *rec, ActorD *a) {
    ActorD *target;
    u16 percent;

    if (a->unkDD7 < 0) {
        if (a->unkDD2 < 0) {
            return 0;
        }
        target = &gPlayers[a->unkDD2];
    } else {
        target = Npc_FindByModel(a->unkDD2);
        if (target == NULL) {
            return 0;
        }
    }
    percent = 100.0f * ((f32)target->hp / (f32)target->maxHp);
    switch (rec->not) {
    case 0:
        return percent == rec->val;
    case 1:
        return percent != rec->val;
    case 2:
        return percent < rec->val;
    case 3:
        return percent > rec->val;
    case 4:
        return percent <= rec->val;
    case 5:
        return percent >= rec->val;
    }
    return 0;
}

/* File 2's talk condition 0x21 (File 1's condition_compare_active_enabled_linked): counts the shown enemies that the
   players' aim does not skip (no value 1 in their enemy flags; File 1 skips those tilting to the ground) and compares
   the count with c->val, by operator c->not (0 equal, 1 different, 2 less, 3 more, 4 at most, 5 at least). @bug:
   operator 1 tests "more", as 3 does.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 check_visible_actor_count_condition(TalkCond *rec) {
    s32 count = 0;
    ActorD *actor = gEnemyList;

    while (actor != NULL) {
        if (actor->active != 0 && actor->visible != 0 && (actor->unkCB0 & 1) == 0) {
            count++;
        }
        actor = actor->next;
    }
    switch (rec->not) {
    case 0:
        if (count == rec->val) {
            return 1;
        }
        break;
    case 1: /* @bug: tests greater, as case 3 does; the other conditions test not equal here */
        if (rec->val < count) {
            return 1;
        }
        break;
    case 2:
        if (count < rec->val) {
            return 1;
        }
        break;
    case 3:
        if (rec->val < count) {
            return 1;
        }
        break;
    case 4:
        if (count <= rec->val) {
            return 1;
        }
        break;
    case 5:
        if (count >= rec->val) {
            return 1;
        }
        break;
    }
    return 0;
}
