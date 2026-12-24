/* FILE 2 ONLY | game > enemies > enemies_f2.c */
/* File 2 helpers shared by enemy kinds: tilt and move by type, hide by type, a step that waits for the target's
   motion 0xB0, and the check for listed types. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "options.h"
#include "actor_f2.h"
#include "model.h"
#include "effect.h"
#include "job.h"
#include "game_enemies_decls.h"
#include "enums/enemy_type.h"
#include "enemies_f2_decls.h"

void func_00630E60(Thing *t);

void Enemy_StartAction1ByOnline(Thing *t);


/* Runs the step of its own that an enemy of kind 0, 6, 7 or 0x24 has.
   File 2 only. */
void Enemy_ApplyTiltAndMoveByType(Thing *t) {
    switch (t->kind) {
    case ENEMY_LICKER:
        Licker_ApplyTiltAndMove(t);
        break;
    case ENEMY_GIANT_BEE:
        GiantBee_ApplyTiltAndMove(t);
        break;
    case ENEMY_GIANT_SPIDER:
        GiantSpider_ApplyTiltAndMove(t);
        break;
    case ENEMY_SCISSORTAIL:
        func_00630E60(t);
        break;
    }
}

/* Hides the enemy and sets one of its unnamed state bytes by its kind (unknowns.tsv).
   File 2 only. */
void Enemy_HideByType(Thing *o) {
    if (o != NULL) {
        o->visible = 0; /* not drawn */
        switch (o->kind) {
        case ENEMY_ZOMBIE:
            FIELD(o, u8, 0xC48) = 0x11;
            break;
        case ENEMY_ALPHA_HUNTER:
            FIELD(o, u8, 0xC48) = 1;
            break;
        case ENEMY_LEECHMAN:
            FIELD(o, u8, 0xC48) = 1;
            break;
        case 0x20:
            FIELD(o, u8, 0xC48) = 7;
            break;
        case 0x29:
            FIELD(o, u8, 0xC48) = 2;
            break;
        case ENEMY_THANATOS:
            FIELD(o, u8, 0xC48) = 4;
            break;
        case 0x2D:
            FIELD(o, u8, 0xC48) = 1;
            break;
        }
    }
}

/* Loads an enemy set entry's state into its enemy when the entry is in the current room (health, posture and the
   action its type starts in); otherwise hides the enemy and sets its reset code.
   Both games; File 2 gives type 32 code 6, drops type 33 and starts type 45 in action 7 instead.
   File 2 only. */
void EnemySet_ApplyToEnemy(Thing *t, EnemySet *rec) {
    if (t != NULL) {
        if (rec->room == gOptionsRoom[0]) {
            t->visible = 0; /* not drawn */
            t->hp = rec->hp;
            t->posture = rec->posture;
            memset(&t->act[0], 0, 4);
            memset(&t->unkC[0], 0, 8);
            switch (t->kind) {
            case ENEMY_ZOMBIE:
                t->act[0] = 7;
                if (rec->unk23[1] >= 0x10) {
                    t->act[1] = 5;
                } else {
                    t->act[1] = 4;
                }
                break;
            case ENEMY_ALPHA_HUNTER:
                t->act[0] = 7;
                if (rec->unk23[1] >= 0x10) {
                    t->act[1] = 1;
                } else {
                    t->act[1] = 0;
                }
                break;
            case ENEMY_LEECHMAN:
                t->unkC2B = 2;
                break;
            case 32:
                t->unkC2B = VER(5, 6);
                break;
#ifndef VERSION_F2
            case 33:
                t->unkC2B = 1;
                break;
#endif
            case 41:
                t->unkC2B = 1;
                break;
            case ENEMY_THANATOS:
                t->unkC2B = 2;
                break;
            case 45:
#ifdef VERSION_F2
                t->act[0] = 7;
                if (rec->unk23[1] >= 0x10) {
                    t->act[1] = 3;
                } else {
                    t->act[1] = 2;
                }
#else
                if (rec->unk23[1] >= 0x10) {
                    t->unkC2B = 3;
                } else {
                    t->unkC2B = 2;
                }
#endif
                break;
            }
        } else {
            Enemy_HideByType(t);
        }
    }
}

/* Runs the handler of the enemy's current step while its target stays in state 0xB0; when the target leaves that
   state during steps 2 to 5, gives up and goes on to another action.
   File 2 only. */
void Enemy_RunStepWhileTargetInMotionB0(Thing *t) {
    DrawObjFull *target = t->target;

    t->moveFlags = 0x2C;
    t->enemyFlags |= 0x2000;
    if (target->motionKind != 0xB0 && t->act[2] > 1 && t->act[2] < 6) {
        Enemy_StartAction1ByOnline(t);
        t->enemyFlags &= ~0x2000;
    } else {
        D_00726A60[t->act[2]](t);
    }
}

/* Tells whether byte 2 of an enemy set (the enemy type) is one of the eleven kinds listed.
   File 2 only. */
s32 Enemy_IsInListedTypes(u16 idx) {
    s32 r = 0;

    switch (gEnemySets[idx].type) {
    case 4:
    case 0x11:
    case 0x22:
    case 0x25:
    case 0x2E:
    case 0x35:
    case 0x36:
    case 0x39:
    case 0x3A:
    case 0x3C:
    case 0x3D:
        r = 1;
        break;
    }
    return r;
}
